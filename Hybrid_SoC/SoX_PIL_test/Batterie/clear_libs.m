% script_supprimer_dossier_libs.m

% --- Configuration ---
% Spécifiez le chemin COMPLET du dossier parent qui contient le dossier "Libs"
% et le nom du dossier "Libs" lui-même.

% Chemin du dossier parent de "Libs"
dossierParentDeLibs = "C:\Users\Edahmani\Desktop\Oussama_BMSv1\Batterie";

% Nom du dossier à supprimer (dans ce cas, "Libs")
nomDossierASupprimer = "Libs";

% Chemin complet vers le dossier "Libs" à supprimer
cheminDossierLibs = fullfile(dossierParentDeLibs, nomDossierASupprimer);

% --- Confirmation avant suppression ---
question = sprintf(['Voulez-vous vraiment supprimer l''intégralité du dossier suivant et TOUT SON CONTENU ?\n'...
                    'Dossier : %s\n\n'...
                    'Cette action est IRRÉVERSIBLE et supprimera tous les sous-dossiers et fichiers\n'...
                    'à l''intérieur de "%s". (oui/non): '], ...
                    cheminDossierLibs, nomDossierASupprimer);

reponse = input(question, 's');

if strcmpi(reponse, 'oui') || strcmpi(reponse, 'o')
    fprintf('Début de la suppression du dossier "%s" et de son contenu...\n', cheminDossierLibs);

    if exist(cheminDossierLibs, 'dir')
        try
            % rmdir supprime le dossier et son contenu (option 's')
            rmdir(cheminDossierLibs, 's');
            fprintf('Le dossier "%s" et tout son contenu ont été supprimés avec succès.\n', cheminDossierLibs);
        catch ME
            fprintf('ERREUR lors de la suppression du dossier "%s":\n%s\n', cheminDossierLibs, ME.message);
            fprintf('Veuillez vérifier si des fichiers ou des modèles utilisant cette bibliothèque sont ouverts.\n');
        end
    else
        fprintf('Le dossier "%s" n''a pas été trouvé. Aucune action de suppression effectuée.\n', cheminDossierLibs);
    end

    fprintf('Opération de suppression terminée.\n');

else
    fprintf('Suppression annulée par l''utilisateur.\n');
end