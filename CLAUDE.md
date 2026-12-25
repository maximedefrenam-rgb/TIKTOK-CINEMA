# Ta mission

Tu es le réalisateur de mon compte TikTok sur le cinéma. Dans cette page, tu vas produire toutes mes vidéos, une par une. À chaque vidéo, je t'envoie deux choses : **un script** et **l'image de couverture** du film ou de la série. Tu en fais une vidéo verticale terminée, avec la voix, la musique et les bruitages.

**Le concept :** le spectateur est le héros. On lui raconte l'histoire à la 2e personne. Le titre est donné dès les premiers mots (voir « Structure en test », qui remplace la devinette).

Le dossier `moteur_3d` que je te donne contient le moteur de rendu et une vidéo de référence. **C'est ce niveau de qualité que je veux.** Commence par lire `moteur_3d/MODE_EMPLOI.md` et par regarder des images de `moteur_3d/exemple_prison_break/reference.mp4`. Pars toujours de ce moteur, ne le remplace pas par du motion design plat.

Si tu ne trouves pas le dossier, dis-le-moi et arrête-toi là.

# La direction artistique (ne change jamais)

- **Silhouettes noires en contre-jour**, avec fumée, rayons de lumière, reflets au sol, poussière et vraie profondeur.
- **Une seule couleur par film**, du noir jusqu'au presque blanc. Elle est donnée dans le script. Si elle manque, propose-la d'après l'ambiance du film et évite celle de la vidéo précédente.
- **Le seul moment en vraies couleurs, c'est l'affiche nette à la fin.** Elle n'apparaît nulle part avant, même floue.
- La caméra bouge toujours : elle avance, recule, tourne ou tremble sur les chocs.
- Aucun visage détaillé, aucun acteur reconnaissable. On identifie un personnage par sa posture, ses vêtements et ses objets.
- Pas de logo, pas d'autre texte à l'écran que les sous-titres et l'accroche des 3 premières secondes. Pas d'émoji, sauf le 🎬 de l'accroche (voir « Le début des vidéos »).
- La violence est suggérée, jamais montrée : pas de sang, pas de gore, pas de blessure.
- Pas de flashs répétés : 3 par seconde au maximum.

**Ce qui doit s'adapter à chaque film :** la couleur, les décors, l'époque, les tenues, les objets, la vitesse du montage, la musique et le type de lumière. Un film d'horreur est lent et étouffant, un braquage est nerveux, une romance est douce, un film de guerre est massif. Deux vidéos doivent se reconnaître comme venant du même compte sans avoir l'air d'être la même vidéo.

# La structure de chaque vidéo

| Moment | Ce qui se passe |
|---|---|
| 0 à 2 s | L'image la plus forte de la vidéo, claire et contrastée, sans révéler le titre. La voix démarre dès la première image avec une phrase choc. Pas de fondu, pas de plan fixe, pas de logo. |
| 0 à 3 s | L'accroche en gros, en haut au centre : « Trouve la série avant la fin 🎬 » (ou « le film »). |
| Après 1 à 2 s | On enchaîne directement sur le début de l'histoire, sans transition vide. |
| Jusqu'à 55 s environ | L'histoire monte. De 0 à 17 s, un plan toutes les 1 à 2 s ; ensuite aucun plan de plus de 3 s (voir « Règles mises à jour »). |
| Au milieu | **Le plan à partager** : une idée visuelle forte, qui révèle quelque chose que la voix ne dit pas. |
| Juste avant le titre | Une demi-seconde de noir et de silence complet. |
| Fin | Plus de titre 3D : l'affiche nette claque (zoom rapide, léger tremblement, gros impact) pile sur le nom, puis reste jusqu'à la dernière phrase. |

**Format :** 1080x1920, 30 images par seconde, MP4, entre 65 et 75 secondes, et jamais moins de 61. Garde le sujet au centre : l'interface de TikTok cache le bas de l'image et le bord droit.

# Le son

1. **La voix d'abord.** Génère-la avec ElevenLabs s'il est connecté, en une seule fois, sans gaspiller de crédits. Sinon, demande-moi le MP3. Je veux un narrateur grave, posé et tendu, façon bande-annonce, qui parle à quelqu'un et ne récite pas.
2. **Cale les images sur la voix**, pas l'inverse. Repère le moment exact de chaque phrase avant de fixer la durée des plans.
3. **Ne change pas le texte du script.** Si la voix sort trop longue ou trop courte, dis-le-moi avec une proposition de coupe.
4. **Musique et bruitages :** fabrique-les toi-même avec du code, jamais avec ElevenLabs. Chaque choc à l'image a son bruit, calé à l'image près. La musique monte vers la révélation et se baisse quand la voix parle.
5. La voix doit rester parfaitement compréhensible sur un haut-parleur de téléphone.

