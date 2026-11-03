# Plan : améliorations graphiques du rendu 3D

Suite de la refonte de la couche recomp ([RECOMP_LAYER_PLAN.md](RECOMP_LAYER_PLAN.md)). But : une image
plus fine en 3D, **réglage par réglage**, sans toucher au jeu ni à son moteur logiciel. Chaque
amélioration est une ligne des options, désactivable ; tout désactivé, l'image 3D est celle
d'aujourd'hui.

## Règles

- Le jeu décompilé ne change pas : `tools/check.ps1` (traces 32 et 64 bits) passe à chaque étape. La
  simulation n'est jamais touchée, météo comprise.
- Tout se fait dans le rendu (shaders, pages de texture, calques) à partir de ce que le jeu déclare
  (ressources, vues, effets). Le moteur logiciel reste celui de 1997 ; les lignes sans effet en
  logiciel sont grisées, comme FORMAT et DEMO EN FOND.
- Chaque réglage : une ligne des options (six langues), une clé de `fun_tracks_recomp.ini`, une
  valeur par défaut qui garde l'image actuelle tant que l'amélioration n'est pas validée, une commande
  du harnais pour le banc.
- Banc d'essai à chaque étape (`tools/render_check.ps1`) : réglages par défaut, captures **égales** aux
  références ; réglage actif, nouvelles références prises et regardées. Coût par image mesuré sur PC
  et sur la console Android (Odin 2 Portal) ; un réglage trop cher sur Android y est désactivé par
  défaut.
- Chaque étape se termine par un commit et une ligne « Réalisation » ici. Pas d'abstraction sans
  usage dans l'étape même.

## Ce que le code impose

- **Textures indexées** : une page de 256 × 256 octets, chaque octet une couleur de palette. Le shader
  lit le texel (`textureLoad`, sans lissage) puis la palette de la vue.
- **Planches** : une page porte plusieurs petites images ; certaines se répètent sur la face
  (coordonnées bouclées sur 256). Lisser ou réduire une image sans connaître son rectangle mélange ses
  voisines.
- **Palette vivante** : une palette par vue ; la pluie et les éclairs la changent pendant la course.
  Une conversion des pages en couleurs vraies doit suivre la palette.
- **Pas de lumière** : l'éclairage est peint dans les tables d'ombre du jeu ; les ombres des voitures
  sont des faces sombres posées au sol (code 20). Les faces translucides passent par des tables de
  mélange (ajustées en couleur + alpha).
- **Couleur 0 transparente** sur les faces découpées (arbres, grillages) et les sprites.

## Étape 0 — Page AMÉLIORATIONS des options

