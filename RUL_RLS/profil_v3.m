%% SCRIPT DE GÉNÉRATION DE 5 PROFILS DE TEST VARIÉS (LENT -> TRÈS LENT)
%
% Objectif:
% Générer 5 profils de test .mat distincts, tous basés sur le
% comportement de référence "Lent -> Très Lent". Chaque profil aura une
% durée de vie (EOL) différente pour simuler des batteries de qualités variées.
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
EOL_cycle_min = 4500;
EOL_cycle_max = 6500;
target_EOL_cycles = linspace(EOL_cycle_min, EOL_cycle_max, num_cases);

% Le point de transition ("coude") variera aussi proportionnellement
kink_cycle_min = 2200;
kink_cycle_max = 2800;
target_kink_cycles = linspace(kink_cycle_min, kink_cycle_max, num_cases);

% Préparation de la figure pour la comparaison finale
figure('Position', [100, 100, 1200, 700]);
hold on;
colors = lines(num_cases);

%% Boucle Principale de Génération des 5 Cas
for case_num = 1:num_cases
    fprintf('\n====================================================\n');
    fprintf('===     GÉNÉRATION DU PROFIL DE TEST #%d / %d     ===\n', case_num, num_cases);
    
    %% Étape 1: Définition des Points Clés pour le Cas Actuel
    
    % Les "x" des points clés sont fixes pour garder la même forme de dégradation
    degradation_knots = [ 0,  16,   DEGRADATION_EOL, DEGRADATION_EOL + 1];
    
    % Les "y" (cycles) varient pour chaque cas pour simuler différentes qualités de batterie
    cycle_knots = [ 0,  target_kink_cycles(case_num), target_EOL_cycles(case_num), target_EOL_cycles(case_num) + 1500];
    
    case_name = sprintf('EOL_%.0f_cycles', target_EOL_cycles(case_num));
    fprintf('Profil Cible: %s\n', case_name);
    
    %% Étape 2: Génération de la Courbe Lisse via PCHIP
    max_degradation = DEGRADATION_EOL + 2;
    degradation_synth = linspace(0, max_degradation, target_num_points)';
    cycle_final = pchip(degradation_knots, cycle_knots, degradation_synth);
    cycle_final(cycle_final < 0) = 0; % Sécurité
    
    %% Étape 3: Structuration, Sauvegarde et Affichage
    fileName_out = sprintf('profil_LentLent_cas%d_%s.mat', case_num, case_name);
    batteryData = table(degradation_synth, cycle_final, 'VariableNames', {'Degradation', 'Cycle'});
    save(fileName_out, 'batteryData');
    fprintf('-> Fichier de test sauvegardé : "%s"\n', fileName_out);

    % Ajout de la courbe au graphique de comparaison
    plot(batteryData.Degradation, batteryData.Cycle, '-', 'LineWidth', 2, 'Color', colors(case_num,:), 'DisplayName', sprintf('Cas %d: %s', case_num, case_name));
    drawnow;
end

%% Finalisation du Graphique de Comparaison
hold off;
title('Comparaison des 5 Profils de Test (LENT -> TRÈS LENT)');
xlabel('Dégradation (%)');
ylabel('Nombre de Cycles');
legend('show', 'Location', 'northwest');
grid on;
axis([0, max_degradation, 0, EOL_cycle_max + 2000]);
% Ligne verticale du seuil RUL
xline(DEGRADATION_EOL, '--k', 'LineWidth', 1.5, 'DisplayName', 'Seuil RUL (20% dégradation)');
set(get(get(xline(DEGRADATION_EOL),'Annotation'),'LegendInformation'),'IconDisplayStyle','off');

fprintf('\n\nOpération terminée. Les 5 fichiers de test ont été générés.\n');