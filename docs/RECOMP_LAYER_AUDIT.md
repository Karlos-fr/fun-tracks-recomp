# Audit de la couche recomp

État au 2026-10-28, après les corrections du rapport de test de la 0.2.0 (commits 1517e13, b94db0d).
Audit seul : rien n'est modifié. Il prépare le plan de la refonte « B » : remettre à plat tout ce que la
recomp a ajouté autour du jeu décompilé (rendu 3D, interface, écran large, effets, démo, plateforme),
sans réécrire le jeu lui-même.

## En bref

Le jeu décompilé dessine toujours comme en 1997 : une image 8 bits, plus des listes de faces pour son
rastériseur logiciel. La couche recomp **se branche après coup** sur ce dessin et **devine** ce qu'elle
doit en faire :

- la scène 3D est reconstruite à partir de **pointeurs bruts** vers la mémoire du jeu, reconnus par leur
  adresse, de taille et de durée de vie inconnues ;
- l'interface (HUD, menus, textes) est **déduite des pixels** de l'image 8 bits : un pixel resté égal au
  fond de la vue devient transparent ;
- l'écran large **suit les pixels changés** entre des appels d'accroche glissés dans le code du jeu ;
- les effets du jeu (cercle d'ouverture, ondulation des menus, menu pause) sont dessinés dans l'image
  4:3 et rattrapés au cas par cas sur les côtés ;
- la course de démo des menus **échange des variables globales** du jeu à chaque image.

Chaque bug du test de la 0.2.0 sur le rendu est un cas où une de ces déductions se trompe, et chaque
correction a ajouté une règle. Le jeu, lui, n'est pas en cause : sa simulation et son dessin logiciel
sont vérifiés image par image contre l'original par le harnais.

## 1. Carte de la couche recomp

| Domaine | Fichiers | Lignes | Rôle |
|---|---|---|---|
| Façade du rendu | `render/ft_render.c/.h`, `ft_render_engine.h` | ≈ 1 140 | image 8 bits, palette, choix du moteur, calque d'interface, écran large, effets rattrapés |
| Description de la scène | `render/ft_render_scene.c/.h` | ≈ 490 | vues, caméras, objets, tables, sprites d'interface, accroches |
| Moteur WebGPU | `render/ft_render_webgpu.c`, `ft_render_webgpu_scene.c`, `ft_render_webgpu_sprites.c` | ≈ 3 030 | surface, scène 3D, sprites d'interface, captures, caches |
| Moteur SDL | `render/ft_render_sdl.c` | ≈ 100 | image logicielle seule |
| Contexte de monde | `render/world/world_context.c` | ≈ 100 | range et remet les globales de dessin (course de démo) |
| Démo des menus | `game/application/menu_demo.c`, `menu_demo_director.c` | ≈ 650 | course IA en fond, caméras |
| Menus ajoutés | `menu_scroll.c`, `menu_captions.c`, `game/text/ft_text.c`, `ft_language.c` | ≈ 3 260 | défilement, six langues, nouvelles lignes |
| Plateforme | `platform/*.c` | ≈ 3 300 | fenêtre, entrées, son, musique, fichiers, réglages, temps, maths |
| Émulation de DirectX | `platform/engine/*` | — | traduction d'origine de la couche DirectX du jeu, branchée sur la plateforme |

Coutures dans le code décompilé : 18 sortes d'appels vers la couche de rendu, répartis dans 9 fichiers
(dont 13 appels d'accroche d'écran large), et des marques « Recomp » dans 36 fichiers ; les plus chargés
sont `race_loading.c` (10, surtout la course de démo), `update_and_render_main_menu.c` (9),
`world_scene.c` (8) et `race_presentation.c` (8).

## 2. Comment une image est faite aujourd'hui (mode 3D)

1. Le jeu dessine son image 8 bits comme en 1997 ; en mode 3D, il ne dessine du décor que le fond d'une
   seule couleur.
2. Avant sa projection, `world_scene.c` donne à `ft_render_scene` la caméra et les objets visibles
   (pointeurs vers maillages, pages de texture, tables).
3. Après le décor d'une vue, `ft_render_mark_world_image` garde une copie de l'image : tout ce qui
   change ensuite sera de l'interface.
4. Les sprites copiés ensuite dans cette image sont détournés vers le moteur GPU (`queue_interface_sprite`) ;
   le reste de l'interface (textes du menu pause, compositions, effets) reste dans l'image.
5. Au moment d'afficher, `ft_render.c` construit le calque d'interface : chaque pixel différent du fond
   gardé est opaque, chaque pixel égal est transparent ; en écran large, le noir devient transparent aussi
   (sauf dans les menus posés sur la démo, et sauf les pixels marqués par une composition) ; les pixels
   sont décalés selon l'accroche de la période où ils ont changé ; les côtés suivent la bande du cercle.
6. Le moteur WebGPU dessine : image entière, scène 3D (vues de course), calque, sprites, puis les vues
   hors course (aperçu des voitures) par-dessus.

## 3. Constats par domaine

### 3.1 Ressources lues par adresse

| Lecture | Où | Clé | Vidé quand | Coût par image |
|---|---|---|---|---|
| Maillages | `find_mesh`, `convert_mesh`, `hash_mesh` | adresse + empreinte + jeu de textures | à 0x00446D60 (`ft_render_forget_world`, b94db0d) et à la destruction | empreinte de chaque objet visible (≤ 1500) ; nouveau tampon pour tout maillage réécrit (roues braquées, ombres) |
| Jeux de pages de texture | `find_texture_set`, `upload_texture_set` | adresse arrondie à 64 Ko | idem | toutes les pages des objets renvoyées (eau animée) |
| Tables de couleurs des vues | `update_materials` | 3 adresses + empreinte de leurs 64 Ko + palette | jamais | 3 × 64 Ko lus par vue |
| Pages d'images de l'interface | `find_page`, `upload_page` | adresse arrondie à 64 Ko | **jamais** (64 places) | 64 Ko par page utilisée |
| Tables de l'interface | `find_table`, `hash_table` | adresse arrondie à 64 Ko | **jamais** (8 places) | 64 Ko par table utilisée |

Où le jeu charge et libère ces données :

| Données | Chargement | Libération |
|---|---|---|
| Maillages, textures, tables de couleurs, voitures, roues, ombres d'une course | arène de la course (`g_race_memory_arena`, `race_loading.c` l. 345 ; `session_asset_loading.c` ; `race_world_initialization.c` ; `race_cars_and_wheels.c`) | `ft_app_reload_session_resources` (0x00420860, `race_session.c` l. 290), à chaque fin de course, championnat compris |
| Réserves de la scène (objets spatiaux) | 0x00446A00 | 0x00446D60, appelée juste avant la libération de l'arène, et à la fermeture des menus |
| Course de démo | même code, même arène globale | `ft_menu_demo_stop` |
| Voiture de l'aperçu, table et images des menus | `menu_canada_resources.cpp`, `update_frontend_sequence_frame.cpp` l. 131, `initialize_menu_resources_and_state.cpp` | fermeture des menus (`update_frontend_sequence_frame.cpp` l. 647-654) |
| Images et polices de l'interface | recopiées dans les pages du registre d'images (0x00461660), sauf au-delà de 256 pixels | page libérée quand elle se vide (0x004619E0) |

Les arènes sont des listes de `malloc` libérées par `free` (`platform/engine/memory_resource_management.c`) :
les mêmes adresses reviennent souvent avec d'autres contenus. Les globales qui pointent vers les tables
d'une course **ne sont pas remises à zéro** à sa libération.

### 3.2 Interface déduite des pixels

- Règle de base : pixel égal au fond gardé = transparent. Une interface qui emploie la couleur du fond
  devient trouée (lettres du menu pause sur Snake Island, corrigé par un masque des compositions).
- Règle du noir en écran large, avec ses exceptions (menus sur la démo, compositions).
- Les sprites détournés vers le GPU et le reste de l'interface dans l'image suivent deux chemins ;
  le GPU lisait une rangée voisine (trait au-dessus de « TOTAL TIME », corrigé).
- Rien ne dit au rendu ce qu'est un élément d'interface : il le reconstruit à chaque image.

### 3.3 Écran large

- Vue élargie par une fenêtre de cellules agrandie dans `world_scene.c`.
- Accroche de l'interface par **périodes** : les pixels changés entre deux appels prennent l'accroche
  courante. Un effet dessiné sans remettre l'accroche hérite de celle de l'interface (cercle décalé à
  droite, corrigé).
- Côtés gérés au cas par cas : fond prolongé (fill), coins arrondis, bande du cercle, ondulation des menus
  sur fond noir, menus réduits par `ft_render_set_image_scale`.

### 3.4 Effets du jeu

Cercle d'ouverture et de fermeture (0x004382F0), ondulation des menus, menu pause et questions, fondus de
palette : tous sont des écritures dans l'image 8 bits ou dans la palette. Chaque effet a demandé sa règle
pour l'écran large ou pour la scène 3D.

### 3.5 Course de démo des menus

- Deux mondes vivent ensemble en échangeant des globales du jeu à chaque image (`world_context.c`,
  `enter_demo_world` / `leave_demo_world`), plus la palette redirigée.
- Dix conditions `g_race_is_demo` dans `race_loading.c` pour sauter l'écran de chargement, le son, le
  HUD, le CD, le fantôme.
- Le monde des menus garde des pointeurs de tables de la course précédente (§ 4).

### 3.6 Moteurs et plateforme

- Deux moteurs derrière une petite table de fonctions (`FtRenderEngine`) ; le moteur WebGPU affiche aussi
  l'image logicielle seule.
- Le harnais de test est consulté dans sept modules (`ft_audio`, `ft_input`, `ft_music`, `ft_time`,
  `ft_render`, `ft_render_webgpu`, `menu_demo`) : chacun a sa branche « sous le harnais ».
- La plateforme (fenêtre, entrées, son, fichiers, réglages) est simple et a peu servi de source de bugs.
  L'émulation de DirectX de `platform/engine/` vient de la décompilation et sert le jeu tel quel.

### 3.7 Coût par image (CPU)

Empreintes de maillages et de tables (plusieurs centaines de Ko lus), pages renvoyées, calque construit
pixel par pixel (et une seconde fois en écran large), conversion par la palette de toute l'image.

## 4. Plantage intermittent : cause trouvée

- Une partie sur une trentaine en enchaînant « course, QUIT, nouvelle course » : violation d'accès en
  lecture au retour dans les menus.
- Pile avec symboles (série du 2026-10-28) : `ft_render_present` → `ft_render_webgpu_scene_prepare` →
  boucle d'empreinte de `update_materials` (FNV-1a sur 64 Ko). Le code désassemblé lit les trois tables
  de la vue (`translucent`, `overlay`, `color_blend`) et plante en lisant l'une d'elles.
- Explication : dans les menus, la vue de l'aperçu des voitures reçoit les tables pointées par les
  globales du monde (`g_world_transparent_overlay_table`, `g_race_world_render_data`,
  `g_world_color_blend_table`). Après une course, elles pointent encore dans l'arène libérée. Le jeu de
  1997 ne lit pas ces tables pour l'aperçu ; le moteur 3D les lit en entier, et plante quand la mémoire a
  été rendue au système.
- C'est le défaut de fond de § 3.1 : le moteur lit des données dont il ne connaît ni la taille ni la durée
  de vie.

## 5. Ce qui est sain et se garde

- Le jeu décompilé, sa simulation, son moteur logiciel, et le harnais qui les vérifie.
- Les shaders et le tracé 3D lui-même : projection du jeu, règles de profondeur d'origine (faces proches,
  sprites, objets mobiles), mélanges ajustés, palettes par vue.
