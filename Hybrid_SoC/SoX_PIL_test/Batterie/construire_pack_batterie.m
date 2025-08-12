% constru_pack_batterie.m

% Assurez-vous que le script des paramètres (parametres_batterie.m) a été exécuté avant celui-ci
% et que ses variables sont dans l'espace de travail MATLAB.
% Vous pouvez l'exécuter manuellement ou l'inclure ici :
% parametres_batterie; % Décommentez si vous voulez l'exécuter automatiquement depuis ce script
                      % et assurez-vous qu'il est dans le même dossier ou dans le path MATLAB.

%% Create Battery Cell Object
foundationCell = batteryCell();

%% Define Cell Geometry
cellGeometry = batteryPrismaticGeometry();
cellGeometry.Length = simscape.Value(0.174,"m");
cellGeometry.Height = simscape.Value(0.207,"m");
cellGeometry.Thickness = simscape.Value(0.072,"m");

%% Assign Geometry and Mass to Cell
foundationCell.Geometry = cellGeometry;
foundationCell.Mass = simscape.Value(5.4,"kg");

disp('Foundation Cell Object created:');
disp(foundationCell);

%% Optional: Visualize Cell
% f_cell = uifigure("Color", "white", "Name", "Foundation Cell Visualization");
% cellChart = batteryChart(f_cell, foundationCell);
% title(cellChart, "Pouch Cell");
% drawnow;

%% Configure Cell Model Options
disp('Cell Model Options (avant configuration):');
disp(foundationCell.CellModelOptions.BlockParameters);

foundationCell.CellModelOptions.BlockParameters.prm_dyn = "rc3";
foundationCell.CellModelOptions.BlockParameters.thermal_port = "model";
foundationCell.CellModelOptions.BlockParameters.T_dependence = "yes";

disp('Cell Model Options (après configuration):');
disp(foundationCell.CellModelOptions.BlockParameters);

%% Create Parallel Assembly
parallelAssembly = batteryParallelAssembly(foundationCell,...
    1, Topology="SingleStack", ...
    InterCellGap=simscape.Value(0.001,"m"));

disp('Parallel Assembly Object created.');
disp('Packaging Volume of Parallel Assembly: ');
disp(parallelAssembly.PackagingVolume);
disp('Cumulative Mass of Parallel Assembly: ');
disp(parallelAssembly.CumulativeMass);

%% Optional: Visualize Parallel Assembly
% f_pa = uifigure("Color", "white", "Name", "Parallel Assembly Visualization");
% parallelAssemblyChart = batteryChart(f_pa, parallelAssembly);
% title(parallelAssemblyChart, "Parallel Assembly Chart");
% drawnow;

%% Create Battery Module
module = batteryModule(...
    parallelAssembly, 1, ...
    InterParallelAssemblyGap=simscape.Value(0.008,"m"), ...
    ModelResolution = "Detailed");

disp('Module Object created.');
disp('Packaging Volume of Module: ');
disp(module.PackagingVolume);
disp('Cumulative Mass of Module: ');
disp(module.CumulativeMass);

%% Optional: Visualize Module
% f_mod = uifigure("Color", "white", "Name", "Module Visualization");
% moduleChart = batteryChart(f_mod, module);
% title(moduleChart, "Module Chart");
% drawnow;

%% Create Battery Module Assembly
moduleAssembly = batteryModuleAssembly(...
    repmat(module,1,4), ...
    InterModuleGap=simscape.Value(0.1,"m"));

disp('Module Assembly Object created.');
disp('Packaging Volume of Module Assembly: ');
disp(moduleAssembly.PackagingVolume);
disp('Cumulative Mass of Module Assembly: ');
disp(moduleAssembly.CumulativeMass);

%% Optional: Visualize Module Assembly
% f_ma = uifigure("Color", "white", "Name", "Module Assembly Visualization");
% moduleAssemblyChart = batteryChart(f_ma, moduleAssembly);
% title(moduleAssemblyChart, "Module Assembly Chart");
% drawnow;

%% Create Battery Pack
pack = batteryPack(...
    [repmat(moduleAssembly,1,1)], ...
    StackingAxis="X",...
    InterModuleAssemblyGap=simscape.Value(0.005,"m"), ...
    AmbientThermalPath="CellBasedThermalResistance", ...  % Active le chemin thermique vers l'ambiante
    CoolantThermalPath="None" ...                         % Pas de refroidissement liquide actif ici
    );

% LES LIGNES SUIVANTES ONT ÉTÉ SUPPRIMÉES CAR INCORRECTES À CE STADE :
% pack.AmbientTemperature = simscape.Value(298.15, "K");
% pack.CellToAmbientThermalResistance = simscape.Value(1.5, "K/W");

disp('Pack Object created.');

%% Configure Balancing Strategy
pack.BalancingStrategy = "Passive";

disp('Packaging Volume du Pack: ');
disp(pack.PackagingVolume);
disp('Masse Cumulative du Pack: ');
disp(pack.CumulativeMass);

%% Optional: Visualize Pack
% f_pack = uifigure("Color", "white", "Name", "Pack Visualization");
% packChart = batteryChart(f_pack, pack);
% title(packChart, "Pack Chart");
% drawnow;

%% Build Battery Library
outputDirectory = "C:\Users\Edahmani\Desktop\Oussama_BMSv1\Batterie\Libs\GeneratedPack";
libraryName = "MyBatteryPackLib";

if ~exist(outputDirectory, 'dir')
   mkdir(outputDirectory);
   disp(['Répertoire de sortie créé : ' outputDirectory]);
end

disp(strcat('Début de la construction de la bibliothèque : ', libraryName, '.slx dans ', outputDirectory));

buildBattery(pack, LibraryName=libraryName, ...
    Directory=outputDirectory, ...
    MaskInitialTargets = "VariableNamesByInstance", ...
    MaskParameters = "VariableNamesByType" );

disp('--------------------------------------------------------------------');
disp('Construction du pack batterie terminée !');
disp(strcat('Bibliothèque Simulink générée : ', fullfile(outputDirectory, strcat(libraryName, '.slx'))));
disp('--------------------------------------------------------------------');