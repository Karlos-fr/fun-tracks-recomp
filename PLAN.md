# Plan du socle de la recomp

Objectif : à partir du C reconstruit de `fun-tracks-decomp`, un jeu moderne, d'abord sous Windows, sur une architecture prête pour Linux, macOS, Android et Web, avec des moteurs de rendu interchangeables, sans perdre le comportement d'origine.

Règles :
- La référence est `fun-tracks-decomp` au commit `dae89b2b` (sous-module `reference/decomp`, épinglé). Elle reste la vérité sur le jeu de 1997 ; une correction de comportement utile là-bas est reportée ici à la main.
- Chaque étape garde le jeu jouable et passe le harnais de comparaison (étape 2) avant la suivante.
- Identifiants en anglais, commentaires et documents en français ; aucune entité anonyme. Règles complètes : [CONVENTIONS.md](CONVENTIONS.md).
- Code : C11 pour le jeu ; C ou C++ seulement dans une couche plateforme ou un moteur de rendu qui le demande (Direct3D, Metal).
- Les données du jeu et les exécutables d'origine ne sont jamais versionnés : le chemin d'une installation est donné à la configuration. Dépôt privé (le code dérive d'un exécutable sous droits).
- Priorité Windows ; le cœur du jeu (sans plateforme ni rendu) se compile aussi sous Linux (GitHub Actions) dès l'étape 0, pour qu'aucune dépendance Windows ne s'y glisse. Toutes les autres vérifications sont locales : `tools/check.ps1` avant chaque commit.

## Ce qui est repris, ce qui est réécrit

| Partie | Traitement |
|---|---|
| Logique du jeu (simulation, IA, menus, course, formats de fichiers) | reprise du decomp, puis entièrement renommée et documentée (étape 4) ; champs de structure à la place des accès par décalage ; sous contrôle du harnais |
| Couche Windows/DirectX de 1997 (DirectDraw, DirectSound, DirectInput, DirectPlay, `winmm`) | remplacée par les interfaces plateforme |
| Assembleur du rendu logiciel (noyaux du rastériseur, spans, blit, échantillonnage) | gardé tel quel pour le mode logiciel d'origine sous Windows 32 bits ; inutile aux moteurs GPU ; portage en C facultatif (mode logiciel sur d'autres cibles) |
| Assembleur hors rendu (mixeur de voix, décodeur vidéo CDP, aides spatiales du monde, noyau de collision) | réécrit en C : nécessaire au 64 bits, à ARM et au Web |
| Rendu | interface `ft_render` ; moteurs : logiciel d'origine, Direct3D 12, puis Vulkan, OpenGL ES / WebGL, Metal (MoltenVK) |

## Architecture visée

```
game/        le jeu (C du decomp, renommé) : simulation, menus, course, IA, formats de fichiers
render/      interface ft_render + moteurs : software (rastériseur d'origine), d3d12 (Windows),
             vulkan (Windows, Linux, Android), gles (Android, Web), metal par MoltenVK (macOS) ;
             choix à la compilation selon la cible, puis dans les options
platform/    interfaces ft_window, ft_input, ft_audio, ft_music, ft_time, ft_fs, ft_net ;
             backend SDL3 (toutes cibles), backend win32 natif optionnel
tests/       harnais de comparaison, tests par routine
reference/   sous-module fun-tracks-decomp (oracle)
docs/        ORIGIN_MAP.csv (nom actuel, nom du decomp, adresse d'origine)
```

Le jeu n'appelle plus ni Windows ni DirectX. Le moteur de rendu reçoit des primitives (triangles texturés, sprites, image 8 bits + palette) : le moteur logiciel les rastérise comme en 1997, les moteurs GPU les tracent. Le rendu Glide de `fun_3dfx.exe` (72 % de code commun avec FUN_WIN, `fun_3dfx/PLAN.md` du decomp) sert de modèle pour cette interface : il montre comment le jeu découpait lui-même son rendu pour une carte 3D.

## Étapes

