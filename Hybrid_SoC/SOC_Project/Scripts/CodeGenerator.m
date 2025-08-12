function  CodeGenerator()

close_system('untitled',0);
close_system('SILBlock',0);

% Open file selection dialog
[fileName, filePath1] = uigetfile('*.slx', 'Select the implementation model'); 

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
    CurrentConfig=getActiveConfigSet(ModelName);

    Check0=strcmp(CurrentConfig.Name,'ProdCodeConfig');

    switch Check0
        case 0
        PrConfActi=ProdCodeConfig();
        set_param(PrConfActi,'Name','ProdCodeConfig');
        attachConfigSet(ModelName,PrConfActi);
        setActiveConfigSet(ModelName','ProdCodeConfig');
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
        
    case 0
        slbuild(firstsubs)
        
    otherwise
        disp("Nothing")
end



Reworker();

end


