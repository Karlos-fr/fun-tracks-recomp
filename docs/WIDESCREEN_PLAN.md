# Plan : écran large et choix du moteur d'affichage

Objectif : en 3D, remplir un écran large (16:9, 16:10, 21:9) sans étirer l'image, comme les jeux
modernes ; choisir le moteur d'affichage dans le menu ; garder le moteur logiciel fidèle à
l'original (4:3, résolutions de 1997).

## Décisions (2026-10-27)

- **Écran large seulement en 3D** (Direct3D 12 ou Vulkan). Le moteur logiciel reste en 4:3.
- **Résolution seulement en logiciel.** En 3D, la scène est déjà tracée à la taille de la
  fenêtre.
- **Nouvelle ligne de menu pour le moteur** : LOGICIEL / DIRECT3D / VULKAN selon la plateforme.
- **Les réglages sans effet dans le moteur choisi sont grisés, jamais cachés.**
- **Côtés de l'écran : on affiche ce qui est dessiné, sans décor ajouté.** La 3D remplit les
  côtés ; un écran fait d'une seule image 2D garde des bandes noires.
- **Page trop longue : défilement dans le style des menus** (voir l'étape 1).
- Le harnais garde le moteur logiciel en 4:3 : ses références ne changent pas.

## État actuel (analyse du 2026-10-27)

### Moteurs

- **Logiciel** (`render/ft_render_sdl.c`) : l'image 8 bits du jeu est affichée dans une zone
  4:3 de la fenêtre, avec des bandes noires. Le 320×200 est étiré comme sur un écran de 1997.
- **3D** (`render/ft_render_webgpu*.c`, wgpu-native) : trois couches dans la zone 4:3.
  1. L'image du jeu en fond.
  2. La scène 3D, tracée à la vraie résolution de la fenêtre avec la caméra du jeu
     (`build_view` : focale `scale_x`, `scale_y` et centre `center_x`, `center_y`).
  3. L'interface : les **sprites** du jeu (textes, compteurs, jauges, cadres) tracés par la
     carte graphique (`ft_render_webgpu_sprites.c`), et un **calque** pour le reste de ce que
     le jeu dessine après le décor (`build_overlay` dans `render/ft_render.c`).
- Choix actuel : réglage `engine=3d` du fichier ini, ou F11 en cours de jeu.
- Dorsal de la 3D imposé par la plateforme (`render/ft_render_webgpu.c`) :
  - Windows 64 bits : Direct3D 12 ;
  - Windows 32 bits : Vulkan, car wgpu-native n'arrive pas à créer un pipeline Direct3D 12 ;
  - Android : Vulkan.

### Résolution dans l'original

- **Les menus sont toujours en 320×200**, quelle que soit la résolution choisie :
  `ft_gfx_initialize_menu_scene_resources` (`update_frontend_sequence_frame.cpp`) remet le mode
  à 0. Le menu n'est donc pas réduit selon la résolution : il a toujours 200 lignes, d'où le
  manque de place.
- **La résolution ne sert qu'en course** (`g_graphics_mode_selection`) :
  - elle est choisie dans le menu, et aussi changée en course avec + et − du pavé numérique
    (`process_race_frame_input_and_state.c`) ;
  - elle change la mise en page de l'interface : tableau des scores, résultats
    (`race_presentation.c` : un placement pour 320×200, un autre pour 640×480 et 800×600).
- Seule image 3D des menus : la voiture qui tourne (`render_main_menu_screen.c`). Le fond des
  menus, les chargements, la vidéo d'introduction et l'écran « insérez le CD » sont des images
  2D.

### Page OPTIONS GRAPHIQUES (`g_menu_display_options_items`, 6 lignes)

| Ligne | Utile en logiciel | Utile en 3D |
|---|---|---|
| RESOLUTION (320×200, 640×480, 800×600) | oui | non |
| TAILLE D'ÉCRAN (4 tailles de vue) | oui | oui |
| MIP-MAPPING | oui | non (à vérifier) |
| POLYGONES EN PERSPECTIVE | oui | non (à vérifier) |
| TRACES DE PNEUS | oui | oui |
| FUMÉE | oui | oui |

Avec MOTEUR et FORMAT, la page passe à 8 lignes. La page OPTIONS n'avait pas la place d'une
8ᵉ ligne sous le logo ; celle-ci est à mesurer.

### Points délicats

- **Objets visibles** : le jeu choisit lui-même les objets que sa caméra voit, dans son cadre
  4:3 (`render/world/world_scene.c` : cellules de 256 unités, `view_cell_span`, `half_width`).
  Élargir l'image sans élargir ce choix ferait apparaître et disparaître des objets sur les
  côtés.
- **Interface** : sprites et calque sont placés dans les coordonnées de l'image du jeu. Pour
  coller le HUD aux bords, il faut savoir à quel bord appartient chaque morceau.
- **Écran partagé, rétroviseur** : chaque vue a son propre cadre (`viewport`) et devra suivre
  la même règle.

## Comment font les jeux modernes

- Ils dessinent à la taille de la fenêtre, sans liste de résolutions ; au mieux une « échelle de
  rendu ».
- Ils élargissent le champ de vision par les côtés (« Hor+ ») : même champ vertical qu'en 4:3,
  plus de décor à gauche et à droite, rien de rogné en haut ni en bas.
- Ils accrochent chaque élément du HUD à un bord ou à un coin, avec une marge de sécurité.
- Les écrans faits d'une image fixe (menus, vidéos) restent en 4:3 au centre.

## Étape 1 : choix du moteur dans le menu, et défilement des pages (faite)

- [x] Ligne MOTEUR (texte dans `ft_text.c`, six langues) en bas de la page OPTIONS GRAPHIQUES,
      après les lignes d'origine. Valeurs selon la plateforme (`ft_render_engine_at`) :
  - Windows 64 bits : LOGICIEL, DIRECT3D, VULKAN ;
  - Windows 32 bits, Android, Linux : LOGICIEL, VULKAN ;
  - macOS : LOGICIEL, METAL.
- [x] Réglage `engine = software | direct3d | vulkan | metal` ; `3d` donne le premier dorsal 3D
      de la plateforme, `original` le logiciel. Le harnais garde toujours le logiciel.
- [x] Changement de moteur à chaud, dans tous les cas : la fenêtre et l'affichage sont refaits
      comme par Alt+Entrée (`ft_app_change_render_engine`). Vérifié logiciel → Direct3D →
      Vulkan → logiciel (64 bits) et logiciel → Vulkan → logiciel (32 bits).
- [x] Un dorsal qui ne démarre pas : repli sur le logiciel, noté dans le journal et gardé comme
      choix.
- [x] F11 : du moteur 3D au logiciel, ou du logiciel au dernier moteur 3D choisi ; la ligne MOTEUR
      suit.
- [x] Place mesurée : les menus sont en 320 × 200 et 6 lignes tiennent sous le logo ; la page en
      a 8.
- [x] Défilement (`game/application/menu_scroll.c`) pour toute page trop haute : seules les
      lignes qui tiennent sont tracées, la partie affichée suit l'entrée choisie et garde visibles
      les lignes grisées voisines ; flèches au-dessus et au-dessous, faites du glyphe « ^ » de la
      police bleue (retourné pour le bas). Les autres pages tiennent et ne changent pas (harnais).
- [x] Nouveau scénario `menus_display_options` (défilement, FORMAT grisé en logiciel).

## Étape 2 : écran large de la scène 3D (faite)

- [x] Réglage `aspect_ratio = wide | 4:3` (`wide` par défaut), ligne FORMAT grisée en logiciel.
- [x] Chaque vue de course a son rectangle à l'écran : la même part de la largeur de la fenêtre
      que de l'image 4:3, la même hauteur. La projection est faite par rapport à ce rectangle,
      avec la focale du jeu en pixels de l'écran (« Hor+ » : plus de décor sur les côtés, rien
      d'étiré). La couleur unie du fond de la vue est prolongée sur les côtés.
- [x] Objets visibles : le jeu ne les rejette pas horizontalement (le test de 0x00448FA0 ne peut
      jamais être vrai) ; seule la fenêtre de cellules autour de la caméra les limite (disque
      d'environ 10 cellules avancé dans la direction du regard, ou carré `view_cell_span`). En
      écran large, cette fenêtre est agrandie du même facteur (`gather_wide_view_cells`). La liste
      ne sert qu'au tracé : trace de la simulation identique à la référence.
- [x] TAILLE D'ÉCRAN : la vue réduite garde le rapport de la fenêtre ; le bord noir que le jeu
      laisse autour ne la cache plus.
- [x] Écran partagé (deux vues côte à côte) : chaque vue prend sa moitié de l'écran large. Le jeu
      n'a pas de rétroviseur (l'échelle négative est le mode miroir des circuits).
- [x] Vérifié sur captures (`FT_WINDOW_SIZE`, `FT_RENDER_SCREENSHOT`) : Moosejaw Falls, Snake
      Island et Lost Ruins (mode poursuite) en 16:9, Moosejaw Falls en 21:9, vue réduite, écran
      partagé. Mouvement : 24 images consécutives (une sur quatre) de Lost Ruins en 16:9, sans
      objet qui apparaisse d'un coup sur les côtés ; reste à confirmer en jouant. L'écran de la
      console Android n'a pas pu être vu (console éteinte), seul l'APK est compilé.

## Étape 3 : HUD accroché aux bords (faite)

- [x] Inventaire : `ft_app_render_race_hud_status` place tout d'après les bords de la vue — temps
      et place à gauche ; compteur, aiguille, rapport et turbo à droite ; panneaux, feux,
      bandeau d'arrivée et messages au milieu ; progression du mode poursuite à gauche. Coins
      arrondis aux bords (`race_presentation.c`).
- [x] Le jeu marque l'accroche de chaque bloc (`ft_render_set_interface_anchor`). Les sprites
      gardent l'accroche et la vue ; un pixel du calque d'interface prend l'accroche du bloc qui
      l'a changé (comparaison de l'image à chaque changement d'accroche). L'interface est
      recomposée dans une image élargie qui couvre l'écran : aiguille et barre du turbo restent
      sur leurs cadrans, le menu de pause et les résultats restent entiers et centrés.
- [x] Écran partagé et vue réduite : chaque vue accroche son HUD à ses propres bords.

## Étape 4 : écrans en image 2D (faite)

- [x] Menus, chargements, vidéo d'introduction et écran « insérez le CD » : 4:3 au centre, bandes
      noires, sans décor ajouté.
- [x] La voiture 3D des menus reste dans l'image 4:3 du menu (seules les vues de course sont
      élargies, `ft_render_scene_begin_race_views`).
