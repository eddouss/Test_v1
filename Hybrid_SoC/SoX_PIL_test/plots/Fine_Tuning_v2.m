%% ========================================================================
% Script d'Optimisation Avancée en 2 Étapes + Prédiction par Modèle
% VERSION VÉRIFIÉE ET CORRIGÉE (Exécution Séquentielle)
% =========================================================================
% Auteur: Oussama EDAHMANI
% Projet: PFE - Design et Simulation d'un BMS
% Objectif: Déterminer le couple (Q, R) idéal par une recherche
%           hiérarchique (large puis affinée) suivie d'une
%           optimisation par modèle de substitution.
% =========================================================================

%% 1. Configuration de l'Environnement et des Paramètres de Test
% -------------------------------------------------------------------------
fprintf('1. Configuration de l''environnement...\n');

modelName = 'BMS'; % ASSUREZ-VOUS QUE LE NOM EST CORRECT
load_system(modelName);

% Durée plus courte pour les simulations d'optimisation, plus rapide
simulation_time_opt = 20*3600; 
set_param(modelName, 'StopTime', num2str(simulation_time_opt));

% Conditions initiales (identiques pour tous les tests)
ModuleAssembly1.Module1.socCell = 0.62;
filter_SOC_initial_guess = 0.70;
initial_R0_guess = 0.9;
SOC0 = repmat(filter_SOC_initial_guess, 4, 1);
R00  = repmat(initial_R0_guess, 4, 1);
assignin('base', 'SOC0', SOC0);
assignin('base', 'R00',  R00);

% Noms des signaux de sortie dans Simulink (À VÉRIFIER)
realSocSignalName = 'SOC_real';
estSocSignalName = 'SOC_UKF';

%% 2. PHASE 1: Recherche Paramétrique LARGE (~30 points)
% -------------------------------------------------------------------------
fprintf('2. Lancement de la PHASE 1 : Recherche Large...\n');

% Plages de valeurs
R_values_coarse = logspace(log10(0.05), log10(1.5), 4);
R_values_coarse = sort([R_values_coarse, 0.3]);
Q_scalar_values_coarse = logspace(-5.5, -2.5, 5);
Q_scalar_values_coarse = sort([Q_scalar_values_coarse, 1e-4]);

results_RMSE_coarse = zeros(length(R_values_coarse), length(Q_scalar_values_coarse));
n_sims_coarse = numel(results_RMSE_coarse);

%% %% CORRECTION DE LA WAITBAR %%
% -------------------------------
h = waitbar(0, 'Phase 1: Initialisation...');
sim_count_coarse = 0; % Initialisation du compteur de simulations

% Boucles séquentielles
for i = 1:length(R_values_coarse)
    for j = 1:length(Q_scalar_values_coarse)
        R_current = R_values_coarse(i);
        Q_current = Q_scalar_values_coarse(j) * diag([1, 10, 0.1]);

        simIn = Simulink.SimulationInput(modelName);
        simIn = simIn.setVariable('R', R_current);
        simIn = simIn.setVariable('Q', Q_current);
        
        simOut = sim(simIn);

        real_ts = simOut.get(realSocSignalName);
        est_ts = simOut.get(estSocSignalName);
        
        real_data = real_ts.Data(:);
        est_data = est_ts.Data(:);
        
        est_data_resampled = interp1(est_ts.Time(:), est_data, real_ts.Time(:));
        error_vector = real_data - est_data_resampled;
        error_vector = error_vector(~isnan(error_vector));
        
        results_RMSE_coarse(i, j) = sqrt(mean(error_vector.^2)) * 100;
        
        %% %% MODIFICATION CLÉ : Mettre à jour la waitbar ICI %%
        sim_count_coarse = sim_count_coarse + 1;
        waitbar(sim_count_coarse / n_sims_coarse, h, ...
            sprintf('Phase 1: Simulation %d/%d', sim_count_coarse, n_sims_coarse));
    end
end
close(h);
fprintf('   Phase 1 terminée. %d simulations effectuées.\n', n_sims_coarse);

% Analyse intermédiaire
[min_rmse_coarse, linear_idx] = min(results_RMSE_coarse(:));
[row_idx, col_idx] = ind2sub(size(results_RMSE_coarse), linear_idx);
best_R_coarse = R_values_coarse(row_idx);
best_Q_scalar_coarse = Q_scalar_values_coarse(col_idx);


%% 3. PHASE 2: Recherche Paramétrique AFFINÉE
% -------------------------------------------------------------------------
fprintf('3. Lancement de la PHASE 2 : Recherche Affinée...\n');

