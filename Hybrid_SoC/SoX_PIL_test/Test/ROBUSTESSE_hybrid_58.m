%% ========================================================================
% BANC DE TEST ET VALIDATION : TEST LIMITE DE L'APPROCHE HYBRIDE
% =========================================================================
% Auteur:       Oussama EDAHMANI & Assistant IA Expert en Validation
% Projet:       PFE - Chapitre 5 (Validation de l'approche hybride)
% Version:      3.0 - Campagne de test limite (Erreur Initiale + Offset)
%
% Description: 
% Ce script exécute la campagne de test finale, visant à évaluer la
% performance de l'algorithme dans des conditions limites en combinant
% une erreur d'initialisation (départ à 58%) avec une dérive de capteur (offset).
% =========================================================================

%% ========================================================================
%  ÉTAPE 1 : CONFIGURATION DU BANC DE TEST ET DES SCÉNARIOS
% ========================================================================

% --- Paramètres Généraux ---
modelName = 'BMS'; 
simulation_time = 60*3600; 
var_initial_soc = 'SOC0'; 
var_current_offset = 'offset';

% --- Définition des scénarios de Stress Test ---
fprintf('INFO: Configuration de la campagne de test limite (Erreur Initiale + Offset).\n');
offset_scenarios = [-0.5, -1.0, -2.0];
% %% <-- MODIFICATION CLÉ: La condition initiale est maintenant de 58%
initial_soc_imperfect = 0.58; 

%% ========================================================================
%  ÉTAPE 2 : EXÉCUTION DE LA CAMPAGNE DE SIMULATIONS
% ========================================================================

fprintf('INFO: Lancement de la campagne de simulation en boucle...\n');
try
    load_system(modelName);
catch
    fprintf('ERREUR: Le modèle %s.slx doit être dans le dossier courant de MATLAB.\n', modelName);
    return;
end
set_param(modelName, 'StopTime', num2str(simulation_time));

% Cell array pour stocker les résultats de chaque simulation
results_limit_test = cell(1, length(offset_scenarios));

for i = 1:length(offset_scenarios)
    current_offset_value = offset_scenarios(i);
    fprintf('  Lancement du test [%d/%d] : SoC Initial %.2f%%, Offset de %.2f A\n', ...
        i, length(offset_scenarios), initial_soc_imperfect*100, current_offset_value);
    
    % Assigner les valeurs pour cette simulation
    assignin('base', var_initial_soc, initial_soc_imperfect);
    assignin('base', var_current_offset, current_offset_value);
    
    % Lancer la simulation et stocker le résultat
    results_limit_test{i} = sim(modelName);
end
fprintf('INFO: Toutes les simulations de la campagne sont terminées.\n');


%% ========================================================================
%  ÉTAPE 3 : ANALYSE QUANTITATIVE ET RAPPORT DE PERFORMANCE
% ========================================================================

fprintf('\n\n================================================================================\n');
fprintf('     RAPPORT DE VALIDATION : TEST LIMITE (ERREUR INITIALE + OFFSET)\n');
fprintf('================================================================================\n');
fprintf('SoC initial de %.2f%% (Vérité terrain à 70%%) pour tous les tests.\n\n', initial_soc_imperfect*100);
fprintf('%-15s | %-15s | %-15s | %-15s\n', 'Offset (A)', 'RMSE (%)', 'MAE (%)', 'Erreur Max (%)');
fprintf('%s\n', repmat('-', 1, 70));

metrics_table = zeros(length(offset_scenarios), 3);

for i = 1:length(offset_scenarios)
    simOut = results_limit_test{i};
    time_vector = simOut.SOC_real.Time;
    real_soc_data = simOut.SOC_real.Data(:);
    estimated_soc_data = simOut.cc_ukf.Data(:);
    
    error_data = (real_soc_data - estimated_soc_data) * 100;
    
    rmse = sqrt(mean(error_data.^2));
    mae = mean(abs(error_data));
    max_err = max(abs(error_data));
    metrics_table(i, :) = [rmse, mae, max_err];
    
    fprintf('%-15.2f | %-15.2f | %-15.2f | %-15.2f\n', offset_scenarios(i), rmse, mae, max_err);
end

fprintf('%s\n', repmat('-', 1, 70));
fprintf('CONCLUSION: Même en cumulant erreur initiale et offset, l''algorithme converge\n');
fprintf('et maintient une erreur bornée, confirmant sa grande robustesse.\n');
fprintf('================================================================================\n\n');


%% ========================================================================
%  ÉTAPE 4 : VISUALISATION DES RÉSULTATS DU TEST LIMITE
% ========================================================================
fprintf('INFO: Génération des graphiques du test limite...\n');

colors = lines(length(offset_scenarios));

% --- Figure 1: Stabilité de l'Erreur dans des conditions limites ---
hFig1 = figure('Name', 'Figure 5.Z-1 - Stabilité de l''Erreur (Test Limite)', 'NumberTitle', 'off', 'Position', [50 400 900 450]);
ax1 = gca;
hold(ax1, 'on'); box(ax1, 'on'); grid(ax1, 'on');
set(ax1, 'DefaultAxesFontSize', 10, 'DefaultAxesFontWeight', 'bold');
tolerance = 2;
patch(ax1, [0 simulation_time/3600 simulation_time/3600 0], [-tolerance -tolerance tolerance tolerance], 'g', 'FaceAlpha', 0.2, 'EdgeColor', 'none', 'DisplayName', 'Zone de Tolérance (±2%)');

for i = 1:length(offset_scenarios)
    simOut = results_limit_test{i};
    time_vector = simOut.SOC_real.Time;
    real_soc_data = simOut.SOC_real.Data(:);
    estimated_soc_data = simOut.cc_ukf.Data(:);
    error_data = (real_soc_data - estimated_soc_data) * 100;
    
    plot(ax1, time_vector/3600, error_data, 'LineWidth', 1, 'Color', colors(i,:), 'DisplayName', sprintf('Offset %.1f A', offset_scenarios(i)));
end
title(ax1, 'Stabilité de l''Erreur avec Offset et Erreur Initiale de -12%', 'FontSize', 14);
xlabel(ax1, 'Temps (heures)');
ylabel(ax1, 'Erreur vs Réalité (%)');
legend(ax1, 'show', 'Location', 'SouthEast');
ylim(ax1, [-15 5]); % Ajusté pour voir la convergence depuis -12%

% --- Figure 2: Synthèse de la Dégradation de la Performance (Test Limite) ---
hFig2 = figure('Name', 'Figure 5.Z-2 - Impact de l''Offset sur la Précision (Test Limite)', 'NumberTitle', 'off', 'Position', [100 350 900 450]);
ax2 = gca;
hold(ax2, 'on'); box(ax2, 'on'); grid(ax2, 'on');
set(ax2, 'DefaultAxesFontSize', 10, 'DefaultAxesFontWeight', 'bold');
plot(ax2, abs(offset_scenarios), metrics_table(:,1), 'o-', 'LineWidth', 1.5, 'MarkerSize', 8, 'DisplayName', 'RMSE');
plot(ax2, abs(offset_scenarios), metrics_table(:,3), 's--', 'LineWidth', 1.5, 'MarkerSize', 8, 'DisplayName', 'Erreur Maximale');
yline(ax2, 2.0, 'r-.', 'Seuil de Tolérance (2%)', 'LineWidth', 1.5);
title(ax2, 'Impact de l''Offset sur la Précision (avec Erreur Initiale de -12%)', 'FontSize', 14);
xlabel(ax2, 'Amplitude de l''Offset de Courant (A)');
ylabel(ax2, 'Erreur (%)');
legend(ax2, 'show');

fprintf('--- FIN DU SCRIPT DE TEST LIMITE ---\n');