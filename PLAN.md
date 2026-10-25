# Plan du socle de la recomp

Objectif : à partir du C reconstruit de `fun-tracks-decomp`, un jeu moderne, d'abord sous Windows, sur une architecture prête pour Linux, macOS, Android et Web, avec des moteurs de rendu interchangeables, sans perdre le comportement d'origine.

Règles :
- La référence est `fun-tracks-decomp` au commit `dae89b2b` (sous-module `reference/decomp`, épinglé). Elle reste la vérité sur le jeu de 1997 ; une correction de comportement utile là-bas est reportée ici à la main.
- Chaque étape garde le jeu jouable et passe le harnais de comparaison (étape 2) avant la suivante.
- Tout en français, identifiants compris ; aucune entité anonyme. Règles complètes : [CONVENTIONS.md](CONVENTIONS.md).
- Code : C11 pour le jeu ; C ou C++ seulement dans une couche plateforme ou un moteur de rendu qui le demande (Direct3D, Metal).
- Les données du jeu et les exécutables d'origine ne sont jamais versionnés : le chemin d'une installation est donné à la configuration. Dépôt privé (le code dérive d'un exécutable sous droits).
- Priorité Windows ; le cœur du jeu (sans plateforme ni rendu) se compile aussi sous Linux en CI dès l'étape 0, pour qu'aucune dépendance Windows ne s'y glisse.

## Ce qui est repris, ce qui est réécrit

| Partie | Traitement |
|---|---|
| Logique du jeu (simulation, IA, menus, course, formats de fichiers) | reprise du decomp, puis entièrement renommée et documentée (étape 4) ; champs de structure à la place des accès par décalage ; sous contrôle du harnais |
| Couche Windows/DirectX de 1997 (DirectDraw, DirectSound, DirectInput, DirectPlay, `winmm`) | remplacée par les interfaces plateforme |
| Assembleur du rendu logiciel (noyaux du rastériseur, spans, blit, échantillonnage) | gardé tel quel pour le mode logiciel d'origine sous Windows 32 bits ; inutile aux moteurs GPU ; portage en C facultatif (mode logiciel sur d'autres cibles) |
| Assembleur hors rendu (mixeur de voix, décodeur vidéo CDP, aides spatiales du monde, noyau de collision) | réécrit en C : nécessaire au 64 bits, à ARM et au Web |
| Rendu | interface `ft_rendu` ; moteurs : logiciel d'origine, Direct3D 11, puis Vulkan, OpenGL ES / WebGL, Metal (MoltenVK) |

## Architecture visée

```
jeu/         le jeu (C du decomp, renommé) : simulation, menus, course, IA, formats de fichiers
rendu/       interface ft_rendu + moteurs : logiciel (rastériseur d'origine), d3d11 (Windows),
             vulkan (Windows, Linux, Android), gles (Android, Web), metal par MoltenVK (macOS) ;
             choix à la compilation selon la cible, puis dans les options
plateforme/  interfaces ft_fenetre, ft_entrees, ft_audio, ft_musique, ft_temps, ft_fichiers, ft_reseau ;
             backend SDL3 (toutes cibles), backend win32 natif optionnel
tests/       harnais de comparaison, tests par routine
reference/   sous-module fun-tracks-decomp (oracle)
docs/        CORRESPONDANCE_ORIGINE.csv (nom actuel, nom du decomp, adresse d'origine)
```

Le jeu n'appelle plus ni Windows ni DirectX. Le moteur de rendu reçoit des primitives (triangles texturés, sprites, image 8 bits + palette) : le moteur logiciel les rastérise comme en 1997, les moteurs GPU les tracent. Le rendu Glide de `fun_3dfx.exe` (72 % de code commun avec FUN_WIN, `fun_3dfx/PLAN.md` du decomp) sert de modèle pour cette interface : il montre comment le jeu découpait lui-même son rendu pour une carte 3D.

## Étapes

