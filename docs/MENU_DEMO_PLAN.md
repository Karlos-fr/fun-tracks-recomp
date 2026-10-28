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

## Étape 1 : la course de démo (faite)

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

Réalisation :

- (Depuis l'étape 4 de [RECOMP_LAYER_PLAN.md](RECOMP_LAYER_PLAN.md), `g_race_is_demo` est remplacé
  par le profil de chargement `game/application/race_load_profile.h`.)
- `game/application/menu_demo.c/.h` : `g_race_is_demo` vaut 1 pendant le chargement et les pas de
  la course de démo. Le chargement est celui des courses (`ft_app_initialize_race_session_memory_and_load_level`,
  `ft_app_initialize_world_assets_with_progress`, `ft_app_load_level_surface`), avec des conditions
  dans `race_loading.c` : ni écran de chargement, ni changement d'affichage, ni son, ni CD, ni HUD
  (polices, images, ressources du tableau de bord), ni fantôme.
- Réglages (`ft_menu_demo_configure_settings`) : ceux des menus (`fun_win.btz` n'existe pas avant
  le premier départ), puis course unique sur le Canada, **six voitures** de l'IA en niveau pro,
  sans fantôme, effets sonores à 0, sans mip-mapping, image de 320 × 200 (projection des caméras
  des voitures).
- La commande `autopilot` du harnais passe maintenant par le même chemin : elle change le réglage
  lu (`participant_controls[0]`) au lieu de corriger le participant dans la boucle.
- Un pas de la course (`step_race`) reprend celui de `ft_app_run_game_frame` sans entrées, réseau,
  son, fantôme ni présentation. Le HUD, la pause et les résultats n'ont pas besoin d'être coupés :
  la démo n'appelle ni le tracé d'une image de course ni le traitement des touches de course.
  Rien n'est écrit : les records et réglages ne s'écrivent qu'aux résultats et en fin de course.
- Fin de course : les voitures s'arrêtent après l'arrivée ; quand toutes ont fini, ou la première
  depuis 10 s, la démo est libérée et rechargée. Le chargement prend une vingtaine de
  millisecondes : il ne se voit pas.
- Essai : la démo est essayée directement dans les menus, sous le harnais en 3D
  (`FT_RENDER_ENGINE=webgpu FT_RENDER_3D=1`) : une commande à part n'apportait rien.

## Étape 2 : le réalisateur (faite)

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

Réalisation (`game/application/menu_demo_director.c/.h`) :

- Repères mesurés sur la caméra de poursuite d'une vraie course : y monte, une voiture de cap h
  avance selon (cos h, sin h), une caméra regarde au cap 900 - h (dixièmes de degré) et son
  inclinaison descend sous l'horizontale ; la route passe à l'opposé du y de ses objets de piste.
- Plans, dans une suite fixe reprise en boucle : **grue** au-dessus de la route devant la voiture,
  qui la regarde passer (le premier plan filme la grille et le départ) ; **travelling avant** en
  surplomb ; **vue plongeante** ; **orbite** lente autour de la voiture ; **poursuite** du jeu.
  Voiture filmée : la tête de course, une bagarre ou une voiture au hasard (hasard à graine fixe).
- Écart au plan : pas de liste de caméras écrite à la main. Les caméras basses au bord de la
  route finissaient dans les falaises et montraient le bout du décor ; comme dans la démo
  d'origine, toutes filment d'assez haut (inclinaison d'au moins 32°), placées d'après les
  segments de piste. Les trois caméras fixes de fin de course, trop basses, ne servent pas.
- Au-delà des falaises, le décor du circuit s'arrête : le fond y prend la couleur 85 de la palette
  du Canada, proche de ses forêts lointaines.

## Étape 3 : le contexte de monde (faite)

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
  animés, chronos) reste unique : une seule course simulée à la fois. Plusieurs courses
  simulées en même temps ne sont pas prévues (décision du 2026-10-27).
