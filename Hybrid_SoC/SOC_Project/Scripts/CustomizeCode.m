function CustomizeCode()
   
    ModelName=evalin('base', 'ModelNa');

    NewPth=evalin('base', 'NewPth');

    path1=strcat(NewPth,ModelName,'_ert_rtw');
    addpath(genpath(strcat(NewPth,ModelName,'_ert_rtw')));
    
    cd(path1);
   
    % Define the file names and the path
    inputFileNames = {strcat(ModelName,'.c'), strcat(ModelName,'.h'),strcat(ModelName,'_types.h')};  % Add your file names here
    inputPath = strcat(NewPth,ModelName,'_ert_rtw');
    

    SRCeFile1 = fullfile(strcat(NewPth,'\Manual Code'), 'MeanMaxMin.c');
    SRCeFile2 = fullfile(strcat(NewPth,'\Manual Code'), 'MeanMaxMin.h');
        % Define the target file path
    TrgtFile1 = fullfile(inputPath, 'MeanMaxMin.c');
    TrgtFile2 = fullfile(inputPath, 'MeanMaxMin.h');
    
     copyfile(SRCeFile1, TrgtFile1);
     copyfile(SRCeFile2, TrgtFile2);
 % sourceFolder2 = strcat(NewPth,'Manual Code'); % Current working directory
 % targetFolder2 = strcat(NewPth, ModelName, '_ert_rtw'); % Define the target folder name
 % 
 %    sourceFile2 = fullfile(sourceFolder2, 'rtwtypes.h');      
 %    targetFile2 = fullfile(targetFolder2, 'rtwtypes.h');
 % 
 %    copyfile(sourceFile2, targetFile2);

    % Loop through each file in the inputFileNames array
    for j = 1:length(inputFileNames)
        inputFileName = inputFileNames{j};
        outputFileName = inputFileName;  % Use the same name for output file
        outputPath = inputPath;  % Output path remains the same

        % Full path of the input file
        inputFullPath = fullfile(inputPath, inputFileName);

        % Read the content of the file into a cell array, where each element is a line
        fileID = fopen(inputFullPath, 'r');
        if fileID == -1
            error('Could not open the file: %s', inputFullPath);
        end

        lines = {};
        line = fgetl(fileID);
        while ischar(line)
            lines{end+1} = line;  % Add each line to the cell array
            line = fgetl(fileID);
        end
        fclose(fileID);

        
        for i = 1:length(lines)
            if contains(lines{i}, '#include "CalibNum"')
                lines{i} = '#include "CalibNum.h"';
            end
            
           
        end

        % Full path of the output file
        outputFullPath = fullfile(outputPath, outputFileName);

        % Write the modified content back to the selected file
        fileID = fopen(outputFullPath, 'w');  % Open the output file in write mode
        if fileID == -1
            error('Could not open the output file for writing: %s', outputFullPath);
        end

        % Write the modified lines back to the output file
        for i = 1:length(lines)
            fprintf(fileID, '%s\n', lines{i});
        end

        fclose(fileID);  % Close the file after writing

        % Display a success message
        disp(['File updated successfully and saved to: ', outputFullPath]);
    end
end
