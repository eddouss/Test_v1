%% Battery parameters
%% Adaptive Kalman Filter for arbitrary n
n = 3;                    % Define the size of the matrices and vectors
m = 4;                    % cells number
Q = 1e-04 * eye(n);        % Covariance of the process noise, Q (nxn) Q = 1e-4 * eye(n);
R =  .2;                  % Covariance of the measurement noise, R (1x1) R = 0.2;
Nbr_Of_Cells = 416;
P0 = diag([repmat(1e-5, 1, n-1), 1]);   % Initial state error covariance, P0 (nxn)
AH=280;
Ts = 1;                                 % Sample time
Test_cells = repmat(1,Nbr_Of_Cells,1);
% Inial_SOC =  repmat(0.65, 52, 1);
 SOC0 =  repmat(0, m, 1);
R00 = repmat(0.9, m, 1);

% Q = 1e-4 * eye(n);        % Covariance of the process noise, Q (nxn) 
% R = 0.2;                  % Covariance of the measurement noise, R (1x1) 

disp("Paramètres de batterie chargés.");

