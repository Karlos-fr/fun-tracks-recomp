# Plan des menus : plus de lignes, défilement propre

Demande du joueur (2026-10-29) : en 3D, les menus doivent prendre toute la place libre de l'écran pour
montrer plus de lignes, **sans changer leur échelle** ; défilement mieux géré (flèches qui débordent
sur le titre et n'apparaissent pas au bon moment) ; pas de retour en boucle au bout d'une page ; la
ligne MOTEUR en premier ; un affichage moins pixelisé. L'architecture des menus peut être revue.

## État de départ

- Le jeu dessine les menus en 320 × 200 (`g_display_dimensions[0]`). En 3D, cette image s'affiche à
  la taille qu'elle aurait dans un jeu en 640 × 480 (`apply_menu_image_scale`,
  `update_and_render_main_menu.c`) : un menu petit au centre, beaucoup de place libre autour.
- Sous le logo, 6 lignes tiennent dans les 200 lignes (`menu_scroll.c`). La page des options graphiques
  en a une trentaine.
- Les flèches de défilement (`ft_menu_scroll_draw_arrows`) passent par la table de couleurs des
  textes, mélangées au pixel dessous : sur le fond transparent de la 3D, elles disparaissent. La flèche
  du haut est posée au-dessus de la première ligne, sur le titre.
- Haut et bas reviennent au début ou à la fin d'une page (boucle).
- La valeur d'une ligne longue (ANTICRENELAGE) chevauche son libellé.

## Principe

En 3D, l'image des menus passe à **320 × 480**, à la même échelle à l'écran (un pixel du menu reste un
demi-pixel d'un jeu en 640 × 480) : toute la hauteur de l'écran. Le menu d'origine (200 lignes) reste
centré verticalement : le jeu continue de dessiner dans un repère de 320 × 200, placé au milieu de
l'image haute (début de ses lignes décalé de 140 lignes). Les tracés à des places fixes (fonds, voiture,
meilleurs temps, calibrage, générique) tombent ainsi au même endroit qu'avant, sans les retoucher un
par un. Seules les listes d'entrées d'une page, placées sous la première, peuvent descendre plus bas
que les 200 lignes, jusqu'au bas de l'image. Le moteur logiciel garde 320 × 200, sans changement.

## Étape 1 — Image des menus plus haute en 3D

- Taille de l'image des menus en 3D : 320 × 480 ; repère d'origine 320 × 200 au milieu (décalage 140).
- Tampons des menus (`g_menu_back_buffer`, image logicielle des menus) à la taille de l'image haute ;
  relever les effacements de taille fixe (`memset(..., 64000)`) et les tailles de copie.
- Cibles de dessin logicielles des menus réglées sur le repère centré (adresse décalée de 140 lignes,
  hauteur jusqu'au bas de l'image).
- Affichage : l'image haute posée à la même échelle (`ft_render_set_image_scale`) ; la voiture 3D de
  l'aperçu et la course de démo en fond suivent le décalage.
- Vérifier sur images chaque page : principale, options, options graphiques, voitures et circuits
  (voiture qui tourne), meilleurs temps, réseau, calibrage du joystick et des pédales, confirmations,
  générique, chargement.

Fini quand : toutes les pages sont à la même place qu'avant en 3D ; logiciel inchangé (traces du
harnais égales aux références).

