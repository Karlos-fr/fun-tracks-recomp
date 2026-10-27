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
- Choix actuel : réglage `moteur = 3d` du fichier ini, ou F11 en cours de jeu.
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

## Étape 1 : choix du moteur dans le menu, et défilement des pages

- [ ] Nouvelle ligne MOTEUR (texte à traduire dans `ft_text.c`) dans la page OPTIONS
      GRAPHIQUES. Valeurs selon la plateforme :
  - Windows 64 bits : LOGICIEL, DIRECT3D, VULKAN ;
  - Windows 32 bits : LOGICIEL, VULKAN ;
  - Android : LOGICIEL, VULKAN.
- [ ] Réglage `moteur = logiciel | direct3d | vulkan` dans le fichier ini. L'ancienne valeur
      `3d` donne le dorsal par défaut de la plateforme, `origine` donne le moteur logiciel.
- [ ] Passage logiciel ↔ 3D immédiat, comme F11 aujourd'hui. Passage Direct3D ↔ Vulkan :
      recréer l'instance et le périphérique WebGPU à chaud si c'est simple, sinon au prochain
      lancement, avec un message.
- [ ] Si un dorsal ne démarre pas, revenir au moteur logiciel et le noter dans le journal.
- [ ] F11 reste un raccourci logiciel ↔ 3D.
- [ ] Mesurer la place de la page OPTIONS GRAPHIQUES à 8 lignes (MOTEUR et FORMAT compris), en
      320×200.
- [ ] Si elle manque : **défilement dans le style des menus**, pour toute page trop longue.
  - On n'affiche que les lignes qui tiennent ; la page suit la ligne choisie.
  - Deux flèches dans la police des menus, en haut et en bas, indiquent qu'il y a d'autres
    lignes. Ce sont des glyphes existants, pas un nouveau graphisme.
  - Lignes coupées au bord de la zone, sans déborder sur le titre ni sur le logo.
  - Une page qui tient garde exactement son affichage d'origine : références du harnais
    inchangées.

## Étape 2 : écran large de la scène 3D

- [ ] Réglage `format = large | 4:3` (`large` par défaut), et ligne FORMAT dans la page OPTIONS
      GRAPHIQUES, grisée en logiciel.
- [ ] La zone de la course prend toute la fenêtre. La focale verticale ne change pas. Le cadre
      horizontal s'élargit : `center_x` et la largeur de l'image passent au rapport de la
      fenêtre dans `build_view`.
- [ ] Lire et documenter le choix des objets visibles (`world_scene.c`), puis l'élargir au
      cadre réel. C'est un ajout de la recomp, comme le moteur 3D : le moteur logiciel garde
      le choix d'origine.
- [ ] TAILLE D'ÉCRAN : la vue réduite garde le rapport de la fenêtre.
- [ ] Écran partagé : chaque vue s'élargit avec la fenêtre. Rétroviseur : même règle.
- [ ] Vérifier à l'œil sur plusieurs circuits, en 16:9 et en 21:9 (fenêtre redimensionnée).
      Aucun objet ne doit apparaître brusquement sur les côtés.

## Étape 3 : HUD accroché aux bords

- [ ] Inventaire du HUD de course (`race_presentation.c` et ses appelants) : temps, tours,
      position, jauges, compteur, messages, tableau des scores. Pour chaque bloc : gauche,
      droite ou centre.
- [ ] Marquer le bord au moment où le jeu dessine chaque bloc (ajout de la recomp, par
      exemple `ft_render_set_interface_anchor`). Le moteur 3D décale alors les sprites du bloc
      et la partie correspondante du calque. Pas de règle devinée d'après la position à
      l'écran : un texte centré pourrait tomber du mauvais côté.
- [ ] Marge de sécurité réglable plus tard (écrans de télévision).
- [ ] Écran partagé : chaque vue accroche son HUD à ses propres bords.

## Étape 4 : écrans en image 2D

- [ ] Menus, chargements, vidéo d'introduction et écran « insérez le CD » restent en 4:3 au
      centre, avec des bandes noires sur les côtés, comme aujourd'hui. Aucun décor ajouté.
- [ ] La voiture 3D des menus reste dans la zone 4:3 de l'image du menu.
- [ ] Écrans posés sur la course (résultats, tableau des scores) : la course en 3D continue de
      remplir les côtés ; leurs cadres suivent l'étape 3.

## Étape 5 : résolution et réglages selon le moteur

- [ ] En 3D, la course utilise un seul mode pour l'image 2D du jeu : 640×480, la mise en page
      d'interface prévue pour les grandes résolutions. La 3D reste tracée à la taille de la
      fenêtre.
- [ ] Ligne RESOLUTION **grisée** en 3D. Elle garde sa valeur pour le retour au logiciel, et
      `fun_win.btz` garde la résolution choisie.
- [ ] + et − du pavé numérique sans effet en 3D.
- [ ] MIP-MAPPING et POLYGONES EN PERSPECTIVE : vérifier leur effet en 3D, puis les griser
      s'ils n'en ont pas.
- [ ] Ligne grisée : affichée dans une teinte plus sombre, et sautée par haut / bas. La teinte
      est à choisir parmi les polices des menus ou par la table de couleurs du menu, sans
      nouveau graphisme.

## Vérifications à chaque étape

- `tools/check.ps1` (harnais en logiciel et en 4:3, 32 et 64 bits) : références inchangées.
- Nouveau scénario de menu : lignes MOTEUR et FORMAT, lignes grisées, défilement, réglages
  écrits dans l'ini.
- Captures en 3D à l'œil : 4:3, 16:9, 21:9, écran partagé, Android (console 16:9).
- Android : l'APK se compile.

## Plus tard (hors plan)

- Échelle de rendu de la 3D (machines faibles).
- Metal sur macOS.
- Menus redessinés en écran large (nouveaux graphismes).
