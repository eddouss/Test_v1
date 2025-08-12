%% ========================================================================
% SCRIPT D'ANALYSE FINALE DES RÉSULTATS PROCESSOR-IN-THE-LOOP (PIL)
% =========================================================================
% Auteur:       Oussama EDAHMANI & Assistant IA Expert en Validation
% Projet:       PFE - Chapitre 5 (Analyse finale des résultats PIL)
% Version:      5.0 - Finalisé, Robuste et Prêt à l'Emploi
%
% INSTRUCTIONS:
% 1. LANCEZ votre simulation PIL manuellement depuis Simulink.
% 2. Une fois la simulation terminée, EXÉCUTEZ ce script.
% =========================================================================

%% ========================================================================
%  ÉTAPE 1 : VÉRIFICATION ET EXTRACTION SÉCURISÉE DES DONNÉES
% ========================================================================

fprintf('--- ANALYSE DES RÉSULTATS PIL (POST-SIMULATION) ---\n');

% Vérifier si les résultats de la simulation existent dans le workspace
if ~exist('simOut', 'var')
    error('ERREUR: Variable "simOut" non trouvée. Veuillez d''abord lancer la simulation PIL depuis Simulink.');
end

% Extraire les données de manière robuste, quel que soit le format de sortie
try
    % La méthode .get('NomDuBloc') est la plus fiable
    time_vector = simOut.get('SOC_real').Time;
    soc_real_matrix = simOut.get('SOC_real').Data; 
    
    soc_received_from_target = simOut.get('SOC_TMS').Data;
    execution_time_ms = simOut.get('Time_ms').Data;

    % Forcer les données à avoir les bonnes dimensions pour éviter toute erreur
    soc_real_matrix = squeeze(soc_real_matrix);
    soc_received_from_target = squeeze(soc_received_from_target);
    execution_time_us = squeeze(execution_time_ms) * 1000; % Conversion en microsecondes
    
    fprintf('INFO: Données de la simulation PIL extraites avec succès.\n');
    has_truth_data = true;
catch e
    fprintf('ERREUR: Impossible d''extraire les données.\n');
    fprintf('Vérifiez les noms de vos blocs "To Workspace" dans le modèle.\n');
    fprintf('Message d''erreur MATLAB: %s\n', e.message);
    return;
end

%% ========================================================================
%  ÉTAPE 2 : ANALYSE DES RÉSULTATS
% ========================================================================

% --- Informations sur le test (pour les rapports et légendes) ---
cell_indices_on_target = [1, 140, 280, 416];
cell_soc_initials = [0.55, 0.70, 0.78, 0.66];

% --- Analyse de la Performance Fonctionnelle ---
fprintf('\n========================================================================\n');
fprintf('     RAPPORT DE VALIDATION FONCTIONNELLE (PRÉCISION PIL)\n');
fprintf('========================================================================\n');
fprintf('%-25s | %-15s | %-15s | %-15s\n', 'Cellule sur Cible', 'RMSE (%)', 'MAE (%)', 'Erreur Max (%)');
fprintf('%s\n', repmat('-', 1, 80));

for i = 1:size(soc_received_from_target, 2)
    % Compare chaque SoC reçu à la vérité terrain correspondante
    soc_real_cell = soc_real_matrix(:, i);
    soc_pil_cell  = soc_received_from_target(:, i);
    
    error_data = (soc_real_cell - soc_pil_cell) * 100;
    
    % Calcul des métriques en ignorant les éventuels NaN (plus robuste)
    rmse = sqrt(mean(error_data(~isnan(error_data)).^2));
    mae = mean(abs(error_data(~isnan(error_data))));
    max_err = max(abs(error_data(~isnan(error_data))));
    
    legend_text = sprintf('Cellule %d (SoC0=%.0f%%)', cell_indices_on_target(i), cell_soc_initials(i)*100);
    fprintf('%-25s | %-15.4f | %-15.4f | %-15.4f\n', legend_text, rmse, mae, max_err);
end
fprintf('%s\n', repmat('-', 1, 80));
fprintf('CONCLUSION: Une faible erreur numérique (<1e-3) prouve que le code sur cible est fonctionnellement équivalent au modèle.\n\n');

% --- Analyse de la Performance Non-Fonctionnelle (Temps d'Exécution) ---
avg_exec_time_us = mean(execution_time_us(execution_time_us > 1 & ~isnan(execution_time_us)));
max_exec_time_us = max(execution_time_us(~isnan(execution_time_us)));
time_step_s = mean(diff(time_vector));
time_step_us = time_step_s * 1e6;

fprintf('\n========================================================================\n');
fprintf('     RAPPORT DE PERFORMANCE TEMPS RÉEL (Efficience PIL)\n');
fprintf('========================================================================\n');
fprintf('Performance de l''algorithme pour le traitement de 416 cellules.\n');
fprintf('Pas de temps du système: %.0f µs (%.2f s)\n\n', time_step_us, time_step_s);
fprintf('  - Temps d''exécution MOYEN: %.2f µs\n', avg_exec_time_us);
fprintf('  - Temps d''exécution MAXIMAL (Pire Cas): %.2f µs\n\n', max_exec_time_us);

if max_exec_time_us < time_step_us
    fprintf('CONCLUSION: TEST TEMPS RÉEL PASSÉ AVEC SUCCÈS !\n');
else
    fprintf('CONCLUSION: ÉCHEC DU TEST TEMPS RÉEL !\n');
end
fprintf('========================================================================\n');

%% ========================================================================
%  ÉTAPE 3 : VISUALISATION
% ========================================================================

% --- Figure 1: Comparaison Visuelle des SoC ---
colors = lines(size(soc_received_from_target, 2));
figure('Name', 'Validation PIL: Comparaison SoC Simulink vs. Cible', 'NumberTitle', 'off');
hold on; grid on; box on;
set(gca, 'FontSize', 10, 'FontWeight', 'bold');
legend_items = {};
if has_truth_data
    plot(time_vector/3600, soc_real_matrix, 'k-', 'LineWidth', 2);
    legend_items{1} = 'SoC Vérité Terrain (Simulink)';
end
for i = 1:size(soc_received_from_target, 2)
    plot(time_vector/3600, soc_received_from_target(:,i), '--', 'LineWidth', 1.5, 'Color', colors(i,:));
    legend_items{end+1} = sprintf('SoC Reçu Cellule %d', cell_indices_on_target(i));
end
title('Validation Fonctionnelle PIL: SoC Estimé sur Cible vs. Vérité Terrain');
xlabel('Temps (heures)');
ylabel('État de Charge (SoC)');
legend(legend_items, 'Location', 'best');
ylim([0 1]);

% --- Figure 2: Temps d'Exécution ---
figure('Name', 'Validation PIL: Temps d''Exécution sur Cible TMS570', 'NumberTitle', 'off');
plot(time_vector, execution_time_us, 'm-', 'LineWidth', 1.5);
grid on; box on;
set(gca, 'FontSize', 10, 'FontWeight', 'bold');
yline(time_step_us, 'r--', 'Limite Temps Réel', 'LineWidth', 2);
title('Performance Temps Réel: Temps d''Exécution par Itération pour 416 Cellules');
xlabel('Temps de la Simulation (secondes)');
ylabel('Temps d''Exécution sur Cible (microsecondes)');

fprintf('\n--- FIN DU SCRIPT D''ANALYSE PIL ---\n');