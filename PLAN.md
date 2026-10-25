# Plan du socle de la recomp

Objectif : à partir du C reconstruit de `fun-tracks-decomp`, un jeu qui se compile et tourne sur Windows, Linux, macOS, Android et Web, avec des moteurs de rendu interchangeables (logiciel d'origine, Direct3D sous Windows, Vulkan, OpenGL ES / WebGL), sans perdre le comportement d'origine.

Règles :
- La référence est `fun-tracks-decomp` au commit `dae89b2b` (sous-module `reference/decomp`, épinglé). Elle reste la vérité sur le jeu de 1997 ; une correction utile là-bas est reportée ici à la main.
- Chaque étape garde le jeu jouable et passe le harnais de comparaison (étape 2) avant la suivante.
- Les données du jeu et les exécutables d'origine ne sont jamais versionnés : le chemin d'une installation est donné à la configuration. Dépôt privé (le code dérive d'un exécutable sous droits).
- Langage : C11 pour le jeu ; C ou C++ seulement dans une couche plateforme ou un moteur de rendu qui le demande (Direct3D, Metal).

## Architecture visée

```
game/        le jeu (C du decomp, nettoyé) : simulation, menus, course, IA
render/      interface ft_render + moteurs : software (rastériseur d'origine),
             d3d11 (Windows), vulkan (Windows, Linux, Android), gles (Android, Web),
             metal par MoltenVK (macOS) ; choix à la compilation, puis à l'exécution
platform/    interfaces ft_window, ft_input, ft_audio, ft_time, ft_fs, ft_music, ft_net
             backends : sdl3 (toutes plateformes), win32 (optionnel)
tests/       harnais de comparaison, tests par routine
reference/   sous-module fun-tracks-decomp (oracle)
```

Le jeu n'appelle plus Windows ni DirectX : il appelle ces interfaces. Le moteur de rendu reçoit des primitives (triangles texturés, sprites, image 8 bits + palette) ; le moteur logiciel les rastérise comme en 1997, les moteurs GPU les tracent. Le rendu Glide de `fun_3dfx.exe` (72 % de code commun avec FUN_WIN, voir `fun_3dfx/PLAN.md` du decomp) sert de modèle pour l'interface GPU : il montre comment le jeu lui-même découpait son rendu pour une carte 3D.

## Étapes

| Fait | # | Étape | Travail | Fini quand |
|---|---|---|---|---|
| [ ] | 0 | Dépôt | arborescence ci-dessus, sous-module `reference/decomp` à `dae89b2b`, CMake + presets (windows-x86, linux, macos, android, web), `.gitignore` des données, CI de compilation | le dépôt compile un exécutable vide sur les 5 cibles en CI |
| [ ] | 1 | Import | copie du C de `reference/decomp/src` (jeu, `world`, `raster`, `engine`, en-têtes communs) et des modules MASM ; build Windows **32 bits** avec un compilateur moderne (clang-cl puis MSVC), couche Windows d'origine conservée (DirectDraw, DirectSound, DirectInput, `winmm`) | le jeu se lance, menus et course jouables, comme l'EXE du decomp |
| [ ] | 2 | Harnais de comparaison | mode déterministe (horloge figée dans `ComputeFrameDelta` / `UpdateAndReadClampedApplicationTimeDelta`, graine du hasard fixe), script de touches, capture de l'image 8 bits à des images données (somme de contrôle + PNG), relecture d'une course par le fantôme (`RecordActiveCarGhostFrame`) avec positions, temps et classement par image ; oracle : l'EXE du decomp, et l'original pour contrôle | une course scriptée donne les mêmes images et les mêmes positions que l'oracle (tolérance documentée pour les flottants) |
| [ ] | 3 | Assainissement | build clang 32 bits avec ASan et UBSan ; corriger : débordements de 1996 (table `0x0051FEAC`, tampon RGB `0x0051FB70` de `resource_memory`), variables lues ensemble par un seul pointeur (cas de `g_FtCanadaShadowTables`), routines au flot différent du decomp (`0x004476F0` et les 5 autres du registre des flots) vérifiées une par une | zéro alerte des sanitizers sur le harnais, harnais toujours vert |
| [ ] | 4 | Interfaces plateforme | `ft_window`, `ft_input` (clavier, manette, tactile), `ft_audio` (mixage du jeu → flux de sortie), `ft_music` (pistes CD → fichiers audio), `ft_time`, `ft_fs` (chemins `\` → `/`, insensibles à la casse, lecture depuis un dossier ou un paquet), `ft_net` (bouchon : DirectPlay retiré, multijoueur plus tard) ; backend SDL3 pour tout | le jeu tourne sous Windows avec le seul backend SDL3, sans DirectX ni `winmm` |
| [ ] | 5 | Interface de rendu, moteur logiciel | `ft_render` (création, image 8 bits + palette, primitives, présentation) ; premier moteur : rastériseur d'origine dans une image mémoire présentée par une texture SDL | rendu identique au decomp sur le harnais (sommes de contrôle des images) |
| [ ] | 6 | Assembleur → C | réécrire en C les modules MASM : noyaux du rastériseur et du tracé de triangles, spans, blit, mixeur de voix, décodeur vidéo CDP, échantillonnage de triangles, blocs `.bss` assembleur ; chaque routine testée contre l'originale (entrées aléatoires, sorties comparées octet pour octet) | plus aucun fichier `.asm` ; harnais vert |
| [ ] | 7 | 64 bits | remplacer `FtAddress32` (adresses rangées dans des entiers) par de vrais pointeurs ; retirer les accès par adresse absolue (`g_FtObservedAbsoluteData_*`, `absolute_symbols.h`) au profit de structures nommées ; lecture des fichiers par des lecteurs petit-boutistes explicites (plus de `struct` plaquées sur les fichiers) | build 64 bits Windows et Linux, harnais vert |
| [ ] | 8 | Plateformes | Linux (gcc/clang), macOS arm64, Android (NDK, données dans l'APK ou le stockage, contrôles tactiles), Web (Emscripten : boucle du jeu rendue à l'appelant via `emscripten_set_main_loop`, données préchargées) | le harnais passe sur Linux et macOS ; Android et Web jouables |
| [ ] | 9 | Moteurs GPU | Direct3D 11 (Windows), Vulkan (Windows, Linux, Android), OpenGL ES 3 / WebGL 2 (Android, Web), Metal par MoltenVK (macOS) ; choix à la compilation puis à l'exécution ; sortie comparée au moteur logiciel (écart d'image mesuré, pas l'égalité) | les quatre moteurs affichent menus et course ; bascule dans les options |
| [ ] | 10 | Évolutions | écran large (champ de vision de la caméra, ancrage de l'interface), haute résolution, manette, réglages ; chaque évolution désactivable pour revenir au rendu d'origine | 4:3 d'origine et 16:9 au choix, harnais vert en mode d'origine |

## Points d'attention

- **Flottants** : le jeu de 1997 calcule en x87 (80 bits) ; les compilateurs modernes en SSE. Le build de l'étape 1 force le x87 (`/arch:IA32`, `-mfpmath=387`) pour comparer à l'oracle ; ensuite le harnais travaille avec une tolérance.
- **Boucle principale** : `WinMain` → `RunGameFrame` ; Android et le Web imposent une boucle appelée de l'extérieur : découper l'image du jeu en une fonction `ft_game_frame()`.
- **Son CD** : les musiques sont des pistes audio du CD ; elles deviennent des fichiers (OGG) lus par `ft_music`.
- **Tests par routine** : `tooling/internal/behavior_diff.py` du decomp sert de base aux tests de l'étape 6.
- **Mise à jour de la référence** : quand le decomp corrige un défaut de comportement (exemple : `dae89b2b`, liste des ombres du décor), monter le sous-module et reporter la correction.