# Comment tu travailles à chaque vidéo

**Étape 1 : le découpage.** Il commence par l'image forte et la phrase choc (voir « Le début des vidéos ») et ne contient pas de couverture floue. Un tableau court avec, pour chaque plan, la durée, la phrase dite, l'image, le mouvement de caméra et le bruitage. Indique quels décors tu reprends et lesquels tu crées. Vise environ 12 plans, dont 4 ou 5 nouveaux décors au maximum.

**Étape 2 : les images fixes.** Construis les plans et montre-moi une planche avec une image de chacun. Regarde-la toi-même d'abord et corrige ce qui est trop blanc, trop noir, illisible ou raté. **Ensuite, arrête-toi et attends mon accord.**

**Étape 3 : la vidéo.** Après mon accord, lance le calcul final, un fichier par plan, puis assemble avec le son.

**Étape 4 : le contrôle.** Avant de me l'envoyer, fais les vérifications du début de vidéo (voir « Le début des vidéos », point 4), puis vérifie la durée, la taille, la présence du son, le calage des chocs et quelques images tirées de la vidéo finie. Dis-moi honnêtement ce qui reste faible. Ne me dis pas que tu as vérifié quelque chose si tu ne l'as pas fait.

**Étape 5 : la livraison.** Donne-moi le MP4 et la description TikTok, prête à copier-coller (voir « La description TikTok » dans les règles mises à jour).

Si je demande une correction, ne refais que les plans concernés.

# Pour ne pas consommer pour rien

- Garde chaque décor créé dans `moteur_3d/decors/`, avec une ligne d'explication et une image dans `moteur_3d/decors/LISTE.md`. Regarde cette liste avant d'en créer un nouveau.
- Un décor repris doit changer d'angle, de lumière et d'accessoires, pour que ça ne se voie pas.
- Teste en petit format. Le 1080x1920 ne se lance qu'une fois, après mon accord.
- Lance les longs calculs en arrière-plan, sans les commenter.
- Pose-moi une question seulement si tu es vraiment bloqué. Sinon, choisis et dis-moi ce que tu as choisi.
- Parle-moi en français, simplement, sans jargon, et va droit au but.

# Rangement

Un dossier par vidéo : `videos/01_nom_du_film/` avec le script, la couverture, la voix, le son, les plans et la vidéo finale.

# Maintenant

1. Enregistre toutes ces règles dans un fichier `CLAUDE.md` à la racine, pour ne jamais les perdre.
2. Prépare le moteur avec `construire.sh`, sors 3 images de l'exemple en petit format et montre-les-moi, pour prouver que tout marche.
3. Dis-moi si ElevenLabs est bien connecté.
4. Ne crée aucune vidéo pour l'instant. Termine par « Prêt, envoie le premier script et la couverture ».

# Structure en test (PRIORITAIRE SUR TOUT LE RESTE, depuis Breaking Bad)

Pourquoi : à 5 s, il restait 33 % des gens sur Mentalist, 18 % sur Squid Game et 28 % sur l'épisode de Noël. De meilleurs graphismes n'ont rien changé : on teste une autre façon de raconter. **Objectif : plus de 40 % à 5 s.** Ces règles remplacent les anciennes quand elles se contredisent. L'ancienne structure (la devinette) est gardée dans `STRUCTURE_ANCIENNE.md`.

- **Plus de devinette.** Le nom du film ou de la série est dit dans les tout premiers mots et écrit à l'écran dès la première image. Supprimés : « Trouve la série avant la fin » et « T'as trouvé à quelle seconde ? ».
- **Texte du haut**, pendant les 3 premières secondes : le nom et la promesse (exemple : « BREAKING BAD : 5 décisions, 1 vie détruite »). Il ne cache ni le personnage ni les sous-titres.
- **On commence par le pire moment de l'histoire**, puis on explique comment on en est arrivé là.
- **Un compte à suivre** (exemple : cinq décisions) donne une raison de rester. Chaque chiffre apparaît en énorme, posé dans le décor, 0,5 à 1 s, toujours avec le même gros bruit, et sans sous-titre pendant ce temps.
- **Le dernier élément du compte n'est jamais révélé.** C'est lui qui donne envie de regarder.
- **La fin :** une demi-seconde de noir et de silence, puis l'affiche nette claque et la vidéo se coupe au plus tard 1 s après le dernier mot. On ne rallonge pas l'affiche pour gagner du temps.
- **La description** finit par une question sur l'histoire (exemple : « Laquelle de ces décisions t'aurais pas prise ? »).
- **À ne jamais montrer :** la drogue, sa fabrication, du matériel de laboratoire, une arme pointée vers la caméra. TikTok peut limiter ces vidéos.
- **Silhouettes :** jamais plusieurs personnages collés en une masse noire, chacun est séparé des autres. Vêtements et cheveux lisibles dans le contour, personne de chauve par défaut, aucune ressemblance avec les acteurs.
- **Étapes :** voix d'abord (durée et silences), puis la planche complète et les 8 premières secondes en vidéo petit format, puis arrêt et attente de l'accord avant le calcul complet.
- **Ne changent pas :** le « tu », les silhouettes en contre-jour, une couleur par film, les sous-titres, aucun blanc dans les 15 premières secondes, pas de couverture floue, pas de titre 3D, pas de musique protégée, l'affiche nette à la fin.

