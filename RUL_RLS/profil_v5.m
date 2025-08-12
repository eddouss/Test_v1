%% SCRIPT DE GÉNÉRATION DE 5 PROFILS MONO-PHASIQUES BRUITÉS
%
% Objectif:
% Générer 5 profils de test .mat distincts, tous basés sur un
% comportement mono-phasique, mais avec l'ajout de bruit réaliste
% pour tester la robustesse des algorithmes de prédiction.
%
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

%% Étape 0: Initialisation
clear; clc; close all;

% --- Paramètres Généraux ---
num_cases = 5;
target_num_points = 100000;
DEGRADATION_EOL = 20.0; 

% --- Paramètres du Bruit (AJOUTÉS POUR LE RÉALISME) ---
amplitude_bruit_gaussien = 50; % Écart-type du bruit de fond en cycles
spike_probability = 0.001;     % Probabilité d'avoir un pic de bruit (1 pour 1000 points)
spike_max_amplitude_cycle = 250; % Amplitude max d'un pic en cycles (+/-)

% --- Définition des Plages de Variation pour les 5 Cas ---
EOL_cycle_min = 2500;
EOL_cycle_max = 7000;
target_EOL_cycles = linspace(EOL_cycle_min, EOL_cycle_max, num_cases);
courbure_min = 0.30;
courbure_max = 0.40;
target_courbures = linspace(courbure_min, courbure_max, num_cases);

% Préparation de la figure pour la comparaison finale
figure('Position', [100, 100, 1200, 700]);
hold on;
colors = lines(num_cases);

%% Boucle Principale de Génération des 5 Cas
for case_num = 1:num_cases
    fprintf('\n====================================================\n');
    fprintf('===  GÉNÉRATION DU PROFIL MONO-PHASIQUE BRUITÉ #%d / %d  ===\n', case_num, num_cases);
    
    %% Étape 1: Définition des Points Clés pour le Cas Actuel
    p_start = [0, 0];
    p_RUL = [DEGRADATION_EOL, target_EOL_cycles(case_num)];
    facteur_courbure = target_courbures(case_num);
    p_mid_deg = DEGRADATION_EOL / 2;
    p_mid_cycle = p_start(2) + (p_RUL(2) - p_start(2)) * facteur_courbure;
    p_mid = [p_mid_deg, p_mid_cycle];
    case_name = sprintf('EOL_%.0f_cycles_Courbe_%.2f', p_RUL(2), facteur_courbure);
    fprintf('Profil Cible: %s\n', case_name);
    
    %% Étape 2: Génération de la Courbe de Tendance Lisse
    max_degradation = DEGRADATION_EOL + 2;
    degradation_synth = linspace(0, max_degradation, target_num_points)';
    poly_coeffs = polyfit([p_start(1), p_mid(1), p_RUL(1)], [p_start(2), p_mid(2), p_RUL(2)], 2);
    cycle_base = polyval(poly_coeffs, degradation_synth);
    
    %% Étape 3: Ajout des Couches de Bruit Réaliste
    fprintf('-> Ajout du bruit pour le réalisme...\n');
    
    % Couche 1: Bruit de fond Gaussien (fluctuations de capteur)
    bruit_gaussien = amplitude_bruit_gaussien * randn(target_num_points, 1);
    cycle_with_noise = cycle_base + bruit_gaussien;
    
    % Couche 2: Bruit impulsionnel (Spikes / erreurs de mesure)
    cycle_final_noisy = cycle_with_noise;
    num_spikes = floor(spike_probability * target_num_points);
    spike_indices = randi(target_num_points, num_spikes, 1);
    spike_values = (2 * rand(num_spikes, 1) - 1) * spike_max_amplitude_cycle;
    cycle_final_noisy(spike_indices) = cycle_final_noisy(spike_indices) + spike_values;
    
    % Nettoyage final pour s'assurer que la courbe part bien de zéro
    cycle_final_noisy(cycle_final_noisy < 0) = 0;
    cycle_final_noisy(1) = 0;
    
    %% Étape 4: Structuration, Sauvegarde et Affichage
    fileName_out = sprintf('profil_monophase_bruite_cas%d_%s.mat', case_num, case_name);
    batteryData = table(degradation_synth, cycle_final_noisy, 'VariableNames', {'Degradation', 'Cycle'});
    save(fileName_out, 'batteryData');
    fprintf('-> Fichier de test sauvegardé : "%s"\n', fileName_out);

    % Pour une meilleure lisibilité, on n'affiche pas tous les points
    plot_step = 200; % On affiche 1 point sur 200
    plot(batteryData.Degradation(1:plot_step:end), batteryData.Cycle(1:plot_step:end), '.', 'MarkerSize', 4, 'Color', colors(case_num,:), 'DisplayName', sprintf('Cas %d: %s', case_num, case_name));
    % On trace aussi la tendance de fond pour visualiser
    plot(degradation_synth, cycle_base, '-', 'LineWidth', 1.5, 'Color', colors(case_num,:), 'HandleVisibility', 'off');
    drawnow;
end

%% Finalisation du Graphique de Comparaison
hold off;
title('Comparaison des 5 Profils de Test (Mono-phasiques et Bruités)');
xlabel('Dégradation (%)');
ylabel('Nombre de Cycles');
legend('show', 'Location', 'northwest');
grid on;
axis([0, max_degradation, 0, EOL_cycle_max + 1000]);
xline(DEGRADATION_EOL, '--k', 'LineWidth', 1.5, 'DisplayName', 'Seuil RUL (20% dégradation)');
set(get(get(xline(DEGRADATION_EOL),'Annotation'),'LegendInformation'),'IconDisplayStyle','off');

fprintf('\n\nOpération terminée. Les 5 fichiers de test mono-phasiques et bruités ont été générés.\n');