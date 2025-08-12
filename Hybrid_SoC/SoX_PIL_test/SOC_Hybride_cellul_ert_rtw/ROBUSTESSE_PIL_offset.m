%% ========================================================================
% BANC DE TEST ET VALIDATION : TEST DE ROBUSTESSE PIL (OFFSET COURANT)
% =========================================================================
% Auteur:       Oussama EDAHMANI & Assistant IA Expert en Validation
% Projet:       PFE - Chapitre 6 (Validation sur Cible Embarquée - PIL)
% Version:      1.1 - Ajout de la pause de validation utilisateur
%
% Description: 
% Ce script exécute une campagne de test en Processor-in-the-Loop (PIL)
% pour évaluer la robustesse de l'algorithme face à une dérive de courant.
% IL DEMANDE UNE AUTORISATION MANUELLE AVANT CHAQUE SIMULATION.
% =========================================================================

%% ========================================================================
%  ÉTAPE 1 : CONFIGURATION DU BANC DE TEST ET DES SCÉNARIOS
% ========================================================================

% --- Paramètres Généraux ---
modelName = 'BMS'; 
simulation_time = 60*3600; 
var_current_offset = 'offset';

% --- Définition des scénarios de test de robustesse ---
fprintf('INFO: Configuration de la campagne de test de robustesse PIL (Offset).\n');
offset_scenarios = [-2.0, -1.0, -0.5];
fprintf('INFO: SoC initial sur cible TMS fixé dans le code (ex: 58%%).\n');

%% ========================================================================
%  ÉTAPE 2 : EXÉCUTION DE LA CAMPAGNE DE SIMULATIONS PIL
% ========================================================================

fprintf('\nINFO: Lancement de la campagne de simulation PIL en boucle...\n');
fprintf('INFO: Assurez-vous que la carte TMS est connectée et flashée.\n');

try
    load_system(modelName);
catch
    fprintf('ERREUR: Le modèle %s.slx doit être dans le dossier courant.\n', modelName);
    return;
end
set_param(modelName, 'StopTime', num2str(simulation_time));

% Cell array pour stocker les résultats de chaque simulation
results_pil_robustness = cell(1, length(offset_scenarios));
stop_campaign = false; % Flag pour arrêter la campagne

for i = 1:length(offset_scenarios)
    current_offset_value = offset_scenarios(i);
    
    fprintf('\n------------------------------------------------------------------\n');
    fprintf('  Prêt pour le test PIL [%d/%d] : Offset de %.2f A\n', ...
        i, length(offset_scenarios), current_offset_value);
    
    % =================================================================
    % %% <-- MODIFICATION CLÉ : DEMANDE D'AUTORISATION UTILISATEUR -->
    % =================================================================
    prompt_message = sprintf('--> Voulez-vous lancer cette simulation? Appuyez sur [ENTRÉE] pour continuer ou tapez ''stop'' pour annuler : ');
    user_response = input(prompt_message, 's'); % 's' pour lire la réponse comme une chaîne de caractères
    
    if strcmpi(user_response, 'stop')
        fprintf('INFO: Campagne de test annulée par l''utilisateur.\n');
        stop_campaign = true;
        break; % Sort de la boucle 'for'
    end
    
    fprintf('  Autorisation reçue. Lancement de la simulation (cela peut prendre du temps)...\n');
    % =================================================================
    
    % Assigner la valeur d'offset pour cette simulation
    assignin('base', var_current_offset, current_offset_value);
    
    % Lancer la simulation PIL et stocker le résultat
    try
        results_pil_robustness{i} = sim(modelName);
        fprintf('  Test avec offset %.2f A terminé avec succès.\n', current_offset_value);
    catch ME
        fprintf('ERREUR: La simulation PIL pour l''offset %.2f A a échoué.\n', current_offset_value);
        fprintf('Message d''erreur : %s\n', ME.message);
        stop_campaign = true;
        break; % Arrête la campagne en cas d'erreur de simulation
    end
end

if ~stop_campaign
    fprintf('\nINFO: Toutes les simulations de la campagne PIL sont terminées.\n');
end

%% ========================================================================
%  ÉTAPE 3 : ANALYSE QUANTITATIVE ET RAPPORT DE PERFORMANCE
% ========================================================================

% Filtrer les résultats pour n'analyser que les simulations qui ont été exécutées
completed_tests_mask = ~cellfun('isempty', results_pil_robustness);
results_to_analyze = results_pil_robustness(completed_tests_mask);
scenarios_analyzed = offset_scenarios(completed_tests_mask);

if isempty(results_to_analyze)
    fprintf('\nINFO: Aucune simulation n''a été exécutée. Fin du script.\n');
    return;
end

