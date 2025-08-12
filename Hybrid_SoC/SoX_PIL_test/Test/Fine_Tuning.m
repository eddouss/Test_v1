% %% ========================================================================
% % Script d'Optimisation Automatisée (Version ~30 Tests)
% % =========================================================================
% % Auteur: Oussama EDAHMANI
% % Projet: PFE - Design et Simulation d'un BMS
% % Objectif: Déterminer le couple (Q, R) optimal par une recherche
% %           paramétrique ciblée (~30 simulations).
% % =========================================================================
% 
% %% 1. Configuration de l'Environnement et des Paramètres de Test
% % -------------------------------------------------------------------------
% 
% modelName = 'BMS';
% load_system(modelName);
% simulation_time = 30*3600; % Durée réduite pour accélérer la recherche
% set_param(modelName, 'StopTime', num2str(simulation_time));
% 
% real_SOC_initial = 0.65;
% filter_SOC_initial_guess = 0.70;
% initial_R0_guess = 0.9;
% SOC0 = repmat(filter_SOC_initial_guess, 4, 1);
% R00  = repmat(initial_R0_guess, 4, 1);
% assignin('base', 'SOC0', SOC0);
% assignin('base', 'R00',  R00);
% 
% %% 2. Définition de l'Espace de Recherche Paramétrique (~30 points)
% % -------------------------------------------------------------------------
% fprintf('Définition de l''espace de recherche pour Q et R...\n');
% 
% % Plage de 5 valeurs pour R, centrée autour de 0.3
% R_values = logspace(log10(0.05), log10(1.5), 4); % 4 points de 0.05 à 1.5
% R_values = sort([R_values, 0.3]); % On force l'inclusion de la valeur exacte (total = 5 points)
% 
% % Plage de 6 valeurs pour le facteur d'échelle de Q, centrée autour de 1e-4
% Q_scalar_values = logspace(-5.5, -2.5, 5); % 5 points de ~3e-6 à ~3e-3
% Q_scalar_values = sort([Q_scalar_values, 1e-4]); % On force l'inclusion de la valeur exacte (total = 6 points)
% 
% results_RMSE = zeros(length(R_values), length(Q_scalar_values));
% n_sims = numel(results_RMSE); % Total = 5 * 6 = 30 simulations
% 
% %% 3. Exécution de la Boucle d'Optimisation
% % -------------------------------------------------------------------------
% fprintf('Lancement de la campagne de simulation (%d exécutions)...\n', n_sims);
% h = waitbar(0, 'Lancement de la campagne de simulation...');
% sim_count = 0;
% 
% for i = 1:length(R_values)
%     for j = 1:length(Q_scalar_values)
%         sim_count = sim_count + 1;
%         waitbar(sim_count / n_sims, h, sprintf('Simulation %d/%d...', sim_count, n_sims));
% 
%         R_current = R_values(i);
%         Q_current = Q_scalar_values(j) * diag([1, 10, 0.1]);
%         assignin('base', 'R', R_current);
%         assignin('base', 'Q', Q_current);
% 
%         simOut = sim(modelName, 'SaveOutput', 'on');
% 
%         real_ts = simOut.get('realSOC');
%         est_ts = simOut.get('estimatedSOC');
% 
%         real_data = real_ts.Data(:);
%         est_data = est_ts.Data(:);
% 
%         est_data_resampled = interp1(est_ts.Time(:), est_data, real_ts.Time(:));
%         error_vector = real_data - est_data_resampled;
%         error_vector = error_vector(~isnan(error_vector));
% 
%         results_RMSE(i, j) = sqrt(mean(error_vector.^2)) * 100;
%     end
% end
% close(h);
% fprintf('Campagne de simulation terminée.\n');

%% 4. Analyse des Résultats et Visualisation de la "Découverte"
% -------------------------------------------------------------------------
fprintf('Analyse des résultats et génération des graphiques...\n');

[min_rmse, linear_idx] = min(results_RMSE(:));
[row_idx, col_idx] = ind2sub(size(results_RMSE), linear_idx);
best_R = R_values(row_idx);
best_Q_scalar = Q_scalar_values(col_idx);

fprintf('\n================== RÉSULTATS DE L''OPTIMISATION ==================\n');
fprintf('RMSE Minimum Trouvé      : %.4f %%\n', min_rmse);
fprintf('Meilleure valeur de R    : %.4e\n', best_R);
fprintf('Meilleur scalaire pour Q : %.4e\n', best_Q_scalar);
fprintf('===================================================================\n');

% --- Figure 1: Carte de performance 3D (La preuve de la recherche) ---
figure('Name', 'Résultats de la Recherche Paramétrique RMSE(Q,R)', 'NumberTitle', 'off');
[R_grid, Q_grid] = meshgrid(R_values, Q_scalar_values);
surf(R_grid, Q_grid, results_RMSE', 'FaceAlpha', 0.8, 'EdgeColor', 'k', 'FaceColor','interp');
hold on;
plot3(best_R, best_Q_scalar, min_rmse, 'r*', 'MarkerSize', 15, 'LineWidth', 3);
text(best_R, best_Q_scalar, min_rmse*1.1, '  Optimum Trouvé', 'Color', 'red', 'FontWeight', 'bold');
hold off;
set(gca, 'XScale', 'log', 'YScale', 'log');
xlabel('Covariance de Mesure R (échelle log)');
ylabel('Facteur d''échelle de Q (échelle log)');
zlabel('Erreur RMSE (%)');
title('Surface de Performance de l''Estimateur en fonction de Q et R');
colorbar; grid on; view(30, 35);

% --- Figure 2: Simulation avec les paramètres "découverts" ---
fprintf('\nLancement de la simulation de validation avec les paramètres optimaux découverts...\n');
assignin('base', 'R', best_R);
assignin('base', 'Q', best_Q_scalar * diag([1, 10, 0.1]));
set_param(modelName, 'StopTime', '7200'); % Remettre le temps long pour le beau graphique
simOut_best = sim(modelName, 'SaveOutput', 'on');

real_ts = simOut_best.get('realSOC');
est_ts = simOut_best.get('estimatedSOC');
time_vec = real_ts.Time(:);
real_data_vec = real_ts.Data(:);
est_data_vec = est_ts.Data(:);
error_vec = (real_data_vec - est_data_vec) * 100;

figure('Name', 'Performance du Filtre UKF avec Paramètres Optimaux Découverts', 'NumberTitle', 'off');
subplot(2, 1, 1);
plot(time_vec, real_data_vec, 'k-', 'LineWidth', 2.5, 'DisplayName', 'SoC Réel (Vérité Terrain)');
hold on;
plot(time_vec, est_data_vec, 'b--', 'LineWidth', 2, 'DisplayName', 'SoC Estimé (UKF Optimal)');
hold off;
grid on; legend('show', 'Location', 'southwest');
xlabel('Temps (s)'); ylabel('État de Charge (SoC)');
title(sprintf('Suivi du SoC avec les Paramètres Optimaux Découverts (R=%.2e, Q_{s}=%.2e)', best_R, best_Q_scalar));
ylim([0.6 1.05]);

subplot(2, 1, 2);
plot(time_vec, error_vec, 'r-', 'LineWidth', 1.5);
grid on;
xlabel('Temps (s)'); ylabel('Erreur d''estimation (%)');
title(sprintf('Erreur d''estimation - RMSE = %.4f %%', min_rmse));
ylim([-2 2]);