- La plateforme SDL3, les six langues, le défilement des menus.

## 6. Orientation pour le plan (à décider)

- **Ressources déclarées** : les chargeurs déclarent ce que le rendu lira (maillage, jeu de pages, table,
  page d'images), avec sa taille ; fin de vie déclarée à la vraie libération (arène, menus, registre).
- **Liste de dessin explicite** par image : vues 3D, éléments d'interface (sprite, texte, composition,
  rectangle) avec leur accroche donnée explicitement, effets plein écran (cercle, ondulation, fondu)
  comme commandes que le rendu applique à toute la largeur. Le calque ne serait plus deviné des pixels.
- **Mondes séparés** : la course de démo comme un monde à part entière, sans échange de globales.
- **Harnais branché à un seul endroit** : sources de temps, d'entrées et de son remplaçables, au lieu
  d'une branche dans chaque module.
- Le moteur logiciel reste celui de 1997 ; le harnais vérifie à chaque étape que le jeu ne change pas.

## 7. État après la refonte (2026-10-28)

Plan réalisé : [RECOMP_LAYER_PLAN.md](RECOMP_LAYER_PLAN.md), étapes 0 à 6 (commits 471239b à la fin du
plan). Constat par constat :

- **3.1 Ressources** : le jeu déclare ce que le rendu lit (`render/ft_render_resources.h` : maillages,
  pages de texture, tables, pages d'images, avec taille et propriétaire) et le libère avec sa mémoire.
  Le rendu ne lit plus rien hors d'une zone déclarée ; ses caches sont rangés par zone et vidés avec
  elle. Seuls les blocs que le jeu réécrit (eau, voitures) gardent une empreinte par image.
- **3.2 Interface** : un masque de couverture, rempli par ce que l'interface écrit (compositions,
  aplats du rastériseur retracés dans le masque) ; plus de comparaison au fond ni de règle du noir.
