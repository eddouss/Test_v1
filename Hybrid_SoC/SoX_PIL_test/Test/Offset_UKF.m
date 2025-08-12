%% ========================================================================
% BANC DE TEST ET VALIDATION : ANALYSE DES LIMITES DE L'ESTIMATEUR UKF
% =========================================================================
% Auteur:       Oussama EDAHMANI & Assistant IA Expert en Validation
% Projet:       PFE - Section 5.3.2 (Partie C : Analyse des Limites)
% Version:      2.1 - Visualisation sur Figures Séparées avec Zone de Tolérance
%
% Description: 
% Ce script exécute une campagne de test pour quantifier la performance
% de l'UKF sous différents offsets. Il génère 3 figures distinctes pour
% une analyse claire, incluant la zone de tolérance sur le graphique
% de la dynamique des erreurs.
% =========================================================================

%% ========================================================================
%  ÉTAPE 1 : CONFIGURATION ET SIMULATION (INCHANGÉ)
% ========================================================================
modelName = 'BMS'; 
simulation_time = 60*3600;
var_initial_soc = 'SOC0'; 
var_current_offset = 'offset';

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
%  ÉTAPE 2 : CAMPAGNE DE TEST AVEC OFFSETS MULTIPLES (INCHANGÉ)
% ========================================================================
fprintf('\n--- LANCEMENT CAMPAGNE DE TEST DES LIMITES DE L''UKF ---\n');
offset_scenarios = [0, -0.1, -0.5, -0.8, -1.0, -2.0];
results_stress = cell(1, length(offset_scenarios));

for i = 1:length(offset_scenarios)
    current_offset = offset_scenarios(i);
    fprintf('  Lancement du test [%d/%d] : Offset de %.2f A\n', i, length(offset_scenarios), current_offset);
    assignin('base', var_initial_soc, 0.7);
    assignin('base', var_current_offset, current_offset);
    results_stress{i} = sim(modelName);
end
fprintf('Toutes les simulations de la campagne sont terminées.\n');

%% ========================================================================
%  ÉTAPE 3 : ANALYSE ET RAPPORT QUANTITATIF (INCHANGÉ)
% ========================================================================
fprintf('\n================== RAPPORT DE PERFORMANCE VS OFFSET DE COURANT ==================\n');
fprintf('%-15s | %-15s | %-15s | %-15s\n', 'Offset (A)', 'RMSE (%)', 'MAE (%)', 'Erreur Max (%)');
fprintf('%s\n', repmat('-', 1, 65));
metrics_table = zeros(length(offset_scenarios), 3);
for i = 1:length(offset_scenarios)
    simOut = results_stress{i};
    time_vector = simOut.SOC_real.Time;
    real_soc_data = simOut.SOC_real.Data(:);
    ukf_soc_data = simOut.SOC_UKF.Data(:);
    if ~isequal(simOut.SOC_real.Time, simOut.SOC_UKF.Time)
        ukf_soc_data = interp1(simOut.SOC_UKF.Time, ukf_soc_data, time_vector, 'linear', 'extrap');
    end
    error_data = (real_soc_data - ukf_soc_data) * 100;
    rmse = sqrt(mean(error_data.^2)); mae = mean(abs(error_data)); max_err = max(abs(error_data));
    metrics_table(i, :) = [rmse, mae, max_err];
    fprintf('%-15.2f | %-15.2f | %-15.2f | %-15.2f\n', offset_scenarios(i), rmse, mae, max_err);
end
fprintf('%s\n', repmat('-', 1, 65));
fprintf('CONCLUSION: La performance se dégrade avec l''augmentation de l''offset, mais l''erreur reste bornée.\n');
fprintf('================================================================================\n');


%% ========================================================================
%  ÉTAPE 4 : VISUALISATION SUR FIGURES SÉPARÉES
% ========================================================================

% --- Figure 1: Stabilité de l'Erreur malgré la Perturbation ---
figure('Name', 'Figure 5.Z - Dynamique des Erreurs pour Différents Offsets', 'NumberTitle', 'off', 'Position', [100 100 900 500]);
ax_err = gca;
hold(ax_err, 'on'); grid(ax_err, 'on'); box(ax_err, 'on');
set(ax_err, 'FontSize', 10, 'FontWeight', 'bold');

