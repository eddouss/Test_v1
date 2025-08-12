% --- Données ---
methodes = categorical({'KF', 'EKF', 'UKF', 'PF', 'Impédance', 'IA', 'Hybride'});
methodes = reordercats(methodes, {'KF', 'EKF', 'UKF', 'PF', 'Impédance', 'IA', 'Hybride'});

precision_rmse = [5.0, 4.0, 1.2, 3.5, 2.0, 2.5, 0.9];
complexite_cpu = [3, 3, 4, 5, 4, 4, 4];

% --- Création du Graphique ---
figure('Color', 'white', 'Position', [100 100 1100 600]);

yyaxis left;
b = bar(methodes, precision_rmse, 0.6);
b.FaceColor = '#0072BD';
ylabel('Erreur d''Estimation (RMSE %)  [↓ Moins c''est mieux]', 'FontSize', 12);
ylim([0 6]);
ax = gca;
ax.YColor = '#0072BD';
ax.FontSize = 11;
ax.XTickLabelRotation = 20;

xtips = b.XEndPoints;
ytips = b.YEndPoints;
labels = string(b.YData) + '%';
text(xtips,ytips,labels,'HorizontalAlignment','center', 'VerticalAlignment','bottom');

yyaxis right;
hold on;
p = plot(methodes, complexite_cpu, 's-', 'LineWidth', 2.5, 'MarkerSize', 10, 'MarkerFaceColor', '#D95319');
p.Color = '#D95319';
ylabel('Complexité CPU  [↓ Moins c''est mieux]', 'FontSize', 12);
ylim([0 6]);
ax = gca;
ax.YColor = '#D95319';
set(ax, 'YTick', 1:5, 'YTickLabel', {'Faible', 'Moyenne', 'Haute', 'Très Haute', ''});
ax.FontSize = 11;

hold off;

title('Analyse Comparative & Choix de la Stratégie d''Estimation', 'FontSize', 16, 'FontWeight', 'bold');
legend('Précision (Erreur)', 'Complexité CPU', 'Location', 'NorthWest', 'FontSize', 12);
grid on;

% --- Double Annotation (MODIFIÉE) ---
% Annotation pour UKF
ukf_index = 3;
% Titre principal de l'annotation
text(ukf_index, complexite_cpu(ukf_index) + 0.8, 'Meilleur Choix Technologique', ...
    'HorizontalAlignment', 'center', 'FontSize', 11, 'FontWeight', 'bold', 'Color', '#77AC30');
% Sous-titre pour la justification LFP
text(ukf_index, complexite_cpu(ukf_index) + 0.3, '(Adapté aux non-linéarités LFP)', ...
    'HorizontalAlignment', 'center', 'FontSize', 9, 'FontStyle', 'italic', 'Color', '#77AC30');


% Annotation pour Hybride
hybride_index = 7;
text(hybride_index, complexite_cpu(hybride_index) + 0.5, 'Implémentation Optimale', ...
    'HorizontalAlignment', 'center', 'FontSize', 11, 'FontWeight', 'bold', 'Color', '#0072BD');

% Utiliser des rectangles de fond légers pour mettre en évidence
ax_pos = get(gca, 'Position');
% Rectangle pour UKF
annotation('rectangle', [ax_pos(1) + (ukf_index-0.85)*ax_pos(3)/7, ax_pos(2), 0.8*ax_pos(3)/7, ax_pos(4)], ...
    'FaceColor', '#77AC30', 'FaceAlpha', 0.1, 'EdgeColor', 'none');
% Rectangle pour Hybride
annotation('rectangle', [ax_pos(1) + (hybride_index-0.85)*ax_pos(3)/7, ax_pos(2), 0.8*ax_pos(3)/7, ax_pos(4)], ...
    'FaceColor', '#0072BD', 'FaceAlpha', 0.1, 'EdgeColor', 'none');