- [x] Écrans posés sur la course (résultats, menu de pause) : centrés, la course 3D remplit les
      côtés (vérifié sur captures).

## Étape 5 : résolution et réglages selon le moteur (faite)

- [x] En 3D, la course prend la mise en page 640 × 480 pour l'image du jeu (fond et interface) ;
      la scène reste tracée à la taille de la fenêtre. Trace de la simulation identique.
- [x] Ligne RESOLUTION grisée en 3D ; sa valeur est gardée pour le logiciel et dans `fun_win.btz`.
- [x] + et − du pavé numérique sans effet en 3D.
- [x] LISSAGE et POLY. PERSP. grisés en 3D : la carte graphique lit toujours la texture pleine et
      trace toujours en perspective.
- [x] Lignes grisées : libellés d'origine pour les entrées désactivées (polices `red_grey` et
      `bluegrey`), sautées par haut / bas ; une entrée choisie qui devient grisée passe à la
      suivante.

## Vérifications à chaque étape

- `tools/check.ps1` (harnais en logiciel et en 4:3, 32 et 64 bits) : références inchangées.
- Nouveau scénario de menu : lignes MOTEUR et FORMAT, lignes grisées, défilement, réglages
  écrits dans l'ini.
- Captures en 3D à l'œil : 4:3, 16:9, 21:9, écran partagé, Android (console 16:9).
- Android : l'APK se compile.

## Plus tard (hors plan)

- Marge de sécurité réglable pour le HUD (écrans de télévision).
- Échelle de rendu de la 3D (machines faibles).
- Metal sur macOS : proposé par la ligne MOTEUR, jamais essayé (pas de build macOS).
- Menus redessinés en écran large (nouveaux graphismes).
