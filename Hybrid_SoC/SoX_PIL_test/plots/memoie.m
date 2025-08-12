%--------------------------------------------------------------------------
% SCRIPT DE GÉNÉRATION DES GRAPHIQUES D'EMPREINTE MÉMOIRE
% Auteur : Votre Nom
% Date   : 23-Juin-2024
% Projet : Présentation de soutenance PFE
%--------------------------------------------------------------------------

% --- 1. DÉFINITION DES DONNÉES (issues du Tableau 5.10 de votre mémoire) ---

% Mémoire FLASH (en kilobytes)
flash_utilisee_kB = 28.70;
flash_totale_kB = 4096;

% Mémoire RAM (en kilobytes)
ram_utilisee_kB = 206.53;
ram_totale_kB = 512;


% --- 2. CALCULS PRÉLIMINAIRES ---

% Calcul des parties libres
flash_libre_kB = flash_totale_kB - flash_utilisee_kB;
ram_libre_kB = ram_totale_kB - ram_utilisee_kB;

% Calcul des pourcentages
pourcentage_flash_utilise = (flash_utilisee_kB / flash_totale_kB) * 100;
pourcentage_ram_utilise = (ram_utilisee_kB / ram_totale_kB) * 100;

% Préparation des données pour les graphiques circulaires
data_flash = [pourcentage_flash_utilise, 100 - pourcentage_flash_utilise];
data_ram = [pourcentage_ram_utilise, 100 - pourcentage_ram_utilise];


% --- 3. CRÉATION ET CONFIGURATION DE LA FIGURE ---

% Crée une nouvelle fenêtre de figure, blanche et de taille adaptée
fig = figure('Color', 'white', 'Position', [100, 100, 1000, 500]);

% Utilise un layout en tuiles pour organiser les graphiques côte à côte
% avec un espacement agréable
tiledlayout(1, 2, 'Padding', 'compact', 'TileSpacing', 'compact');


% --- 4. GÉNÉRATION DU GRAPHIQUE POUR LA MÉMOIRE FLASH (Graphique de gauche) ---

% Sélectionne la première tuile pour le prochain graphique
ax1 = nexttile;

% Crée le graphique circulaire (pie chart)
p1 = pie(ax1, data_flash);

% Ajoute un titre clair et professionnel
title('Utilisation Mémoire Flash (Code & Constantes)', 'FontSize', 14, 'FontWeight', 'bold');

% Appliquer un design moderne et lisible
% Cacher les labels de pourcentage par défaut sur les tranches
p1(2).String = ''; 
p1(4).String = '';

% Personnaliser les couleurs : une couleur vive pour la partie utilisée,
% une couleur neutre pour la partie libre.
p1(1).FaceColor = '#0072BD'; % Bleu vif
p1(1).EdgeColor = 'white';
p1(1).LineWidth = 1.5;

p1(3).FaceColor = '#D9E2F3'; % Bleu très clair (neutre)
p1(3).EdgeColor = 'white';
p1(3).LineWidth = 1.5;

% Créer une légende personnalisée, informative et bien placée
legend(sprintf('Utilisée : %.2f%% (%d kB)', pourcentage_flash_utilise, round(flash_utilisee_kB)), ...
       'Libre', ...
       'Location', 'southoutside', 'FontSize', 12);

% Appliquer une taille de police cohérente
ax1.FontSize = 12;


% --- 5. GÉNÉRATION DU GRAPHIQUE POUR LA MÉMOIRE RAM (Graphique de droite) ---

% Sélectionne la deuxième tuile
ax2 = nexttile;

% Crée le graphique circulaire
p2 = pie(ax2, data_ram);

% Ajoute un titre clair et professionnel
title('Utilisation Mémoire RAM (Données & Variables)', 'FontSize', 14, 'FontWeight', 'bold');

% Appliquer le même design que pour la Flash pour la cohérence
% Cacher les labels par défaut
p2(2).String = '';
p2(4).String = '';

% Personnaliser les couleurs
p2(1).FaceColor = '#D95319'; % Orange vif
p2(1).EdgeColor = 'white';
p2(1).LineWidth = 1.5;

p2(3).FaceColor = '#FDEADA'; % Orange très clair (neutre)
p2(3).EdgeColor = 'white';
p2(3).LineWidth = 1.5;

% Créer la légende personnalisée
legend(sprintf('Utilisée : %.2f%% (%d kB)', pourcentage_ram_utilise, round(ram_utilisee_kB)), ...
       'Libre', ...
       'Location', 'southoutside', 'FontSize', 12);
       
% Appliquer une taille de police cohérente
ax2.FontSize = 12;


% --- 6. FINALISATION ET EXPORTATION ---

% Ajouter un titre général à toute la figure
sgtitle('Empreinte Mémoire de l''Algorithme Hybride sur Cible TMS570', 'FontSize', 16, 'FontWeight', 'bold');

% Sauvegarder automatiquement la figure en tant que fichier image PNG
% Le fichier sera créé dans le dossier où se trouve votre script .m
% La résolution de 300 DPI est bonne pour les présentations.
exportgraphics(fig, 'empreinte_memoire_finale.png', 'Resolution', 300);

% Afficher un message de confirmation dans la console MATLAB
disp('Le graphique "empreinte_memoire_finale.png" a été généré avec succès !');

% --- Fin du Script ---