- Deux mondes dans les menus : celui de la course de démo et celui de l'aperçu des voitures.
- Essai dédié : l'aperçu des voitures dessiné **avec** et **sans** la démo derrière donne
  exactement les mêmes images de voitures. Une globale oubliée dans le contexte se voit ici.

Réalisation :

- `FtWorldContext` (`render/world/world_context.h`) : réserves et allocations du monde, grille
  spatiale (`g_world_spatial_grid_height`, auparavant statique, devient une globale), état du
  rendu, tables de couleurs du dessin, filtre des objets et palette de la scène
  (`g_world_scene_palette`, nouvelle). `ft_world_context_store` range le monde actif et laisse un
  monde vide ; `ft_world_context_restore` en remet un.
- La démo entre dans son monde pour se charger, avancer et se dessiner, puis rend celui des menus
  (`enter_demo_world`, `leave_demo_world`), avec l'état de dessin des menus
  (`g_software_render_parameters`, table de couleurs active) et sa cible de dessin.
- Essai : `FT_MENU_DEMO=0` garde le fond d'origine en 3D ; `FT_RENDER_SCENE_DUMP=fichier` écrit
  les vues de l'aperçu telles que la carte graphique les trace (caméra, palette, empreintes des
  maillages et des textures). Les relevés de la page de choix de voiture avec et sans la démo
  sont identiques (676 vues). L'essai a trouvé une limite : quatre vues par image, alors que la
  démo et le carrousel de quatre voitures en demandent cinq ; la limite passe à huit.

## Étape 4 : la course en fond des menus (faite)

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

Réalisation :

- `update_and_render_main_menu.c` : en 3D, `ft_menu_demo_draw_background` remplace le fond
  d'origine ; la course est une vue de course (élargie en écran large), le menu son interface.
- Palette par vue dans le moteur 3D (`FtRenderSceneTables.palette`, palettes et lignes de mélange
  par vue dans `ft_render_webgpu_scene.c`). Pendant que la démo est active, les palettes que la
  course envoie (pluie, éclairs) vont à sa scène (`ft_render_redirect_graphics_palette`), pas aux
  menus.
- Ordre des calques : les vues de course sous l'interface, les autres vues (voitures de l'aperçu)
  posées par-dessus ; chaque vue a sa propre profondeur. L'interface n'est rendue transparente que
  dans les vues de course.
- Coins arrondis du menu : accrochés aux bords de l'écran large, comme en course
  (`ft_render_scene_anchor_view` : l'interface s'accroche à la dernière vue de course).
- Corrections trouvées en route : en écran large, tout pixel noir de l'interface devenait
  transparent (contours des textes compris) ; seul le bord hors des vues l'est maintenant. Le
  moteur 3D renvoyait chaque image toutes les textures déjà vues, même celles d'un monde libéré
  (lecture de mémoire libérée) ; il ne renvoie plus que celles des objets de l'image.

## Étape 5 : passage au jeu et retours au menu (faite)

- Lancer une vraie course : libérer la course de démo, puis chargement normal.
- Retour au menu : recharger la course de démo ; pendant ce chargement, le fond d'origine.
- Passage du logiciel à la 3D (F11 ou menu) dans les menus : la course de démo démarre ou
  s'arrête, et le fond d'origine prend le relais en logiciel.
- Intro (vidéos CDP) : inchangée ; la course de démo se charge après.

Réalisation :