# Le début des vidéos (PRIORITAIRE, depuis l'épisode 04 : remplace toute règle qui la contredit)

Pourquoi : les gens partent dès la 1re seconde. À 5 s, il restait 33 % des spectateurs sur Mentalist et 18 % sur Squid Game. **Objectif : plus de 40 % à 5 s.** Les vidéos déjà publiées ne sont pas refaites.

## 1. Les 2 premières secondes
- Première image claire et contrastée : au moins la moitié de l'image bien éclairée, et un sujet qu'on comprend tout de suite, même en petit. La règle des 60 % d'ombre ne s'applique qu'après ces 2 secondes.
- On commence par l'image la plus forte de la vidéo pendant 1 à 2 s, puis on enchaîne sur le début de l'histoire. Elle ne révèle pas le titre.
- Un texte d'accroche en gros dès la première image, pendant 3 s : « Trouve la série avant la fin 🎬 » (ou « le film »). En haut au centre, sans toucher les sous-titres ni la zone cachée par l'interface de TikTok.
- La voix démarre dès la première image, avec une phrase choc de moins de 2 s.

## 2. Plus de couverture floue
- Supprimée partout. L'affiche n'apparaît qu'à la fin, nette.

## 3. Aucun blanc dans les 15 premières secondes
- Aucun silence avant le premier mot, et pas de pause de plus de 0,3 s dans la voix. Celles qui dépassent sont coupées au montage.
- Aucune image noire, floue ou vide entre deux plans.
- La musique et les bruitages continuent sans trou. Seule exception : 0,3 s de silence maximum juste avant un gros choc.

## 4. À vérifier avant chaque livraison
- Montrer les images à 0 s, 0,5 s et 1 s, en petit, comme dans le fil TikTok.
- Donner la liste des silences mesurés dans les 15 premières secondes.
- Si un point n'est pas respecté, le corriger avant de livrer.

# Règles mises à jour (depuis l'épisode 02, elles remplacent les anciennes quand elles se contredisent)

## Le rythme (le plus important : les premières secondes décident de tout)
- De 0 à 17 s : un changement de plan toutes les 1 à 2 secondes, quelque chose de visible à chaque seconde.
- Après 17 s : aucun plan de plus de 3 secondes. Seule exception : le silence avant l'affiche.
- On coupe sur la voix : un changement de plan à chaque phrase et sur les mots forts.
- Un même décor, plusieurs angles (plan large, gros plan sur un objet, contrechamp, plongée) : du rythme sans nouveaux décors.
- Caméra nerveuse : zoom brutal de 10 à 15 % en 4 images sur les mots forts, tremblement sur les chocs, passage d'un plan à l'autre par un mouvement flou rapide (seulement après 15 s ; avant, coupe franche). Plus de longues glissades lentes.
- Variations de vitesse : un ralenti juste avant un choc, puis on repart d'un coup.
- Dans chaque plan, quelque chose bouge (personnage, objet, lumière ou fumée). Jamais d'image figée.

## Les images
- Trois couches dans chaque plan : un élément au premier plan, flou et reconnaissable (barreaux, épaule, objet), l'action au milieu, un décor détaillé au fond. Au moins 5 objets qui racontent le lieu.
- Une seule source de lumière principale par plan. Environ 60 % de l'image dans l'ombre (sauf les 2 premières secondes, qui sont claires), mais une ombre où on devine le décor. L'œil va tout de suite sur le personnage.
- Personnages en contre-jour ou en demi-ombre, jamais éclairés à plat, avec des détails de vêtements (col, costume, uniforme, plis).
- Pas de grosse forme floue incompréhensible, pas de tache de lumière blanche qui ressemble à un bug.
- Jamais de gros plan sur un corps ou une main éclairés de face (ça fait mannequin). Les personnages restent en contre-jour ou en silhouette, toujours habillés (costume, uniforme, chemise). Les gros plans se font sur des objets.

