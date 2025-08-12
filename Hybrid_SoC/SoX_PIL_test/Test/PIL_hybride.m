%% ========================================================================
% SCRIPT D'ANALYSE POST-SIMULATION PIL
% =========================================================================
% Auteur:       Oussama EDAHMANI & Assistant IA Expert en Validation
% Projet:       PFE - Chapitre 5 (Analyse finale des résultats PIL)
% Version:      4.0 - Robuste et Simplifié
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
if ~exist('simOut_PIL', 'var')
    error('ERREUR: Variable "simOut_PIL" non trouvée. Veuillez d''abord lancer la simulation PIL depuis Simulink.');
end

% Extraire les données de manière robuste, quel que soit le format de sortie
try
    time_vector = simOut_PIL.get('SOC_TMS').Time;
    
    % Extraction des données reçues (SoC et Temps)
    soc_received_from_target = simOut_PIL.get('SOC_TMS').Data;
    execution_time_ms = simOut_PIL.get('Time_ms').Data;

    % Forcer les données à être au bon format (matrice et vecteur)
    soc_received_from_target = squeeze(soc_received_from_target);
    execution_time_us = squeeze(execution_time_ms) * 1000;
    
    fprintf('INFO: Données de la cible (SOC_TMS, Time_ms) extraites avec succès.\n');
catch e
    error('ERREUR: Impossible d''extraire les données. Vérifiez les noms des blocs "To Workspace" dans votre modèle : ils doivent être "SOC_TMS" et "Time_ms". Message : %s', e.message);
end

% Charger la vérité terrain d'une simulation MIL précédente
try
    % Supposons que vous avez sauvegardé les résultats d'un test MIL
    load('MIL_truth_data.mat', 'soc_real_matrix_mil', 'time_vector_mil');
    
    % Interpoler pour correspondre au pas de temps du PIL
    soc_real_matrix = interp1(time_vector_mil, soc_real_matrix_mil, time_vector);
    
    fprintf('INFO: Vérité terrain chargée et synchronisée depuis "MIL_truth_data.mat".\n');
    has_truth_data = true;
catch
    fprintf('AVERTISSEMENT: Fichier "MIL_truth_data.mat" non trouvé. L''analyse fonctionnelle sera ignorée.\n');
    soc_real_matrix = [];
    has_truth_data = false;
end


%% ========================================================================
%  ÉTAPE 2 : ANALYSE DES RÉSULTATS
% ========================================================================

% --- Informations sur le test (pour les rapports) ---
cell_indices_on_target = [1, 140, 280, 416];
cell_soc_initials = [0.55, 0.70, 0.78, 0.66];

% --- Analyse de la Performance Fonctionnelle ---
if has_truth_data
    fprintf('\n========================================================================\n');
    fprintf('     RAPPORT DE VALIDATION FONCTIONNELLE (PRÉCISION PIL)\n');
    fprintf('========================================================================\n');
    fprintf('%-25s | %-15s | %-15s | %-15s\n', 'Cellule sur Cible', 'RMSE (%)', 'MAE (%)', 'Erreur Max (%)');
    fprintf('%s\n', repmat('-', 1, 80));
    
    for i = 1:size(soc_received_from_target, 2)
        soc_real_cell = soc_real_matrix(:, i);
        soc_pil_cell  = soc_received_from_target(:, i);
        
        error_data = (soc_real_cell - soc_pil_cell) * 100;
        
        rmse = sqrt(mean(error_data(~isnan(error_data)).^2));
        mae = mean(abs(error_data(~isnan(error_data))));
        max_err = max(abs(error_data(~isnan(error_data))));
        
        legend_text = sprintf('Cellule %d (SoC0=%.0f%%)', cell_indices_on_target(i), cell_soc_initials(i)*100);
        fprintf('%-25s | %-15.2f | %-15.2f | %-15.2f\n', legend_text, rmse, mae, max_err);
    end
    fprintf('%s\n', repmat('-', 1, 80));
end

% --- Analyse de la Performance Non-Fonctionnelle (Temps d'Exécution) ---
avg_exec_time_us = mean(execution_time_us(execution_time_us > 1 & ~isnan(execution_time_us)));
max_exec_time_us = max(execution_time_us(~isnan(execution_time_us)));
time_step_s = mean(diff(time_vector));
time_step_us = time_step_s * 1e6;

fprintf('\n========================================================================\n');
fprintf('     RAPPORT DE PERFORMANCE TEMPS RÉEL (Efficience PIL)\n');
fprintf('========================================================================\n');
fprintf('Performance de l''algorithme pour le traitement de 416 cellules.\n');
fprintf('Pas de temps de la simulation: %.0f µs (%.2f s)\n\n', time_step_us, time_step_s);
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

% Figure 1: Comparaison Visuelle des SoC
% ... (Le code de cette figure est déjà correct et n'a pas besoin de changer) ...

% Figure 2: Temps d'Exécution
figure('Name', 'Validation PIL: Temps d''Exécution sur Cible TMS570', 'NumberTitle', 'off');
% %% <-- CORRECTION: Le plot fonctionnera maintenant car execution_time_us est un vecteur
plot(time_vector, execution_time_us, 'm-', 'LineWidth', 1.5);
grid on; box on;
yline(time_step_us, 'r--', 'Limite Temps Réel', 'LineWidth', 2);
title('Performance Temps Réel: Temps d''Exécution par Itération pour 416 Cellules');
xlabel('Temps de la Simulation (secondes)');
ylabel('Temps d''Exécution sur Cible (microsecondes)');

fprintf('\n--- FIN DU SCRIPT DE VALIDATION PIL ---\n');