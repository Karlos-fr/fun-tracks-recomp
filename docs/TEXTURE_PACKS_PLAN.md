# Plan des packs de textures

But : un seul mécanisme de pack qui remplace **toutes** les images du jeu (textures 3D du décor, des
voitures et des effets, HUD, polices, capsules et fonds des menus, logos), à n'importe quelle
résolution, choisi dans le menu. Il remplace le pack HD actuel (`textures_hd\x2`, `textures_hd\x4`) et
sa fabrication automatique.

## Ce qui existe aujourd'hui

- `render/ft_render_texture_pack.c` : pages de texture 3D remplacées par une image nommée d'après
  l'empreinte de la page d'origine (FNV-1a, `1a2b3c4d.png`), dans `textures_hd\x2` (512 × 512) ou
  `textures_hd\x4` (1024 × 1024) ; images décodées gardées en mémoire (128 Mio).
- Le jeu fabrique lui-même ces deux packs au premier lancement (Scale2x, fil d'arrière-plan).
- Ligne **TEXTURES : ORIGINE / HD 2X / HD 4X**, moteur 3D seulement.
- L'interface n'est pas couverte. Toutes ses images passent par le même noyau de copie de sprite
  (`ft_render_draw_software_resource`), polices LFT comprises. Ce noyau lit des pages de 256 × 256,
  comme les textures 3D. En course, en 3D, ces sprites sont déjà tracés par la carte graphique
  (`ft_render_scene_add_sprite`). Les menus restent une image 8 bits agrandie.
- Codex a préparé des images HD (voitures, et des essais pour le HUD, les polices et les capsules)
  dans `assets/`. Le jeu ne les lit pas.

## Principes

1. **Une seule règle de nommage : le nom du fichier du jeu.** Le pack reprend les chemins des fichiers
   du jeu, avec une image par image contenue dans le fichier (voir Dossiers). Le chargeur dit, quand il
   lit un fichier, où il le range en mémoire (`ft_render_texture_pack_note_file`) : le moteur 3D retrouve
   ainsi le fichier d'origine de chaque page qu'il trace. Décision du 2026-11-03, à la place des
   empreintes de pages : les pages d'images de l'interface se remplissent au fil des chargements, dans
   un ordre qui change d'un menu à l'autre, et leur empreinte n'était pas stable ; les noms de fichiers
   sont stables et lisibles pour un artiste.
2. **Toute taille à l'échelle.** Une image est acceptée si elle a les proportions de l'original
   (carrée pour une page), quelle que soit sa taille : 512, 1024, 1254, 2048… Une image aux mauvaises
   proportions est ignorée, avec une ligne dans le journal.
3. **Pack incomplet permis.** Une image absente, ou une page que le jeu a réécrite depuis sa lecture
   (eau animée, cases du décor 3dfx : le chargeur garde l'empreinte de chaque page lue), garde l'original.
4. **Transparence.** Dans l'interface, le canal alpha de l'image fait foi ; une image sans pixel
   transparent reprend la transparence (et la translucidité) de la page d'origine. Les faces 3D gardent
   la transparence de la page d'origine.
5. **Rien n'est modifié** dans les fichiers du jeu. Les packs ne sont pas versionnés : ils
   contiennent des images dérivées du jeu.
6. Les packs ne servent qu'avec le moteur 3D (WebGPU). Le moteur logiciel garde son image 8 bits, et
   la ligne du menu y est grisée. Jamais sous le harnais.

## Dossiers

```
<dossier des données du jeu>/packs/
  fun-tracks-hd/
    CARS/Cars.tex/00.png                  page 0 de CARS/Cars.tex (une image par atlas de 256 × 256)
    Baltazar/data/textures/Cars.tex/00.png
    H_pan1.pic/0_72_157_130.png           bloc de h_pan1.pic en (0, 72), 157 × 130 : le cadran
    H_pan1.pic.png                        toute la planche, pour les blocs sans image
    fonts/POS_H.LFT/0036.png              le chiffre 6 (code 0x36) de fonts/POS_H.LFT
  MON PACK/
    ...
```

- Un sous-dossier par pack ; son nom est celui qu'affiche le menu (en majuscules).
- Dans un pack, les chemins sont ceux des fichiers du jeu, majuscules indifférentes : une image par
  image contenue dans le fichier (un atlas d'un .TEX, un bloc d'une planche .pic — le rectangle que le
  jeu y découpe —, une lettre d'un .LFT, un bloc de MenuBkg.dat). PNG ou BMP.
- Le dossier `packs/` est dans le dossier des données, donc au même endroit sur Windows, Android et
  Linux (`gamedata/` de PortMaster). L'ancien dossier `textures_hd` est ignoré.

## Étapes

### 1. Retirer la fabrication automatique

- Supprimer `ft_render_texture_pack_build_start` et tout ce qui la sert (Scale2x, écriture des PNG,
  palettes, fil d'arrière-plan), ses deux appels dans `application_main_window.c`, et
  `tools/upscale_textures.py`.
- Garder `tools/dump_textures.py` : il extrait les pages d'origine, base de travail d'un artiste.
- Une page sans image HD reste agrandie au plus proche par la carte graphique, comme aujourd'hui.

Fini quand : le jeu ne fabrique plus rien au lancement et la course reste identique, au bit près, sur
les références du harnais.

Résultat (2026-11-03) : fait. Références du harnais égales (single_race, menus_tour, menus_input,
menus_display_options) ; rendu 3D sans pack égal au bit près au rendu d'avant (mipmaps, tokyo, même
architecture).

### 2. Lecture d'un pack, toute taille

- `ft_render_texture_pack.c` lit le pack choisi : liste des sous-dossiers de `packs/`, recherche d'une
  image par empreinte dans `textures/` ou `interface/`, contrôle des proportions, mémoire des images
  décodées (inchangée).
- Côté carte graphique, les pages HD d'un pack ont une seule taille : celle de la plus grande image du
  pack, bornée par la limite de la carte (et 4096). Chaque image est mise à cette taille au chargement
  par la carte graphique, avec le tracé qui agrandit déjà les pages (`cover_level`) en filtrage lissé.
  Pas de redimensionnement par le processeur, pas de nouvelle bibliothèque.
- Les niveaux réduits (mipmaps) des pages HD restent calculés comme aujourd'hui.

Fini quand : un pack d'essai mélangeant 512, 1254 et 2048 s'affiche correctement, les pages absentes
restent d'origine et une image aux mauvaises proportions est refusée avec une ligne dans le journal.

Résultat (2026-11-03) : fait. `render/ft_render_texture_pack.c` liste les packs et les images de chacun
(taille lue dans l'en-tête PNG ou BMP : stb_image lit un PNG jusqu'à ses pixels pour la donner, et les
images de Codex ont 22 Ko de métadonnées avant). Sur la carte graphique, `FtWebgpuPackPages`
(`ft_render_webgpu_colors.c`) ne tient que les pages remplacées, une couche chacune, toutes au côté de
la plus grande image du pack ; une table donne au tracé la couche de chaque page. Le pack sert aussi
sans mipmaps. Sous le harnais, `0 option texture_pack <nom>` choisit un pack.

### 3. Choix du pack dans le menu

- La ligne **TEXTURES : ORIGINE / HD 2X / HD 4X** devient **PACK : AUCUN / <nom> / <nom>…**, dans la
  même page des réglages graphiques.
- Les valeurs sont les sous-dossiers de `packs/`, triés par nom. C'est le seul réglage à valeurs
  variables : un nouveau genre de ligne dans `settings_pages.c` (`LINE_PACK`), sans toucher au
  tableau fixe des réglages.
- Réglage enregistré par le nom du dossier (`texture_pack = VOITURES HD` dans
  `fun_tracks_recomp.ini`). Un dossier disparu revient à AUCUN.
- Changer de pack prend effet tout de suite : images oubliées, pages marquées à refaire.
- Textes PACK et AUCUN dans les six langues ; anciens textes HD 2X et HD 4X supprimés.
- Ligne grisée avec le moteur logiciel, ou s'il n'y a aucun pack.

Fini quand : depuis le menu, on passe d'AUCUN à un pack et retour, en course et dans les menus, et le
choix est retrouvé au lancement suivant.

Résultat (2026-11-03) : fait (`LINE_PACK` de `settings_pages.c`). La ligne garde le libellé TEXTURES
et la valeur ORIGINE des six langues ; un pack s'affiche sous le nom de son dossier, en majuscules.
Réglage `texture_pack` (ancienne clé `textures`).

### 4. Premier pack : les voitures de Codex

- Les douze atlas de `assets/cars_png/png/textures` (1254 × 1254, RGB) :
  - `main` : `CARS/Cars.tex`, voitures de course et voitures tournantes du menu ;
  - `scene` : `Baltazar/data/textures/Cars.tex`, voitures de la scène animée des menus.
- Leur empreinte est déjà dans `assets/cars_png/texture_pack_mapping.json`. Un petit outil,
  `tools/make_pack.py <correspondances> <dossier du pack>`, copie chaque PNG sous son empreinte dans
  `packs/VOITURES HD/textures/`. Le même outil servira aux packs suivants.
- Contrôle visuel contre l'original : course, voitures tournantes, scène des menus. Les images ont été
  générées par une IA : les coordonnées de texture (UV) peuvent avoir bougé et seul l'œil peut le
  dire. Toute image fautive est signalée à refaire, sans retouche dans le jeu.

Fini quand : les voitures HD s'affichent dans les trois cas, captures avant / après jointes.

Résultat (2026-11-03) : pack `voitures-hd` (12 images de 1254 × 1254) ; les voitures de la course et
de la scène des menus prennent leurs images, sans décalage visible des coordonnées de texture. Le choix
de la voiture (voitures tournantes) reste à regarder à l'œil.

### 5. L'interface par la carte graphique, partout

- Étendre à toute l'interface, en mode 3D, le chemin qui trace déjà les sprites de la course par la
  carte graphique : menus, polices, capsules, HUD, menu pause, logos. Chaque sprite lit sa page HD
  si le pack en a une, aux mêmes coordonnées relatives, découpé à son rectangle pour ne pas déborder
  sur ses voisins de page.
- Les images plein écran (logos, fonds de menus) sont reconnues par l'empreinte de l'image entière
  et tracées de la même façon.
- Ce qui n'est pas un sprite (remplissages, assombrissement) reste dans l'image 8 bits posée en
  dessous, comme aujourd'hui en course (`ft_render_mark_interface_pixels`).
- Commencer par la liste des genres de tracé 2D du jeu, pour confirmer que chaque élément visible
  passe par une page stable. Un tracé qui n'y passe pas est ajouté à cette liste avec sa solution,
  avant d'écrire le code.
- Les vidéos (intro) ne sont pas couvertes.

Fini quand : sans pack, menus et course sont identiques à aujourd'hui (banc `render_check`), et un
pack d'essai aux pages d'interface colorées change tout le HUD, les textes et les capsules à la
résolution de l'écran.

Résultat (2026-11-03), course, par empreintes de pages (à refaire par noms de fichiers, étape 3 du
nouveau rangement) : les sprites de l'interface de la course (`ft_render_webgpu_sprites.c`)
lisent les pages d'interface du pack ; un pack d'essai aux couleurs inversées change TOTAL TIME, LAP
TIME, POS, les chiffres et le compteur. Restent dans l'image 8 bits : l'aiguille et la jauge du turbo
(à vérifier), et tout ce qui n'est pas un sprite.

Inventaire des menus (reste à faire) :

- Les textes passent tous par le noyau de copie (`ft_render_lft_text`, puis
  `ft_render_draw_software_resource`), comme en course.
- Mais les capsules des pages de réglages (`menu_pills.c`) et leurs textes sont composés dans une image
  à part, puis recopiés dans l'image des menus ; les capsules du menu principal viennent de
  `region_rendering.c` (blocs de `MenuBkg.dat`), les fonds et logos d'images copiées en entier, et
  l'ondulation des menus déforme l'image composée.
- Solution retenue pour la suite : les sprites tracés dans une image à part sont notés avec leur image
  cible ; chaque recopie d'une image dans une autre (capsules, régions) déplace les sprites notés qu'elle
  contient. Les sprites qui arrivent dans l'image affichée et dont la page a une image dans le pack sont
  tracés par la carte graphique au lieu du logiciel, comme en course. Les blocs de capsules et les images
  plein écran suivent la même règle avec l'empreinte de leur bloc ou de leur image. L'ondulation reste
  à traiter à part (pages HD ondulées comme l'image).

### 6. Pages d'interface pour les artistes

- `tools/dump_textures.py` extrait aussi les pages d'interface et les images plein écran, chacune
  sous son empreinte, avec la liste des rectangles qu'elle contient (glyphes, éléments du HUD).
- `tools/make_pack.py` sait aussi assembler des éléments séparés (un PNG par glyphe ou par élément
  du HUD, comme ceux de Codex) en pages, à leur place. C'est le lien avec la production de
  `docs/HD_UI_PLAN.md`, dont l'étape 5 renvoie ici.

Fini quand : un pack d'interface fait à partir des images de Codex s'affiche dans le jeu.

Résultat (2026-11-03), course, remplacé ensuite par les noms de fichiers : avec `FT_PACK_DUMP=<dossier>`, le jeu écrit chaque page
d'interface qu'il trace (`interface/<empreinte>.png`, couleur 0 transparente) : c'est plus sûr qu'un
outil, car ces pages sont composées en mémoire à partir de plusieurs fichiers. `tools/make_pack.py
--elements` retrouve chaque élément d'origine de Codex (`assets/hud_png/manifest.json`) dans ces pages,
pose sa version HD à sa place (pages agrandies 8 fois) : 45 éléments sur 47 dans 3 pages, pack
`hud-hd`. TOTAL TIME et LAP TIME sont refusés : leurs images n'ont pas les proportions de l'original
(13,5 × 30 fois), à refaire.

### 7. Documentation

- README de la recomp et des versions (six langues) : où mettre un pack, sa forme, les tailles
  acceptées, les images manquantes.
- CHANGELOG.
- `docs/GRAPHICS_PLAN.md` (étapes 4 et 5) et `docs/HD_UI_PLAN.md` (étape 5) renvoient à ce plan.

## Hors du plan

- Packs avec le moteur logiciel.
- Remplacement des vidéos.
- Fabrication d'images HD par le jeu ou par un outil d'agrandissement automatique.

## Nouveau rangement par noms de fichiers (2026-11-03)

1. Textures 3D : fait. Chaque chargeur de .TEX note le fichier lu (course : circuit, voitures, effets ;
   menus : voitures de l'aperçu, scène animée). `tools/dump_textures.py` écrit les pages sous
   `<fichier>/<rang>.bmp` ; `tools/make_pack.py` copie les images sous `<fichier>/<rang>.png`, aussi pour
   les fichiers de même contenu (`aliases`). Pack `fun-tracks-hd` : voitures remplacées en course et dans
   les menus ; sans pack, rendu 3D et références du harnais égaux.
2. HUD de course (planches .pic, lettres des polices) : fait. Le chargeur annonce chaque planche .pic
   (`ft_render_texture_pack_note_picture`) et chaque lettre d'une police
   (`ft_render_texture_pack_note_image`) ; le registre d'images note, en copiant une image dans ses
   pages, de quel fichier et de quelle place elle vient (`ft_render_texture_pack_note_copy`). Les
   sprites prennent l'image de leur bloc (les blocs d'une planche se chevauchent : le cadran recouvre
   la place de l'aiguille), sinon celle de la planche, dans un atlas de la carte graphique
   (`ft_render_webgpu_atlas.c`, rangement par rangées dans des couches de 2048). L'image remplace la
   couleur et garde la translucidité d'origine (vitres du compteur et de la jauge du turbo, sous
   lesquelles passent l'aiguille et le remplissage). `tools/dump_interface.py` extrait les planches et
   les lettres ; `tools/make_pack.py --interface` range les éléments de Codex (`assets/hud_png`) sous les
   noms de leurs blocs : 45 sur 47, TOTAL TIME et LAP TIME refusés (pas à l'échelle, 13,5 × 30 fois).
3. Menus : capsules et textes faits (2026-11-04), avec la course de démo en fond. Avec un pack qui a des
   images d'interface, les sprites tracés dans une image des menus (`ft_render_track_menu_image`) n'y
   sont plus copiés : ils y restent attachés jusqu'à son effacement, la suivent dans ses recopies
   (bandes de la page vers l'image affichée, capsules des réglages vers la page), découpés comme ses
   pixels, puis rejoignent les sprites d'interface de la carte graphique (`ft_render.c`). Capsules
   (solution 2, décidée le 2026-11-04) : chaque région de la liste du jeu est une pastille entière,
   `MenuBkg.dat\capsule.png` (rouge) ou `capsule_bleu.png`, aux proportions d'une capsule de 160 × 38,
   découpée en bout gauche (16 colonnes), milieu étiré et bout droit ; les 66 blocs ne sont plus tracés et
   les capsules voisines ne se soudent plus. `tools/make_pack.py --capsules` remet les capsules de Codex
   aux bonnes proportions d'après leur calage. Sans pack, menus et références du harnais égaux.
   Pages de réglages faites aussi : leurs curseurs prennent leurs couleurs sur une capsule d'échantillon
   (tracée par le jeu dans une petite image, sous une autre capsule comme dans une page) et leurs
   rectangles deviennent des rectangles pleins de la carte graphique, au-dessus des pastilles.
   Police des menus faite (2026-11-04) : `tools/make_pack.py --menu-font` pose les lettres de Codex
   (Leelawadee Bold, couleurs bright, dark et grey) dans des images aux proportions des cases des six
   polices `*_lite`, `*_dark` et `*_grey` ; un pixel d'origine vaut la largeur de leur contour (80 px),
   chaque lettre est posée sur la ligne de base de l'original (sous la 13e rangée) et resserrée en
   largeur si elle dépasse sa case (au plus d'un cinquième : H, I, M, N, W). Fond transparent : plus de
   rouge plein sur les pastilles HD. Fiches des voitures faites : `--cards` copie les fiches de Codex
   sous les blocs de `bilar.pic` (`0_<61 × rang>_186_61.png`) et la planche entière des commandes
   (`Car_sel.pic.png`, régénérée par Codex aux proportions de 255 × 74). Fiches « indisponibles » de
   Codex (`democar.pic`) sans usage : le jeu ne lit pas ce fichier. Lettres rangées à 16 fois leur case
   (`--scale`), ce que l'atlas en garde : rendues en 1 200 pixels de haut, elles remplissaient l'atlas
   de l'interface (4 couches de 2048) et les suivantes retombaient sur l'original ; l'atlas borne aussi
   chaque image à 16 fois son original.
   Reste : menus sans course de démo, logo, images des menus.

## Une image par texture (2026-11-04)

Un circuit est donné texture par texture : `<fichier>/<page>/<x>_<y>_<largeur>_<hauteur>.png`, le
rectangle de la page qu'occupe la texture (`LEVELS/Canada/CANADA.TEX/05/0_128_64_64.png`), à toute taille
aux proportions du rectangle ; une page entière (`<fichier>/<page>.png`) reste possible.
`tools/make_pack.py --track` range ainsi les 256 textures de Moosejaw Falls faites par Codex (1024 × 1024
chacune), sans atlas.

- Assemblage : la carte graphique pose chaque image dans son rectangle d'une couche de la page,
  transparente ailleurs ; le tracé 3D y mêle la page d'origine selon l'opacité. Une texture absente du
  pack, ou réécrite par le jeu depuis la lecture (eau animée), garde son image d'origine, case par case :
  le chargeur garde une copie du fichier lu et compare chaque rectangle.
- Décor 3dfx : le jeu recopie des cases du `.TFX` du circuit dans ses pages ; il le dit au pack
  (`ft_render_texture_pack_note_page_rect`), et la case prend l'image de sa place dans ce fichier
  (`LEVELS/Canada/CANADA.TFX/00/64_0_64_64.png`). `--track` retrouve cette place en comparant l'original
  de la case aux cases du `.TFX`.
- Mémoire : pages de 4096 × 4096 compressées en BC3 par la carte graphique
  (`ft_render_webgpu_compress.c`, un bloc de 4 × 4 texels par fil de calcul), comme les jeux du commerce
  : 21 Mio par page au lieu de 85, environ 340 Mio pour le circuit. Sans BC (certaines cartes Android),
  pages en couleurs bornées à 2048.
- Chargement : les images d'une page sont décodées en parallèle, sur tous les cœurs ; chaque page
  compressée est gardée dans `packs/<nom>/.cache` (nommée d'après ses images, leur taille et leur date)
  et relue telle quelle aux lancements suivants. Course de Moosejaw Falls : 571 images décodées en 4,6 s
  avant, 41 en 0,7 s avec le cache. Le dossier peut être supprimé : il est refait au besoin.
- Les niveaux réduits sont des moyennes pondérées par l'opacité (identiques pour une page opaque) ; une
  image réduite fait la moyenne de toute la zone qu'un texel couvre.
- Sans pack, captures égales au pixel près à la version d'avant (menus, réglages, choix de voiture,
  course, course avec le décor 3dfx).

Écran de chargement (2026-11-04) : tracé par la carte graphique comme les menus. Le fond du circuit
(`LEVELS/<pays>/<PAYS>.PIC/0_0_320_200.png`, la planche étant annoncée à sa lecture) est une image du
pack posée sous les sprites (`ft_render_add_menu_picture`) ; coins et éclair (`N_sysgfx.pic/...`), titres et
capsules suivent les recopies de l'écran. L'écran est une « image d'écran »
(`ft_render_show_screen_image`) : présentée telle quelle d'une mise à jour à l'autre, ses sprites y restent
jusqu'à la fin du chargement. La barre de progression repeint une bande : les copies qui y tiennent
entièrement sont oubliées (`ft_render_drop_menu_copies`), puis recopiées à leur nouvelle découpe. Une
copie dont le coin déborde à gauche d'une bande recopiée garde sa vraie place. `--interface` range les
images de Codex (`assets/loading_png`, 7 fonds de 2560 × 1600, coins, éclair). Sans pack, captures égales.

Compléments du HUD et logo (2026-11-04) : `--interface` range les 51 sprites de Codex
(`assets/hud_additions_png` : logo des menus, 16 panneaux, feux de départ, petites voitures, explosion,
poursuite, fin de course, pause) ; `--hud-font` pose les lettres de ses polices TrueType (position et
temps en Segoe UI Black, vitesse en DSEG7, petits textes) dans des images aux proportions des cases des
11 polices du HUD (S, normale, H), 12 fois plus grandes, à la hauteur et à la place de l'encre de chaque
lettre d'origine. Deux corrections du moteur : la clé d'un chemin fusionne les séparateurs répétés (le jeu
lit `fonts\` suivi de `\pos_h.lft` : les polices du HUD n'étaient jamais trouvées) ; l'atlas de
l'interface range chaque image à l'agrandissement de l'interface à l'écran (hauteur affichée sur hauteur
de l'image du jeu, arrondie au-dessus, refait si l'écran grandit) au lieu de 16 fois l'original, sans quoi
les grandes polices le remplissaient. Sans pack, captures égales.

Transparence des sprites (2026-11-04) : une image du pack qui a sa propre transparence en décide seule ;
une image opaque garde la forme du sprite d'origine. L'ancienne règle (opacité de l'image fois celle du
texel d'origine, pour les vitres des compteurs que Codex a dessinées opaques) effaçait à moitié les
contours HD posés sur une ombre translucide de l'original (POS). Les vitres du compte-tours, du tube et de
la boule du turbo sont donc à refaire translucides par Codex : opaques, elles cachent l'aiguille et le
remplissage.

Le pack `fun-tracks-hd` est versionné dans `packs/` (images dans Git LFS, `.cache` ignoré), pour être
livré plus tard avec les versions publiées.

Constaté dans les images de Codex, à leur reprendre : traits noirs au bord des routes, surtout
`base_p01_c08` (bande utile de 8 pixels sur 64 au lieu de 12 dans l'original), et des bandes d'étendue
différente dans `p01_c12`, `p01_c13`, `p02_c01`, `p05_c09` à `c11`, `p05_c13`, `p05_c14`, `p06_c04`,
`p06_c05`, `p06_c07` à `c09`, `p13_c04`, `p13_c08`, `p14_c10` ; reflets bruns de la boule et du tube du
turbo du HUD.

## Couverture du pack

`python tools/pack_coverage.py --game <dossier du jeu>` récrit `docs/TEXTURE_PACK_COVERAGE.md`, un seul tableau :
chaque image que le jeu découpe dans ses fichiers (interface, polices, textures des voitures, des effets et
des circuits case par case), relevée dans le code, avec son image HD dans le pack, ou « manque » ; puis
les images du pack sans découpe et les fichiers inutiles.