| Fait | # | Étape | Travail | Fini quand |
|---|---|---|---|---|
| [x] | 0 | Dépôt | arborescence, sous-module `reference/decomp` à `dae89b2b` (allégé), CMake + presets (`windows-x86`, `windows-x64`, `core-check`, `linux-core`), `.gitignore` des données, `.clang-format`, contrôle des noms interdits (`tools/check_names.ps1`, exceptions dans `docs/NAME_EXCEPTIONS.txt`) ; vérification locale `tools/check.ps1` (Windows 32 et 64 bits, cœur avec en-têtes Windows et DirectX piégés, noms) ; GitHub Actions seulement pour le build Linux du cœur | fait : `tools/check.ps1` passe ; les deux garde-fous détectent une faute volontaire |
| [x] | 1 | Import | copie du C de `reference/decomp/src` dans `legacy/` (jeu, `world`, `raster`, `engine`, en-têtes communs, modules MASM ; sources dans l'ordre de link d'origine, `legacy/sources.cmake`) ; build Windows **32 bits** MSVC 2022 (`fun_tracks_legacy`, CRT statique, x87) ; couche Windows d'origine conservée mais **uniquement sur le SDK Windows actuel**, sans SDK DirectX 5 : DirectInput 5 → DirectInput 8, DirectPlay chargé à la demande (`dplayx.dll`, absent du SDK) ; ressources d'origine facultatives (`local/settings.cmake`) | fait : menus, choix du circuit et course jouables au clavier (accélération par DirectInput 8), comme l'EXE du decomp |
| [x] | 2 | Harnais de comparaison | `tests/harness/` : horloge déterministe (`ReadApplicationClockMilliseconds`, tick de 28 ms), touches du scénario à la place de `GetDeviceData`, trace par image copiée vers l'écran (CRC de l'image visible, palette, temps de course, position x, y, z des voitures en doubles exacts), images BMP à la demande ; crochets intégrés à la recomp (`ft_harness.c`, actif avec `FT_HARNESS_SCRIPT`) et pilote sous débogueur pour l'oracle sans le modifier (`oracle_driver.py`) ; référence de la recomp `baselines/single_race.txt`, rejouée par `tools/check.ps1 -GameDir` | fait : chaque exécutable est déterministe (1 620 images sur 1 620) ; recomp = EXE du decomp au pixel près sur les 686 premières images (menus, choix, chargement) ; en course, écarts flottants connus (bord du cercle d'ouverture, positions au dernier bit dès l'image 877, puis dérive chaotique), même famille que l'écart connu decomp/original : non corrigés ; critère des étapes suivantes = référence de la recomp reproduite exactement |
| [x] | 3 | Assainissement | build AddressSanitizer 32 bits (`windows-x86-asan`, MSVC : le clang installé n'a pas les runtimes i386) et UndefinedBehaviorSanitizer (`windows-x86-ubsan`, clang-cl, runtime minimal fourni par `tests/harness/ubsan_minimal_handlers.c`) ; le code importé compile avec clang-cl ; corriger : débordements de 1996, variables lues ensemble par un seul pointeur, routines au flot différent du decomp vérifiées une par une ; contrôle `tools/check_sanitizers.ps1` | fait : zéro alerte ASan et UBSan sur `single_race` et `menus_tour`, références exactes avec MSVC. Corrigé : FreeIndices écrit depuis le tableau voisin ; boucles de l'allocateur qui lisaient avant de tester leur borne ; réglages du mode graphique écrits à travers une structure posée sur `g_FtGraphicsWidth` ; 34 blocs `__asm` dont le noyau écrase EBX/ESI/EDI (plantage au choix de la voiture) ; `InitializeDirectInput` appelée sans argument (valeurs de 1997 passées explicitement) ; 50 déclarations contradictoires entre fichiers ; bloc de réglages déclaré de 12 octets au lieu de 1 431 ; pointeurs calculés hors de leur objet et décalages de négatifs réécrits ; `-fwrapv` pour clang (le code compte sur le rebouclage des entiers signés). `0x0051FEAC` et `0x0051FB70` : code mort (moteur 3DS jamais appelé). 6 routines `FLOW-GAP` : aucune divergence (`behavior_diff`, harnais). Gardé pour plus tard : accès non alignés (sans effet sur x86, étape 8), avertissements de types de clang (étape 4) |
| [ ] | 4 | Nommage complet | renommer et documenter toutes les entités selon les conventions : fonctions, globales, types, champs, constantes ; déclarer les structures à la place des accès par décalage ; supprimer les noms tirés d'adresses ; `docs/ORIGIN_MAP.csv` généré ; un module à la fois, harnais vert à chaque module | la vérification des noms interdits passe sur tout le dépôt, harnais vert |
| [ ] | 5 | Interfaces plateforme (Windows) | `ft_window`, `ft_input` (clavier, manette ; tactile prévu), `ft_audio` (mixage du jeu → flux de sortie), `ft_music` (pistes CD → fichiers OGG), `ft_time`, `ft_fs` (chemins `\` → `/`, insensibles à la casse, dossier ou paquet), `ft_net` (bouchon, DirectPlay retiré) ; backend SDL3 | le jeu tourne sous Windows sans DirectDraw, DirectSound, DirectInput ni `winmm` |
| [ ] | 6 | Rendu : interface et moteur logiciel | `ft_render` (création, image 8 bits + palette, primitives, présentation) ; moteur logiciel = rastériseur d'origine (assembleur gardé, Windows 32 bits) présenté par une texture | rendu identique au decomp sur le harnais (sommes de contrôle des images) |
| [ ] | 7 | Rendu Direct3D 12 (Windows) | premier moteur GPU, en Direct3D 12 (dernière version de DirectX), sur le modèle du rendu Glide ; bascule logiciel / Direct3D dans les options ; sortie comparée au moteur logiciel (écart d'image mesuré) | menus et course jouables en Direct3D 12 |
| [ ] | 8 | Assembleur hors rendu → C, 64 bits | mixeur de voix, décodeur CDP, aides spatiales, noyau de collision en C, chacun testé contre l'original (entrées aléatoires, sorties comparées) ; `FtAddress32` → vrais pointeurs ; plus aucun accès par adresse absolue ; lecture des fichiers par lecteurs petit-boutistes explicites | build Windows 64 bits (moteur Direct3D), harnais vert |
| [ ] | 9 | Évolutions Windows | écran large (champ de vision de la caméra, ancrage de l'interface), haute résolution, manette, réglages ; chaque évolution désactivable pour revenir au rendu d'origine | 4:3 d'origine et 16:9 au choix, harnais vert en mode d'origine |
| [ ] | 10 | Autres plateformes | Linux (Vulkan), macOS arm64 (Metal par MoltenVK), Android (NDK, Vulkan / OpenGL ES, données dans l'APK, contrôles tactiles), Web (Emscripten, WebGL 2, boucle confiée au navigateur, données préchargées) ; portage en C du rastériseur si le mode logiciel y est voulu | harnais vert sous Linux et macOS ; Android et Web jouables |

## Points d'attention

- **Flottants** : le jeu de 1997 calcule en x87 (80 bits), les compilateurs modernes en SSE. Le build de l'étape 1 force le x87 (`/arch:IA32`, `-mfpmath=387`) pour comparer à l'oracle ; ensuite le harnais travaille avec une tolérance.
- **Boucle principale** : `WinMain` → `RunGameFrame` ; Android et le Web imposent une boucle appelée de l'extérieur : prévoir dès l'étape 5 une fonction `ft_game_run_frame()` qui joue une image.
- **Son CD** : les musiques sont des pistes audio du CD ; elles deviennent des fichiers lus par `ft_music`.
- **Nommage** : le decomp donne déjà un nom à la plupart des routines ; les données nommées par adresse (`g_FtObservedAbsoluteData_*`, `g_FtOpaqueZeroFillRegion_*`) et les accès par décalage sont le gros du travail de l'étape 4 : on les nomme d'après leurs lecteurs et leurs écrivains, avec le harnais pour garantir que rien ne change.
- **Tests par routine** : `tooling/internal/behavior_diff.py` du decomp sert de base aux tests de l'étape 8.
- **Dossier `legacy/`** : code importé ; l'étape 4 le renomme sur place, module par module (décision du 2026-10-25 : il ne compile pas encore en 64 bits) ; `docs/NAME_EXCEPTIONS.txt` liste les fichiers pas encore traités et sert de suivi ; les tables de renommage sont dans `docs/renames/` (`tools/rename_symbols.py`), la carte `docs/ORIGIN_MAP.csv` est générée (`tools/gen_origin_map.py`). Un module passe dans `game/` quand il devient portable (étape 8) ; la règle `FtAddress32` du contrôle des noms attend aussi l'étape 8.
- **DirectX** : seule la dernière version est visée. L'étape 1 n'utilise que le SDK Windows actuel ; DirectDraw, DirectSound et DirectInput 8 y restent jusqu'à l'étape 5 (SDL3, qui s'appuie sous Windows sur WASAPI et XInput) ; le moteur GPU Windows est Direct3D 12.
- **Mise à jour de la référence** : quand le decomp corrige un défaut de comportement (exemple : `dae89b2b`, liste des ombres du décor), monter le sous-module et reporter la correction.

## Point de reprise de l'étape 4

Mesure : `python tools/naming_progress.py` (2026-10-25 : 9 entités renommées sur 2 095 ; 3 147 noms « Observed », 10 419 noms à adresse, 3 877 champs anonymes).

Fait : module `math` (`game/math/game_math.c`) ; réglages et meilleurs temps (`common/settings/game_settings.h`, structure `FtSettings` de fun_win.btz, copies `g_settings_menu` et `g_settings_race`, 520 accès par décalage remplacés).

Méthode, pour chaque sous-système : lire tous les usages d'une donnée avant de la nommer (plusieurs noms du decomp sont faux : `g_FtCdTrackSelectionByOffset527F6C` reçoit le mode de jeu, `g_FtPaletteMode` le mip-mapping) ; table dans `docs/renames/`, `tools/rename_symbols.py`, puis `tools/use_module_header.py` ; pour un bloc de données, structure dans un en-tête et réécriture des accès (`tools/struct_rewrite/`) ; `tools/check.ps1 -GameDir` exact à chaque lot, `tools/check_sanitizers.ps1` de temps en temps.

Suite proposée : globales lues depuis g_settings_race au départ de la course (mode de jeu, nombre de joueurs, réglages d'affichage, `race_loading.c` vers 0x00418C70) ; tables d'éléments des pages de menu (`g_FtMenuTextElements_*`, 376 tables) ; puis les modules du plus petit au plus gros (`engine/runtime`, `game/platform`, `engine/formats`, `raster`, `engine/application`, `game/world`, `engine/platform`, `engine/audio`, `game/renderer`, `world`, `engine/renderer`, `game/simulation`, `game/application`).

