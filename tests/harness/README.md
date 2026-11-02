# Harnais de comparaison

Joue une partie scriptée, toujours identique, et en relève une trace image par image : somme de contrôle de l'image affichée, palette, temps de course et position des voitures. Deux traces se comparent ligne à ligne.

## Principe

Quatre crochets rendent le jeu déterministe et l'observent :

| Crochet | Routine d'origine | Effet |
|---|---|---|
| horloge | `ReadApplicationClockMilliseconds` (0x004123A0) | remplacée : chaque appel avance d'un tick de 28 ms (1,008 unité d'horloge du jeu, une avance de simulation par image) |
| clavier | `IDirectInputDevice::GetDeviceData` (appelée par `PollDirectInputEvents`, 0x00456020) | remplacée : livre les touches du scénario ; le vrai clavier est ignoré |
| palette | `UploadRgbPaletteToDirectDraw` (0x0045C800) | observée : palette courante |
| image | `CopyDirectDrawSurfacePixels` (0x0045C300) | observée : chaque copie de l'image vers l'écran donne une ligne de trace |

Ailleurs, le jeu est déjà déterministe : son hasard (`rand`) est semé à partir des données du circuit.

Le jeu écrit dans son dossier ses meilleurs temps, ses réglages et ses derniers choix (`fun_win.btz`) et un profil (`Default.fil`). Chaque partie du harnais démarre **sans ces fichiers** : ils sont mis de côté, le jeu les recrée par défaut (affichage 320×200), puis ceux de l'installation sont remis. Sans cela, une partie dépendrait des précédentes (un changement de voiture est mémorisé).

Deux façons de poser ces crochets, pour une même trace :
- **recomp** : harnais intégré (`ft_harness.c`), appelé depuis le code importé, actif quand la variable `FT_HARNESS_SCRIPT` donne un scénario (sortie dans `FT_HARNESS_OUTPUT`) ;
- **oracle** (original ou EXE du decomp, compilés en 1997 ou avec MSVC 4.2) : `oracle_driver.py` lance l'exécutable sous un petit débogueur, sans le modifier. Adresses de l'original par défaut, ou celles d'un fichier `.map` (EXE du decomp).

## Scénario

