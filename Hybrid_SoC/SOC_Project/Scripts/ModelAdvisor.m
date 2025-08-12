function ModelAdvisor()

% Open file selection dialog
[fileName, filePath1] = uigetfile('*.slx', 'Select the implementation model'); 
var=fileName
Lp=length(filePath1);
NewPth=filePath1(1:Lp-21); 

cd(NewPth);


assignin('base', 'NewPth', NewPth);

% Check if the user selected a file
if fileName ~= 0
    % If a file is selected, construct the full path
    fullPath = fullfile(filePath1, fileName);

    L=length(fileName);

    ModelName=fileName(1:L-4); % L-4 the lenght of .slx

    customCheckIDs = {
    'mathworks.hism.hisl_0033',  
    'mathworks.misra.BlkSupport', 
    'mathworks.misra.CodeGenSettings',
    'mathworks.jmaab.ar_0001',
    'mathworks.jmaab_v6.ar_0002',
    'mathworks.jmaab_v6.db_0032',
    'mathworks.jmaab.db_0042',
    'mathworks.jmaab.db_0043',
    'mathworks.jmaab.db_0081',
    'mathworks.jmaab_v6.db_0097',
    'mathworks.maab.db_0110',
    'mathworks.jmaab.db_0112',
    'mathworks.maab.db_0123',
    'mathworks.jmaab_v6.db_0125',
    'mathworks.jmaab.db_0126',
    'mathworks.jmaab_v6.db_0127',
    'mathworks.jmaab_v6.db_0129',
    'mathworks.jmaab.db_0132',
    'mathworks.jmaab.db_0137',
    'mathworks.maab.db_0140',
    'mathworks.maab.db_0141',
    'mathworks.maab.db_0142',
    'mathworks.maab.db_0143'

};


MaPth=strcat(NewPth,'Model advisor')
ModelAdvisor.run(ModelName, customCheckIDs,...
'ReportFormat', 'docx','ReportPath', MaPth, 'ReportName', 'ModelAdvisorReport')


    

end
end