fprintf('\n\n================================================================================\n');
fprintf('     RAPPORT DE VALIDATION : ROBUSTESSE PIL (OFFSET COURANT)\n');
fprintf('================================================================================\n');
fprintf('Nombre de tests exécutés : %d / %d\n\n', length(results_to_analyze), length(offset_scenarios));
fprintf('%-15s | %-15s | %-15s | %-15s\n', 'Offset (A)', 'RMSE (%)', 'MAE (%)', 'Erreur Max (%)');
fprintf('%s\n', repmat('-', 1, 70));

metrics_table = zeros(length(results_to_analyze), 3);

for i = 1:length(results_to_analyze)
    simOut = results_to_analyze{i};
    time_vector = simOut.SOC_real.Time;
    real_soc_data = simOut.SOC_real.Data(:);
    estimated_soc_data = simOut.SOC_TMS.Data(:);
    
    estimated_soc_data_interp = interp1(simOut.SOC_TMS.Time, estimated_soc_data, time_vector, 'previous');
    error_data = (real_soc_data - estimated_soc_data_interp) * 100;
    
    rmse = sqrt(mean(error_data.^2));
    mae = mean(abs(error_data));
    max_err = max(abs(error_data));
    metrics_table(i, :) = [rmse, mae, max_err];
    
    fprintf('%-15.2f | %-15.2f | %-15.2f | %-15.2f\n', scenarios_analyzed(i), rmse, mae, max_err);
end

fprintf('%s\n', repmat('-', 1, 70));
fprintf('CONCLUSION: Analyse de robustesse terminée.\n');
fprintf('================================================================================\n\n');


%% ========================================================================
%  ÉTAPE 4 : VISUALISATION DES RÉSULTATS
% ========================================================================
fprintf('INFO: Génération des graphiques du test de robustesse PIL...\n');

colors = lines(length(results_to_analyze));

% --- Figure 1: Convergence de l'Erreur face à l'Offset ---
hFig1 = figure('Name', 'Robustesse PIL - Convergence de l''Erreur', 'NumberTitle', 'off');
ax1 = gca;
hold(ax1, 'on'); box(ax1, 'on'); grid(ax1, 'on');
set(ax1, 'DefaultAxesFontSize', 10, 'DefaultAxesFontWeight', 'bold');
tolerance = 2;
patch(ax1, [0 simulation_time/3600 simulation_time/3600 0], ...
    [-tolerance -tolerance tolerance tolerance], 'g', 'FaceAlpha', 0.15, ...
    'EdgeColor', 'none', 'DisplayName', 'Zone de Tolérance (±2%)');

for i = 1:length(results_to_analyze)
    simOut = results_to_analyze{i};
    time_vector_hr = simOut.SOC_real.Time / 3600;
    real_soc_data = simOut.SOC_real.Data(:);
    estimated_soc_data_interp = interp1(simOut.SOC_TMS.Time, simOut.SOC_TMS.Data(:), simOut.SOC_real.Time, 'previous');
    error_data = (real_soc_data - estimated_soc_data_interp) * 100;
    
    plot(ax1, time_vector_hr, error_data, 'LineWidth', .5, 'Color', colors(i,:), ...
        'DisplayName', sprintf('Offset = %.1f A', scenarios_analyzed(i)));
end
title(ax1, 'Convergence de l''Erreur d''Estimation (PIL) avec Offset de Courant', 'FontSize', 14);
xlabel(ax1, 'Temps (heures)');
ylabel(ax1, 'Erreur vs Réalité (%)');
legend(ax1, 'show', 'Location', 'SouthEast');
ylim(ax1, [-15 5]);

% --- Figure 2: Impact de l'Offset sur la Précision Globale ---
hFig2 = figure('Name', 'Robustesse PIL - Dégradation de la Performance', 'NumberTitle', 'off');
ax2 = gca;
hold(ax2, 'on'); box(ax2, 'on'); grid(ax2, 'on');
set(ax2, 'DefaultAxesFontSize', 10, 'DefaultAxesFontWeight', 'bold');
plot(ax2, abs(scenarios_analyzed), metrics_table(:,1), 'o-', 'LineWidth', .5, 'MarkerSize', 8, 'DisplayName', 'RMSE');
plot(ax2, abs(scenarios_analyzed), metrics_table(:,2), '^-', 'LineWidth', .5, 'MarkerSize', 8, 'DisplayName', 'MAE');
yline(ax2, 2.0, 'r-.', 'Seuil de Tolérance (2%)', 'LineWidth', .5);
title(ax2, 'Impact de l''Amplitude de l''Offset sur la Précision (PIL)', 'FontSize', 14);
xlabel(ax2, 'Amplitude de l''Offset de Courant (A)');
ylabel(ax2, 'Erreur Globale (%)');
legend(ax2, 'show');
grid on;

fprintf('\n--- FIN DU SCRIPT DE ROBUSTESSE PIL ---\n');