Réalisation (2026-10-29) : `game/application/menu_canvas.c`. Les deux images des menus
(`g_gfx_software_framebuffer`, `g_menu_back_buffer`) sont allouées à la taille haute ; le jeu garde un
pointeur sur leur bande. `ft_menu_canvas_set_tall` (appelé par `apply_menu_image_scale`) passe
l'affichage à 320 × 480 en 3D et recrée ses surfaces ; le réglage du mode d'affichage le remet à la
taille du jeu (vidéo, chargements, course). La présentation copie l'image haute ; les cibles de dessin
des pages descendent dans la marge du bas ; la course de démo en fond est tracée sur toute la hauteur ;
l'aperçu 3D des voitures et sa zone du monde suivent le décalage. Les sprites d'interface posés dans la
bande (logo, voiture de l'aperçu) sont décalés d'autant par le moteur 3D
(`ft_render_interface_sprite_row`). Pages vues en 3D : principale, options, options graphiques, jeu en
solo, modes, voitures, circuits, meilleurs temps, début de course ; harnais (logiciel) égal aux
références.

## Étape 2 — Défilement

- Nombre de lignes affichées : autant qu'il en tient entre la première ligne et le bas de l'image haute.
- Flèches dessinées dans leur propre couleur (pas mélangées au fond), visibles en 3D et en logiciel.
- Flèche du haut entre le titre et la première ligne, sans le chevaucher (la liste descend d'un cran
  pour lui faire la place) ; flèche du bas sous la dernière ligne affichée.
- Chacune seulement s'il reste des lignes cachées de son côté, mise à jour à chaque déplacement.
- Plus de retour en boucle : haut sur la première ligne et bas sur la dernière ne font rien, dans
  toutes les pages des menus.

Fini quand : page des options graphiques parcourue de haut en bas et retour, flèches justes à chaque
pas (images).

Réalisation (2026-10-29) : `menu_scroll.c`. En 3D, la page des options graphiques montre 14 cases au
lieu de 6. Une case en haut et une en bas sont prises par les flèches quand des entrées sont cachées de
ce côté (`shown_count`) : plus de chevauchement du titre. Les flèches sont posées dans les couleurs de
leur police (plus mêlées au fond transparent de la 3D) et marquées comme interface. Plus de boucle :
les commandes « entrée suivante / précédente en boucle » s'arrêtent au bord
(`script_player_runtime.cpp`). Vu sur images en 3D et en logiciel (scénario `menus_display_options`).

## Étape 3 — Options graphiques

- Ligne MOTEUR en premier.
- Colonne des valeurs placée après le libellé le plus long de la page (ANTICRENELAGE ne chevauche plus).

Fini quand : images de la page dans les six langues.

Réalisation (2026-10-29) : la ligne MOTEUR est la première (`g_menu_display_options_items`, rangs
`FT_MENU_DISPLAY_OPTIONS_*`), ses libellés montent et ceux des six lignes du jeu descendent d'une ligne
(`move_engine_line_first`). Chaque valeur garde sa colonne d'origine, ou se place juste après son
libellé s'il est plus long (`ft_menu_align_value_column`) : ANTICRENELAGE ne chevauche plus sa valeur,
et rien ne sort de l'écran. Vu en français, allemand et suédois (les libellés les plus longs).

## Étape 4 — Affichage moins pixelisé

- Lissage de l'image des menus à l'agrandissement, à la même échelle : bords des lettres et des bulles
  adoucis, sans flou (agrandissement de pixel art, comme les packs de textures HD). Option si le rendu
  change trop l'aspect d'origine.

Fini quand : images avant / après validées par le joueur.

Réalisation (2026-10-29) : ligne LISSAGE INTERFACE (`lissage_interface`, NON par défaut) après
ANTICRENELAGE. L'image du jeu et le calque d'interface passent par `fragment_smooth`
(`ft_render_webgpu.c`) : coins des texels arrondis par la règle EPX (agrandissement de pixel art), puis
quatre échantillons par pixel de l'écran, moyennés selon leur alpha ; même échelle, sans flou. Images
avant / après envoyées au joueur.

## Étape 5 — Bilan

- Scénario `menus_display_options` et ses références réenregistrés (ordre des lignes changé).
- `tools/check.ps1` (avec le dossier du jeu), changelog, commit.

Réalisation (2026-10-29) : référence `menus_display_options` réenregistrée (MOTEUR en premier, flèches
dans leur case, pas de boucle) ; 32 et 64 bits donnent les mêmes 863 images. `tools/check.ps1` passe
(les douze parcours du harnais égaux à leurs références). Coût mesuré en même temps (course Snake Island,
réglages du joueur) : 10 % en 1280 × 720, deux fois plus lent en 2560 × 1440 ; REFLETS en prend la
plus grosse part (sa passe sur l'image relit 25 fois l'image par pixel mouillé) : à alléger.

## Suite — Image des menus élargie en 3D (2026-10-29)

Vu par le joueur avec ses réglages : les lignes longues des options graphiques ne tenaient pas dans les
320 pixels (mesuré avec les polices du jeu : plus long libellé et plus longue valeur alignés font de
380 à 414 pixels selon la langue) ; ce qui dépassait à droite ressortait à gauche de la ligne suivante.
Les voitures de la course de démo étaient écrasées (projection faite pour 200 lignes).

- L'image des menus en 3D passe à 640 × 480, à la même échelle (`menu_canvas.c`) : la bande de 320 ×
  200 du jeu au milieu, des marges de 160 colonnes et de 140 lignes. Les lignes des images ont la
  longueur de l'image (`ft_menu_canvas_pitch`) ; le module suit les pointeurs du jeu sur ses deux
  images et les replace au passage du logiciel à la 3D.
- Les pages sont dessinées depuis le bord gauche de la grande image (`page_origin`, `page_x` ; placement
  du lecteur de scripts décalé de la marge) : leurs lignes prennent les marges des deux côtés.
- Options graphiques : deux colonnes alignées sur le plus long libellé et la plus longue valeur, centrées
  (`ft_menu_align_value_column`) ; en logiciel, sans la place, les colonnes du jeu.
- Course de démo : toute la grande image ; projection multipliée par la taille de l'image sur celle du
  jeu, dans les deux sens.
- Sprites d'interface posés dans la bande (logo) : décalés en colonnes et en lignes
  (`ft_render_interface_sprite_origin`).

## Déjà fait dans la même série (pas encore commité)

- Menu pause : ligne OPTIONS et sa page des améliorations du rendu (`pause_render_options.c`) ; le menu
  pause ne boucle plus.
- Météo sur caméra : deux gouttes qui s'avalaient à tour de rôle grossissaient sans fin et cachaient
  l'écran.
- Plots lumineux (obstacles de genre 154) : lumière pendant leur clignotement seulement.
- Étoiles du turbo : sprites lumineux, ni assombris la nuit ni teintés par la météo.
- Jusqu'à 128 sources de lumière par vue ; lampes de la plus proche à la plus lointaine.