R_values_refined = logspace(log10(best_R_coarse/10), log10(best_R_coarse*10), 5);
Q_scalar_values_refined = logspace(log10(best_Q_scalar_coarse/10), log10(best_Q_scalar_coarse*10), 6);

results_RMSE_refined = zeros(length(R_values_refined), length(Q_scalar_values_refined));
n_sims_refined = numel(results_RMSE_refined);

%% %% CORRECTION DE LA WAITBAR %%
% -------------------------------
h2 = waitbar(0, 'Phase 2: Initialisation...');
sim_count_refined = 0; % Initialisation du compteur

for i = 1:length(R_values_refined)
    for j = 1:length(Q_scalar_values_refined)
        R_current = R_values_refined(i);
        Q_current = Q_scalar_values_refined(j) * diag([1, 10, 0.1]);

        simIn = Simulink.SimulationInput(modelName);
        simIn = simIn.setVariable('R', R_current);
        simIn = simIn.setVariable('Q', Q_current);
        
        simOut = sim(simIn);

        real_ts = simOut.get(realSocSignalName);
        est_ts = simOut.get(estSocSignalName);
        
        real_data = real_ts.Data(:);
        est_data = est_ts.Data(:);
        
        est_data_resampled = interp1(est_ts.Time(:), est_data, real_ts.Time(:));
        error_vector = real_data - est_data_resampled;
        error_vector = error_vector(~isnan(error_vector));
        
        results_RMSE_refined(i, j) = sqrt(mean(error_vector.^2)) * 100;
        
        %% %% MODIFICATION CLÉ : Mettre à jour la waitbar ICI %%
        sim_count_refined = sim_count_refined + 1;
        waitbar(sim_count_refined / n_sims_refined, h2, ...
            sprintf('Phase 2: Simulation %d/%d', sim_count_refined, n_sims_refined));
    end
end
close(h2);
fprintf('   Phase 2 terminée. %d simulations supplémentaires effectuées.\n', n_sims_refined);

% =========================================================================
% LE RESTE DU CODE (PHASES 4 ET 5) EST CORRECT ET N'A PAS BESOIN DE MODIFICATION
% =========================================================================

%% 4. PHASE 3: Optimisation par Modèle de Substitution et Prédiction
% ... (Code inchangé)
fprintf('4. Lancement de la PHASE 3 : Prédiction par Modèle de Substitution...\n');
[R_grid_c, Q_grid_c] = meshgrid(R_values_coarse, Q_scalar_values_coarse);
[R_grid_r, Q_grid_r] = meshgrid(R_values_refined, Q_scalar_values_refined);
all_R_points = [R_grid_c(:); R_grid_r(:)];
all_Q_points = [Q_grid_c(:); Q_grid_r(:)];
all_RMSE_points = [results_RMSE_coarse(:); results_RMSE_refined(:)];
surface_model = fit([all_R_points, all_Q_points], all_RMSE_points, 'cubicinterp');
f_to_minimize = @(x) surface_model(x(1), x(2));
[~, idx_best] = min(all_RMSE_points);
start_point = [all_R_points(idx_best), all_Q_points(idx_best)];
options = optimset('TolX', 1e-12, 'MaxFunEvals', 5000);
[predicted_optimum, predicted_rmse] = fminsearch(f_to_minimize, start_point, options);
predicted_best_R = predicted_optimum(1);
predicted_best_Q_scalar = predicted_optimum(2);
fprintf('\n================== RÉSULTATS DE LA PRÉDICTION ==================\n');
fprintf('RMSE Minimum Prédit par le modèle : %.4f %%\n', predicted_rmse);
fprintf('Valeur de R idéale prédite        : %.4e\n', predicted_best_R);
fprintf('Scalaire de Q idéal prédit        : %.4e\n', predicted_best_Q_scalar);
fprintf('===================================================================\n');


