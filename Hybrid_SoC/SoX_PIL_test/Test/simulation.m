%% ====================================================================
%       SCRIPT CORRIGÉ AVEC GESTION EXPLICITE DE L'ESPACE DE TRAVAIL
% ====================================================================

% --- 1. Lancer la simulation ---
disp('Lancement de la simulation Simulink...');

model_name = 'BMS'; % !! REMPLACEZ par le nom de votre fichier .slx

% --- MODIFICATION ICI ---
% On utilise l'option 'SrcWorkspace' pour s'assurer que les variables créées
% par les blocs 'To Workspace' sont bien disponibles dans le scope du script
% après l'exécution de la simulation.
simOut = sim(model_name, 'StopTime', '72000', 'SrcWorkspace', 'current'); 

disp('Simulation terminée.');

% --- 2. Extraire les données des objets Timeseries ---
disp('Traitement des données depuis les objets Timeseries...');

% Les données sont maintenant dans les champs de la structure 'simOut'
% que la simulation a retournée.
time_vec = simOut.sim_temp.Time;
temp_data = simOut.sim_temp.Data;
voltage_data = simOut.sim_voltage.Data;
current_data = simOut.sim_current.Data;
soc_data = simOut.sim_soc.Data;

% --- 3. Downsampling pour un fichier plus léger (INCHANGÉ) ---
% ... (le reste du script est identique) ...
num_points = 2000;
time_interp = linspace(time_vec(1), time_vec(end), num_points)';

temp_interp = interp1(time_vec, temp_data, time_interp);
voltage_interp = interp1(time_vec, voltage_data, time_interp);
current_interp = interp1(time_vec, current_data, time_interp);
soc_interp = interp1(time_vec, soc_data, time_interp);

% --- 4. Sauvegarder dans un fichier .dat (INCHANGÉ) ---
disp('Sauvegarde des données dans le fichier .dat...');

sim_data_matrix = [time_interp, temp_interp, voltage_interp, current_interp, soc_interp];
sim_filename = 'sim_results.dat';
writematrix(sim_data_matrix, sim_filename, 'Delimiter', 'space');

fprintf('Fichier de données de simulation "%s" créé avec succès.\n', sim_filename);