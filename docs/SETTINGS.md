# Réglages de la recomp

`fun_tracks_recomp.ini` se trouve à la racine des données du jeu, y compris sous Android.
Le premier accès aux réglages le crée s'il est absent, avec les options ci-dessous. Les valeurs
par défaut reproduisent les choix initiaux de la recomp : rendu logiciel, langue du système,
démonstration des menus active et améliorations graphiques désactivées.

Les clés et les valeurs sont en anglais. Leurs anciens noms français sont traduits automatiquement,
sans changer les réglages choisis, la langue du jeu ou les libellés des menus. Une ligne contient
`clé=valeur`, sans espaces autour du signe égal ; `#` commence un commentaire. La casse des noms et des valeurs est ignorée.

| Clé | Ancienne clé | Défaut | Valeurs |
|---|---|---|---|
| `engine` | `moteur` | `software` | `software`, `direct3d`, `vulkan`, `metal` ; `3d` choisit le premier moteur 3D disponible, `original` équivaut à `software` |
| `aspect_ratio` | `format` | `wide` | `wide`, `4:3` |
| `language` | `langue` | `auto` | `auto`, `en`, `de`, `it`, `es`, `sv`, `fr` |
| `menu_demo` | `demo` | `yes` | `yes`, `no` |
| `check_updates` | identique | `yes` | `yes`, `no` : au lancement (Windows), cherche une version plus récente sur GitHub et propose de l'installer ; ligne MISES A JOUR des options graphiques |
| `gamepad_keyboard` | `manette_clavier` | `1` | `1`, `0` |
| `filtering` | `filtrage` | `nearest` | `nearest`, `smooth` |
| `mipmaps` | identique | `no` | `no`, `yes` |
| `anisotropy` | `anisotrope` | `no` | `no`, `2`, `4`, `8`, `16` |
| `sharpness` | `nettete` | `no` | `no`, `low`, `medium` |
| `antialiasing` | `anticrenelage` | `no` | `no`, `fxaa`, `msaa4` |
| `smooth_interface` | `lissage_interface` | `no` | `no`, `yes` |
| `texture_pack` | `textures` | `none` | `none`, ou le nom d'un sous-dossier de `packs` : pack de textures du moteur 3D ([plan](TEXTURE_PACKS_PLAN.md)) ; les anciennes valeurs `original`, `hd2` et `hd4` valent `none` |
| `weather` | `meteo` | `original` | `original`, `rain`, `storm`, `snow` |
| `weather_camera` | `meteo_camera` | `no` | `no`, `yes` |
| `lighting` | `eclairage` | `original` | `original`, `dynamic` |
| `shadows` | `ombres` | `original` | `original`, `simple`, `detailed` |
| `reflections` | `reflets` | `no` | `no`, `yes`, `full` |
| `rain_ripples` | `impacts_pluie` | `no` | `no`, `yes` |
| `relief` | identique | `no` | curseur de `0` à `100` (pas de 10) : force du relief ; `40` le relief de la route et du sol, au-delà plus marqué, aussi sur le décor ([plan](ATMOSPHERE_PLAN.md)) ; `no`, `yes` et `strong` valent `0`, `40` et `100` |
| `round_wheels` | `roues_rondes` | `no` | `no`, `yes` : roues des voitures rondes, qui tournent selon la vitesse et le sens de marche (moteur 3D) |
| `time_of_day` | `moment` | `original` | `original`, `day`, `dusk`, `night` |
| `sky` | `ciel` | `original` | `original`, `yes` : ciel derrière le décor, reflété par l'eau (avec l'éclairage dynamique, [plan](SKY_PLAN.md)) ; `weather`, `weather_camera`, `rain_ripples`, `time_of_day`, `sky`, `light_balance`, `sun_height`, `sun_direction`, `moon_phase`, `soft_shadows`, `film_look`, `bloom`, `god_rays`, `ambient_occlusion`, `clouds`, `rain_amount` et `wind` se règlent dans OPTIONS → ATMOSPHÈRE |
| `light_balance` | identique | `soft` | `soft`, `realistic` : lumière déduite de la hauteur du soleil (couleur, ombres, ambiance du ciel et du sol, exposition), [plan](ATMOSPHERE_PLAN.md) |
| `sun_height` | identique | `original` | curseur de `0` à `85` degrés (pas de 5) : hauteur du soleil (la nuit, de la lune) ; `0` ou `original` celle du circuit |
| `sun_direction` | identique | `original` | curseur de `0` à `345` degrés (pas de 15) : soleil du circuit tourné d'autant ; `0` ou `original` sans le tourner |
| `moon_phase` | identique | `original` | curseur de `0` à `100` : part éclairée de la lune (`100` : pleine lune) ; `0` ou `original` lune gibbeuse |
| `soft_shadows` | identique | `no` | curseur de `0` à `100` (pas de 10) : douceur des ombres, nettes au pied des objets et floues plus loin (avec les ombres) |
| `film_look` | identique | `no` | `no`, `yes` : courbe de couleurs façon cinéma sur la scène, les zones très claires se tassent au lieu de brûler |
| `bloom` | identique | `no` | curseur de `0` à `100` : halo autour des zones très claires (avec le rendu film) |
| `god_rays` | identique | `no` | curseur de `0` à `100` : rayons du soleil découpés par le décor (avec le ciel) |
| `ambient_occlusion` | identique | `no` | curseur de `0` à `100` : recoins, pied des murs et dessous des voitures assombris |
| `clouds` | identique | `original` | curseur de `0` à `100` : couverture nuageuse ; `0` ou `original` celle de la météo ; les nuages épais voilent le soleil |
| `rain_amount` | identique | `original` | curseur de `0` à `100` : quantité de pluie ajoutée, de la bruine (`10`) au déluge (`100`) ; `0` ou `original` celle d'origine |
| `wind` | identique | `no` | curseur de `0` à `100` : pluie inclinée, gerbes poussées, nuages qui dérivent |
| `frame_rate` | identique | `max` | `36`, `60`, `120`, `144`, `max` : en 3D, images par seconde au plus ; au-delà de 36 (le rythme du jeu de 1997), images entre deux pas du jeu, en course et dans la course de démo des menus, course inchangée ([plan](SMOOTH_FRAMES_PLAN.md)) ; `max` : le rythme de l'écran ; ligne IMAGES/SECONDE des options graphiques |
| `fps_counter` | `compteur_fps` | `no` | `no`, `yes` |
| `menu_size` | identique | `normal` | `normal`, `large`, `larger` : taille des menus (× 1,25, × 1,5) ; en 3D, ils dépassent la place d'un jeu en 640 × 480, sans couper les pages les plus longues ; ligne TAILLE MENUS des options graphiques ([plan](FEEDBACK_KERNELS_PLAN.md)) |
| `suspension` | identique | `no` | `no`, `yes` : en 3D, la caisse des voitures penche dans les virages, plonge au freinage et se cabre à l'accélération, comme dans la version DOS ; image seule, course inchangée ; ligne SUSPENSION des options graphiques |
| `smooth_surfaces` | identique | `no` | `no`, `yes` : en 3D avec l'éclairage dynamique, la lumière varie doucement d'une face à l'autre (normales lissées aux coins des faces, calculées sur tout le circuit), les arêtes de plus de 45° restent franches ; ligne SURFACES LISSES des options graphiques |
| `rounded_shapes` | identique | `no` | curseur de `0` à `100` (`yes` : `40`) : en 3D, les faces du décor (hors route, eau et objets mobiles) sont découpées en seize et bombées selon les normales lissées, sans fente entre les tronçons du circuit, ni dans le décor des menus ; les arêtes plus vives que 25° + 5° par dizaine restent droites (`40` : 45°, `100` : 75°), seuil suivi aussi par SURFACES LISSES ; environ 10 % d'images par seconde en moins ; ligne FORMES ARRONDIES des options graphiques |
| `camera_shake` | identique | `no` | curseur de `0` à `100` (`yes` : `50`) : en 3D, la caméra tremble quand la voiture du joueur subit un choc (collision, réception de saut, grosse bosse), d'autant plus que le choc est fort ; en écran partagé, chaque vue suit son joueur ; la valeur règle la force (`50` : moyenne, `100` : double) ; image seule, la course ne change pas ; ligne SECOUSSES CAMERA des options graphiques |
| `3dfx_effects` | identique | `original` | `original`, `3dfx` : atlas d'effets de l'édition 3dfx (`.TFX`), fumée et étincelles en vraies couleurs ([plan](3DFX_PLAN.md)) |
| `3dfx_scenery` | identique | `original` | `original`, `3dfx` : cases redessinées des circuits (`.TFX`), faces translucides tracées comme le 3dfx |
| `3dfx_rain` | identique | `original` | `original`, `3dfx` : pluie du circuit (Moosejaw Falls) en traits du bleu au blanc, additifs |
| `3dfx_shadows` | identique | `original` | `original`, `3dfx` : ombres du jeu en triangles sombres à moitié transparents |
| `3dfx_colors` | identique | `24bit` | `24bit`, `16bit` : image de la scène réduite à 16 bits tramés, comme une carte Voodoo |
| `network_port` | identique | `17970` | port UDP des parties en réseau (docs/NETWORK_PLAN.md) ; la découverte sur le réseau local prend le suivant |
| `network_address` | identique | vide | dernière adresse saisie dans le salon (JEU EN RÉSEAU → ADRESSE) |