%% 5. PHASE 4: Validation Finale et Visualisation Complète
% ... (Code inchangé)
fprintf('5. Lancement de la PHASE 4 : Validation et Visualisation...\n');
set_param(modelName, 'StopTime', '7200');
assignin('base', 'R', best_R_coarse);
assignin('base', 'Q', best_Q_scalar_coarse * diag([1, 10, 0.1]));
simOut_best_grid = sim(modelName, 'SaveOutput', 'on');
assignin('base', 'R', predicted_best_R);
assignin('base', 'Q', predicted_best_Q_scalar * diag([1, 10, 0.1]));
simOut_predicted = sim(modelName, 'SaveOutput', 'on');
real_ts_final = simOut_predicted.get(realSocSignalName);
est_ts_final = simOut_predicted.get(estSocSignalName);
real_data_final = real_ts_final.Data(:);
est_data_final = est_ts_final.Data(:);
est_data_final_resampled = interp1(est_ts_final.Time(:), est_data_final, real_ts_final.Time(:));
error_vector_final = real_data_final - est_data_final_resampled;
error_vector_final = error_vector_final(~isnan(error_vector_final));
final_real_rmse = sqrt(mean(error_vector_final.^2)) * 100;
fprintf('Le RMSE RÉEL obtenu avec les paramètres prédits est : %.4f %%\n', final_real_rmse);

% --- Plots (Code inchangé)
figure('Name', 'Phase 1: Surface de Recherche Large', 'NumberTitle', 'off');
surf(R_grid_c, Q_grid_c, results_RMSE_coarse', 'FaceAlpha', 0.8, 'EdgeColor', 'k');
hold on;
plot3(best_R_coarse, best_Q_scalar_coarse, min_rmse_coarse, 'r*', 'MarkerSize', 15, 'LineWidth', 3);
text(best_R_coarse, best_Q_scalar_coarse, min_rmse_coarse*1.1, '  Meilleur point de la grille', 'Color', 'red');
hold off;
set(gca, 'XScale', 'log', 'YScale', 'log', 'ZScale', 'lin');
xlabel('Covariance R (log)'); ylabel('Facteur de Q (log)'); zlabel('Erreur RMSE (%)');
title('Surface de Performance Initiale');
colorbar; grid on; view(30, 35);

figure('Name', 'Phase 3: Modèle de Substitution et Données', 'NumberTitle', 'off');
plot(surface_model, [all_R_points, all_Q_points], all_RMSE_points);
hold on;
plot3(predicted_best_R, predicted_best_Q_scalar, final_real_rmse, 'gp', 'MarkerSize', 20, 'LineWidth', 3, 'MarkerFaceColor', 'g');
hold off;
set(gca, 'XScale', 'log', 'YScale', 'log');
xlabel('R'); ylabel('Q'); zlabel('RMSE (%)');
title('Surface Prédite vs. Points de Simulation Réels');
legend('Surface Prédite', 'Points de données réels', 'Optimum Idéal Prédit', 'Location', 'NorthEast');
grid on;

figure('Name', 'Phase 4: Validation - Comparaison Finale', 'NumberTitle', 'off', 'Position', [100 100 900 700]);
time_vec = simOut_predicted.get(realSocSignalName).Time(:);
real_data_vec = simOut_predicted.get(realSocSignalName).Data(:);
est_data_grid = simOut_best_grid.get(estSocSignalName).Data(:);
est_data_predicted = simOut_predicted.get(estSocSignalName).Data(:);
error_grid = (real_data_vec - est_data_grid) * 100;
error_predicted = (real_data_vec - est_data_predicted) * 100;
subplot(2, 1, 1);
plot(time_vec, real_data_vec, 'k-', 'LineWidth', 3, 'DisplayName', 'SoC Réel (Vérité Terrain)');
hold on;
plot(time_vec, est_data_grid, 'b--', 'LineWidth', 2, 'DisplayName', sprintf('SoC Estimé (Meilleur Grille, RMSE=%.3f%%)', min_rmse_coarse));
plot(time_vec, est_data_predicted, 'r-', 'LineWidth', 2, 'DisplayName', sprintf('SoC Estimé (Idéal Prédit, RMSE=%.3f%%)', final_real_rmse));
hold off;
grid on; legend('show', 'Location', 'best');
xlabel('Temps (s)'); ylabel('État de Charge (SoC)');
title('Comparaison de Performance : Meilleur de la Grille vs. Idéal Prédit');
subplot(2, 1, 2);
plot(time_vec, error_grid, 'b--', 'LineWidth', 1.5, 'DisplayName', 'Erreur - Meilleur de la Grille');
hold on;
plot(time_vec, error_predicted, 'r-', 'LineWidth', 2, 'DisplayName', 'Erreur - Idéal Prédit');
hold off;
grid on; legend('show', 'Location', 'best');
xlabel('Temps (s)'); ylabel('Erreur d''estimation (%)');
title('Comparaison des Erreurs d''Estimation');
ylim([-2 2]); 

fprintf('\n\nOptimisation et analyse terminées avec succès !\n');