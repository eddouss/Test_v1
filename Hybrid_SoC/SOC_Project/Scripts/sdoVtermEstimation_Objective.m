function vals = sdoVtermEstimation_Objective(v,Simulator,Exp) 

%% Globlasl variables
global Start Stop

TwoRc=evalin("base","TwoRc");
if TwoRc
    modelname='SingleSOC_Battery_ModelTwo';
else
    modelname='SingleSOC_Battery_Model';
end
r = sdo.requirements.SignalTracking;
r.Type      = '==';
r.Method    = 'Residuals';
r.Normalize = 'off';

%%
% Update the experiments with the estimated parameter values.
%
Exp  = setEstimatedValues(Exp,v);

%%
% Simulate the model and compare model outputs with measured experiment
% data.
%
Simulator = createSimulator(Exp,Simulator);
Simulator = sim(Simulator, 'StartTime', Start, 'StopTime', Stop );

SimLog      = find(Simulator.LoggedData,get_param(modelname,'SignalLoggingName'));
TerminalV   = find(SimLog,'TerminalV');

VtermError = evalRequirement(r,TerminalV.Values,Exp.OutputData(1).Values);


%%
% Return the residual errors to the optimization solver.
%
vals.F = [VtermError(:)];
end