- La démo se charge à la première image de fond en 3D (après l'intro) et se libère quand le menu
  se ferme (`ft_app_run_game_frame`), avant ses propres ressources. Libérée, elle ne laisse
  aucune voiture en mémoire (`g_car_state_base` remis à zéro).
- À chaque image de fond, la démo démarre ou s'arrête selon le moteur : passer au logiciel rend
  le fond d'origine, revenir à la 3D relance la démo.
- Le chargement ne prend qu'une vingtaine de millisecondes : le fond d'origine n'a pas à le
  couvrir.

## Vérifications à chaque étape

- `tools/check.ps1` passe (32 et 64 bits) : harnais en logiciel, donc références inchangées.
- Traces de simulation des scénarios existants identiques aux références.
- Captures en 3D (4:3, 16:9, 21:9) : menus, crédits, changements de plan.
- Aucun fichier écrit pendant la démo (records, ini, fantômes).
- Android : APK construit ; essai sur la console quand elle est disponible.

Résultats (2026-10-27) :

- `tools/check.ps1` passe en 32 et 64 bits ; les images et traces des six scénarios du harnais
  (logiciel) sont identiques aux références, `snake_island` compris (commande `autopilot` passée
  par les réglages).
- Captures en 3D en 16:9, 4:3 et 21:9 : menus, crédits, plans variés, coins aux bords ; séance
  de plus de quatre minutes : la course finit et repart de la grille.
- Page de choix de voiture : voitures de l'aperçu au-dessus de la course ; relevés identiques
  avec et sans la démo (`FT_MENU_DEMO=0`).
- Vraie course en 3D après la démo : inchangée.
- Fichiers : `fun_win.btz` est le même après une séance de menus avec et sans la démo.
- APK Android construit. Non essayé : la console Android, et le changement de moteur depuis le
  menu (le harnais impose son moteur) : à essayer à la main.

## Suites après les premiers essais (2026-10-27)

- **Ligne DEMO EN FOND** (options graphiques, OUI par défaut, réglage `demo` du fichier
  `fun_tracks_recomp.ini`), grisée avec le moteur logiciel.
- **Menus réduits** (décision : comme le menu pause) : les menus, toujours dessinés en 320 × 200,
  prennent à l'écran la place qu'ils auraient dans la résolution du jeu (`ft_render_set_image_scale`) :
  640 × 480 en 3D (la course de démo remplit l'écran autour), la résolution choisie avec le
  moteur logiciel (bandes noires autour). La vidéo d'introduction garde tout l'écran. Sur la
  course de démo, plus de coins arrondis.
- **Fenêtre inactive** (décision : le jeu continue) : la boucle principale ne se bloque plus en
  attendant le retour de la fenêtre et l'horloge du jeu avance toujours.
- **Exécutable** : `fun_tracks_recomp.exe` (cible CMake et bibliothèque Android `fun_tracks_recomp`).
- **Flèches de défilement** : le fond bleu de leur glyphe (bulle des valeurs) est transparent.
- **HUD** : le petit trait noir au-dessus de POS et du compteur venait de la règle du noir changée
  à l'étape 4 ; la règle de l'écran large est rétablie pour les courses, et le noir reste opaque
  seulement dans les menus posés sur la démo (`ft_render_scene_set_menu_frame`). Depuis l'étape 2 de
  [RECOMP_LAYER_PLAN.md](RECOMP_LAYER_PLAN.md), l'interface est marquée par couverture : cette règle
  et ce drapeau ont disparu.
- **Plantages au retour d'une course** (1 essai sur 4 environ) : le moteur 3D gardait des choses
  par adresse et relisait la mémoire d'un monde libéré : tables de couleurs des sprites, nombre de
  pages d'un jeu de textures, jeu de textures d'un maillage rechargé (voiture de l'aperçu). Il ne
  relit plus que ce que l'image utilise, et vérifie contenu et jeu de pages. Une course libérée
  remet aussi à zéro ses voitures (`g_car_state_base`). Essai : course, pause, QUITTER, deux
  fois de suite, répété 14 fois sans plantage.
- **Menu pause sur l'île** : pas reproduit (captures 3D et logiciel identiques) ; à revoir avec une
  capture si le défaut reste.

## Plus tard (hors plan)

- Autres circuits en fond, au hasard.
- Écran partagé à 3 ou 4 joueurs : un seul monde, une caméra par joueur ; l'original est écrit
  pour deux (caméra secondaire, découpage, touches, HUD). Sans lien avec le contexte de monde.
- Démo aussi en logiciel, avec des couleurs ramenées dans la palette du menu.
