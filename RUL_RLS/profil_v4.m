%% SCRIPT DE GÉNÉRATION DE 5 PROFILS DE TEST VARIÉS (MONO-PHASIQUES)
%
% Objectif:
% Générer 5 profils de test .mat distincts, tous basés sur un
% comportement mono-phasique (courbe quadratique lisse). Chaque profil
% aura une durée de vie (EOL) et une courbure différentes.
%
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

%% Étape 0: Initialisation
clear; clc; close all;

% --- Paramètres Généraux ---
num_cases = 5;
target_num_points = 100000;
DEGRADATION_EOL = 20.0; % Seuil de fin de vie

% --- Définition des Plages de Variation pour les 5 Cas ---
% On définit une plage pour la fin de vie (EOL) à 20% de dégradation
EOL_cycle_min = 2500;
EOL_cycle_max = 7000;
target_EOL_cycles = linspace(EOL_cycle_min, EOL_cycle_max, num_cases);

% On fait aussi varier légèrement le facteur de courbure pour diversifier les formes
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
    fprintf('===   GÉNÉRATION DU PROFIL MONO-PHASIQUE #%d / %d   ===\n', case_num, num_cases);
    
    %% Étape 1: Définition des Points Clés pour le Cas Actuel
    p_start = [0, 0];
    p_RUL = [DEGRADATION_EOL, target_EOL_cycles(case_num)];
    
    % Point intermédiaire pour définir la courbure
    facteur_courbure = target_courbures(case_num);
    p_mid_deg = DEGRADATION_EOL / 2;
    p_mid_cycle = p_start(2) + (p_RUL(2) - p_start(2)) * facteur_courbure;
    p_mid = [p_mid_deg, p_mid_cycle];
    
    case_name = sprintf('EOL_%.0f_cycles_Courbe_%.2f', p_RUL(2), facteur_courbure);
    fprintf('Profil Cible: %s\n', case_name);
    
    %% Étape 2: Génération de la Courbe Lisse via Polyfit
    max_degradation = DEGRADATION_EOL + 2;
    degradation_synth = linspace(0, max_degradation, target_num_points)';
    
    % On ajuste UN SEUL polynôme du second degré sur les trois points clés
    poly_coeffs = polyfit([p_start(1), p_mid(1), p_RUL(1)], [p_start(2), p_mid(2), p_RUL(2)], 2);

    % On calcule la courbe finale en utilisant ce polynôme unique
    cycle_final = polyval(poly_coeffs, degradation_synth);
    cycle_final(cycle_final < 0) = 0; % Sécurité
    
    %% Étape 3: Structuration, Sauvegarde et Affichage
    fileName_out = sprintf('profil_monophase_cas%d_%s.mat', case_num, case_name);
    batteryData = table(degradation_synth, cycle_final, 'VariableNames', {'Degradation', 'Cycle'});
    save(fileName_out, 'batteryData');
    fprintf('-> Fichier de test sauvegardé : "%s"\n', fileName_out);

    % Ajout de la courbe au graphique de comparaison
    plot(batteryData.Degradation, batteryData.Cycle, '-', 'LineWidth', 2, 'Color', colors(case_num,:), 'DisplayName', sprintf('Cas %d: %s', case_num, case_name));
    drawnow;
end

%% Finalisation du Graphique de Comparaison
hold off;
title('Comparaison des 5 Profils de Test (Mono-phasiques)');
xlabel('Dégradation (%)');
ylabel('Nombre de Cycles');
legend('show', 'Location', 'northwest');
grid on;
axis([0, max_degradation, 0, EOL_cycle_max + 1000]);
xline(DEGRADATION_EOL, '--k', 'LineWidth', 1.5, 'DisplayName', 'Seuil RUL (20% dégradation)');
set(get(get(xline(DEGRADATION_EOL),'Annotation'),'LegendInformation'),'IconDisplayStyle','off');

fprintf('\n\nOpération terminée. Les 5 fichiers de test mono-phasiques ont été générés.\n');