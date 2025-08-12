 % --- SCRIPT DE PRÉPARATION POUR SIMULINK (VERSION 2 BLOCS) ---
clear; clc; close all;

%% 1. DÉFINIR LES PARAMÈTRES
fprintf('Configuration des paramètres...\n');
fileName ='profil_LentLent_cas3_EOL_5500_cycles.mat';
trigger_cycle_initial = 1500;
update_frequency = 500;
eol_threshold = 80.0;
poly_degree = 2;

%% 2. CHARGER ET SÉPARER LES DONNÉES
fprintf('Chargement et séparation des données...\n');
load(fileName);

% On crée deux variables distinctes pour Simulink
% Chacune est un tableau [temps, valeur]
% Le 'temps' va de 0 à N-1
num_samples = height(batteryData);
time_vector = (0:num_samples-1)'; % Vecteur temps de 0 à N-1

 Cycle_input_sim = [time_vector, batteryData.Cycle];
 Deg_input_sim   = [time_vector, batteryData.Degradation];


%% 3. DÉFINIR LE TEMPS D'ARRÊT
stop_time = time_vector(end); % Le dernier instant est N-1

%% FIN
fprintf('Workspace prêt avec deux sources de données.\n');
fprintf('Temps d''arrêt de la simulation: %d\n', stop_time);