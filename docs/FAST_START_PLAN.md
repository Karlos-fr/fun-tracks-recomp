# Plan : un lancement instantané avec le moteur 3D

But : la fenêtre s'ouvre tout de suite. Le moteur logiciel joue le logo et l'intro pendant que le
moteur 3D se prépare sur un autre fil, puis le jeu passe en 3D dès qu'il est prêt. Une barre de
progression, dans le style des menus de Fun Tracks, montre où en est la préparation.

## Constat (2 novembre 2026)

- Lancement avec le moteur 3D : environ 4 s avec Direct3D 12 (11 s avant DXC et les shaders
  compilés au premier usage), 1,9 s avec Vulkan. Pendant ce temps, aucune fenêtre.
- `ft_platform_initialize_graphics_display` (`platform/engine/graphics_backend.c`) crée la fenêtre,
  puis le rendu (`ft_render_create`), puis seulement montre la fenêtre (`ft_window_show`).
- `create_engine` (`render/ft_render_webgpu.c`) fait tout d'un bloc, sur le fil principal :
  instance, surface de la fenêtre, carte, périphérique, puis les pipelines et les shaders du
  dessin de l'image, de la scène, des sprites, des effets (`post`) et de l'objectif (`lens`).
- Changer de moteur (F11, ligne MOTEUR) passe par `recreate_display`
  (`game/application/application_main_window.c`), qui détruit et refait la fenêtre.

## Principes

- **Couche recomp seulement** : le code de 1997 ne voit rien ; il dessine son image comme avant,
  le moteur en service la montre.
- **Rien ne change sans le moteur 3D** : le moteur logiciel choisi démarre comme aujourd'hui.
- **Windows d'abord** ; Android ensuite, une fois Windows validé (sa fenêtre native vit autrement).
- **Aucune attente du fil principal** : il ne fait que lire un compteur de progression et, une fois
  la préparation finie, brancher le moteur 3D (rapide).
- **Repli sûr** : si la préparation échoue, le jeu reste en logiciel, comme le repli d'aujourd'hui.
- Essais sur la carte graphique de l'utilisateur seulement avec son accord : le blocage
  intermittent au chargement de la 3D peut revenir pendant ces essais.

## Étapes

### Étape 1 — Mesurer

- Journal du temps de chaque partie de `create_engine` : instance, surface, carte, périphérique,
  puis chaque groupe de pipelines et de shaders (image, scène, sprites, effets, objectif).
- Relevé sur Direct3D 12 et sur Vulkan, trois lancements chacun.

Fini quand : on sait quelles parties pèsent, et donc quoi déplacer sur l'autre fil.

**Fait (2026-11-02).** Journal « Moteur 3D prêt (ms) » à chaque création. Sur la GTX 1050 :

| Partie | Direct3D 12 | Vulkan |
|---|---|---|
| Instance | 0,01 à 0,17 s | 0,5 à 1,4 s |
| Carte | 0,5 à 1,2 s | moins de 0,02 s |
| Périphérique | 0,06 à 0,08 s | 0,05 à 0,35 s |
| Shaders de la scène | 1,2 à 2,4 s | 0,03 à 1,2 s (cache des pipelines) |
| Effets | 0,35 à 0,5 s | 0,01 à 0,2 s |
| Total | 2,4 à 4,3 s | 0,6 à 3 s |

`FT_RENDER_BACKEND` (direct3d, vulkan) choisit le dorsal avec `FT_RENDER_ENGINE=webgpu`.

### Étape 2 — Couper la création du moteur 3D en deux

- **Préparation**, sur un fil à part : instance, surface créée sans être configurée (la fenêtre
  reste au moteur logiciel), carte, périphérique, pipelines et shaders. Elle avance un compteur de
  progression (de 0 à 100) à chaque partie.
- **Branchement**, sur le fil principal : le moteur logiciel rend la fenêtre (son rendu SDL est
  détruit, la fenêtre gardée), la surface est configurée, l'image du jeu reprend sa taille et sa
  palette, le jeu continue en 3D.
- La création d'aujourd'hui devient préparation puis branchement à la suite, sur le même fil : F11
  et la ligne MOTEUR gardent leur chemin.

Fini quand : le moteur 3D se crée par ces deux temps sans changement visible.