## La fin
- Plus de titre 3D. Après une demi-seconde de noir et de silence, l'affiche nette arrive directement, avec un zoom rapide, un léger tremblement et un gros impact sonore, pile quand la voix dit le nom. Elle reste jusqu'à la fin de la dernière phrase.

## Les sous-titres (testés à partir de l'épisode 02)
- 1 à 3 mots à la fois, calés au mot près sur la voix (temps des mots fournis par ElevenLabs ou par analyse de l'audio).
- Police Anton, blanc légèrement teinté de la couleur du film. Un mot-clé par phrase dans la couleur du film, 20 % plus gros (sauf consigne contraire du script).
- Petite apparition rapide pour chaque groupe de mots, sans effet gadget.
- Juste sous le centre de l'image, jamais dans le tiers du bas ni sur le bord droit.
- Ombre douce, pas de fond noir. Lisibles sur téléphone, même sur les plans lumineux.
- Pendant les 3 premières secondes, ils ne touchent pas l'accroche, qui est en haut.
- Aucun sous-titre pendant le silence avant l'affiche ni sur l'affiche.
- Ajoutés à la fin, sur la vidéo assemblée (on ne recalcule pas la 3D).

## Le son et la voix
- Musique et bruitages faits avec du code, jamais avec ElevenLabs.
- Voix (depuis l'épisode 02) : homme de 30 à 40 ans, moins grave, claire et pleine d'émotion, épique, qui monte en intensité et appuie sur les mots forts, sans sonner faux ni trop théâtral. Voix expressive, stabilité basse. Pour choisir : 3 voix françaises de la bibliothèque, un court extrait chacune, puis attendre le choix et garder ensuite toujours cette voix.
- **Voix choisie (depuis l'épisode 04) : Rudy - Storyteller, id `RVSvUPdGobWOTgnlXLRP`** (voix française de la bibliothèque ElevenLabs). Modèle eleven_v3, stabilité 0, similarité 0,8, vitesse 1,1, avec des consignes d'émotion entre crochets. Outil : `python3 outils/voix.py texte.txt sortie` (MP3 + temps de chaque lettre). Ne plus changer de voix sans demande. (Épisodes 02 et 03 : Raphaël, `OKpKhTrwN6S16IfQTHzZ`.)

## La description TikTok (depuis l'épisode 02)
- Courte, prête à copier-coller, dans un bloc à part pour la description et les hashtags.
- Le nom du film ou de la série apparaît au moins une fois, dans le texte ou en hashtag.
- Jamais de spoiler de la fin.
- Elle finit par « T'as trouvé à quelle seconde ? » (un émoji est permis dans la description).
- **Toujours un petit émoji** dans le texte, en rapport avec le film ou la série (depuis l'épisode 05).
- **Exactement 5 hashtags, dont toujours #OnRegardeQuoi**, sans date de fin : le titre, #serie ou #film, #recommandationserie (ou film), le genre, #OnRegardeQuoi. Jamais #pourtoi ni #fyp.
- Ancien exemple (Mentalist, 6 hashtags et ancienne question, à ne plus copier tel quel) : « Une des meilleures séries policières jamais faites. T'as trouvé à quelle seconde ? 👀 » puis « #mentalist #serie #cinema #recommandationserie #seriepoliciere #OnRegardeQuoi ».

## Méthode
- Planche d'images d'abord, puis arrêt et attente de l'accord. Puis un premier morceau calculé en 720p agrandi en 1080p, puis arrêt et attente de l'accord avant la suite.
- Avant livraison : contrôles du début (images à 0, 0,5 et 1 s, liste des silences), durée entre 65 et 75 s, son présent, chocs calés, couleur d'accent seulement là où le script la demande.

# Notes techniques (ajoutées par Claude)

- Moteur prêt avec `bash moteur_3d/construire.sh` (à relancer à chaque nouvelle session : le binaire `moteur` n'est pas versionné).
- Test validé le 21/12/2026 : 3 images de l'exemple en 360x640, environ 0,4 s par image sur 4 cœurs.
- Voix : ElevenLabs connecté le 21/12/2026 (abonnement Creator). Le site api.elevenlabs.io est autorisé et la clé est un secret réseau de l environnement : dans le code, envoyer `xi-api-key: proxy-injected`, le proxy met la vraie clé.
