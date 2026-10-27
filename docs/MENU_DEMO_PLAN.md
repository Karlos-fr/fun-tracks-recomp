# Plan : course en direct en fond des menus

Objectif : remplacer le fond animé des menus (un enregistrement) par une vraie course sur le
circuit Canada (Moosejaw Falls), conduite par l'IA du jeu, filmée par des plans de caméra qui
changent comme dans la démo d'origine. Les menus et les crédits restent dessinés par-dessus.

## Décisions (2026-10-27)

- **Une vraie course, pas une copie de l'enregistrement.** Les plans ressemblent à ceux de la
  démo, sans chercher l'exactitude.
- **Le circuit tel quel** : chargé par le code normal des courses, sans modifier ses objets.
- **Toutes les voitures conduites par l'IA du jeu**, comme la commande `autopilot` du harnais.
- **Pas de HUD** ni rien de ce qui appartient au joueur (voir l'étape 1).
- **Les crédits de l'équipe restent**, affichés par-dessus la course comme aujourd'hui.
- **Pas de bidouille** : un état « course de démo » clair, des conditions lisibles, un module à
  part pour les plans ; aucun code d'origine détourné en douce.
- **Un « contexte de monde »** pour faire cohabiter la course de démo et l'aperçu des voitures
  (étape 3), plutôt que des sauvegardes de variables éparpillées ou une démo en pause.
- **Seulement en 3D** (Direct3D 12 ou Vulkan). Le moteur logiciel garde le fond d'origine (voir
  « Palette »). Le harnais reste en logiciel : ses références ne changent pas.

## État actuel (analyse du 2026-10-27)

### Le fond d'aujourd'hui

