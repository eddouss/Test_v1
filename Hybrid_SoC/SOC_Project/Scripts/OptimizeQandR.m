function OptimizeQandR()


prompt = {'Minimum value for Q:', 'Minimum value for R :'...
     ,'Maximum value for Q:'...
     ,'Maximum value for R:'...
     'initial guesse for Q:'...
     'initial guesse for R'...
     'The simulation time :'};


dlgtitle = 'User Input';
dims = [1 1 1 1 1 1 1]; % Size of input fields
definput = {'1e-4', '0.01', '2', '2', '1e-4', '0.01', '5*3600'}; % Default values
userInput = inputdlg(prompt, dlgtitle, dims, definput);
MiniQ=eval(string(userInput(1)));
MiniR=eval(string(userInput(2)));
MaxQ=eval(string(userInput(3)));
MaxR=eval(string(userInput(4)));
InitialQ=eval(string(userInput(5)));
InitialR=eval(string(userInput(6)));
SimuTime=eval(string(userInput(7)));


%% 

model = 'TestHarness';  

simout=sim(model, 'StopTime', num2str(SimuTime));

Real_SOC=simout.Real_SOC;

function mse = kalmanObjectiveFunction(params, Real_SOC)
    % Extract parameters

    Q1 = params(1);
    R = params(2);
    
    % Load or access your Simulink model
   
    load_system(model);
    
    Q=Q1*eye(3);
    
  
    save('DataDictionary.mat', 'Q', '-append');
    save('DataDictionary.mat', 'R', '-append');
    
    % Run the simulation
    simout=sim(model, 'StopTime', num2str(SimuTime));
  
    
    % Calculate MSE
    mse = mean((double(simout.SOC_KALMAN) - Real_SOC).^2);

end
%% 
% Define initial guesses for Q and R

initialParams = [InitialQ, InitialR];  % [Q_initial, R_initial]

% Define lower and upper bounds for Q and R
lb = [MiniQ, MiniR];    % Minimum values for Q and R
ub = [MaxQ, MaxR];      % Maximum values for Q and R

% Define optimization options
options = optimoptions('fmincon', ...
    'Display', 'iter', ...
    'Algorithm', 'sqp', ...
    'MaxFunctionEvaluations', 100);
%options.UseParallel = true;
% Run the optimization
[optimalParams, minMSE] = fmincon(@(params) kalmanObjectiveFunction(params, Real_SOC), ...
    initialParams, [], [], [], [], lb, ub, [], options);

% Extract the optimal values
Q_optimal = optimalParams(1);
R_optimal = optimalParams(2);

disp(['Optimal Q: ', num2str(Q_optimal)]);
disp(['Optimal R: ', num2str(R_optimal)]);
disp(['Minimum MSE: ', num2str(minMSE)]);

end