- **3.3 Écran large** : l'accroche est rangée dans le masque au moment du dessin ; plus de suivi des
  pixels changés.
- **3.4 Effets** : cercle d'ouverture et ondulation des menus sont un seul effet
  (`ft_render_effect_shade_row`) appliqué par le rendu à tout l'écran.
- **3.5 Démo** : un profil de chargement (`race_load_profile.h`) remplace `g_race_is_demo` ; le monde
  d'une course libérée est vidé (`ft_world_context_clear`).
- **3.6 Harnais** : branché au démarrage par `tests/harness/harness_install.c` ; la plateforme et le
  rendu ne le connaissent plus.
- **3.7 Coût** : scénarios 3D complets (chargements compris, harnais sans attente de l'écran) :
  Tokyo 15,4 s → 12,1 s, Snake Island 11,9 s → 9,6 s, soit environ 20 % de moins (médianes de trois
  essais, Windows 32 bits).
- **4. Plantage** : 100 enchaînements « course, QUIT, course » sans plantage après l'étape 1, puis 20 à
  40 à chaque étape. Un arrêt isolé (1 sur 20) a été vu une fois à l'étape 3 sans journal ; il n'est pas
  revenu en 100 enchaînements depuis.
- Le jeu décompilé ne change pas : `tools/check.ps1` (traces 32 et 64 bits) passe à chaque étape.

