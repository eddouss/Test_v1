function BatteryBuilder()
prompt = {'Enter the number of cells:', 'Enter Enter the number of parallelAssembly :'...
     ,'Enter the number of modules :'...
     ,'Enter the number of moduleAssembly :'};
dlgtitle = 'User Input';
dims = [1 1 1 1]; % Size of input fields
definput = {'1', '1', '4', '1'}; % Default values
userInput = inputdlg(prompt, dlgtitle, dims, definput);
NumbCell=eval(string(userInput(1)))
NumbParAssemb=eval(string(userInput(2)))
NumbModul=eval(string(userInput(3)))
NumbModAs=eval(string(userInput(4)))
%%
%Create and Visualize Battery Cell Object
foundationCell = batteryCell();

%%
cellGeometry = batteryPrismaticGeometry();
cellGeometry.Length = simscape.Value(0.174,"m");
cellGeometry.Height = simscape.Value(0.207,"m");
cellGeometry.Thickness = simscape.Value(0.072,"m");

%%
foundationCell.Geometry = cellGeometry;
foundationCell.Mass = simscape.Value(5.4,"kg");
disp(foundationCell)

%%
f = uifigure("Color", "white");
cellChart = batteryChart(f,foundationCell);
title(cellChart,"Pouch Cell")
%%
disp(foundationCell.CellModelOptions.CellModelBlockPath);
foundationCell.CellModelOptions.BlockParameters.prm_dyn = "rc1";
foundationCell.CellModelOptions.BlockParameters.thermal_port = "model";
foundationCell.CellModelOptions.BlockParameters.T_dependence = "yes";
disp(foundationCell.CellModelOptions.BlockParameters);
%%
parallelAssembly = batteryParallelAssembly(foundationCell,...
    NumbCell,Topology="SingleStack", ...
    InterCellGap=simscape.Value(0.001,"m"));

f = uifigure("Color","white");
parallelAssemblyChart = batteryChart(f,parallelAssembly);
title(parallelAssemblyChart,"Parallel Assembly Chart");
%%

disp(parallelAssembly.PackagingVolume);
disp(parallelAssembly.CumulativeMass);
%%

%Create and Visualize Battery Module Object
module = batteryModule(...
    parallelAssembly,NumbParAssemb, ... 
    InterParallelAssemblyGap=simscape.Value(0.008,"m"), ...
    ModelResolution = "Detailed");
f = uifigure("Color","white");
moduleChart = batteryChart(f,module);
title(moduleChart,"Module Chart")
%Display the total packaging volume and cumulative mass of your battery module.
disp(module.PackagingVolume)
disp(module.CumulativeMass)
%%

%Create and Visualize Battery ModuleAssembly Object
moduleAssembly = batteryModuleAssembly(...
    repmat(module,1,NumbModul), ...
    InterModuleGap=simscape.Value(0.1,"m"));
f = uifigure("Color","white");
moduleChart = batteryChart(f,moduleAssembly);
title(moduleChart,"Module Assembly Chart")

%%
%zStackedModuleAssembly = batteryModuleAssembly(...
%    repmat(module,1,3), ...
%    NumLevel=2,...
%    InterModuleGap=simscape.Value(0.1,"m"));
%f = uifigure("Color","white");
%moduleChart = batteryChart(f,zStackedModuleAssembly);
%title(moduleChart,"Module Assembly Chart zStacked")

%%
%Create and Visualize Battery Pack Object
pack = batteryPack(...
    [repmat(moduleAssembly,NumbModAs,NumbModAs)], ...
    StackingAxis="X",...
    InterModuleAssemblyGap=simscape.Value(0.005,"m"), ...
    AmbientThermalPath="CellBasedThermalResistance", ...  % Active le chemin thermique vers l'ambiante
    CoolantThermalPath="None" ...                   
    );
%, ...
%    AmbientThermalPath="CellBasedThermalResistance", ...
%    CoolantThermalPath="CellBasedThermalResistance");

f = uifigure("Color","white");
packChart = batteryChart(f,pack);
title(packChart,"Pack Chart")

%%
pack.BalancingStrategy = "Passive";
%disp(pack.ModuleAssembly(1).Module(1).BalancingStrategy);
%disp(pack.PackagingVolume)
%disp(pack.CumulativeMass)

%%
allPaths = strsplit(path, pathsep);
matchingPaths = allPaths(endsWith(allPaths, 'Config Battery'));

if isempty(matchingPaths)
    error('SOC_Project path not found');
else
    SOC_Project_Path = matchingPaths{1};
    
end

buildBattery(pack,LibraryName="ConfigPackLibTest", ...
    Directory=SOC_Project_Path, ...
    MaskInitialTargets = "VariableNamesByInstance", ...
    MaskParameters = "VariableNamesByType" );
end