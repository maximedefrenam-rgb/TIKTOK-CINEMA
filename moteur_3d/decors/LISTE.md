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

## Décors riches (règle des 3 couches)

| Décor | Scène | Contenu | Réutilisable pour | Image |
|---|---|---|---|---|
| Cellule riche | SC 13 (`d13_cellule.c`) | Lit superposé défait, lavabo, tuyaux, jours gravés, cellule d'en face avec un détenu. VAR 2 porte qui se ferme, VAR 1 silhouette derrière toi | prison, cachot, chambre d'hôpital | ![](d13_cellule.jpg) |
| Tribunal riche | SC 14 (`d14_tribunal2.c`) | Rayon d'une haute fenêtre sur le juge en robe, marteau, horloge, drapeau, public, policiers à casquette | procès, audience, conseil | ![](d14_tribunal2.jpg) |

## Décors ajoutés (vidéo 02 Mentalist) — tous dans `d15_mentalist.c`
Le rouge (smileys, fils) se calcule à part : `RED='#d1121b' python3 rendu.py ...` (calque de peinture colorié en rouge). Le smiley vient de `smiley.f32` (`python3 smiley.py modele.png`). L'écran du salon montre `ecran.f32` (image du plateau, `./moteur 288 162 10 11 1 15 4`).

