function  SILmanager()

close_system('untitled',0);
close_system('SILBlock',0);

% Open file selection dialog
[fileName, filePath1] = uigetfile('*.slx', 'Select the implementation model'); 

Lp=length(filePath1);
NewPth=filePath1(1:Lp-21); 

cd(NewPth);
FullPath=strcat(NewPth,'Tests\SIL\Design\SILBlock');
assignin('base', 'NewPth', NewPth);

% Check if the user selected a file
if fileName ~= 0
    % If a file is selected, construct the full path
    fullPath = fullfile(filePath1, fileName);

    L=length(fileName);

    ModelName=fileName(1:L-4); % L-4 the lenght of .slx
    CurrentConfig=getActiveConfigSet(ModelName);

    Check0=strcmp(CurrentConfig.Name,'Configuration') || strcmp(CurrentConfig.Name,'ProdCodeConfig');

    switch Check0
        case 1
        ConfActi=ConfigSIL();
        set_param(ConfActi,'Name','SilConfig');
        attachConfigSet(ModelName,ConfActi);
        setActiveConfigSet(ModelName','SilConfig');
        detachConfigSet(ModelName,CurrentConfig.Name);
        save_system(ModelName,fullPath);
        otherwise
        disp("Do Nothing")
    end

    disp(['Selected file: ', ModelName]); 
    uiopen(fullPath); 
    
   
else
    disp('No file was selected');
end


AllSubs=find_system(ModelName, 'BlockType', 'SubSystem');

firstsubs=char(AllSubs(1));

Secondtsubs=char(AllSubs(2));

L1=length(firstsubs);
L2=length(Secondtsubs);

Check1=strcmp(firstsubs(L1-9:L1), 'Model Info');
Pos2=strfind(Secondtsubs,'/');
Pos1=strfind(firstsubs,'/');

switch Check1
    case 1
           
        Subsysnam=Secondtsubs(Pos2+1:L2);
        assignin('base', 'ModelNa', Subsysnam);
    case 0
        
        Subsysnam=firstsubs(Pos1+1:L1);
        assignin('base', 'ModelNa', Subsysnam);
    otherwise
        disp("Nothing")
end

switch Check1
    case 1
        slbuild(Secondtsubs)   
        Subsysnam=Secondtsubs(Pos2+1:L2);
    case 0
        slbuild(firstsubs)
        Subsysnam=firstsubs(Pos1+1:L1);
    otherwise
        disp("Nothing")
end


assignin('base', 'Subsysnam', Subsysnam);  
output_ports = find_system(strcat('untitled/',Subsysnam,'/__OutputSSForSFun__'), 'BlockType', 'Outport');
input_ports = find_system(strcat('untitled/',Subsysnam,'/__InputSSForSFun__'), 'BlockType', 'Inport');
for i = 1:length(input_ports)
    input_name = get_param(input_ports{i}, 'Name');
    temp=strcat('untitled/',input_name);
    add_block('simulink/Ports & Subsystems/In1', temp);
    temp1=strcat(input_name,'/1');
    temp2=strcat(Subsysnam,'/',string(i));
    add_line('untitled',temp1 ,temp2);
end

for i = 1:length(output_ports)
    output_name = get_param(output_ports{i}, 'Name');
    temp=strcat('untitled/',output_name);
    add_block('simulink/Quick Insert/Ports & Subsystems/Outport', temp);
    temp3=strcat(output_name,'/1');
    temp4=strcat(Subsysnam,'/',string(i));
    add_line('untitled',temp4 ,temp3);
end


Simulink.BlockDiagram.arrangeSystem('untitled');



set_param('TestHarness/Soc_Estimator/SIL', 'ModelName', 'emp.slx')
delete(strcat(FullPath,'.slx'));
close_system('SILBlock');
save_system('untitled',FullPath);

set_param('TestHarness/Soc_Estimator/SIL', 'ModelName', 'SILBlock.slx')

end


