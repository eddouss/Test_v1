function Reworker()
    % Define the source folder (current directory) and target folder
    NewPth = evalin('base', 'NewPth');
    ModelNa = evalin('base', 'ModelNa');
    sourceFolder = strcat(NewPth, ModelNa, '_ert_rtw'); % Current working directory
    targetFolder = strcat(NewPth, 'Generated code\C code'); % Define the target folder name
    
    % Clear the target folder
    files = dir(targetFolder);
    for i = 1:length(files)
        if ~files(i).isdir
            delete(fullfile(targetFolder, files(i).name)); % Delete files
        elseif ~strcmp(files(i).name, '.') && ~strcmp(files(i).name, '..')
            rmdir(fullfile(targetFolder, files(i).name), 's'); % Delete subfolders
        end
    end
    
    ModelName = evalin('base', 'ModelNa');
    NewPth = evalin('base', 'NewPth');
    path1 = strcat(NewPth, ModelName, '_ert_rtw');
    addpath(genpath(strcat(NewPth, ModelName, '_ert_rtw')));
    cd(path1);
    
    % Define the file names and the path
    inputFileNames = {strcat(ModelName, '.c'), strcat(ModelName, '.h'), strcat(ModelName, '_types.h')};
    inputPath = strcat(NewPth, ModelName, '_ert_rtw');
    
    % Loop through each file in the inputFileNames array
    for j = 1:length(inputFileNames)
        inputFileName = inputFileNames{j};
        outputFileName = inputFileName; % Use the same name for output file
        outputPath = inputPath; % Output path remains the same
        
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
            lines{end+1} = line; % Add each line to the cell array
            line = fgetl(fileID);
        end
        fclose(fileID);
        
        
        for i = 1:length(lines)
            if contains(lines{i}, '#include "CalibNum.h"')
                lines{i} = '#include "battery_system_cfg.h"';
            end
        end
        
        
        if strcmp(inputFileName, strcat(ModelName, '_types.h'))
            i = 1;
            while i <= length(lines)
                
                if contains(lines{i}, '#if NumberOfCells != 416')
                    
                    lines(i:i+2) = [];
                    disp('Removed NumberOfCells preprocessor check from types.h file');
                else
                    i = i + 1;
                end
            end
        end
        
        % Full path of the output file
        outputFullPath = fullfile(outputPath, outputFileName);
        
        % Write the modified content back to the selected file
        fileID = fopen(outputFullPath, 'w'); % Open the output file in write mode
        if fileID == -1
            error('Could not open the output file for writing: %s', outputFullPath);
        end
        
        % Write the modified lines back to the output file
        for i = 1:length(lines)
            fprintf(fileID, '%s\n', lines{i});
        end
        fclose(fileID); % Close the file after writing
        
        % Display a success message
        disp(['File updated successfully and saved to: ', outputFullPath]);
    end
    
    % Create the target folder if it doesn't exist
    if ~exist(targetFolder, 'dir')
        mkdir(targetFolder);
    end
    
    % Get all .c and .h files in the source folder
    files = dir(fullfile(sourceFolder, '*.c'));
    files = [files; dir(fullfile(sourceFolder, '*.h'))];
    
    % Loop through the files and copy them to the target folder
    for i = 1:length(files)
        % Get the full path of the current file
        sourceFile = fullfile(sourceFolder, files(i).name);
        % Define the target file path
        targetFile = fullfile(targetFolder, files(i).name);
        
        if ~strcmp(files(i).name, 'ert_main.c') && ~strcmp(files(i).name, 'CalibNum.h')
            % Before copying, check if this is SOC_Estimator.h or SOC_Estimator.c and modify it
            if strcmp(files(i).name, 'SOC_Estimator.h')
                % Read the file
                fileID = fopen(sourceFile, 'r');
                if fileID == -1
                    error('Could not open the file: %s', sourceFile);
                end
                
                lines = {};
                line = fgetl(fileID);
                while ischar(line)
                    lines{end+1} = line;
                    line = fgetl(fileID);
                end
                fclose(fileID);
                
                % Find the target line and add two new lines after it
                for k = 1:length(lines)
                    if contains(lines{k}, 'int32_t ImpAsg_InsertedFor_ForEachc[NumberOfCells];')
                        % Insert two new lines after the target line
                        lines = [lines(1:k), {'  int16_t BatchSize;', '  int16_t BatchIndex;'}, lines(k+1:end)];
                        break;
                    end
                end
                
                % Write the modified content to the target file
                fileID = fopen(targetFile, 'w');
                if fileID == -1
                    error('Could not open the file for writing: %s', targetFile);
                end
                
                for k = 1:length(lines)
                    fprintf(fileID, '%s\n', lines{k});
                end
                fclose(fileID);
                
                disp(['Modified and copied file: ', files(i).name]);
            elseif strcmp(files(i).name, 'SOC_Estimator.c')
                % Read the file
                fileID = fopen(sourceFile, 'r');
                if fileID == -1
                    error('Could not open the file: %s', sourceFile);
                end
                
                lines = {};
                line = fgetl(fileID);
                while ischar(line)
                    lines{end+1} = line;
                    line = fgetl(fileID);
                end
                fclose(fileID);
                
                % Find the target line and replace it
                for k = 1:length(lines)
                    if contains(lines{k}, 'for (ForEach_itr = 0; ForEach_itr < NumberOfCells; ForEach_itr++)')
                        % Replace the line with the new code block
                        lines{k} = 'SOC_Estimator_B.ImpAsg_InsertedFor_ForEachc[NumberOfCells - 1] = 0;';
                        % Insert additional lines after the replaced line
                        lines = [lines(1:k), {'StartCondit = SOC_Estimator_B.BatchIndex*SOC_Estimator_B.BatchSize;', ...
                            'EndCondit   = SOC_Estimator_B.BatchSize*(SOC_Estimator_B.BatchIndex+1);', ...
                            '', ...
                            'if (EndCondit>=NumberOfCells){ ', ...
                            '      EndCondit=NumberOfCells;', ...
                            '     }', ...
                            'if (StartCondit>=NumberOfCells){', ...
                            '      if(SOC_Estimator_B.BatchSize > NumberOfCells){', ...
                            '        StartCondit=0;', ...
                            '      }else{', ...
                            '        StartCondit=NumberOfCells-SOC_Estimator_B.BatchSize;  ', ...
                            '      }} ', ...
                            '  for (ForEach_itr = StartCondit; ForEach_itr < EndCondit; ForEach_itr++){'}, ...
                            lines(k+1:end)];
                        break;
                    end
                end
                
                
                fileID = fopen(targetFile, 'w');
                if fileID == -1
                    error('Could not open the file for writing: %s', targetFile);
                end
                
                for k = 1:length(lines)
                    fprintf(fileID, '%s\n', lines{k});
                end
                fclose(fileID);
                
                disp(['Modified and copied file: ', files(i).name]);
            else
                % Copy the file to the target folder without modification
                copyfile(sourceFile, targetFile);
                disp(['Copied file: ', files(i).name]);
            end
        end
    end
    
    
end