## Joueurs du poste

Jeu à plusieurs sur le même écran, en 3D (docs/MULTIPLAYER_PLAN.md) : jusqu'à six joueurs, deux au
plus au clavier (ses moitiés gauche et droite), les autres à la manette. Chaque joueur `N` (1 à 6) a
ses clés `playerN_*`, écrites quand il change ses réglages (OPTIONS → JOUEURS, écran « rejoindre »,
ligne JOUEURS du menu pause) ou choisit sa voiture. Une clé absente prend sa valeur par défaut.

| Clé | Défaut | Valeurs |
|---|---|---|
| `playerN_device` | J1 `keyboard_right`, J2 `keyboard_left`, J3 à J6 la première à la quatrième manette | `keyboard_left`, `keyboard_right`, ou `gamepad:<GUID>:<rang>` (modèle de la manette et rang parmi celles du même modèle : débranchée puis rebranchée, elle retrouve son joueur) |
| `playerN_<action>` | commande par défaut de l'appareil | `key:<code>` (touche, code DirectInput), `button:<nom>` (`A`, `B`, `X`, `Y`, `BACK`, `START`, `LB`, `RB`, `UP`, `DOWN`, `LEFT`, `RIGHT`…), `axis:<axe><sens>` (`LEFTX-`, `LEFTY+`, `LT+`, `RT+`…), ou `none` |
| `playerN_<action>_2` | seconde commande par défaut | une seconde commande pour la même action, mêmes valeurs |
| `playerN_name` | vide | nom du joueur |
| `playerN_car` | `0` | rang de la dernière voiture choisie dans la liste des menus |
| `playerN_gearbox` | `automatic` | `automatic`, `manual` |
| `playerN_auto_accelerate` | `no` | `no`, `yes` |

