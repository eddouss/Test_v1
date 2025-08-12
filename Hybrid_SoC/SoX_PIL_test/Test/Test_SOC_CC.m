%% ========================================================================
% BANC DE TEST ET VALIDATION VECTORIEL : LIMITES DU COMPTAGE DE COULOMBS
% =========================================================================
% Auteur:       Oussama EDAHMANI & Assistant IA Expert en Validation
% Projet:       PFE - Section 5.3.1
% Version:      7.1 - Analyse Métrique Complète pour les Deux Campagnes
%
% Description: 
% Ce script exploite la capacité du modèle à traiter des vecteurs pour
% lancer tous les scénarios de la Campagne 1 en une seule simulation.
% Il fournit une analyse métrique détaillée (RMSE, MAE, Erreur Max)
% pour chaque scénario des deux campagnes de test.
% =========================================================================
%% ========================================================================
%  ÉTAPE 1 : CONFIGURATION DU BANC DE TEST
% ========================================================================

% --- Paramètres Généraux ---
modelName = 'BMS'; 
simulation_time = 10*3600;

% --- Noms des variables de pilotage ---
% IMPORTANT: Ces noms de variables sont utilisés dans le modèle Simulink
var_initial_soc = 'SOC0'; 
var_current_offset = 'offset';

% --- Chargement et préparation du modèle ---
fprintf('INFO: Chargement du modèle %s...\n', modelName);
try
    load_system(modelName);
catch
    fprintf('ERREUR: Le modèle %s.slx doit être dans le dossier courant de MATLAB.\n', modelName);
    return;
end
set_param(modelName, 'StopTime', num2str(simulation_time));
fprintf('INFO: Configuration du banc de test terminée.\n');


%% ========================================================================
%  ÉTAPE 2 : CAMPAGNE DE TEST 1 (SENSIBILITÉ À L'ERREUR D'INITIALISATION)
% ========================================================================
fprintf('\n--- LANCEMENT CAMPAGNE 1 : ERREUR D''INITIALISATION (Mode Vectoriel) ---\n');

% --- Définition des scénarios de test ---
scenarios = {
    struct('Name', 'Sur-estimation Initiale (départ 78%)', 'Initial_SoC', 0.78, 'Color', [0.8500 0.3250 0.0980], 'LineStyle', '--'),
    struct('Name', 'Estimation Parfaite (départ 70%)', 'Initial_SoC', 0.70, 'Color', [0.9290 0.6940 0.1250], 'LineStyle', '-.'),
    struct('Name', 'Sous-estimation Initiale (départ 62%)', 'Initial_SoC', 0.62, 'Color', [0, 0.4470, 0.7410], 'LineStyle', '--')
};

% On crée le vecteur des SoC initiaux
initial_soc_vector = [scenarios{1}.Initial_SoC, scenarios{2}.Initial_SoC, scenarios{3}.Initial_SoC];

% --- Préparation de la simulation unique ---
assignin('base', var_initial_soc, initial_soc_vector);
assignin('base', var_current_offset, 0); % Pas d'offset pour ce test

% --- Lancement de la simulation ---
fprintf('  Lancement de la simulation unique avec un vecteur de conditions initiales...\n');
simOut = sim(modelName);
fprintf('  Simulation terminée.\n');

% --- Analyse et Visualisation des résultats ---
figure('Name', 'Résultats Campagne 1 : Analyse de l''Erreur d''Initialisation (Vectoriel)', 'NumberTitle', 'off', 'Position', [100 100 900 600]);

time_vector = simOut.SOC_real.Time;
real_soc_data = simOut.SOC_real.Data;
cc_soc_data_matrix = simOut.SOC_CC.Data;

fprintf('\n================ RAPPORT DE VALIDATION (ERREUR D''INITIALISATION) ================\n');
fprintf('Le SoC réel de référence démarre à 70%%.\n\n');

% Boucle pour analyser et tracer les résultats de chaque scénario
for i = 1:length(scenarios)
    case_info = scenarios{i};
    
    % Extraire la colonne correspondant à ce scénario
    cc_soc_scenario_data = cc_soc_data_matrix(:, i);
    
    % Calculer l'erreur pour ce scénario
    error_data = (real_soc_data - cc_soc_scenario_data) * 100;
    
    % --- **NOUVEAU** : Calcul des métriques pour ce scénario ---
    rmse = sqrt(mean(error_data.^2));
    mae = mean(abs(error_data));
    max_err = max(abs(error_data));
    
    % Affichage des métriques dans la console
    fprintf('--- Scénario : %s ---\n', case_info.Name);
    fprintf('  - Erreur Quadratique Moyenne (RMSE) : %.2f %%\n', rmse);
    fprintf('  - Erreur Absolue Moyenne (MAE)      : %.2f %%\n', mae);
    fprintf('  - Erreur Maximale Absolue           : %.2f %%\n\n', max_err);
    
    % --- Visualisation ---
    subplot(2,1,1); hold on;
    plot(time_vector/3600, cc_soc_scenario_data, 'Color', case_info.Color, 'LineStyle', case_info.LineStyle, 'LineWidth', 1.5, 'DisplayName', case_info.Name);

    subplot(2,1,2); hold on;
    plot(time_vector/3600, error_data, 'Color', case_info.Color, 'LineStyle', case_info.LineStyle, 'LineWidth', 1.5, 'DisplayName', ['Erreur (' case_info.Name ')']);
