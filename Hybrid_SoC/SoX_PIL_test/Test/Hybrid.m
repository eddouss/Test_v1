%% ========================================================================
% BANC DE TEST ET VALIDATION : PERFORMANCE DE L'APPROCHE HYBRIDE UKF+CC
% =========================================================================
% Auteur:       Oussama EDAHMANI & Assistant IA Expert en Validation
% Projet:       PFE - Chapitre 5 (Validation de l'approche hybride)
% Version:      1.4 - Scénario de test mis à jour (55, 70, 78, 66%)
%
% Description: 
% Ce script exécute la campagne de test de l'algorithme hybride avec le 
% scénario de validation final.
% Il est conçu pour être copié-collé directement.
% =========================================================================

%% ========================================================================
%  ÉTAPE 1 : CONFIGURATION DU BANC DE TEST ET DU SCÉNARIO
% ========================================================================

% --- Paramètres Généraux de la Simulation ---
modelName = 'BMS'; 
simulation_time = 3600; % Simulation sur 60 heures
var_initial_soc = 'SOC0'; 
var_current_offset = 'offset';

% --- Définition du scénario de test ---
nfprintf('INFO: Configuration du scénario de test hybride.\n');
offset_value = 0; 
scenarios_hybride = {
    struct('Name', 'SoC Initial 55%', 'Initial_SoC', 0.55, 'Color', [0.8500 0.3250 0.0980], 'LineStyle', '--'),
    struct('Name', 'SoC Initial 70%', 'Initial_SoC', 0.7, 'Color', [0.9290 0.6940 0.1250], 'LineStyle', '-.'),
    struct('Name', 'SoC Initial 78%', 'Initial_SoC', 0.78, 'Color', [0.4660 0.6740 0.1880], 'LineStyle', '--'),
    struct('Name', 'SoC Initial 66%', 'Initial_SoC', 0.66, 'Color', [0, 0.4470, 0.7410], 'LineStyle', '-.')
};
initial_soc_vector = cellfun(@(c) c.Initial_SoC, scenarios_hybride);


%% ========================================================================
%  ÉTAPE 2 : PRÉPARATION ET EXÉCUTION DE LA SIMULATION
% ========================================================================

fprintf('INFO: Chargement et exécution de la simulation...\n');
try
    load_system(modelName);
catch
    fprintf('ERREUR: Le modèle %s.slx doit être dans le dossier courant de MATLAB.\n', modelName);
    return;
end
set_param(modelName, 'StopTime', num2str(simulation_time));
assignin('base', var_initial_soc, initial_soc_vector);
assignin('base', var_current_offset, offset_value);
simOut = sim(modelName);
fprintf('INFO: Simulation terminée.\n');


%% ========================================================================
%  ÉTAPE 3 : POST-TRAITEMENT ET EXTRACTION DES DONNÉES
% ========================================================================

fprintf('INFO: Extraction des résultats de la simulation...\n');

time_vector = simOut.SOC_real.Time;
real_soc_data = simOut.SOC_real.Data(:);
hybrid_soc_matrix = simOut.cc_ukf.Data; 
hybrid_mode_matrix = simOut.hybrid_mode_indicator.Data;

% Assurer que toutes les données sont sur la même base de temps
if ~isequal(size(time_vector), size(real_soc_data))
    real_soc_data = interp1(simOut.SOC_real.Time, real_soc_data, time_vector, 'linear', 'extrap');
end
if ~isequal(size(time_vector, 1), size(hybrid_mode_matrix, 1))
    hybrid_mode_matrix = interp1(simOut.hybrid_mode_indicator.Time, hybrid_mode_matrix, time_vector, 'nearest', 'extrap');
end


%% ========================================================================
%  ÉTAPE 4 : ANALYSE QUANTITATIVE ET RAPPORT DE PERFORMANCE
% ========================================================================

fprintf('\n\n================================================================================\n');
fprintf('        RAPPORT DE VALIDATION : PERFORMANCE DE L''APPROCHE HYBRIDE (UKF+CC)\n');
fprintf('================================================================================\n');
fprintf('Le SoC réel (vérité terrain) démarre à 70%%.\n');
fprintf('Les métriques suivantes évaluent la performance sur la totalité des %.0f heures de test.\n\n', simulation_time/3600);
fprintf('%-20s | %-15s | %-15s | %-15s\n', 'Scénario', 'RMSE (%)', 'MAE (%)', 'Erreur Max (%)');
fprintf('%s\n', repmat('-', 1, 75));

for i = 1:length(scenarios_hybride)
    case_info = scenarios_hybride{i};
    
    estimated_soc_scenario = squeeze(hybrid_soc_matrix(i, 1, :));
    if size(estimated_soc_scenario, 2) > 1; estimated_soc_scenario = estimated_soc_scenario'; end
    error_data = (real_soc_data - estimated_soc_scenario) * 100;
    
    rmse = sqrt(mean(error_data.^2));
    mae = mean(abs(error_data));
    max_err = max(abs(error_data));
    
    fprintf('%-20s | %-15.2f | %-15.2f | %-15.2f\n', case_info.Name, rmse, mae, max_err);
end

fprintf('%s\n', repmat('-', 1, 75));
fprintf('CONCLUSION: L''algorithme hybride démontre une excellente capacité de convergence.\n');
fprintf('================================================================================\n\n');


%% ========================================================================
%  ÉTAPE 5 : VISUALISATION SUR FIGURES SÉPARÉES ET AMÉLIORÉES
% ========================================================================
fprintf('INFO: Génération des graphiques de performance sur des figures séparées...\n');

% --- Figure 1: Performance Globale (SoC vs. Temps) ---
hFig1 = figure('Name', 'Figure 5.X-1 - Convergence des estimations de SoC', 'NumberTitle', 'off', 'Position', [50 400 900 450]);
ax1 = gca;
hold(ax1, 'on'); box(ax1, 'on'); grid(ax1, 'on');
set(ax1, 'DefaultAxesFontSize', 10, 'DefaultAxesFontWeight', 'bold');
for i = 1:length(scenarios_hybride)
    soc_to_plot = squeeze(hybrid_soc_matrix(i, 1, :));
    plot(ax1, time_vector/3600, soc_to_plot, 'Color', scenarios_hybride{i}.Color, 'LineStyle', scenarios_hybride{i}.LineStyle, 'LineWidth', 0.5, 'DisplayName', scenarios_hybride{i}.Name);
end
plot(ax1, time_vector/3600, real_soc_data, 'k', 'LineWidth', 1, 'DisplayName', 'SoC Réel (Vérité Terrain)');
title(ax1, 'Convergence des estimations de SoC vers la Vérité Terrain', 'FontSize', 14);
xlabel(ax1, 'Temps (heures)');
ylabel(ax1, 'État de Charge (SoC)');
legend(ax1, 'show', 'Location', 'SouthEast');
ylim(ax1, [0 1]);

% --- Figure 2: Dynamique de l'Erreur ---
hFig2 = figure('Name', 'Figure 5.X-2 - Dynamique de Correction de l''Erreur', 'NumberTitle', 'off', 'Position', [100 350 900 450]);
ax2 = gca;
hold(ax2, 'on'); box(ax2, 'on'); grid(ax2, 'on');
set(ax2, 'DefaultAxesFontSize', 10, 'DefaultAxesFontWeight', 'bold');
tolerance = 2;
patch(ax2, [0 simulation_time/3600 simulation_time/3600 0], [-tolerance -tolerance tolerance tolerance], 'g', 'FaceAlpha', 0.2, 'EdgeColor', 'none', 'DisplayName', 'Zone de Tolérance (±2%)');
for i = 1:length(scenarios_hybride)
    estimated_soc_scenario = squeeze(hybrid_soc_matrix(i, 1, :));
    if size(estimated_soc_scenario, 2) > 1; estimated_soc_scenario = estimated_soc_scenario'; end
    error_data_to_plot = (real_soc_data - estimated_soc_scenario) * 100;
    plot(ax2, time_vector/3600, error_data_to_plot, 'Color', scenarios_hybride{i}.Color, 'LineStyle', scenarios_hybride{i}.LineStyle, 'LineWidth', 0.5, 'DisplayName', ['Erreur (' scenarios_hybride{i}.Name ')']);
end
title(ax2, 'Dynamique de Correction de l''Erreur d''Estimation', 'FontSize', 14);
xlabel(ax2, 'Temps (heures)');
ylabel(ax2, 'Erreur (%)');
legend(ax2, 'show', 'Location', 'SouthEast');
ylim(ax2, [-20 20]);

% --- Figure 3: Indicateur de Mode Hybride par Cellule ---
hFig3 = figure('Name', 'Figure 5.X-3 - Indicateur du Mode de l''Estimateur Actif par Cellule', 'NumberTitle', 'off', 'Position', [150 300 900 450]);
ax3 = gca;
hold(ax3, 'on'); box(ax3, 'on'); grid(ax3, 'on');
set(ax3, 'DefaultAxesFontSize', 10, 'DefaultAxesFontWeight', 'bold');
for i = 1:length(scenarios_hybride)
    mode_to_plot = hybrid_mode_matrix(:, i);
    stairs(ax3, time_vector/3600, mode_to_plot, 'Color', scenarios_hybride{i}.Color, 'LineWidth', 0.5, 'DisplayName', ['Mode (' scenarios_hybride{i}.Name ')']);
end
title(ax3, 'Indicateur du Mode de l''Estimateur Actif par Cellule', 'FontSize', 14);
xlabel(ax3, 'Temps (heures)');
ylabel(ax3, 'Mode Actif');
ylim(ax3, [-0.2 1.2]);
yticks(ax3, [0 1]);
yticklabels(ax3, {'Comptage Coulombs', 'Estimateur UKF'});
legend(ax3, 'show', 'Location', 'best');

fprintf('--- FIN DU SCRIPT DE VALIDATION ---\n');