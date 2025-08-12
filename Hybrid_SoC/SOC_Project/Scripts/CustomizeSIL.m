
    NewPth = evalin('base', 'NewPth');
    ModelNa = evalin('base', 'ModelNa');
    sourceFolder2 = strcat(NewPth,'Manual Code'); % Current working directory
    targetFolder2 = strcat(NewPth, ModelNa, '_ert_rtw'); % Define the target folder name
 sourceFile2 = fullfile(sourceFolder2, 'rtwtypes.h');
        % Define the target file path
 targetFile2 = fullfile(targetFolder2, 'rtwtypes.h');
     
 copyfile(sourceFile2, targetFile2);