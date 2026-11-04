# fun-tracks-recomp

Recompilation moderne et multiplateforme de Fun Tracks (Ignition Entertainment, 1997), à partir du C reconstruit par [fun-tracks-decomp](https://github.com/Karlos-fr/fun-tracks-decomp).

Cibles : Windows, Linux, macOS, Android, Web. Rendus : logiciel d'origine, Direct3D (Windows), Vulkan, OpenGL ES / WebGL.

Les données du jeu ne sont pas fournies : il faut une installation de Fun Tracks.

Feuille de route : [PLAN.md](PLAN.md).

## Compiler

Prérequis (Windows) : Visual Studio 2022 (outils C/C++ et MASM), CMake 3.28 ou plus.

```
git clone --recurse-submodules https://github.com/Karlos-fr/fun-tracks-recomp.git
cmake --preset windows-x86
cmake --build --preset windows-x86
```

Le jeu importé du decomp est `build/windows-x86/Release/fun_tracks_recomp.exe` : le lancer depuis le dossier d'une installation de Fun Tracks. Sous Windows 10/11, ce jeu 8 bits DirectDraw demande la compatibilité `DWM8And16BitMitigation` (variable `__COMPAT_LAYER` ou onglet Compatibilité). Les ressources d'origine (icône, dialogue du multijoueur) sont facultatives : voir `local/settings.cmake.example`.

### Réglages de la recomp

Au premier lancement, `fun_tracks_recomp.ini` est créé dans le dossier des données du jeu avec les
29 réglages et leurs valeurs par défaut. Les clés et les valeurs sont en anglais
(`engine=software`, `weather=rain`, `mipmaps=yes`…), sans espaces autour de `=`. Un fichier existant conserve
ses choix et ses commentaires ; ses anciennes clés et valeurs sont traduites à la lecture.
Les valeurs manquantes gardent leur défaut sans compléter le fichier existant.
Liste des clés, valeurs et anciens noms : [docs/SETTINGS.md](docs/SETTINGS.md).

### Jeu à plusieurs sur le même écran

Avec un moteur 3D, jusqu'à six joueurs : deux au plus au clavier (ses moitiés gauche et droite), les
autres à la manette. MULTI JOUEURS → ÉCRAN DIVISÉ : chaque manette rejoint ou quitte avec Y, la
moitié gauche du clavier avec une de ses touches ; puis tous choisissent leur voiture en même temps,
chacun dans son cadre. Les vues se partagent et se regroupent selon la course : les joueurs proches
partagent une vue, ceux qui s'écartent ont la leur (de 1 à 6 vues). Chaque joueur règle son appareil
et ses commandes (OPTIONS → JOUEURS, Select sur l'écran « rejoindre », ligne JOUEURS du menu pause) ;
celui qui met en pause pilote le menu de pause avec son appareil. Le moteur logiciel garde le jeu à
deux de 1997. Plan et choix : [docs/MULTIPLAYER_PLAN.md](docs/MULTIPLAYER_PLAN.md) ; clés des
joueurs : [docs/SETTINGS.md](docs/SETTINGS.md).

### Jeu en réseau

De 2 à 6 postes (PC ou console Android), un joueur par poste. MULTI JOUEURS → JEU EN RÉSEAU ouvre le
salon : NOM (celui du joueur 1, montré aux autres), CRÉER UNE PARTIE, ou rejoindre une partie. Les
parties du réseau local apparaissent seules dans la liste ; par Internet, saisir l'adresse de l'hôte
(IP ou nom) dans ADRESSE, puis REJOINDRE CETTE ADRESSE. Le nom et l'adresse se tapent au clavier
(clavier de l'écran sous Android) ou à la manette : haut et bas changent la dernière lettre, droite
en ajoute une, gauche l'efface. La suite est celle du jeu de 1997 : l'hôte choisit le mode
(course unique, temps limite ou poursuite), le circuit, et donne le départ.

- **Port** : UDP 17970 pour la partie, 17971 pour la recherche sur le réseau local (réglage
  `network_port`). Pour jouer par Internet, l'hôte ouvre ou redirige le port UDP 17970 de sa box
  vers son PC ; les invités n'ont rien à ouvrir.
- **Version** : tous les postes doivent avoir la même version de la recomp ; sinon l'hôte refuse
  l'invité (AUTRE VERSION).
- **Messages du salon** : PARTIE INTROUVABLE (adresse, port ou box), PARTIE COMMENCÉE (l'hôte a déjà
  lancé la course, ou la partie est pleine), PORT DÉJÀ PRIS (un autre jeu écoute déjà ce port),
  L'HÔTE EST PARTI. En course, un hôte qui disparaît est remarqué en quelques secondes.
- **Par Internet** : les voitures des autres sont lissées à l'affichage, et leur état part 30 fois
  par seconde si la liaison est lente. L'aller-retour et les pertes s'affichent sur la page de la
  partie.

Plan, choix et essais (plusieurs exemplaires sur un PC : `tools/net/net_games.py`) :
[docs/NETWORK_PLAN.md](docs/NETWORK_PLAN.md) ; ce que faisait l'original :
[docs/NETWORK_ANALYSIS.md](docs/NETWORK_ANALYSIS.md).

### Android (consoles portables à manette)

Prérequis : Android Studio (SDK, NDK 30 et CMake 4.1 installés par son gestionnaire de SDK), Python, et
l'icône du jeu d'origine réglée dans `local/settings.cmake` (`FT_ICON_FILE`, voir
`local/settings.cmake.example`). Avec le Java d'Android Studio (`JAVA_HOME`) :

```
cd android
gradlew assembleRelease
adb install -r app/build/outputs/apk/release/app-release.apk
```

Le paquet (ARM 64 bits, Android 10 au minimum) ne contient pas les données du jeu : copier le dossier
d'une installation de Fun Tracks dans `Android/data/com.karlos.funtracks/files/` de l'appareil
(adb ou câble USB). Dans les menus, les boutons de la manette sont changés en touches du jeu ; en
course, chaque manette conduit la voiture de son joueur par ses propres commandes, et la page des
touches du jeu accepte aussi les boutons (« PAD A »...). La partie Java de SDL est reprise de son archive à la
construction.

Vérification complète avant un commit : `powershell -File tools\check.ps1`.
Détecteurs d'erreurs (AddressSanitizer, UndefinedBehaviorSanitizer) sur les scénarios du harnais : `powershell -File tools\check_sanitizers.ps1 -GameDir <dossier du jeu>` (LLVM installé pour clang-cl).
Banc d'essai du rendu 3D (captures comparées à des références, enchaînements de courses) : `powershell -File tools\render_check.ps1 -GameDir <dossier du jeu>` (`-Update` pour reprendre les références, `-Stress N` pour N enchaînements).
Packs de textures (ligne TEXTURES des options graphiques, moteur 3D) : un sous-dossier de `packs\` dans les données du jeu, qui reprend les chemins des fichiers du jeu, une image de toute taille aux proportions de l'original par image remplacée (`CARS\Cars.tex\00.png` : page 0 de `CARS\Cars.tex` ; `LEVELS\Canada\CANADA.TEX\05\0_128_64_64.png` : une texture d'une page, compressée par la carte graphique et gardée dans `.cache` ; `H_pan1.pic\0_72_157_130.png` : un bloc de la planche `H_pan1.pic` ; `fonts\POS_H.LFT\0036.png` : une lettre) ; `tools\dump_textures.py` et `tools\dump_interface.py` extraient les images d'origine sous ces noms, `tools\make_pack.py` fabrique un pack à partir d'images de pages ou d'éléments de l'interface (docs/TEXTURE_PACKS_PLAN.md).
Architecture de la couche recomp (le jeu déclare, le rendu exécute) : [docs/RECOMP_LAYER_PLAN.md](docs/RECOMP_LAYER_PLAN.md).
Conventions de code : [CONVENTIONS.md](CONVENTIONS.md).
### Version 3dfx

En 3D, OPTIONS → 3DFX règle les différences de rendu de l'édition 3dfx de 1997 (`fun_3dfx.exe`), une
par ligne ou toutes d'un coup (PRÉRÉGLAGE) : effets des atlas TFX en vraies couleurs, décor redessiné
des circuits, pluie en traits lumineux, ombres semi-transparentes, couleurs 16 bits tramées. Analyse,
comparaisons avec l'original et outils : [docs/3DFX_PLAN.md](docs/3DFX_PLAN.md).
Publier une version alpha (fichiers, CHANGELOG, README du dépôt des versions) : [docs/RELEASE.md](docs/RELEASE.md).