end

fprintf('CONCLUSION DU TEST: L''erreur initiale est intégralement propagée.\n');
fprintf('L''erreur absolue moyenne (MAE) est directement liée à l''erreur d''initialisation.\n');
fprintf('================================================================================\n');

% Tracer la réalité une seule fois par-dessus
subplot(2,1,1);
plot(time_vector/3600, real_soc_data, 'k', 'LineWidth', 2.5, 'DisplayName', 'SoC Réel (Vérité Terrain)');
legend('show', 'Location', 'best'); % Mettre à jour la légende

% Finalisation des graphiques
grid on; title('Propagation de l''Erreur d''Initialisation par le Comptage de Coulombs'); ylabel('État de Charge (SoC)'); ylim([0, 1]);
subplot(2,1,2); grid on; legend('show', 'Location', 'best');
title('Persistance de l''Erreur d''Estimation dans le Temps'); ylabel('Erreur Absolue (%)'); xlabel('Temps (heures)');
fprintf('\n--- FIN DE LA CAMPAGNE 1 ---\n');


%% ========================================================================
%  ÉTAPE 3 : CAMPAGNE DE TEST 2 (DIVERGENCE DUE À L'OFFSET)
% ========================================================================
fprintf('\n--- LANCEMENT CAMPAGNE 2 : DÉRIVE DU CAPTEUR (STRESS TEST) ---\n');

% Pour ce test, l'entrée SOC0 doit être un scalaire
assignin('base', var_initial_soc, 0.7); 
offsetValue = -1.0;
assignin('base', var_current_offset, offsetValue);
fprintf('  Conditions: SoC initial parfait (70%%), Offset de courant de %.3f A\n', offsetValue);
fprintf('  Lancement de la simulation...\n');
simOut_offset = sim(modelName);
fprintf('  Simulation terminée.\n');

% Analyse et métriques (cette partie était déjà correcte)
time_vector = simOut_offset.SOC_real.Time;
real_soc_data = simOut_offset.SOC_real.Data;
% Important: la sortie est un scalaire car l'entrée était un scalaire
cc_soc_data_offset = simOut_offset.SOC_CC.Data; 
error_offset_data = (real_soc_data - cc_soc_data_offset) * 100;

fprintf('\n================== RAPPORT DE VALIDATION (STRESS TEST OFFSET) ==================\n');
rmse = sqrt(mean(error_offset_data.^2)); mae = mean(abs(error_offset_data));
max_err = max(abs(error_offset_data)); final_err = error_offset_data(end);

fprintf('Conditions du test :\n');
fprintf('  - Durée              : %.1f heures\n', simulation_time/3600);
fprintf('  - Offset de courant  : %.3f A\n', offsetValue);
fprintf('Résultats de performance de l''algorithme de Comptage de Coulombs :\n');
fprintf('  - Erreur Quadratique Moyenne (RMSE) : %.2f %%\n', rmse);
fprintf('  - Erreur Absolue Moyenne (MAE)      : %.2f %%\n', mae);
fprintf('  - Erreur Maximale Absolue           : %.2f %%\n', max_err);
fprintf('  - Erreur Finale (Divergence)        : %.2f %%\n', final_err);
fprintf('CONCLUSION DU TEST: L''algorithme DIVERGE de manière significative.\n');
fprintf('================================================================================\n');

% Visualisation (cette partie était déjà correcte)
figure('Name', 'Résultats Campagne 2 : Analyse de la Divergence du CC', 'NumberTitle', 'off', 'Position', [150 150 800 600]);
subplot(2,1,1);
hold on;
plot(time_vector/3600, real_soc_data, 'k', 'LineWidth', 2.5, 'DisplayName', 'SoC Réel (Vérité Terrain)');
plot(time_vector/3600, cc_soc_data_offset, 'r--', 'LineWidth', 2, 'DisplayName', 'Estimation CC (avec dérive)');
hold off; grid on; legend('show');
title(sprintf('Divergence de l''Estimation avec un Offset de %.2f A', offsetValue));
ylabel('État de Charge (SoC)'); ylim([0, 1]);

subplot(2,1,2);
plot(time_vector/3600, error_offset_data, 'r', 'LineWidth', 2);
grid on;
title('Croissance de l''Erreur d''Estimation due à la Dérive du Capteur');
ylabel('Erreur Absolue (%)'); xlabel('Temps (heures)');
fprintf('\n--- FIN DE LA CAMPAGNE 2 ---\n');