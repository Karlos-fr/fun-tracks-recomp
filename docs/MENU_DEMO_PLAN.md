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

- **Un seul monde à la fois.** L'aperçu des voitures des menus
  (`ft_app_render_menu_world_object_preview`) dessine avec le même pool d'objets
  (`g_world_record_pool_base`) et le même état de caméra que la course. Course de démo et
  aperçu ne peuvent pas cohabiter tels quels (voir l'étape 3).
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

## Étape 3 : la course en fond des menus

- En 3D, la boucle du menu remplace l'appel à `ft_app_advance_and_submit_software_render_frame`
  par : avancer la course de démo d'un pas, la dessiner avec la caméra du réalisateur, puis
  dessiner le menu par-dessus. Une seule boucle : la course devient le fond du menu.
- Le menu est posé comme le HUD d'une course : ses pixels de fond sont transparents. En écran
  large, la course remplit tout l'écran ; le menu reste au centre en 4:3.
- Palette par vue dans le moteur 3D : la scène avec la palette du circuit, le menu avec la
  sienne.
- Pages qui montrent les voitures qui tournent (aperçu) : à trancher en mesurant ce que
  l'aperçu écrase.
  - Si l'aperçu n'a besoin que de la caméra et du pool d'objets : on enregistre l'état de la
    course avant l'aperçu et on le remet après (recommandé si c'est possible).
  - Sinon : la course de démo se met en pause sur ces pages, et l'aperçu garde son monde.
- Les crédits s'affichent par-dessus, sans changement.

## Étape 4 : passage au jeu et retours au menu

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
- Démo aussi en logiciel, avec des couleurs ramenées dans la palette du menu.