**Fait (2026-11-02).** `build_engine` (`render/ft_render_webgpu.c`) fait tout, sans toucher la
fenêtre ; `ft_render_webgpu_begin_prepare` le lance sur un fil, `ft_render_webgpu_prepare_state`
donne l'étape et l'avancement ; `create_engine` reprend la préparation (attendue si besoin) ou
construit sur place ; `destroy_engine` attend le fil.

### Étape 3 — Démarrer en logiciel, passer en 3D dès que possible

- Au lancement avec le moteur 3D choisi : la fenêtre s'ouvre avec le moteur logiciel, qui joue le
  logo et l'intro ; la préparation tourne en même temps.
- Préparation finie : branchement à la fin de l'image en cours, sans refaire la fenêtre (pas de
  clignotement).
- Intro passée avant la fin de la préparation : un écran d'attente montre la progression jusqu'au
  branchement, pour que les menus ne s'ouvrent pas en 2D puis changent sous les yeux du joueur.
- Préparation manquée : message dans le journal, le jeu reste en logiciel et le réglage `engine`
  passe à `software`, comme le repli d'aujourd'hui.

Fini quand : la fenêtre paraît en moins d'une demi-seconde, et la 3D prend le relais sans
clignotement, sur Direct3D 12 et sur Vulkan.

**Fait autrement (2026-11-02).** `ft_render_create` (`render/ft_render.c`) lance la préparation au
premier rendu et démarre avec le moteur logiciel ; `finish_pending_3d`, au début de chaque
`ft_render_present`, branche le moteur 3D dès qu'il est prêt (rendu SDL détruit, fenêtre gardée,
image et palette gardées). Pas d'écran d'attente : si l'intro est passée avant, les menus s'ouvrent
en logiciel avec la barre, puis prennent leur grande image d'eux-mêmes au branchement (ils la
choisissent à chaque image selon le moteur en service). Le harnais et `FT_RENDER_ENGINE` gardent la
création d'un bloc (images identiques d'un essai à l'autre). Essais : Direct3D 12 et Vulkan, fenêtre
ouverte avant 2 s, 3D en service en 3 à 4,3 s (Direct3D 12) et 2,9 s (Vulkan).

### Étape 4 — Barre de progression

- Capsule de menu en bas de l'image, dessinée comme les curseurs d'ATMOSPHÈRE
  (`ft_menu_pills_add_slider`) : piste sombre, remplissage clair, texte PRÉPARATION 3D à côté (six
  langues).
- Montrée par-dessus le logo et l'intro tant que la préparation tourne, et sur l'écran d'attente.
- Elle avance selon le compteur de l'étape 2, pondéré par les temps mesurés à l'étape 1.

Fini quand : la barre avance régulièrement et disparaît au branchement.

**Fait (2026-11-02).** `draw_progress_bar` (`render/ft_render.c`) pose la capsule en couleurs
vraies sur l'image (la palette du moment est celle de l'intro) : contour sombre, piste bleue,
remplissage jaune éclairé par le haut, bords arrondis ; avancement pondéré par les mesures (carte
35 %, scène 85 %). Au-dessus, le libellé PREPARATION 3D (six langues, `FT_TEXT_PREPARING_3D`) :
`make_preparing_3d_label` (`game/application/game_lifecycle_graphics.c`) l'écrit, une fois les
polices et les capsules (MenuBkg.dat) chargées, comme une valeur des menus (`menu_pills`, police
et capsule bleues) dans une image à part, convertie par les couleurs du système (SYS.COL) ;
`ft_render_set_progress_label` la donne au rendu. Barre et libellé sont composés dans une image à part (`draw_progress_widget`) que le
moteur logiciel pose par-dessus l'image du jeu dans son affichage de 640 × 480 (`ft_render_sdl_set_widget`) :
posés dans l'image de l'intro (320 × 200), ils étaient agrandis deux fois et pixélisés.

### Étape 5 — Android

- Même démarrage, si la fenêtre native d'Android permet de garder le rendu SDL puis de brancher la
  surface 3D sans la refaire ; sinon, préparation sur l'autre fil et branchement au premier écran
  noir de l'intro.

Fini quand : même gain sur la console Android, sans écran noir plus long qu'aujourd'hui.

## Hors du plan

- F11 et la ligne MOTEUR du menu gardent leur bascule d'aujourd'hui, qui refait la fenêtre.
- Le blocage intermittent de la carte graphique au chargement de la 3D a son propre suivi.