| Décor | Scène | Contenu | Réutilisable pour | Image |
|---|---|---|---|---|
| Plateau télé | SC 15 | Public en gradins, fauteuil, rampe de projecteurs, caméras de télé. VAR 0 foncer vers la scène, 1 contrechamp, 2 main sur la tempe, 3 carte dans la manche, 4 image télé | talk-show, conférence, théâtre, procès télévisé | ![](d15_plateau.jpg) |
| Salon | SC 16 | Télé allumée seule lumière, fauteuil de dos, étagères, store. VAR 0 vue de la pièce, 1 derrière le fauteuil (main sur l'accoudoir) | appartement, planque, attente | ![](d16_salon.jpg) |
| Maison la nuit | SC 17 | Façade, porche, porte entrouverte, boîte aux lettres, arbres, phares | arrivée, retour, banlieue | ![](d17_maison.jpg) |
| Couloir et chambre | SC 18 | Couloir (escalier, horloge, portemanteau, photos), porte de chambre poussée, mur au smiley. VAR 0, 1, 2 | maison, hôtel, scène de crime | ![](d18_couloir.jpg) |

## Épisode 02 (suite) : `d20_mentalist2.c`
- **SC 20, bureau de police la nuit** : fenêtres à stores (lumière principale), deux rangées de bureaux, écrans, lampes, classeurs, machine à café, canapé en cuir. Angles : insigne (0), toi allongé avec la tasse (1), dossiers et cuillère (2), inconnu parmi les flics (3), vu de loin (4), silhouette derrière toi + smiley sur la vitre (5). ![](images/d20_bureau.jpg)
- **SC 21, salle d'interrogatoire** : table, lampe suspendue, miroir sans tain, caméra, porte. Angles : alliance (0), main qui tremble (1), regard qui fuit (2), par-dessus l'épaule (3), caméra de surveillance (4), le suspect craque (5), toi calme (6). ![](images/d21_interrogatoire.jpg)
- **SC 22, mur d'indices** : photos, punaises, fils rouges qui dessinent un smiley géant, ampoule qui se balance. Angles : recul depuis une photo (0), le mur entier avec ta silhouette (1), smiley sur une photo (2). ![](images/d22_mur_indices.jpg)
- Nouveaux angles dans `d15` : studio vide (SC15 VAR5), inconnu dans le public (VAR6), fenêtre éclairée vue des buissons (SC17 VAR1), maison sous scellés (VAR2), boîte aux lettres au smiley (VAR3), assis sous le smiley (SC18 VAR4), tu marches vers nous (VAR5), insomnie au bord du lit (VAR6).

## Test Blender (épisode 02, plan 2) : `moteur_3d/blender/plan02_blender.py`
- Plateau télé refait dans Blender 5.3.1 (module Python `bpy`, rendu Cycles sur processeur, débruitage OpenImageDenoise).
- **Modèle humain : MakeHuman** (maillage de base, cibles « homme jeune », squelette et poids par défaut), dépôt `github.com/makehumancommunity/makehuman`, dossier `makehuman/data`. **Licence CC0 1.0** (domaine public, usage commercial libre, sans attribution obligatoire), voir `LICENSE.ASSETS.md` de ce dépôt.
- Le costume trois pièces (veste à épaulettes, gilet, col de chemise, pantalon, chaussures) et les cheveux sont modelés par nous sur le corps MakeHuman : pas d'autre licence.
- Fauteuil, cameras de télé, portique, fond lumineux et fumée : faits par nous.

## Épisode 03 (Squid Game) : `decors/d30_squid.c`
- **SC 30, dortoir géant** : murs de lits superposés sur 6 étages, échelles, matelas, couvertures qui pendent, néons, grande porte au fond, boule de verre suspendue, foule de joueurs en survêtement (bandes blanches, t-shirt, dossard numéroté lisible). La foule est répétée par cases (pose, orientation et numéro au hasard, version simplifiée au loin). Angles : réveil dans le lit, travelling arrière, plongée, dos numérotés, ton dos 456. ![](images/d30_dortoir.jpg)
- **SC 31, quai de métro la nuit** : carrelage, piliers, banc, poubelle, cadres d'affiches vides, lampes, voies, rame éclairée qui passe. Angles : toi seul + lettres, l'homme en costume sur le banc, la mallette, les carrés de papier, la gifle en silhouette, billets au ralenti, la carte tendue, la carte aux symboles roses. ![](images/d31_metro.jpg)
- Le rose `#ff2e7e` passe par le calque à part (variable `RED`), seulement pour les symboles (et plus tard les gardes).

## Épisode 04 (spécial Noël) : `decors/d40_noel.c`
- **SC 40, salon géant au sapin** : grandes fenêtres sur la neige, sapin à étages avec boules rouges et ampoules, cadeaux, cheminée, fauteuil, poutres. ![](images/d40_salon.jpg)
- **SC 41, salon télé** : salon de Mentalist repris : film de gangsters à l'écran, bol de glace géant, enfant assis de dos. ![](images/d41_tele.jpg)
- **SC 42, entrée** : couloir de Mentalist repris : guirlandes, porte vitrée avec couronne ; bondée (VAR 20, 21) ou vide avec la moufle (22). ![](images/d42_entree.jpg)
- **SC 43, grenier** : lit, fenêtre, poutres, peluche ; assis (0), saute (1), caché sous le lit (2). ![](images/d43_grenier.jpg)
- **SC 44, cadre de famille** : les silhouettes s'effacent une par une. ![](images/d44_cadre.jpg)
- **SC 45, avion devant la lune** : mer de nuages. ![](images/d45_avion.jpg)
- **SC 46, cabine d'avion** : rangées de sièges de dos ; calme (0), la mère se redresse (1), moufle sur la tablette (2). ![](images/d46_cabine.jpg)
- **SC 47, rue enneigée** : maisons, sapins, lampadaires, camionnette, deux cambrioleurs, grande maison décorée au bout (VAR 0 à 5). ![](images/d47_rue.jpg)
- **SC 48, horloge à balancier** : la minute avance (0), elle sonne (1). ![](images/d48_horloge.jpg)
- **SC 49, escalier** : ombre immense sur le mur (0), luge (1). ![](images/d49_escalier.jpg)
- **SC 50, pièges** : pot de peinture (0), fer à repasser (1), boules rouges (2). ![](images/d50_pieges.jpg)
- **SC 51, plan au crayon** : les traits se dessinent puis montent en 3D. ![](images/d51_dessin.jpg)
- **SC 52, maison en coupe** : 3 étages et grenier, l'enfant court, les pièges se mettent en place. ![](images/d52_coupe.jpg)
- **SC 53, porte d'entrée** : ombres sous la porte (0), poignée en gros plan (1). ![](images/d53_porte.jpg)
- L'enfant est une marionnette articulée (`pup`, positions des genoux, coudes, tête). Rouge `#d1121b` (variable `RED`) : boules et rubans seulement. Flou d'arrière-plan : `FARZ`.

## Breaking Bad (`d60_breaking.c`, couleur `#f2b632`, vert `#3fae49` par `RED`)
- **SC 60, desert** : désert : route de sable, camping-car, mesas, poteaux, police à l'horizon, chiffre dans le sable vu du ciel (VAR 0 à 11). ![](images/d60_desert.jpg)
- **SC 61, lunettes** : lunettes en gros plan : gyrophares dans les verres (0, 1). ![](images/d61_lunettes.jpg)
- **SC 62, classe** : salle de classe : prof au tableau vu du fond (0), avions en papier (1). ![](images/d62_classe.jpg)
- **SC 63, dominos** : dominos sur un bureau : le premier tombe (0), le dernier vacille (1). ![](images/d63_dominos.jpg)
- **SC 64, medecin** : cabinet : chiffre sur la radio (0), patient assis de dos (1), gros plan de la radio (2). ![](images/d64_medecin.jpg)
- **SC 65, maison prof** : femme enceinte à la fenêtre (0), table couverte de factures (1), dîner vu du dehors (2). ![](images/d65_maison_prof.jpg)
- **SC 66, porte perron** : porte qui explose (0), ombre qui frappe (1), face à face sur le perron (2 à 4). ![](images/d66_porte_perron.jpg)
- **SC 68, voiture police** : arrière de voiture de police, grille et rue qui défile (0, 1). ![](images/d68_voiture_police.jpg)
- **SC 69, maison eleve** : maison à étage : saut du toit (0), face à face (1), chiffre dans les phares (2), policier massif (3). ![](images/d69_maison_eleve.jpg)
- **SC 70, telephone** : téléphone décroché qui se balance. ![](images/d70_telephone.jpg)
- **SC 71, capot** : enveloppe qui glisse sur un capot. ![](images/d71_capot.jpg)
- **SC 72, liasses** : liasses qui montent sur une table. ![](images/d72_liasses.jpg)
- **SC 73, ombre chapeau** : l'ombre au mur grandit et prend un chapeau. ![](images/d73_ombre_chapeau.jpg)
- **SC 74, porte camping car** : deux hommes attendent, vus de l'intérieur. ![](images/d74_porte_camping_car.jpg)
- **SC 75, photo famille** : cadre de famille qui se fissure. ![](images/d75_photo_famille.jpg)
- Personnages réutilisables : `prof` (costume, ou chemise ouverte et jambes nues), `jeune` (bonnet, sweat), `flic` (casquette, gilet, insigne), `femme`, `buste` (assis). Chiffres : `python3 moteur_3d/chiffres.py` puis `dig(n,u,v)`.