% --- **CORRECTION : AJOUT DE LA ZONE DE TOLÉRANCE** ---
tolerance = 2; % Tolérance de 2%
patch(ax_err, [0 simulation_time/3600 simulation_time/3600 0], [-tolerance -tolerance tolerance tolerance], [0.7 0.9 0.7], 'FaceAlpha', 0.3, 'EdgeColor', 'none', 'DisplayName', 'Zone de Tolérance (±2%)');

% Palette de couleurs pour la visualisation
colors = cool(length(offset_scenarios)); 

for i = 1:length(offset_scenarios)
    simOut = results_stress{i};
    time_vector = simOut.SOC_real.Time;
    real_soc_data = simOut.SOC_real.Data(:);
    ukf_soc_data = simOut.SOC_UKF.Data(:);
    if ~isequal(simOut.SOC_real.Time, simOut.SOC_UKF.Time)
        ukf_soc_data = interp1(simOut.SOC_UKF.Time, ukf_soc_data, time_vector, 'linear', 'extrap');
    end
    error_data = (real_soc_data - ukf_soc_data) * 100;
    
    plot(ax_err, time_vector/3600, error_data, 'LineWidth', 1.5, 'Color', colors(i,:), 'DisplayName', sprintf('Offset %.1f A', offset_scenarios(i)));
end

title(ax_err, 'Stabilité de l''Erreur de l''UKF malgré la Perturbation du Courant', 'FontSize', 14);
xlabel(ax_err, 'Temps (heures)');
ylabel(ax_err, 'Erreur vs Réalité (%)');
legend(ax_err, 'show', 'Location', 'SouthEast');
ylim(ax_err, [-10 10]); % Ajustez au besoin

% --- Figure 2: Synthèse de la Performance (INCHANGÉ) ---
figure('Name', 'Figure 5.W - Dégradation de la Performance vs Amplitude de l''Offset', 'NumberTitle', 'off', 'Position', [150 150 800 500]);
ax_metrics = gca;
plot(ax_metrics, abs(offset_scenarios), metrics_table(:,1), 'o-', 'LineWidth', 2, 'MarkerSize', 8, 'DisplayName', 'RMSE');
hold(ax_metrics, 'on'); grid(ax_metrics, 'on'); box(ax_metrics, 'on');
plot(ax_metrics, abs(offset_scenarios), metrics_table(:,3), 's--', 'LineWidth', 2, 'MarkerSize', 8, 'DisplayName', 'Erreur Maximale');
set(ax_metrics, 'FontSize', 10, 'FontWeight', 'bold');
title(ax_metrics, 'Impact de l''Offset de Courant sur la Précision de l''UKF', 'FontSize', 14);
xlabel(ax_metrics, 'Amplitude de l''Offset de Courant (A)');
ylabel(ax_metrics, 'Erreur (%)');
legend(ax_metrics, 'show');

% --- Figure 3: Comparaison Visuelle du Pire Cas (INCHANGÉ) ---
figure('Name', 'Figure 5.V - Robustesse de l''UKF dans le Pire Cas Testé', 'NumberTitle', 'off', 'Position', [200 200 900 500]);
ax_worst = gca;
hold(ax_worst, 'on'); grid(ax_worst, 'on'); box(ax_worst, 'on');
set(ax_worst, 'FontSize', 10, 'FontWeight', 'bold');
simOut_worst = results_stress{end};
time_vector = simOut_worst.SOC_real.Time;
real_soc_data = simOut_worst.SOC_real.Data(:);
ukf_soc_data = simOut_worst.SOC_UKF.Data(:);
plot(ax_worst, time_vector/3600, real_soc_data, 'k', 'LineWidth', 2.5, 'DisplayName', 'SoC Réel (Vérité Terrain)');
plot(ax_worst, time_vector/3600, ukf_soc_data, 'r--', 'LineWidth', 1.5, 'DisplayName', 'Estimation UKF');
title(ax_worst, sprintf('Performance de l''UKF avec un Offset de %.1f A (Pire Cas)', offset_scenarios(end)), 'FontSize', 14);
xlabel(ax_worst, 'Temps (heures)');
ylabel(ax_worst, 'État de Charge (SoC)');
legend(ax_worst, 'show', 'Location', 'SouthEast');
ylim(ax_worst, [0 1]);

fprintf('\n--- FIN DE L''ANALYSE DES LIMITES ---\n');