- Nouvelle ligne AMÉLIORATIONS dans les options graphiques, qui ouvre une page à elle (le défilement
  des menus est déjà là si elle dépasse l'écran). Les lignes des étapes suivantes y sont ajoutées au fil
  des étapes ; la page est grisée en logiciel.
- Un module de réglages du rendu (`render/ft_render_options.c/.h`) : lecture et écriture des clés, valeur
  lue par le rendu à chaque image (un changement s'applique tout de suite, sans relancer la course).
- Commande du harnais `option <clé> <valeur>` : le banc joue un scénario avec un réglage.

Fini quand : la page s'ouvre et revient, dans les six langues, au clavier et à la manette ; banc égal.

Réalisation (2026-10-28) : pas de page à part. Une page du menu demande une entrée dans la table des
transitions (qui conduit aussi la caméra du décor des menus) et une place dans `fun_win.btz`, qui garde
le choix de 25 pages exactement : les lignes des améliorations sont donc ajoutées au bout des options
graphiques, qui défilent déjà (FILTRAGE d'abord, les suivantes au fil des étapes). Module
`render/ft_render_options.c/.h` (clés de `fun_tracks_recomp.ini`, valeur lue à chaque image), lignes
décrites une fois dans `menu_captions.c` (six langues, grisées en logiciel), commande du harnais
`option <clé> <valeur>`. Référence du scénario `menus_display_options` reprise (ligne grisée de plus).

## Étape 1 — Filtrage lissé

Ligne **FILTRAGE : NET / LISSE** (`filtering = nearest | smooth`, défaut : nearest).

- Lissé : le shader lit les quatre texels voisins, les passe chacun par la palette, puis les mélange
  (jamais les numéros de couleur entre eux).
- Chaque face connaît le rectangle de son image dans la page (comme les sprites depuis le test de la
  0.2.0) : un texel hors du rectangle est pris au bord, ou en boucle pour une image qui se répète.
- Couleur 0 transparente : les texels transparents ne comptent pas dans le mélange (pas de contour
  sombre), et le bord de la découpe garde sa netteté.
- Faces translucides et ombres : la ligne de table de chacun des quatre texels, puis mélange.

Fini quand : banc égal en NET ; en LISSE, plus de gros pixels sur la route ni de liserés autour des
arbres et des panneaux (captures regardées) ; coût mesuré.

Réalisation (2026-10-28) : chaque sommet porte le rectangle de texture de sa face (ses trois
coordonnées) ou de son sprite ; en LISSE, le shader lit quatre texels bornés à ce rectangle, chacun par
la palette (faces opaques) ou par sa ligne de mélange ajustée (faces translucides, sprites), puis les
mélange. Les faces opaques du jeu n'ont pas de couleur transparente ; les translucides ont une ligne
transparente, que le mélange en couleur prémultipliée garde sans liseré. Banc égal en NET ; scénario
`tests/render/filtrage_lisse.txt` ajouté (Snake Island en LISSE). Coût : mesuré à la fin du plan.

## Étape 2 — Mipmaps et filtrage anisotrope

Lignes **MIPMAPS : NON / OUI** (`mipmaps`) et **ANISOTROPE : NON / 2× / 4× / 8× / 16×** (`anisotrope`),
actives avec le filtrage lissé.

- Pages de couleurs vraies, faites par le rendu à partir des pages du jeu et de la palette de la vue :
  chaque image rangée avec une marge (bords recopiés, ou bouclés pour une image qui se répète), puis ses
  niveaux réduits calculés en lumière linéaire. Refaites quand la palette change ; quelques palettes
  gardées (éclairs : deux palettes qui alternent).
- Les rectangles des images viennent des faces des maillages déclarés (étape 1).
- Anisotrope : l'échantillonneur de la carte graphique sur ces pages.

Fini quand : la route ne scintille plus au loin et reste nette jusqu'à l'horizon (captures en
mouvement) ; banc égal réglages coupés ; coût et mémoire mesurés sur la console.

Réalisation (2026-10-28) : `render/ft_render_webgpu_colors.c/.h`. Pour chaque jeu de pages, une texture
sRGB de même taille, avec ses neuf niveaux ; la carte graphique y convertit les pages par la palette
de la première vue qui les montre, puis calcule chaque niveau (moyenne de quatre texels, en lumière
linéaire). Seules les pages dont le contenu (empreinte) ou la palette change sont refaites. Les faces
opaques lisent cette texture par l'échantillonneur du groupe 0 (mipmaps, anisotrope refait quand le
réglage change), le texel borné au rectangle de la face ; les faces translucides gardent le lissage de
l'étape 1 (leurs couleurs passent par les tables de mélange). Pas de marges ni de nouvelle planche : au
niveau le plus fin, la borne de la face suffit ; aux niveaux réduits, une image peut prendre un peu de la
couleur de ses voisines, au loin seulement. Lignes MIPMAPS et ANISOTROPE grisées sans le lissage (et
sans les mipmaps pour l'anisotrope). Scénario `tests/render/mipmaps.txt`. Coût et mémoire : mesurés à la
fin du plan.

## Étape 3 — Netteté

Ligne **NETTETE : NON / FAIBLE / MOYENNE** (`nettete`).

- Une passe sur l'image finale de la scène, à la manière de CAS (contraste adaptatif) : rend le piqué
  perdu par le lissage, sans toucher à l'interface ni aux textes.

Fini quand : réglage visible et réglable, sans halo autour des bords ; banc égal réglage coupé.

Réalisation (2026-10-28) : `render/ft_render_webgpu_sharpen.c/.h` (devenu
`render/ft_render_webgpu_post.c/.h` à l'étape 9). Netteté active, l'image du jeu et la
scène sont tracées dans une texture intermédiaire de la taille de la surface ; une passe la recopie
en renforçant chaque pixel d'après ses quatre voisins (poids négatif d'autant plus faible que le
contraste local est fort, à la manière de CAS), puis l'interface, les sprites et l'effet sont posés
comme avant. Force : faible 0,5, moyenne 1. Ligne NETTETE grisée sans le lissage. Scénario
`tests/render/nettete.txt`.

## Étape 4 — Remplacement des textures

Ligne **TEXTURES : ORIGINE / HD** (`textures`). Remplacée le 2026-11-03 par les packs de
[TEXTURE_PACKS_PLAN.md](TEXTURE_PACKS_PLAN.md) (dossier `packs`, toute taille, interface comprise) ;
les étapes 4 et 5 ci-dessous restent comme historique.

- Chaque image d'une page a une empreinte (son contenu). Un dossier `textures_hd/` à côté des données du
  jeu donne, pour une empreinte, une image en couleurs vraies plus grande (PNG, deux ou quatre fois la
  taille, avec transparence). Trouvée : elle remplace l'image dans la page de couleurs vraies (étape 2) ;
  absente : l'image d'origine.
- Outil d'extraction (`tools/dump_textures`) : toutes les images des circuits et des voitures, en PNG
  nommés par empreinte, avec leur palette et l'indication « se répète » ; base de travail d'un pack.
- Les fichiers `.TEX` du jeu ne sont pas modifiés ; un pack ne contient que des images.

Fini quand : un pack d'essai (quelques images retouchées) s'affiche, les autres restent d'origine ;
ORIGINE donne le banc égal ; pas de pack : la ligne est grisée.

Réalisation (2026-10-28) : remplacement **par page** plutôt que par image. Le jeu charge chaque fichier
.TEX page par page (64 Ko alignés), et une page n'a pas de liste d'images : l'empreinte du contenu de
la page (FNV-1a sur ses mots, complétée de zéros) nomme l'image du pack, `textures_hd\x2\1a2b3c4d.png`
(ou `x4`, PNG ou BMP lus par stb_image, du même commit de stb que stb_vorbis). Une page que le jeu
réécrit (eau animée) n'a plus l'empreinte du fichier : elle n'est jamais remplacée et reste animée.
`render/ft_render_texture_pack.c/.h` (empreintes, présence des packs, lecture, mémoire des pages
absentes) ; le module des couleurs tient une seconde texture, deux ou quatre fois plus grande : l'image
du pack, ou la page agrandie au plus proche, puis ses niveaux. `tools/dump_textures.py` extrait les 126
pages distinctes du jeu (BMP indexés, nommés par la même empreinte, et index.csv). Ligne TEXTURES
(ORIGINE / HD 2X / HD 4X, les deux valeurs HD faisant aussi l'étape 5), grisée sans mipmaps ni pack.
Essai : pack rouge des 17 pages de Snake Island, remplacées ; voitures et effets inchangés. Les fichiers
communs (voitures, effets) sont extraits avec la palette du Canada.

## Étape 5 — Agrandissement des textures (outil)

Pas de calcul dans le jeu : un outil (`tools/upscale_textures.py`) fabrique un pack pour l'étape 4.

- Agrandissement ×2 ou ×4 fidèle au dessin : algorithme pour pixel-art (famille xBR / ScaleFX), puis
  léger renforcement ; pas d'IA qui invente des détails.
- Tenu aux raccords : une image qui se répète est agrandie entourée de ses propres bords (en boucle),
  puis recoupée ; une image découpée garde une transparence nette.
- Ligne **TEXTURES** de l'étape 4 : ORIGINE / HD ×2 / HD ×4 selon les packs présents.

Fini quand : pack ×2 et ×4 de tous les circuits produits par l'outil, sans couture visible sur la route
ni les falaises ; poids et mémoire mesurés (Android : ×2 au plus si ×4 ne tient pas).

Réalisation (2026-10-28) : `tools/upscale_textures.py`, Python seul (aucune bibliothèque à installer).
Scale2x (EPX) sur les numéros de couleur, une fois pour ×2, deux fois pour ×4 : aucune couleur ni aucun
détail inventés, seuls les escaliers des diagonales s'adoucissent ; pas de renforcement dans l'outil,
la ligne NETTETE le fait en jeu. Voisins pris en boucle sur la page, comme le jeu lit ses textures : les
raccords tiennent. Écrit `textures_hd\x2` et `textures_hd\x4` (PNG nommés par l'empreinte) dans le
dossier du jeu, en une minute ; 126 pages, 7 Mo et 15 Mo. Les couleurs des fichiers communs (voitures)
ne diffèrent d'un circuit à l'autre que de 0 à 2 couleurs sur 96 : une image par page suffit. Essai en
jeu ×4 : textures plus fines, couleurs et raccords inchangés. Les packs ne sont pas versionnés (tirés
des données du jeu).

## Étape 6 — Météo

Ligne **METEO : ORIGINE / CLAIR / PLUIE / ORAGE / NEIGE** (`meteo`, défaut : origine).

- D'abord, relever ce que le jeu fait de la pluie et des éclairs (palette, objets d'éclair, son) et
  s'ils changent la conduite. La météo ajoutée est un **décor** : particules de pluie ou de neige, voile,
  éclairs (flash de palette et son), sol mouillé ou enneigé par teinte. Rien n'entre dans la
  simulation ; une météo d'origine qui change la conduite reste liée à son circuit.
- Tirages au hasard séparés de ceux du jeu (le harnais garde les mêmes traces).
- ORIGINE : la météo du circuit, comme en 1997.

Fini quand : chaque météo jouable sur chaque circuit, traces du harnais identiques avec et sans ; banc
égal en ORIGINE ; coût mesuré sur la console.

Réalisation (2026-10-28) : relevé du jeu : chaque circuit a un mode météo (pluie ou neige) avec ses
zones ; les gouttes et les flocons sont un maillage refait autour de la voiture suivie, la pluie
assombrit la palette, l'orage tire des éclairs avec un son, et **tout passe par le tirage au hasard du
jeu**, partagé avec l'IA : changer la météo du jeu changerait les courses. La météo ajoutée est donc
entièrement dans le rendu (`render/ft_render_webgpu_weather.c/.h`) : particules autour de la caméra de
chaque vue de course (segments tracés en bandes face à l'écran, cachés par le décor), teinte de la scène
(champ `tint` de la vue : assombrie sous la pluie et l'orage, voile blanc sous la neige), éclairs en flash
toutes les 5 à 15 secondes ; tirages et mouvement propres au module (horloge des images, 60 par
seconde). Valeurs ORIGINE / PLUIE / ORAGE / NEIGE : pas de CLAIR, retirer la pluie d'un circuit voudrait
changer le dessin du jeu ; pas de tonnerre, le son est au jeu. Le jeu n'étant pas touché, ses traces ne
changent pas. Scénarios `tests/render/meteo_pluie.txt`, `meteo_orage.txt`, `meteo_neige.txt`.

## Étape 7 — Éclairage et ombres dynamiques

Lignes **ECLAIRAGE : ORIGINE / DYNAMIQUE** (`eclairage`) et **OMBRES : ORIGINE / SIMPLES / DETAILLEES**
(`ombres`).

- Une lumière de soleil par circuit (direction et couleur choisies circuit par circuit, d'après ses
  ombres peintes), normales calculées sur les faces des maillages. L'éclairage peint du jeu est gardé
  et seulement nuancé, pour ne pas perdre l'aspect d'origine.
- Ombres : carte d'ombre du soleil pour les voitures et le décor proche (SIMPLES : voitures seules ;
  DETAILLEES : voitures et décor). Les ombres d'origine (faces sombres) sont retirées quand les
  nouvelles sont actives.
- Phares et lampadaires : lumières ponctuelles, préparées pour l'étape 8.

Fini quand : chaque circuit réglé (fichier de lumières par circuit, versionné) ; ORIGINE donne le banc
égal ; coût mesuré, valeur par défaut choisie par plateforme.

Réalisation (2026-10-28) : le jeu déclare son circuit au rendu (`ft_render_scene_set_track`, appel court
dans `ft_app_set_selected_track_asset_names`) ; `render/ft_render_lights.c/.h` donne le soleil de chaque
circuit (direction, couleur, part ambiante : table versionnée, réglée à l'œil ; Tokyo a une lune).
Éclairage : la normale de chaque face vient des dérivées de sa position, la lumière (ambiante + soleil)
multiplie l'éclairage peint du jeu à 60 % de sa force. Ombres : une carte de 2048 × 2048 par vue de course
(deux au plus), vue du soleil en projection orthogonale autour de la caméra, calée sur ses texels ; tracée
avant la scène avec son propre groupe de liaisons (la carte écrite ne peut être lue dans la même passe) ;
comparaison lissée. SIMPLES : voitures et objets mobiles ; DETAILLEES : tout le décor. Les ombres
d'origine (faces sombres du code 20) sont masquées quand les ombres sont actives. Les ombres du jeu
étant juste sous les voitures (soleil au zénith), les soleils sont réglés entre 20 et 45° de hauteur pour
que les nouvelles ombres se voient. Lignes ECLAIRAGE (ORIGINE / DYNAMIQUE) et OMBRES (ORIGINE / SIMPLES /
DETAILLEES, grisée sans l'éclairage). Scénarios `tests/render/ombres_simples.txt` et
`ombres_detaillees.txt`. Phares et lampadaires : étape 8.

## Étape 8 — Jour et nuit

Ligne **MOMENT : ORIGINE / JOUR / CREPUSCULE / NUIT** (`moment`).

- Teinte de la palette du circuit et de la lumière du soleil (étape 7) selon le moment ; ciel et fond
  suivent.
- Vraie nuit (demande du joueur, 2026-10-28) : des sources de lumière qui éclairent la scène, pas une
  simple teinte : phares avant de chaque voiture (éclairent la route devant elle), feux arrière, et
  lampadaires et éclats de lentille du circuit allumés.
- Phares et feux arrière avec un léger halo, surtout sur les circuits sombres.
- Feux stop : les feux arrière s'allument vraiment au freinage (le rendu lit l'état de freinage de
  chaque voiture, déclaré par le jeu).
- Sans l'éclairage dynamique, la nuit n'est qu'une teinte : la ligne le dit (NUIT grisée).

Fini quand : les quatre moments sur chaque circuit, lisibles en course (HUD inchangé) ; banc égal en
ORIGINE.

Réalisation (2026-10-28) : ligne MOMENT (ORIGINE / JOUR / CREPUSCULE / NUIT), grisée sans l'éclairage
dynamique (sans lui, la nuit ne serait qu'une teinte). `ft_render_lights_sun` règle le soleil selon le
moment (jour haut et blanc ; crépuscule rasant et orangé ; nuit : lune faible et bleutée) et
l'assombrissement du fond et des faces translucides (champ `sky` de la vue) ; l'éclairage dynamique y
pèse de tout son poids. Vraie nuit : le jeu déclare au rendu le maillage des lampadaires (descripteur de
l'éclat de lentille) et, à chaque image de course, les voitures qui freinent (poussée moteur négative) ;
le rendu en tire jusqu'à 48 sources par vue (tampon du groupe 0) : deux phares en cône à l'avant de
chaque voiture, deux feux arrière rouges, plus forts et plus larges au freinage, et un lampadaire par
éclat ; les faces opaques additionnent leur lumière (portée décroissante, cône des phares). Chaque
source a un halo doux, posé en couleur additive par le module des particules (renommé
`render/ft_render_webgpu_particles.c/.h` : gouttes, flocons et halos). L'axe avant des voitures a été
mesuré : allongées selon le x de leur maillage, avant vers les x positifs. Lumières allumées au
crépuscule (voitures) et la nuit (voitures et lampadaires), et sur Tokyo, circuit de nuit, dès
l'éclairage dynamique. Scénarios `tests/render/moment_nuit.txt` et `moment_crepuscule.txt`.

Correctifs (2026-10-28, vus sur une vidéo de nuit) : les sprites de taille fixe (code 8 : flèche
au-dessus de la voiture du joueur, noms des voitures, éclats des lampadaires) sont des repères et des
lueurs, plus assombris par le moment ni teintés par la météo ; la flèche restait terne la nuit. Les feux
arrière n'éclairent plus tout autour comme une ampoule (grosse flaque rouge) : un faisceau court vers
l'arrière, faible en roulant, plus fort au freinage. Les phares d'une voiture qui sortait de l'écran
(derrière la caméra) s'éteignaient d'un coup : le rendu ne connaissait que les objets vus. Le jeu
déclare désormais toutes les voitures à chaque image de course (`ft_render_scene_set_car` : caisse,
position, angles, freinage ; la déclaration du seul freinage est retirée) ; leurs feux sont posés de la
plus proche à la plus lointaine et s'estompent entre 1 800 et 2 600 unités de la caméra. Sans
déclaration (course de démo des menus), les voitures de la vue, comme avant.

Performances (2026-10-29), mesurées en 2560 × 1440 sur Snake Island (course entière : 29,7 s sans
amélioration, 60 s avec les réglages du joueur ; mesures bruitées de quelques secondes, la carte
graphique faisant l'essentiel du travail) :

- Reflets du décor : essayés à 10 lectures par pixel mouillé au lieu de 25 (environ 4 s de moins),
  puis rétablis à 25 : le joueur trouvait les reflets en pointillé, puis ondulés avec des lectures
  filtrées ; le gain ne se voit pas en jeu, la course étant plafonnée à 36 images par seconde par le
  pas du jeu (1/36 s).
- Pluie : la lumière de chaque goutte (ciel et sources de la vue) est calculée par sommet et non par
  pixel ; le flou des gouttes proches est plafonné à six pixels de l'image du jeu. Pluie seule : de
  36,7 à 32,0 s.
- Lampes : une source dont toute la portée est derrière la caméra n'est pas posée (une lampe hors champ
  qui éclaire un objet visible reste) ; nuit seule : de 41,7 à 38,4 s.
- Reste cher par nature à cette taille : l'anticrénelage MSAA 4X.
- Ligne COMPTEUR FPS (`fps_counter`) : images par seconde, mises à jour deux fois par seconde, en
  chiffres de 3 × 5 pixels dans le coin en haut à droite (`draw_fps_counter`, `ft_render.c`), avec tous
  les moteurs.

Feux photoréalistes (2026-10-29) :

- Halos selon le sens du feu (`lamp_facing`) : une lampe derrière son réflecteur n'éblouit que de face.
  Vus de dos, les phares ne gardent que 5 % de leur halo (on voit leur faisceau sur la route) ; vus de
  face, le halo grandit. Les feux arrière sont vus de derrière.
- Phares : blanc chaud (lampes à incandescence), faisceau de croisement un peu baissé vers la route ;
  bord du faisceau adouci et point chaud au centre (shader du tracé 3D).
- Feux arrière : plus forts que les feux de position d'origine ; leurs halos sont avancés vers la caméra
  au tracé des particules, la carrosserie ne les cache pas.
- Freinage progressif (`brake_level`) : les feux stop montent et descendent en un dixième de seconde
  environ, une fois par image quel que soit le nombre de vues ; trois à quatre fois plus forts, ils
  éclairent la route derrière la voiture (portée de 80 à 200 unités).
- Halos comme sur une photo de nuit (particules) : un cœur très vif et petit, puis une lueur large qui
  s'efface ; les lampadaires en profitent aussi. Sur une peinture très claire, le rouge ajouté tire vers
  le blanc (addition sans tonalité).

Feux par véhicule (2026-10-29) :

- Chaque modèle a sa table de feux (`game/application/car_lamps.c`) : genre (phare, feu arrière, feu
  de gabarit), centre et taille (largeur, hauteur) de chaque feu dessiné. Relevés sur les voitures
  rendues de face et de dos depuis `CARS/Cars.msh`, `Cars.plc` et `Cars.tex` (tache de couleur de
  chaque feu). Le nombre de feux varie : doubles phares de la police, trois feux empilés de chaque
  côté de la jeep, deux feux ronds de chaque côté du bus et ses quatre feux de gabarit en haut.
- Coordonnées du maillage chargé : au chargement, le jeu remonte chaque caisse pour poser son bas à
  y = 0 (`ft_sim_initialize_race_cars_and_wheels`) ; des centres pris dans le fichier tombaient sous
  les feux.
- Le jeu déclare ces tables au rendu une fois les maillages des voitures chargés
  (`ft_app_declare_car_lamps`, `ft_render_scene_set_car_lamps`) ; le rendu ne sait d'un maillage que
  son adresse.
- Un halo par feu, de sa taille et de sa forme (`ft_render_webgpu_particles_add_lamp_halo`) : un
  quadrilatère dans le plan du feu, ses quatre coins projetés comme la carrosserie (il suit la
  perspective). La glace pleine en occupe les deux tiers du milieu : disque pour un feu rond,
  rectangle aux bords droits pour un feu droit (forme notée dans la table) ; une lueur courte autour
  (une lueur plus large débordait de la carrosserie). Les voitures sont tracées plus près qu'elles
  ne sont (avance de profondeur du jeu, environ 100 unités) : leurs halos reçoivent la même avance,
  sinon la caisse les cachait. L'avance des halos ne touche que la profondeur testée : les déplacer
  vers la caméra les décalait à l'écran (la projection du jeu ajoute depth_bias).
- La route est éclairée par une source par genre et par côté, au milieu des feux de ce côté : pas de
  source de plus pour les doubles phares.
- Feux de gabarit : halos ambrés, sans éclairage.
- Voiture sans table (voiture ajoutée) : deux phares et deux feux arrière supposés aux coins de la
  boîte de son maillage (`guess_car_lamps`).
- Visualiseur de voitures (mise au point) : variable d'environnement `FT_CAR_VIEWER`. En course, la
  première vue ne montre plus qu'une voiture, à la place de la voiture 0, la caméra tournant autour.
  `auto` : chaque modèle à son tour (un tour complet en 8 s, feux stop une seconde sur deux) ;
  `modèle,angle,hauteur,distance,freinage` : vue fixe (par exemple `5,180,12,1.5,1` : le bus de dos,
  freinant).

## Étape 9 — Anticrénelage

Ligne **ANTICRENELAGE : NON / FXAA / MSAA 4X** (`antialiasing`), ajoutée après le plan, à la demande
du joueur : les bords des faces (bordures de la route, banderole du départ) sont en escalier.

- MSAA 4× : quatre échantillons par pixel au tracé des faces ; corrige exactement les bords, sans
  toucher à l'intérieur des textures.
- FXAA : une passe sur l'image de la scène, moins coûteuse, qui repère les bords au contraste ; elle
  adoucit aussi les textures très contrastées du jeu.
- La scène 3D seule : l'interface, les textes et les menus restent nets.

Fini quand : les deux modes visibles et réglables ; banc égal réglage coupé.

Réalisation (2026-10-28) : le module de netteté devient `render/ft_render_webgpu_post.c/.h`, les passes
sur l'image de la scène. Avec l'anticrénelage ou la netteté, l'image du jeu et la scène sont tracées
dans la texture intermédiaire, recopiée sur la surface avant l'interface : par FXAA (seuils habituels,
bord suivi sur 4 pixels au plus), puis par la netteté, une seconde texture séparant les deux quand ils
sont demandés ensemble ; sinon recopiée telle quelle. En MSAA, l'image du jeu est recopiée dans une
texture à quatre échantillons par pixel, la scène y est tracée (pipelines des faces, du fond et des
particules en deux variantes, profondeur à quatre échantillons), puis ramenée dans la texture
intermédiaire à la fin de chaque vue. Les vues posées sur l'interface (aperçu des voitures des menus)
restent tracées directement. Scénarios `tests/render/anticrenelage_fxaa.txt` et
`anticrenelage_msaa4.txt`.

## Étape 10 — Météo sur la caméra

Ligne **METEO SUR CAMERA : NON / OUI** (`weather_camera`), ajoutée après le plan, à la demande du joueur,
grisée sans météo ajoutée : gouttes et flocons qui frappent l'objectif, glissent, fondent et sèchent.

- Rendu photographique : une goutte collée à l'objectif est trop près pour être nette ; c'est une tache
  d'eau floue qui déforme la scène derrière elle, sans contour dessiné (comme les gouttes des
  retransmissions de course sous la pluie).
- La scène seule : l'interface reste nette.

Fini quand : pluie, orage et neige jouables avec l'effet ; banc égal réglage coupé.

Réalisation (2026-10-28) : `render/ft_render_webgpu_lens.c/.h`. Simulation propre au module (tirage au
hasard à lui, horloge des images) : impacts d'autant plus nombreux que la caméra avance (vitesse tirée
de sa position d'une image à l'autre), deux fois plus sous l'orage ; une goutte assez lourde glisse en
zigzaguant, plus vite et plus tôt quand la caméra va vite, l'air l'écartant vers les bords ; elle avale
les gouttes qu'elle touche (les aires s'ajoutent) et laisse une traînée humide qui sèche ; les autres
sèchent sur place. Sous la neige, un flocon se pose, reste blanc un moment puis fond en tache d'eau.
Tracé : une instance par goutte, posée sur la surface après les passes sur l'image de la scène et avant
l'interface ; le shader lit l'image de la scène (texture intermédiaire, que le réglage met en service)
renversée vers le centre de la goutte et rejoignant l'image voisine au bord, floutée par huit lectures
en disque avec une frange de couleur, bord à peine assombri et lumière concentrée en bas ; opacité qui
s'efface en douceur. Un flocon est une tache blanche floue qui devient eau en fondant. Essais écartés :
petites gouttes nettes avec reflet et flocons à six branches, jugés « dessinés » ; la piste
photographique (gouttes floues) vient des effets de course et de pluie sur vitre publiés (MotoGP,
« Heartfelt »). Scénario `tests/render/meteo_camera.txt`.

## Ordre et dépendances

| Étape | Dépend de | Change l'aspect du jeu |
|---|---|---|
| 0 Page des options | — | non |
| 1 Filtrage lissé | 0 | peu |
| 2 Mipmaps, anisotrope | 1 | peu |
| 3 Netteté | 1 | peu |
| 4 Remplacement des textures | 2 | selon le pack |
| 5 Agrandissement (outil) | 4 | oui, fidèle au dessin |
| 6 Météo | 0 | oui (décor) |
| 7 Éclairage et ombres | 2 | oui |
| 8 Jour et nuit | 7 | oui |
| 9 Anticrénelage | 0 | peu |
| 10 Météo sur la caméra | 6 | oui (décor) |

Les étapes 1 à 5 améliorent l'image sans trahir le jeu ; 6 à 8 en font un « remaster » : à valider
une à une par le joueur avant de passer à la suivante.

## Bilan (2026-10-28)

Les huit étapes sont faites ; neuf lignes au bout des options graphiques (FILTRAGE, MIPMAPS, ANISOTROPE,
NETTETE, TEXTURES, METEO, ECLAIRAGE, OMBRES, MOMENT), et ANTICRENELAGE après NETTETE depuis l'étape 9,
METEO SUR CAMERA après METEO depuis l'étape 10, toutes à leur valeur d'origine par défaut, sur PC
comme sur Android.

- Le jeu n'a pas changé : `tools/check.ps1` passe (traces 32 et 64 bits ; la référence du scénario
  `menus_display_options` a été reprise, ses lignes grisées en plus). Le banc d'essai garde ses
  références d'avant le plan (égales) et en ajoute une par amélioration ; 20 enchaînements sans plantage.
- Coût, sur le scénario Tokyo complet, dans les mêmes conditions : jeu d'avant la refonte de la couche
  recomp 23,0 s ; réglages par défaut 17,9 s ; toutes les améliorations au maximum (lissé, mipmaps,
  anisotrope 16×, netteté moyenne, pack HD ×4, orage, éclairage dynamique, ombres détaillées, nuit) 21,4 s,
  soit environ 19 % de plus que par défaut.
- Android : l'APK se construit (le shader de la scène est désormais découpé en morceaux de moins de
  4 095 caractères, limite du compilateur d'Android) ; le coût sur la console reste à mesurer en jeu. Les
  réglages y sont, comme ailleurs, coupés par défaut.
