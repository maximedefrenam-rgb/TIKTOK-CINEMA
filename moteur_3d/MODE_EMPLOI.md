# Moteur 3D « silhouettes » : mode d'emploi pour Claude Code

Rendu 3D calculé en C, sans carte graphique et sans image générée par IA. Le moteur sort des images en noir et blanc, puis `rendu.py` ajoute l'éclat, le grain et la couleur du film. Changer la couleur ne demande donc aucune modification de scène.

## Fichiers
| Fichier | Rôle |
|---|---|
| `construire.sh` | Installe les bibliothèques Python et compile `moteur.c` en `moteur` |
| `moteur.c` | Le moteur et les 6 scènes d'exemple |
| `rendu.py` | Lance le moteur, met la couleur, écrit une vidéo ou des images fixes |
| `couleur.py` | Fabrique le dégradé noir → couleur → presque blanc |
| `titre.py` | Transforme un titre en lettres 3D (`title.f32`) |
| `couverture.py` | Plan de couverture floue, puis plan de couverture nette |
| `exemple_prison_break/` | Vidéo de référence, plan de la prison, bruitages d'exemple |

## Démarrer
```
bash construire.sh
python3 exemple_prison_break/plan.py          # textures du tatouage et de la maquette
python3 titre.py "PRISON" "BREAK"             # texture du titre
mkdir -p test
python3 rendu.py 360 640 20 402 25 test "#e84a0a"                      # images fixes rapides
python3 rendu.py 1080 1920 0 72 1 plan_01.mp4 "#e84a0a" "72,135"       # un plan en vidéo
python3 couverture.py affiche.jpg floue 0.7 1080 1920 "#e84a0a" couv_floue.mp4
python3 couverture.py affiche.jpg nette 5 1080 1920 "#e84a0a" couv_nette.mp4
```
Tout se lance depuis ce dossier. Les fichiers `.f32` doivent exister, même si la scène ne s'en sert pas.

## Les 6 scènes d'exemple (30 images par seconde)
| SC | Images | Contenu | Réutilisable pour |
|---|---|---|---|
| 0 | 0-71 | Grand hall à colonnes, tir en l'air, papiers qui volent | banque, palais, tribunal, musée |
| 1 | 72-134 | Silhouette face à deux voitures, mains en l'air | police, route, parking, enlèvement |
| 2 | 135-185 | Cellule, grille qui claque, rayon de fenêtre | prison, cave, hôpital, interrogatoire |
| 3 | 186-254 | Dos en gros plan, motif lumineux qui se dessine | tatouage, cicatrice, marque, secret |
| 4 | 255-332 | Maquette qui sort du sol, lumière qui trace un chemin | plan, ville, labyrinthe, casse |
| 5 | 333-401 | Titre 3D qui s'écrase dans la lumière | fin de chaque vidéo |

## Ajouter ou rallonger une scène dans `moteur.c`
1. **Formes :** dans `map_()`, ajouter un bloc `SC==n`. On assemble avec `box`, `cap` (capsule), `ell` (ellipsoïde), `smin` (fusion douce) et `U(distance, matière)`. Les unités sont des mètres, le sol est à `y=0` et une personne mesure environ 1,80 m.
2. **Temps, caméra, lumières :** dans `setup()`, ajouter le même `n`. `T` est le temps en secondes depuis le début du plan. `cam(position, cible, inclinaison, zoom)`, puis `LI(position, cible, cos intérieur, cos extérieur, force sur les objets, force dans la fumée, ombres)`.
3. **Durées :** les débuts de plan sont dans le tableau `ST`. Sa taille et la limite `SC<5` sont à adapter au nombre de scènes.
4. **Personnage :** `person()` se pose avec `F.pos`, `F.e` (coudes), `F.w` (poignets), `F.cy/F.sy` (rotation) et `F.bow` (tête baissée). Les poses s'animent avec `mix3` et `ss`.
5. **Particules et éclats :** à la fin de `frame()` : `splat` (halo), `flare` (trait de lumière), `quad` (papiers, débris).

Matières : 1 sol brillant avec reflets, 2 mur, 3 vêtement, 4 métal, 6 peau et motif lumineux, 7 et 8 maquette, 9 titre.

## Pièges déjà rencontrés
- **Image toute blanche :** la fumée est trop éclairée. Baisser d'abord le 6e réglage de `LI`, pas la couleur. Une lampe à 4 m demande une force de fumée autour de 8, un soleil à 20 m autour de 500.
- **Plan tout noir :** un mur ou un plafond bloque la lampe. Vérifier que la pièce est ouverte du côté de la lampe.
- **Silhouette illisible :** mettre la lumière derrière le personnage, et de la fumée claire derrière la tête et les mains.
- **Geste invisible :** décoller les bras du corps. Une silhouette ne montre que son contour.
- **Personnage qui fait mannequin :** le garder en contre-jour, éviter les gros plans éclairés de face sur le visage et les mains.

## Temps de calcul mesuré
Environ 2 secondes par image en 720x1280 sur 2 cœurs, donc 13 minutes pour 13 secondes de vidéo. En 1080x1920, compter environ 2,25 fois plus. C'est du calcul machine : le lancer en arrière-plan, un fichier par plan, et ne refaire que les plans modifiés. Il faut assembler avec `ffmpeg -f concat -c copy`.

Testé sous Linux. Les commandes Mac de `construire.sh` n'ont pas encore été testées.

- Ralenti / accéléré en mode plan : `TSCALE=0.7 python3 rendu.py ... "" DECOR VARIANTE` (le temps du plan avance à 0,7x).
