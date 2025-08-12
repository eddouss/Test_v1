%% ========================================================================
% Script de Validation et Démonstration des Paramètres (Q, R) pour Filtre UKF
% =========================================================================
% Auteur: Oussama EDAHMANI
% Projet: PFE - Design et Simulation d'un BMS
% Objectif: Démontrer la pertinence du réglage optimal de (Q, R) en
%           le comparant à des cas de réglages sous-optimaux.
% =========================================================================

%% 1. Configuration de l'Environnement et Scénario de Test Commun
% -------------------------------------------------------------------------

% Nom du modèle Simulink
modelName = 'BMS'; % Nom de votre fichier .slx

% Charger le système sans l'ouvrir
load_system(modelName);

% Paramètres de la simulation
simulation_time = 50*3600;
set_param(modelName, 'StopTime', num2str(simulation_time));

% Conditions Initiales du Scénario de Test
real_SOC_initial = 0.65;
filter_SOC_initial_guess = 0.70;
initial_R0_guess = 0.9;

% Définir les conditions initiales directement comme des vecteurs 4x1
SOC0 = repmat(filter_SOC_initial_guess, 4, 1);
R00  = repmat(initial_R0_guess, 4, 1);
assignin('base', 'SOC0', SOC0);
assignin('base', 'R00',  R00);

% Note: Assurez-vous que le SoC initial du bloc batterie ('Pack1')
% est bien réglé à 'real_SOC_initial'.

%% 2. Définition des Cas de Test pour le Réglage de (Q, R)
% -------------------------------------------------------------------------
fprintf('Définition des scénarios de test pour Q et R...\n');

test_cases = {
    struct('Name', 'Réglage Optimal', 'Q_scalar', 1e-4, 'R', 0.3, 'LineStyle', '-', 'Color', 'b'),
    struct('Name', 'Filtre Nerveux (R faible)', 'Q_scalar', 1e-3, 'R', 0.01, 'LineStyle', ':', 'Color', 'r'),
    struct('Name', 'Filtre Lent (Q faible)', 'Q_scalar', 1e-7, 'R', 1.0, 'LineStyle', '--', 'Color', [0.3 0.7 0.3])
};

results = struct();

%% 3. Exécution des Simulations pour chaque Cas de Test
% -------------------------------------------------------------------------
fprintf('Lancement des 3 simulations de validation...\n');

for i = 1:length(test_cases)
    case_name = test_cases{i}.Name;
    fprintf('  Simulation du cas : %s\n', case_name);
    
    R_current = test_cases{i}.R;
    Q_current = test_cases{i}.Q_scalar * diag([1, 10, 0.1]);
    assignin('base', 'R', R_current);
    assignin('base', 'Q', Q_current);

    simOut = sim(modelName, 'SaveOutput', 'on');
    
    results(i).Name = case_name;
    results(i).simOut = simOut;
end
fprintf('Simulations terminées.\n');

%% 4. Analyse Comparative et Visualisation (Version Simplifiée et Corrigée)
% -------------------------------------------------------------------------
fprintf('Analyse des résultats et génération des graphiques comparatifs...\n');

figure('Name', 'Validation Comparative du Réglage de l''Estimateur UKF', 'NumberTitle', 'off', 'WindowState', 'maximized');

% --- Subplot 1: Suivi du SoC (Vue Globale) ---
subplot(2, 2, 1:2);
hold on;

% Extraire la vérité terrain
real_soc_ts = results(1).simOut.get('realSOC');
% Forcer les données à être des vecteurs colonnes pour la robustesse
real_time = real_soc_ts.Time(:);
real_data = real_soc_ts.Data(:);
plot(real_time, real_data, 'k-', 'LineWidth', 3, 'DisplayName', 'SoC Réel (Vérité Terrain)');

% Initialiser la table des métriques
metrics_table = table();

% Boucle pour tracer chaque cas de test
for i = 1:length(results)
    est_soc_ts = results(i).simOut.get('estimatedSOC');
    
    % Forcer les données à être des vecteurs colonnes
    est_time = est_soc_ts.Time(:);
    est_data = est_soc_ts.Data(:);
    
    % Tracer l'estimation
    plot(est_time, est_data, ...
        'LineStyle', test_cases{i}.LineStyle, 'Color', test_cases{i}.Color, ...
        'LineWidth', 2, 'DisplayName', results(i).Name);
        
    % ======================================================================= %
    % ================ CALCUL DE RMSE ROBUSTE =============================== %
    % Pour comparer, on ré-échantillonne l'estimation aux instants du réel
    est_data_resampled = interp1(est_time, est_data, real_time);
    
    % Calculer l'erreur
    error_vector = real_data - est_data_resampled;
    
    % Enlever les NaN qui peuvent résulter de l'interpolation
    error_vector = error_vector(~isnan(error_vector));
    
    % Calculer la RMSE (la moyenne d'un vecteur est un scalaire)
    rmse_val = sqrt(mean(error_vector.^2)) * 100;
    % ======================================================================= %
    
    % Stocker les métriques
    metrics_table.Cas{i} = results(i).Name;
    metrics_table.RMSE(i) = round(rmse_val, 4);
end
hold off;
grid on; legend('show', 'Location', 'best'); xlabel('Temps (s)'); ylabel('État de Charge (SoC)');
title('Comparaison des Performances de Réglage de l''Estimateur UKF');
ylim([0.6 1.05]);

% --- Subplot 2: Zoom sur la Phase de Convergence Initiale ---
subplot(2, 2, 3);
hold on;
plot(real_time, real_data, 'k-', 'LineWidth', 3, 'DisplayName', 'SoC Réel');
for i = 1:length(results)
    est_soc_ts = results(i).simOut.get('estimatedSOC');
    est_time = est_soc_ts.Time(:);
    est_data = est_soc_ts.Data(:);
    
    plot(est_time, est_data, ...
        'LineStyle', test_cases{i}.LineStyle, 'Color', test_cases{i}.Color, ...
        'LineWidth', 2, 'DisplayName', results(i).Name);
end
hold off;
grid on; legend('hide'); xlabel('Temps (s)'); ylabel('État de Charge (SoC)');
title('Zoom sur la Dynamique de Convergence (0-500s)');
xlim([0 500]); ylim([0.64 0.72]);

% --- Subplot 3: Affichage du Tableau de Métriques ---
subplot(2, 2, 4);
uitable('Data', table2cell(metrics_table), ...
        'ColumnName', {'Cas de Test', 'Erreur RMSE (%)'}, ...
        'Units', 'normalized', 'Position', [0.55, 0.1, 0.4, 0.3]);
axis off; title('Synthèse Quantitative des Performances', 'FontSize', 12);

%% Affichage des résultats dans la console
fprintf('\n================== SYNTHÈSE DES PERFORMANCES ==================\n');
disp(metrics_table);
fprintf('===============================================================\n');