- Ce n'est pas une vidéo : `baltazar/data/test.pfm` contient, pour chaque image, les triangles
  déjà projetés en 320×200 (blocs LI), et `baltazar/data/default.psq` les découpe en 24 plans
  (1 124 images, environ 17 par seconde, boucle d'environ 66 s).
- Dessin : `ft_app_advance_and_submit_software_render_frame`
  (`game/application/render_main_menu_screen.c`), qui avance d'une image du plan en cours et
  soumet les triangles de `ft_app_build_software_render_command_stream_by_index`
  (`script_player_runtime.cpp`).
- Ressources : textures et ombres du Canada recalculées dans la palette du menu
  (`menu_canada_resources.cpp`).

### Les crédits

- Textes du menu (`g_menu_credits_names`, `g_menu_credits_phases` dans `menu_text_tables.c`),
  dessinés par `render_main_menu_screen.c`.
- Ils dépendent seulement du temps `g_menu_credits_time` (`update_frontend_sequence_frame.cpp`) :
  après un moment sans toucher aux touches, le menu s'efface et les crédits défilent par phases,
  en boucle ; une touche les arrête (`process_main_menu_input_and_state.cpp`).
- Ils ne lisent rien du fond : ils marchent tels quels au-dessus d'une course.

### Conduite par l'IA

- Le harnais le fait déjà : `game/application/race_loading.c`
  (`ft_app_configure_race_participant_vehicles`) met `control_type = 1` sur la voiture du joueur
  quand `ft_harness_is_autopilot()` ; le scénario `snake_island` court une course entière ainsi.
- `driver_kind` (`game/simulation/car.h`) : 0 joueur, 1 ordinateur, 2 joueur distant.

### Caméras existantes (`ft_app_render_race_frame`, `race_presentation.c`)

- Caméra de poursuite et vue arrière de chaque voiture (`FtSimCarCamera`).
- Vue de dessus (code de triche `g_keyboard_cheat_toggle_flags[5]`).
- 3 caméras fixes par circuit, utilisées en fin de course (`FT_FRAME_CAMERA(track * 3 + n)`),
  avec un léger balancement.
- Choix de la voiture suivie : `ft_app_update_observed_car_selection`.

### Points délicats

- **Un seul monde à la fois.** Le menu et la course créent chacun leur monde par la même
  fonction, `ft_scene_initialize_world_memory_pools` (`render/world/world_scene.c`), appelée
  dans `update_frontend_sequence_frame.cpp` et `race_world_initialization.c` : chaque appel
  remplace les globales du monde précédent (réserves d'objets, état de la caméra…). L'aperçu
  des voitures des menus (`ft_app_render_menu_world_object_preview`) dessine avec ces mêmes
  globales (`g_world_record_pool_base`, `g_game_main_render_state_address`,
  `g_gfx_active_level_shadow_data`). Course de démo et aperçu ne peuvent pas cohabiter tels
  quels : voir l'étape 3 (contexte de monde).
- **Le moteur 3D n'est pas en cause** : il dessine déjà plusieurs vues dans une image (écran
  partagé, voitures de l'aperçu). Le blocage est seulement dans la préparation des triangles
  par le code d'origine.
- **Palette.** En logiciel, le menu n'a qu'une palette de 256 couleurs ; une course dessinée en
  logiciel utilise celle du circuit : ses couleurs seraient fausses sous le menu. L'original
  avait recalculé les textures pour cette raison. En 3D, la scène est en vraies couleurs avec
  sa propre palette : le problème disparaît.
- **Enregistrements.** Une course normale écrit records, temps et fantômes : la démo ne doit
  rien écrire.
- **Chargement.** Charger le circuit prend un peu de temps, au lancement et à chaque retour au
  menu : à mesurer.

## Étape 1 : la course de démo, lancée seule

- Un état « course de démo » (`g_race_is_demo` ou un nom équivalent, dans le module de la
  session de course), mis avant le chargement.
- Chargement normal du circuit Canada, 4 voitures, toutes en `control_type = 1`. La commande
  `autopilot` du harnais passe par le même chemin, au lieu de son test à part.
- Ce que la démo coupe, par des conditions sur cet état :
  - HUD, compte à rebours, messages (« RECORD »…), menu pause, écran de résultats ;
  - toute écriture : records, temps, fantômes, réglages ;
  - bruits de moteur et effets sonores de la course (la musique du menu continue).
- Fin de course : on relance depuis la grille quand la première voiture a fini, ou après un
  nombre de tours fixé.
- Essai : lancer cette course seule (commande du harnais `demo`, par exemple) et vérifier
  qu'elle tourne en boucle sans rien écrire.

## Étape 2 : le réalisateur

- Nouveau module `game/application/menu_demo_director.c/.h` : il choisit à chaque image la
  caméra de la vue de course.
- Un plan dure 3 à 6 s, puis coupe franche vers le suivant. Genres de plans :
  - caméra fixe au bord de la piste qui suit la voiture qui passe ;
  - poursuite basse derrière une voiture ;
  - vue de dessus ;
  - changement de voiture suivie (la première, ou deux voitures proches).
- Les caméras de bord de piste : une liste de positions écrite à la main, inspirée des plans de
  la démo d'origine ; on passe à la caméra suivante quand la voiture suivie s'éloigne.
- Le choix des plans dépend seulement du temps et de la course : même suite d'images à chaque
  lancement (utile pour les essais).
- Essai : captures de la course de démo seule, plans variés, aucune caméra dans le décor.

## Étape 3 : le contexte de monde

Plusieurs mondes de dessin en mémoire, un seul actif à la fois, comme le « contexte courant »
d'OpenGL ou de Lua. Le code d'origine n'est pas modifié : il lit toujours ses globales, qui
désignent le monde actif.

- Nouveau module `render/world/world_context.c/.h` :
  - une structure qui porte toutes les globales créées par
    `ft_scene_initialize_world_memory_pools`, plus celles que le dessin d'un monde lit en
    dehors (ombres du niveau, palette de la vue…) ;
  - créer un monde (la fonction existante, appelée pour remplir une structure), l'activer, le
    libérer.
- La liste de ces globales vit **uniquement** dans ce module, avec un renvoi à la fonction
  d'origine. Pas de sauvegarde et de remise de variables une à une ailleurs dans le code.
- Recensement d'abord : toutes les écritures de ces globales, et tout ce que lisent la course
  et l'aperçu. L'aperçu ne doit lire aucune donnée de la course (voitures, piste).
- Limite voulue : le contexte couvre le **dessin**. La simulation (voitures, IA, piste, objets
  animés, chronos) reste unique : une seule course simulée à la fois, ce qui suffit ici.
- Deux mondes dans les menus : celui de la course de démo et celui de l'aperçu des voitures.
- Essai dédié : l'aperçu des voitures dessiné **avec** et **sans** la démo derrière donne
  exactement les mêmes images de voitures. Une globale oubliée dans le contexte se voit ici.

## Étape 4 : la course en fond des menus

- En 3D, la boucle du menu remplace l'appel à `ft_app_advance_and_submit_software_render_frame`
  par : activer le monde de la démo, avancer la course d'un pas et la dessiner avec la caméra
  du réalisateur ; activer le monde de l'aperçu pour les pages qui montrent les voitures ;
  puis dessiner le menu par-dessus. Le moteur 3D reçoit toutes ces vues dans la même image.
  Une seule boucle : la course devient le fond du menu.
- Le menu est posé comme le HUD d'une course : ses pixels de fond sont transparents. En écran
  large, la course remplit tout l'écran ; le menu reste au centre en 4:3.
- Palette par vue dans le moteur 3D : la course avec la palette du circuit, les voitures de
  l'aperçu et le menu avec celle du menu.
- Les crédits s'affichent par-dessus, sans changement.

## Étape 5 : passage au jeu et retours au menu

- Lancer une vraie course : libérer la course de démo, puis chargement normal.
- Retour au menu : recharger la course de démo ; pendant ce chargement, le fond d'origine.
- Passage du logiciel à la 3D (F11 ou menu) dans les menus : la course de démo démarre ou
  s'arrête, et le fond d'origine prend le relais en logiciel.
- Intro (vidéos CDP) : inchangée ; la course de démo se charge après.

## Vérifications à chaque étape

- `tools/check.ps1` passe (32 et 64 bits) : harnais en logiciel, donc références inchangées.
- Traces de simulation des scénarios existants identiques aux références.
- Captures en 3D (4:3, 16:9, 21:9) : menus, crédits, changements de plan.
- Aucun fichier écrit pendant la démo (records, ini, fantômes).
- Android : APK construit ; essai sur la console quand elle est disponible.

## Plus tard (hors plan)

- Autres circuits en fond, au hasard.
- Plusieurs courses simulées à la fois : étendre le contexte à toute la simulation (des
  centaines de globales) ; seulement si un vrai besoin apparaît.
- Écran partagé à 3 ou 4 joueurs : un seul monde, une caméra par joueur ; l'original est écrit
  pour deux (caméra secondaire, découpage, touches, HUD). Sans lien avec le contexte de monde.
- Démo aussi en logiciel, avec des couleurs ramenées dans la palette du menu.