Une commande par ligne, repérée par son tick. Scénarios : `single_race` (menus par défaut, course, accélération), `menus_tour` (meilleurs temps, mode poursuite, autre voiture, autre circuit, début de course ; aucun réglage modifié), `menus_input` (saisie du nom du joueur 1, valeur d’une option, touches affectées dont une déjà prise ; référence faite avec le code de la fin de l’étape 8.2, régénérée le 2026-11-02 : ligne COMMANDES à deux valeurs, CLAVIER et MANETTE, page sans les deux lignes de calibrage), `snake_island` (course unique sur le circuit 3, l'île, trois tours entiers pilotés par l'IA : tracé 3D des drapeaux et de l'interface, dérive 32/64 bits sur une longue course), `menus_language` (ligne « langue » des options de jeu : français, auto, anglais, allemand, pages suivantes en allemand, départ d'une course), `menus_display_options` (options graphiques : lignes MOTEUR, FORMAT et DEMO EN FOND, défilement de la page, FORMAT et DEMO EN FOND grisés avec le moteur logiciel ; référence régénérée le 2026-10-27 pour la ligne DEMO EN FOND et le fond transparent des flèches, puis le 2026-11-02 pour la ligne MISES A JOUR, active en logiciel : la page défile d'une ligne de plus). Le harnais garde le moteur logiciel en 4:3 quel que soit le réglage `moteur` du joueur.

Format :

```
# commentaire
250 press RETURN      touche enfoncée (codes DirectInput, table dans harness_script.py ; KP_PLUS : + du pavé)
254 release RETURN    touche relâchée
600 image             enregistrer en BMP l'image affichée au premier tick >= 600
1600 end              arrêter le jeu à ce tick
0 autopilot           recomp seulement : la voiture du joueur est conduite par l'IA du jeu
0 language de         recomp seulement : langue de départ du jeu (« fr » par défaut, celle des références)
0 unlock              recomp seulement : circuits et voitures bonus ouverts (Cape Thor, Tokyo Bullet)
0 host HOTE           recomp seulement : MULTI JOUEURS → RÉSEAU crée une partie (nom facultatif)
0 join 127.0.0.1 BOB  recomp seulement : MULTI JOUEURS → RÉSEAU rejoint cette adresse (nom facultatif)
0 net_delay 150       recomp seulement : chaque paquet envoyé attend 150 ms (essai d'Internet)
0 net_loss 2          recomp seulement : 2 % des paquets sans garantie sont perdus
```

## Trace

Une ligne par image copiée vers l'écran :

```
frame 912 tick 892 image 1c2f... palette 6e77... size 640x480 race <double> cars 6 <x y z> ...
```

`image` est le CRC-32 de l'image **visible** (indices passés par la palette ; plan rouge, puis vert, puis bleu) : une image que la palette rend invisible (fondu uniforme) ne compte pas comme différente. Les doubles sont écrits en hexadécimal, pour une comparaison exacte.

## Utilisation

```
python tests/harness/run_scenario.py tests/harness/scenarios/single_race.txt --game <dossier du jeu> --output <dossier>
    [--baseline tests/harness/baselines/single_race.txt]
    [--oracle <decomp>/reconstruction/build/from-scratch/FUN_WIN.exe --oracle-map <decomp>/.../FUN_WIN.map]
python tests/harness/compare_traces.py <trace_a> <trace_b>
```

`tools/check.ps1 -GameDir <dossier du jeu>` (ou la variable `FT_GAME_DIR`) rejoue chaque scénario qui a une référence dans `baselines/` et le compare à elle.

## État mesuré (2026-10-25, sauvegardes neuves)

- Chaque exécutable (original, EXE du decomp, recomp) est déterministe : deux parties donnent des traces identiques.
- Recomp contre l'EXE du decomp : menus, choix et chargements identiques au pixel près. En course, deux écarts flottants connus :
  - bord du cercle d'ouverture (`ApplyFramebufferWarpBlend`, `cos(asin(x))` avec x tout près de -1) ;
  - positions des voitures : écart au dernier bit d'un double, qui grandit ensuite (trajectoires chaotiques).
- EXE du decomp contre l'original : même famille d'écart flottant. Connu, il n'est pas à corriger.
- Builds AddressSanitizer (`windows-x86-asan`) et UndefinedBehaviorSanitizer (`windows-x86-ubsan`, défauts notés par `ubsan_minimal_handlers.c`) : aucune alerte sur les deux scénarios (`tools/check_sanitizers.ps1` ; leurs traces dérivent en course : l'instrumentation change le code des flottants).

Le critère des étapes suivantes est donc la **référence de la recomp** (`baselines/<scénario>.txt`) : une étape qui ne veut pas changer le comportement doit la reproduire exactement. La comparaison à l'oracle reste une mesure : toute différence dans les menus est une régression ; en course, seuls les écarts flottants ci-dessus sont attendus.

Une référence dépend de la version des données du jeu : après un changement voulu de comportement, la régénérer avec `run_scenario.py` et le dire dans le commit.

## Même calcul en 32 et en 64 bits (2026-10-26, étape 8.6)

Le 32 bits compile en SSE2 comme le 64 bits (et non plus en x87), et sin, cos, atan, atan2, asin passent par `platform/ft_math` au lieu de la bibliothèque C, dont le dernier bit diffère entre 32 et 64 bits. Les deux exécutables donnent alors des traces identiques au bit près sur les trois scénarios ; `tools/check.ps1` rejoue chaque référence avec l'un puis l'autre. Les références ont été régénérées à ce moment : par rapport aux précédentes, rien ne change dans les menus ; la course de démonstration de `menus_tour` (14 images) et la course de `single_race` (784 images à partir de l'image 821) dérivent comme les écarts flottants décrits plus haut.

Ajout du 2026-10-26 : tan passe aussi par `platform/ft_math`. La longue course de `snake_island` divergeait au dernier bit entre 32 et 64 bits à l'image 4747 : la vitesse de lacet (`car_planar_motion.c`) appelait encore le `tan` de la bibliothèque C. Les trois anciennes références sont inchangées (tan n'y donnait pas d'écart).

## Précision du x87 (2026-10-26, étape 8.3)

Cause de l'écart « au dernier bit » : le tracé des triangles en perspective du rastériseur (0x0045390C) réinitialise le x87 (`fninit`) et le laisse en précision étendue (64 bits de mantisse). En 1997, toute la suite du jeu, physique comprise, calculait donc ainsi dès le premier triangle tracé ; le dernier bit des résultats dépend alors du code machine (une valeur gardée dans un registre de 80 bits ou relue depuis un double en mémoire), donc du compilateur et de ses options. Depuis l'étape 8.3, la précision double est rétablie après chaque liste de commandes (`software_rasterizer_command_list.c`) : les calculs ne dépendent plus du code généré, ni du mode d'affichage (en mode 3D, ce tracé ne passe plus), et sont ceux du 64 bits (SSE). Les deux références ont été régénérées à ce moment, avec le code de la fin de l'étape 8.2 ; le code de l'étape 8.3 les reproduit exactement.
