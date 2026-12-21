# Décors disponibles

À lire avant de créer un décor. Une ligne par décor : numéro de scène, description, image.

| Décor | Scène (moteur.c) | Contenu | Image |
|---|---|---|---|
| Grand hall à colonnes | SC 0 | Tir en l'air, papiers qui volent | (exemple d'origine) |
| Route et deux voitures | SC 1 | Silhouette mains en l'air face aux phares | (exemple d'origine) |
| Cellule | SC 2 | Grille qui claque, rayon de fenêtre | (exemple d'origine) |
| Dos en gros plan | SC 3 | Motif lumineux qui se dessine | (exemple d'origine) |
| Maquette | SC 4 | Plan qui sort du sol, chemin lumineux | (exemple d'origine) |
| Titre 3D | SC 5 | Titre qui s'écrase dans la lumière | (exemple d'origine) |

## Décors ajoutés (vidéo 01 Prison Break)
Mode plan : `python3 rendu.py W H début fin pas sortie couleur "" DECOR VARIANTE` (images comptées depuis le début du plan).

| Décor | Scène | Contenu | Réutilisable pour | Image |
|---|---|---|---|---|
| Parloir | SC 10, VAR 0 (`d10_parloir.c`) | Vitre, comptoir, homme seul dans le rayon d'une fenêtre à barreaux, gardien qui passe | visite, hôpital, guichet, interrogatoire | ![](d10_parloir.jpg) |
| Chambre de la chaise | SC 10, VAR 1 (`d10_parloir.c`, x+40) | Chaise électrique vide, lampe basse qui avance, ombre qui grandit | exécution, salle d'attente, objet menaçant seul | ![](d10_chaise.jpg) |
| Tribunal | SC 11 (`d11_tribunal.c`) | Contre-plongée, juge géant, marteau, 3 fenêtres en arc, accusé de dos | jugement, église, conseil, roi sur son trône | ![](d11_tribunal.jpg) |
| Coursives | SC 12 (`d12_coursives.c`) | Trois étages de cellules, détenus sur les passerelles qui se tournent, puits de lumière | prison, usine, asile, internat | ![](d12_coursives.jpg) |
| Variantes de l'exemple | `variantes_prison.c` | Hall : l'arme tombe et les billets pleuvent (SC0 V1). Route : marche vers les phares (SC1 V1). Cellule : grille qui claque plus tard (SC2 V2), silhouette derrière toi (SC2 V1). Dos : encre sombre (SC3 V1), lignes qui s'allument (V2), plongée raccord maquette (V3). Maquette : murs qui sortent (SC4 V1), chemin qui s'arrête (V2), ombre géante (V3) | | |

Personnages : `fig(p,&Fig)` avec `k` (échelle), `wa`/`wp` (marche), deux figures `F` et `F2`.
