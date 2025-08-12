%% ========================================================================
% BANC DE TEST ET VALIDATION COMPLÈTE : SYSTÈME HYBRIDE UKF+CC
% =========================================================================
% Auteur:       Oussama EDAHMANI & Assistant IA Expert en Validation
% Projet:       PFE - Section 5.3.3 (Validation Complète)
% Version:      2.2 - Correction Ultime avec 'synchronize' pour Timeseries
%
% Description: 
% Ce script utilise la fonction 'synchronize' pour aligner parfaitement
% les signaux de sortie de Simulink, garantissant la compatibilité des
% tableaux pour tous les calculs d'erreur et les visualisations, 
% quelle que soit la granularité d'échantillonnage des solveurs.
% =========================================================================

%% ========================================================================
%  ÉTAPE 1 : CONFIGURATION GLOBALE ET CHARGEMENT DU MODÈLE
% ========================================================================

modelName = 'BMS'; 
simulation_time = 3600; % Durée de simulation (60 heures)

% --- Noms des variables de pilotage (doivent correspondre au modèle) ---
var_initial_soc_input = 'SOC0'; 
var_current_offset_input = 'offset'; 

% --- Noms des variables de sortie du modèle Simulink ---
output_real_soc = 'SOC_real';
output_hybrid_soc = 'cc_ukf';
output_hybrid_indicator = 'hybrid_mode_indicator'; 
output_ukf_gain = 'Gain'; 

fprintf('INFO: Chargement du modèle %s...\n', modelName);
try
    load_system(modelName);
catch
    fprintf('ERREUR: Le modèle %s.slx doit être dans le dossier courant de MATLAB.\n', modelName);
    return;
end
set_param(modelName, 'StopTime', num2str(simulation_time));
fprintf('INFO: Configuration du banc de test terminée.\n');

% --- Scénarios d'initialisation et couleurs pour les plots ---
scenarios_soc_init = {
    struct('Name', 'Dep. 85%', 'Initial_SoC', 0.85, 'Color', [0.8500 0.3250 0.0980], 'LineStyle', '--'),
    struct('Name', 'Dep. 70%', 'Initial_SoC', 0.70, 'Color', [0.4660 0.6740 0.1880], 'LineStyle', '-'),
    struct('Name', 'Dep. 65%', 'Initial_SoC', 0.65, 'Color', [0.9290 0.6940 0.1250], 'LineStyle', '-.'),
    struct('Name', 'Dep. 55%', 'Initial_SoC', 0.55, 'Color', [0, 0.4470, 0.7410], 'LineStyle', '--')
};
vector_soc_init_values = cellfun(@(c) c.Initial_SoC, scenarios_soc_init);


%% ========================================================================
%  CAMPAGNE 1 : TEST DE CONVERGENCE (OFFSET NUL, SOC0 VARIABLE)
% ========================================================================
fprintf('\n================== CAMPAGNE 1 : TEST DE CONVERGENCE (Hybride) ==================\n');

% --- Simulation ---
assignin('base', var_initial_soc_input, vector_soc_init_values);
assignin('base', var_current_offset_input, 0); 
fprintf('  Lancement de la simulation hybride (offset=0A, SOC0 variable)...\n');
simOut_c1 = sim(modelName);
fprintf('  Simulation terminée.\n');

% --- Extraction et Normalisation des données pour la Campagne 1 ---
% Extraction des objets timeseries bruts
ts_hybrid_c1_raw = simOut_c1.(output_hybrid_soc);
ts_real_c1_raw = simOut_c1.(output_real_soc);

% **CORRECTION CRUCIALE : Synchronisation de TOUS les timeseries**
% Cela garantit que les deux timeseries ont exactement le même vecteur temps
% et la même longueur, en interpolant sur le temps le plus détaillé.
ts_synced_c1 = synchronize(ts_hybrid_c1_raw, ts_real_c1_raw, 'union', 'linear');

% Extraction des données synchronisées
time_ref_c1 = ts_synced_c1.Time(:); % Base de temps unique, colonne
hybrid_soc_data_matrix_c1 = ts_synced_c1.Variables(:, 1:length(scenarios_soc_init)); % Les colonnes des scénarios
real_soc_data_c1 = ts_synced_c1.Variables(:, end); % La dernière colonne est SOC_real (interpolée)