| Fait | # | Étape | Travail | Fini quand |
|---|---|---|---|---|
| [ ] | 0 | Dépôt | arborescence ci-dessus, sous-module `reference/decomp` à `dae89b2b`, CMake + presets (`windows-x86`, `windows-x64`, `linux-coeur`), `.gitignore` des données, `.clang-format`, vérification des noms interdits ; CI : build Windows complet, build Linux du cœur seul | la CI est verte sur les deux |
| [ ] | 1 | Import | copie du C de `reference/decomp/src` (jeu, `world`, `raster`, `engine`, en-têtes communs) et des modules MASM ; build Windows **32 bits** avec un compilateur moderne (clang-cl puis MSVC), couche Windows d'origine conservée | le jeu se lance, menus et course jouables, comme l'EXE du decomp |
| [ ] | 2 | Harnais de comparaison | mode déterministe (horloge figée dans `ComputeFrameDelta` et `UpdateAndReadClampedApplicationTimeDelta`, graine du hasard fixe), script de touches, capture de l'image 8 bits à des images données (somme de contrôle + PNG), relecture d'une course par le fantôme (`RecordActiveCarGhostFrame`) avec positions, temps et classement par image ; oracle : l'EXE du decomp, et l'original pour contrôle | une course scriptée donne les mêmes images et les mêmes positions que l'oracle (tolérance documentée pour les flottants) |
| [ ] | 3 | Assainissement | build clang 32 bits avec ASan et UBSan ; corriger : débordements de 1996 (table `0x0051FEAC`, tampon RGB `0x0051FB70`), variables lues ensemble par un seul pointeur (cas de `g_FtCanadaShadowTables`), routines au flot différent du decomp (`0x004476F0` et les 5 autres) vérifiées une par une | zéro alerte des sanitizers sur le harnais, harnais vert |
| [ ] | 4 | Nommage complet | renommer et documenter toutes les entités selon les conventions : fonctions, globales, types, champs, constantes ; déclarer les structures à la place des accès par décalage ; supprimer les noms tirés d'adresses ; `docs/CORRESPONDANCE_ORIGINE.csv` généré ; un module à la fois, harnais vert à chaque module | la vérification des noms interdits passe sur tout le dépôt, harnais vert |
| [ ] | 5 | Interfaces plateforme (Windows) | `ft_fenetre`, `ft_entrees` (clavier, manette ; tactile prévu), `ft_audio` (mixage du jeu → flux de sortie), `ft_musique` (pistes CD → fichiers OGG), `ft_temps`, `ft_fichiers` (chemins `\` → `/`, insensibles à la casse, dossier ou paquet), `ft_reseau` (bouchon, DirectPlay retiré) ; backend SDL3 | le jeu tourne sous Windows sans DirectDraw, DirectSound, DirectInput ni `winmm` |
| [ ] | 6 | Rendu : interface et moteur logiciel | `ft_rendu` (création, image 8 bits + palette, primitives, présentation) ; moteur logiciel = rastériseur d'origine (assembleur gardé, Windows 32 bits) présenté par une texture | rendu identique au decomp sur le harnais (sommes de contrôle des images) |
| [ ] | 7 | Rendu Direct3D 11 (Windows) | premier moteur GPU, sur le modèle du rendu Glide ; bascule logiciel / Direct3D dans les options ; sortie comparée au moteur logiciel (écart d'image mesuré) | menus et course jouables en Direct3D 11 |
| [ ] | 8 | Assembleur hors rendu → C, 64 bits | mixeur de voix, décodeur CDP, aides spatiales, noyau de collision en C, chacun testé contre l'original (entrées aléatoires, sorties comparées) ; `FtAddress32` → vrais pointeurs ; plus aucun accès par adresse absolue ; lecture des fichiers par lecteurs petit-boutistes explicites | build Windows 64 bits (moteur Direct3D), harnais vert |
| [ ] | 9 | Évolutions Windows | écran large (champ de vision de la caméra, ancrage de l'interface), haute résolution, manette, réglages ; chaque évolution désactivable pour revenir au rendu d'origine | 4:3 d'origine et 16:9 au choix, harnais vert en mode d'origine |
| [ ] | 10 | Autres plateformes | Linux (Vulkan), macOS arm64 (Metal par MoltenVK), Android (NDK, Vulkan / OpenGL ES, données dans l'APK, contrôles tactiles), Web (Emscripten, WebGL 2, boucle confiée au navigateur, données préchargées) ; portage en C du rastériseur si le mode logiciel y est voulu | harnais vert sous Linux et macOS ; Android et Web jouables |

## Points d'attention

- **Flottants** : le jeu de 1997 calcule en x87 (80 bits), les compilateurs modernes en SSE. Le build de l'étape 1 force le x87 (`/arch:IA32`, `-mfpmath=387`) pour comparer à l'oracle ; ensuite le harnais travaille avec une tolérance.
- **Boucle principale** : `WinMain` → `RunGameFrame` ; Android et le Web imposent une boucle appelée de l'extérieur : prévoir dès l'étape 5 une fonction `ft_jeu_jouer_image()` qui joue une image.
- **Son CD** : les musiques sont des pistes audio du CD ; elles deviennent des fichiers lus par `ft_musique`.
- **Nommage** : le decomp donne déjà un nom à la plupart des routines ; les données nommées par adresse (`g_FtObservedAbsoluteData_*`, `g_FtOpaqueZeroFillRegion_*`) et les accès par décalage sont le gros du travail de l'étape 4 : on les nomme d'après leurs lecteurs et leurs écrivains, avec le harnais pour garantir que rien ne change.
- **Tests par routine** : `tooling/internal/behavior_diff.py` du decomp sert de base aux tests de l'étape 8.
- **Mise à jour de la référence** : quand le decomp corrige un défaut de comportement (exemple : `dae89b2b`, liste des ombres du décor), monter le sous-module et reporter la correction.