Ligne COMMANDES des options des joueurs 1 et 2 (issue 11) : CLAVIER ou MANETTE, le même réglage
que l'appareil `playerN_device` (la changer change l'appareil : moitié du clavier du joueur, ou
première manette branchée et libre). Les modes joystick, pédalier et manette de jeu de 1997, à
disposition fixe des boutons, sont retirés avec leurs pages de calibrage : en course, le clavier et la
manette passent toujours par les commandes des joueurs, la manette avec direction, accélérateur et
frein progressifs (stick et gâchettes, zone morte de 15 %). Un ancien `fun_win.btz` en mode joystick
passe en MANETTE.

Les actions (`<action>`) sont `left`, `right`, `accelerate`, `brake`, `gear_up`, `gear_down`,
`turbo`, `rear_view`, `pause` et `headlights` (phares : un appui les allume ou les éteint ; au départ,
allumés la nuit et éteints le jour ; par défaut L, X pour le joueur 2, croix haut à la manette).
Exemple : `player3_accelerate=axis:RT+`. Les touches du clavier des
joueurs 1 et 2 restent celles des pages des touches du jeu, et leur boîte, leur accélération
automatique et leur voiture sont recopiées dans `fun_win.btz` au format d'origine : le jeu à deux
en moteur logiciel reste celui de 1997.

Les options graphiques gardent leurs dépendances (par exemple les ombres demandent l'éclairage
dynamique ; la ligne TEXTURES demande le moteur 3D et un pack dans `packs`).

À la lecture d'un ancien fichier, les clés et les valeurs connues sont traduites automatiquement
et les espaces autour de `=` sont supprimés. Les commentaires, les fins de ligne et le texte des
clés et valeurs inconnues sont conservés. Un fichier déjà en anglais au format `clé=valeur`
n'est pas réécrit à la lecture ; un fichier vide reste vide. Une clé manquante prend sa valeur par
défaut en mémoire, sans être ajoutée à un fichier existant. Les anciens noms restent acceptés par
les scénarios du banc de rendu.

Si le dossier ne permet pas l'écriture, le jeu continue avec les réglages lus ou les valeurs par
défaut ; une modification reste valable pour la session. Le harnais de comparaison détache les
réglages du disque : il ne crée, ne migre ni ne modifie le fichier du joueur.

Exemple : `meteo = pluie` devient `weather=rain` ; `reflections = oui` devient `reflections=yes`.