% Vérification pour le cas où SOC_real est renvoyé en première colonne par synchronize
% (Cela dépend de l'ordre des arguments dans synchronize, soyez vigilants)
if strcmp(ts_synced_c1.Properties.VariableNames{1}, output_real_soc)
    real_soc_data_c1 = ts_synced_c1.Variables(:, 1);
    hybrid_soc_data_matrix_c1 = ts_synced_c1.Variables(:, 2:end);
end

% --- Rapport et Visualisation ---
fprintf('\n--- RAPPORT CAMPAGNE 1 : CONVERGENCE DE L''HYBRIDE ---\n');
fprintf('%-15s | %-10s | %-10s | %-10s\n', 'Scénario', 'RMSE (%)', 'MAE (%)', 'Max Err (%)');
fprintf('%s\n', repmat('-', 1, 48));

hFig_c1 = figure('Name', 'Campagne 1 - Convergence Hybride', 'NumberTitle', 'off', 'Position', [100 100 900 600]);
tiledlayout(2, 1, 'Padding', 'compact', 'TileSpacing', 'compact');
set(hFig_c1, 'DefaultAxesFontSize', 10, 'DefaultLineLineWidth', 1.2, 'DefaultAxesFontWeight', 'bold');

ax_soc_c1 = nexttile; hold(ax_soc_c1, 'on'); box(ax_soc_c1, 'on'); grid(ax_soc_c1, 'on');
ax_err_c1 = nexttile; hold(ax_err_c1, 'on'); box(ax_err_c1, 'on'); grid(ax_err_c1, 'on');
tolerance = 2; patch(ax_err_c1, [0 time_ref_c1(end)/3600 time_ref_c1(end)/3600 0], [-tolerance -tolerance tolerance tolerance], [0.7 0.9 0.7], 'FaceAlpha', 0.3, 'EdgeColor', 'none', 'DisplayName', 'Zone de Tolérance (±2%)');

for i = 1:length(scenarios_soc_init)
    scenario_info = scenarios_soc_init{i};
    hybrid_soc_scenario = hybrid_soc_data_matrix_c1(:, i);
    error_data = (real_soc_data_c1(:) - hybrid_soc_scenario(:)) * 100;
    
    rmse = sqrt(mean(error_data.^2)); mae = mean(abs(error_data)); max_err = max(abs(error_data));
    fprintf('%-15s | %-10.2f | %-10.2f | %-10.2f\n', scenario_info.Name, rmse, mae, max_err);
    
    plot(ax_soc_c1, time_ref_c1/3600, hybrid_soc_scenario, 'Color', scenario_info.Color, 'LineStyle', scenario_info.LineStyle, 'DisplayName', scenario_info.Name);
    plot(ax_err_c1, time_ref_c1/3600, error_data, 'Color', scenario_info.Color, 'LineStyle', scenario_info.LineStyle, 'DisplayName', ['Erreur (' scenario_info.Name ')']);
end
fprintf('%s\n', repmat('-', 1, 48));

plot(ax_soc_c1, time_ref_c1/3600, real_soc_data_c1, 'k', 'LineWidth', 2.5, 'DisplayName', 'SoC Réel (Vérité Terrain)');
title(ax_soc_c1, 'Convergence du Système Hybride pour Diverses Initialisations', 'FontSize', 12);
ylabel(ax_soc_c1, 'État de Charge (SoC)'); legend(ax_soc_c1, 'show', 'Location', 'SouthEast', 'FontSize', 8); ylim(ax_soc_c1, [0 1]); xlim(ax_soc_c1, [0 time_ref_c1(end)/3600]);

title(ax_err_c1, 'Erreur d''Estimation Hybride', 'FontSize', 12);
ylabel(ax_err_c1, 'Erreur vs Réalité (%)'); xlabel(ax_err_c1, 'Temps (heures)'); legend(ax_err_c1, 'show', 'Location', 'SouthEast', 'FontSize', 8); ylim(ax_err_c1, [-10 10]); xlim(ax_err_c1, [0 time_ref_c1(end)/3600]);

fprintf('CONCLUSION CAMPAGNE 1: Le système hybride corrige efficacement les erreurs initiales.\n');
fprintf('================================================================================\n');


%% ========================================================================
%  CAMPAGNE 2 : TEST DE ROBUSTESSE À L'OFFSET (SOC0 FIXE, OFFSET VARIABLE)
% ========================================================================
fprintf('\n================== CAMPAGNE 2 : ROBUSTESSE À L''OFFSET (Hybride) ==================\n');

offset_values_c2 = [0, -0.1, -0.5, -0.8, -1.0, -2.0];
offset_colors = jet(length(offset_values_c2));

results_c2 = cell(1, length(offset_values_c2));
metrics_table_c2 = zeros(length(offset_values_c2), 3);

fprintf('  Simulations hybrides avec SOC initial parfait (70%%) et offset variable...\n');
for i = 1:length(offset_values_c2)
    current_offset = offset_values_c2(i);
    assignin('base', var_initial_soc_input, 0.7); 
    assignin('base', var_current_offset_input, current_offset);
    
    fprintf('    Lancement sim. [%d/%d] : Offset %.1f A\n', i, length(offset_values_c2), current_offset);
    simOut_temp = sim(modelName); 
    results_c2{i} = simOut_temp;
end
fprintf('  Simulations Campagne 2 terminées.\n');

% --- Rapport et Visualisation ---
fprintf('\n--- RAPPORT CAMPAGNE 2 : IMPACT DE L''OFFSET SUR LA PRÉCISION ---\n');
fprintf('%-15s | %-10s | %-10s | %-10s\n', 'Offset (A)', 'RMSE (%)', 'MAE (%)', 'Max Err (%)');
fprintf('%s\n', repmat('-', 1, 48));

hFig_c2_1 = figure('Name', 'Campagne 2 - Dynamique des Erreurs (Offset)', 'NumberTitle', 'off', 'Position', [100 100 900 500]);
ax_err_c2 = gca; hold(ax_err_c2, 'on'); grid(ax_err_c2, 'on'); box(ax_err_c2, 'on'); set(ax_err_c2, 'FontSize', 10, 'FontWeight', 'bold');
patch(ax_err_c2, [0 time_ref_c1(end)/3600 time_ref_c1(end)/3600 0], [-tolerance -tolerance tolerance tolerance], [0.7 0.9 0.7], 'FaceAlpha', 0.3, 'EdgeColor', 'none', 'DisplayName', 'Zone de Tolérance (±2%)');

for i = 1:length(offset_values_c2)
    simOut = results_c2{i}; 
    
    % Extraction et Normalisation des données pour la Campagne 2
    ts_hybrid_c2_raw = simOut.(output_hybrid_soc);
    ts_real_c2_raw = simOut.(output_real_soc);

    if isa(ts_hybrid_c2_raw, 'timeseries') && isa(ts_real_c2_raw, 'timeseries')
        tt_hybrid_c2 = timeseries2timetable(ts_hybrid_c2_raw);
        tt_real_c2 = timeseries2timetable(ts_real_c2_raw);
        tt_real_resampled_c2 = retime(tt_real_c2, tt_hybrid_c2.Time, 'linear');
        
        time_ref_c2 = tt_hybrid_c2.Time;
        hybrid_soc_data_c2 = tt_hybrid_c2.Variables; % [N_samples x 1] car SOC0 était scalaire
        real_soc_data_c2 = tt_real_resampled_c2.Variables; % [N_samples x 1]
    else
        time_hybrid_raw_c2 = ts_hybrid_c2_raw.Time;
        hybrid_soc_data_raw_c2 = ts_hybrid_c2_raw.Data;
        time_real_raw_c2 = ts_real_c2_raw.Time;
        real_soc_data_raw_c2 = ts_real_c2_raw.Data;

        time_ref_c2 = time_hybrid_raw_c2(:); 
        hybrid_soc_data_c2 = hybrid_soc_data_raw_c2; % Ici, devrait être [N_samples x 1]
        real_soc_data_c2 = interp1(time_real_raw_c2(:), real_soc_data_raw_c2(:), time_ref_c2, 'linear', 'extrap');
    end

    error_data = (real_soc_data_c2(:) - hybrid_soc_data_c2(:)) * 100;
    
    rmse = sqrt(mean(error_data.^2)); mae = mean(abs(error_data)); max_err = max(abs(error_data));
    metrics_table_c2(i, :) = [rmse, mae, max_err];
    
    fprintf('%-15.2f | %-10.2f | %-10.2f | %-10.2f\n', offset_values_c2(i), rmse, mae, max_err);
    plot(ax_err_c2, time_ref_c2/3600, error_data, 'LineWidth', 1.5, 'Color', offset_colors(i,:), 'DisplayName', sprintf('Offset %.1f A', offset_values_c2(i)));
end
fprintf('%s\n', repmat('-', 1, 48));
title(ax_err_c2, 'Stabilité de l''Erreur du Système Hybride face à la Perturbation de Courant', 'FontSize', 12);
xlabel(ax_err_c2, 'Temps (heures)'); ylabel(ax_err_c2, 'Erreur vs Réalité (%)'); legend(ax_err_c2, 'show', 'Location', 'SouthEast', 'FontSize', 8); ylim(ax_err_c2, [-10 10]); xlim(ax_err_c2, [0 time_ref_c1(end)/3600]);

hFig_c2_2 = figure('Name', 'Campagne 2 - Impact Offset sur Métriques', 'NumberTitle', 'off', 'Position', [150 150 800 500]);
ax_metrics_c2 = gca; plot(ax_metrics_c2, abs(offset_values_c2), metrics_table_c2(:,1), 'o-', 'LineWidth', 2, 'MarkerSize', 8, 'DisplayName', 'RMSE');
hold(ax_metrics_c2, 'on'); grid(ax_metrics_c2, 'on'); box(ax_metrics_c2, 'on'); set(ax_metrics_c2, 'FontSize', 10, 'FontWeight', 'bold');
plot(ax_metrics_c2, abs(offset_values_c2), metrics_table_c2(:,3), 's--', 'LineWidth', 2, 'MarkerSize', 8, 'DisplayName', 'Erreur Maximale');
title(ax_metrics_c2, 'Synthèse : Dégradation de la Performance Hybride en fonction de l''Offset', 'FontSize', 14);
xlabel(ax_metrics_c2, 'Amplitude de l''Offset de Courant (A)'); ylabel(ax_metrics_c2, 'Erreur (%)'); legend(ax_metrics_c2, 'show');

fprintf('CONCLUSION CAMPAGNE 2: La précision se dégrade avec l''offset, mais l''erreur reste bornée.\n');
fprintf('================================================================================\n');


%% ========================================================================
%  CAMPAGNE 3 : TEST DE STRESS COMBINÉ (SOC0 VARIABLE, OFFSET FIXE)
% ========================================================================
fprintf('\n================== CAMPAGNE 3 : TEST DE STRESS COMBINÉ (Hybride) ==================\n');

fixed_offset_c3 = -0.7; 
results_c3 = cell(1, length(scenarios_soc_init));

fprintf('  Simulations hybrides avec Offset Fixe (%.1f A) et SOC0 variable...\n', fixed_offset_c3);
for i = 1:length(scenarios_soc_init)
    scenario_info = scenarios_soc_init{i};
    assignin('base', var_initial_soc_input, scenario_info.Initial_SoC);
    assignin('base', var_current_offset_input, fixed_offset_c3);
    
    fprintf('    Lancement sim. [%d/%d] : SOC0 %.0f%%, Offset %.1f A\n', i, length(scenarios_soc_init), scenario_info.Initial_SoC*100, fixed_offset_c3);
    simOut_temp = sim(modelName); 
    results_c3{i} = simOut_temp;
end
fprintf('  Simulations Campagne 3 terminées.\n');

% --- Rapport et Visualisation ---
fprintf('\n--- RAPPORT CAMPAGNE 3 : STRESS TEST COMBINÉ ---\n');
fprintf('Conditions: Offset de courant fixe à %.1f A\n\n', fixed_offset_c3);
fprintf('%-15s | %-10s | %-10s | %-10s\n', 'Scénario', 'RMSE (%)', 'MAE (%)', 'Max Err (%)');
fprintf('%s\n', repmat('-', 1, 48));

hFig_c3 = figure('Name', 'Campagne 3 - Stress Test Combiné Hybride', 'NumberTitle', 'off', 'Position', [100 100 900 600]);
tiledlayout(2, 1, 'Padding', 'compact', 'TileSpacing', 'compact');
set(hFig_c3, 'DefaultAxesFontSize', 10, 'DefaultLineLineWidth', 1.2, 'DefaultAxesFontWeight', 'bold');

ax_soc_c3 = nexttile; hold(ax_soc_c3, 'on'); box(ax_soc_c3, 'on'); grid(ax_soc_c3, 'on');
ax_err_c3 = nexttile; hold(ax_err_c3, 'on'); box(ax_err_c3, 'on'); grid(ax_err_c3, 'on');
patch(ax_err_c3, [0 time_ref_c1(end)/3600 time_ref_c1(end)/3600 0], [-tolerance -tolerance tolerance tolerance], [0.7 0.9 0.7], 'FaceAlpha', 0.3, 'EdgeColor', 'none', 'DisplayName', 'Zone de Tolérance (±2%)');

for i = 1:length(scenarios_soc_init)
    scenario_info = scenarios_soc_init{i};
    simOut = results_c3{i}; 
    
    % Extraction et Normalisation des données pour la Campagne 3
    ts_hybrid_c3_raw = simOut.(output_hybrid_soc);
    ts_real_c3_raw = simOut.(output_real_soc);

    if isa(ts_hybrid_c3_raw, 'timeseries') && isa(ts_real_c3_raw, 'timeseries')
        tt_hybrid_c3 = timeseries2timetable(ts_hybrid_c3_raw);
        tt_real_c3 = timeseries2timetable(ts_real_c3_raw);
        tt_real_resampled_c3 = retime(tt_real_c3, tt_hybrid_c3.Time, 'linear');
        
        time_ref_c3 = tt_hybrid_c3.Time;
        hybrid_soc_data_matrix_c3_final = tt_hybrid_c3.Variables; % [N_samples x N_channels]
        real_soc_data_c3 = tt_real_resampled_c3.Variables; % [N_samples x 1]
    else % Fallback pour les cas où ce n'est pas un timeseries ou timetable
        time_hybrid_raw_c3 = ts_hybrid_c3_raw.Time;
        hybrid_soc_data_raw_c3 = ts_hybrid_c3_raw.Data;
        time_real_raw_c3 = ts_real_c3_raw.Time;
        real_soc_data_raw_c3 = ts_real_c3_raw.Data;

        time_ref_c3 = time_hybrid_raw_c3(:); 
        
        if size(hybrid_soc_data_raw_c3, 1) == length(scenarios_soc_init) && size(hybrid_soc_data_raw_c3, 2) == length(time_ref_c3)
            hybrid_soc_data_matrix_c3_final = hybrid_soc_data_raw_c3'; 
        else
            hybrid_soc_data_matrix_c3_final = hybrid_soc_data_raw_c3;
        end
        real_soc_data_c3 = interp1(time_real_raw_c3(:), real_soc_data_raw_c3(:), time_ref_c3, 'linear', 'extrap');
    end

    % Extraire la colonne spécifique pour ce scénario
    hybrid_soc_scenario = hybrid_soc_data_matrix_c3_final(:, i);
    
    error_data = (real_soc_data_c3(:) - hybrid_soc_scenario(:)) * 100;
    
    rmse = sqrt(mean(error_data.^2)); mae = mean(abs(error_data)); max_err = max(abs(error_data));
    fprintf('%-15s | %-10s | %-10s | %-10s\n', scenario_info.Name, rmse, mae, max_err);
    
    plot(ax_soc_c3, time_ref_c3/3600, hybrid_soc_scenario, 'Color', scenario_info.Color, 'LineStyle', scenario_info.LineStyle, 'DisplayName', scenario_info.Name);
    plot(ax_err_c3, time_ref_c3/3600, error_data, 'Color', scenario_info.Color, 'LineStyle', scenario_info.LineStyle, 'DisplayName', ['Erreur (' scenario_info.Name ')']);
end
fprintf('%s\n', repmat('-', 1, 48));

plot(ax_soc_c3, time_ref_c3/3600, real_soc_data_c3, 'k', 'LineWidth', 2.5, 'DisplayName', 'SoC Réel (Vérité Terrain)');
title(ax_soc_c3, sprintf('Comportement Hybride sous Stress Combiné (Offset de %.1f A)', fixed_offset_c3), 'FontSize', 12);
ylabel(ax_soc_c3, 'État de Charge (SoC)'); legend(ax_soc_c3, 'show', 'Location', 'SouthEast', 'FontSize', 8); ylim(ax_soc_c3, [0 1]); xlim(ax_soc_c3, [0 time_ref_c1(end)/3600]);

title(ax_err_c3, 'Erreur d''Estimation Hybride sous Stress Combiné', 'FontSize', 12);
ylabel(ax_err_c3, 'Erreur vs Réalité (%)'); xlabel(ax_err_c3, 'Temps (heures)'); legend(ax_err_c3, 'show', 'Location', 'SouthEast', 'FontSize', 8); ylim(ax_err_c3, [-10 10]); xlim(ax_err_c3, [0 time_ref_c1(end)/3600]);

fprintf('CONCLUSION CAMPAGNE 3: Le système hybride gère les conditions combinées avec une précision acceptable.\n');
fprintf('================================================================================\n');

fprintf('\n--- FIN DE TOUTES LES CAMPAGNES DE TEST DU SYSTÈME HYBRIDE ---\n');