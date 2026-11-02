# Plan : Linux ARM 64 bits pour les consoles portables (PortMaster)

But : une version Linux ARM 64 bits du jeu pour les consoles portables sous Linux (Anbernic et
autres), distribuée par [PortMaster](https://portmaster.games). Elle embarque les deux moteurs, le
logiciel d'origine et la 3D (Vulkan), et le joueur choisit dans les options, comme sur PC.
Demande : [issue 9](https://github.com/Karlos-fr/fun-tracks-recomp-releases/issues/9) (telemak0,
qui propose d'essayer sur deux appareils).

## Constat (2 novembre 2026)

- Le jeu tourne déjà en ARM 64 bits sous Android (noyau Linux, clang, `-Werror`) : le code de 1997
  et la couche recomp ne dépendent pas de Windows.
- `platform/ft_fs.c` retrouve les fichiers du jeu sans tenir compte de la casse : les dossiers
  copiés tels quels (`LEVELS`, `fun_win.btz`…) marchent sur un système de fichiers Linux.
- Manette par SDL3, déjà réglée pour Android (console AYN Odin 2 Portal).
- Le preset `linux-core` ne compile que le cœur portable (`FT_CORE_ONLY`), pas le jeu complet.
- 3D : wgpu-native `v29.0.1.1` publie `wgpu-linux-aarch64-release.zip` et
  `wgpu-linux-x86_64-release.zip` ; `render/render.cmake` ne connaît que Windows et Android.
- `create_window_surface` (`render/ft_render_webgpu.c`) ne crée une surface que sous Windows et
  Android ; ailleurs elle rend NULL, et `ft_render_create` se replie sur le moteur logiciel
  (`render/ft_render.c`, « repli sur le moteur logiciel »).
- La liste des moteurs (`s_engines`, `render/ft_render.c`) propose déjà logiciel et Vulkan hors
  Windows et Apple.
- Mise à jour du jeu (`platform/ft_update.c`) : Windows seulement ; PortMaster met à jour ses
  ports lui-même.
- Consoles visées :
  - puce H700 (RG35XX, RG40XX, RG CubeXX…), Mali-G31 : OpenGL ES seulement, pas de Vulkan →
    moteur logiciel ;
  - RK3566 (RG353, RG503, RG ARC…), Mali-G52 : Vulkan possible avec un Mesa récent (PanVK, par
    exemple ROCKNIX) → 3D à essayer ;
  - écran 640 × 480 le plus souvent : le 4:3 du jeu sans bandes.
- Beaucoup de ces systèmes n'ont pas de bureau : SDL affiche directement sur l'écran (KMSDRM).
  wgpu ne sait pas dessiner ainsi ; il lui faut une fenêtre Wayland (ou X11).
- Documentation de PortMaster (lue le 2 novembre 2026) :
  - ports compilés sous Ubuntu 22.04 (chroot arm64 ou compilation croisée) ;
  - pas de Vulkan ni de X11 sur la base commune ; Westonpack (serveur Wayland lancé avec le jeu)
    n'apporte qu'un Vulkan logiciel (Lavapipe), bien trop lent pour la scène 3D : il ne sert pas ;
  - la 3D ne marchera donc que là où le système fournit lui-même Vulkan et Wayland (ROCKNIX sur
    Panfrost, à confirmer sur appareil) ; ailleurs, repli logiciel ;
  - paquet : `port.json`, `gameinfo.xml`, `README.md`, capture 4:3 d'au moins 640 × 480 d'une
    course, `Fun Tracks.sh`, dossier `funtracks/` ; essais documentés sur plusieurs systèmes
    (AmberELEC, dArkOS, muOS, ROCKNIX, Knulli) exigés avant la demande d'ajout.

## Principes

- **Une seule version, deux moteurs** : logiciel par défaut dans le paquet PortMaster (sûr sur
  toutes les consoles), 3D au choix (ligne MOTEUR, F11, `engine` du `.ini`).
- **Repli sûr** : sans Vulkan ou sans surface, le jeu démarre en logiciel, sans écran noir.
- **Couche recomp seulement** : le code de 1997 ne change pas.
- **Mêmes calculs partout** : les courses restent identiques entre Windows, Android et Linux
  (calculs par ft_math, comme sur l'ARM d'Android).
- Pas d'appareil chez nous : chaque étape sur console passe par les essais de telemak0 ; sur PC,
  essais sous WSL.

## Étapes

### Étape 1 — Compiler le jeu complet sous Linux

- `render/render.cmake` : archives wgpu-native `linux-aarch64` et `linux-x86_64`, avec leurs
  empreintes SHA256 ; liens `dl m pthread`.
- `game/game.cmake` : exécutable Linux (le mot-clé `WIN32` d'`add_executable` ne joue que sous
  Windows) ; vérifier les bibliothèques liées.
- SDL3 compilé avec le jeu (statique) avec les pilotes vidéo KMSDRM, Wayland et X11, et l'audio
  ALSA et PulseAudio/PipeWire (en-têtes installés par `tools/linux/setup_ubuntu.sh`).
- Presets `linux-x64` et `linux-arm64` dans `CMakePresets.json` ; compilation croisée ARM par
  `tools/linux/aarch64-linux-gnu.cmake` ; `tools/linux/build_release.sh` compile les deux.
- Corriger ce que gcc et clang refusent avec `-Werror` (comme les deux corrections pour Android
  du 2 novembre).

Fini quand : `linux-x64` compile sous WSL et le jeu y démarre en logiciel avec les fichiers du jeu.

### Étape 2 — Surface 3D Wayland et X11

- `create_window_surface` : surface Wayland (`SDL_PROP_WINDOW_WAYLAND_DISPLAY_POINTER`,
  `..._SURFACE_POINTER`) ou X11 (`SDL_PROP_WINDOW_X11_DISPLAY_POINTER`, `..._WINDOW_NUMBER`),
  selon le pilote vidéo de SDL ; NULL en KMSDRM (repli logiciel).
- Lancement rapide (préparation de la 3D sur un autre fil) : l'activer aussi sous Linux si la
  surface se crée sans souci depuis ce fil, sinon le garder à Windows.

Fini quand : sous WSL (WSLg, Wayland), le moteur 3D s'affiche, et le repli logiciel marche en
forçant un pilote sans Vulkan.

### Étape 3 — Version ARM 64 bits compatible avec les vieux systèmes

- Compilation croisée depuis un Ubuntu 22.04 (WSL), la base des ports PortMaster (glibc 2.35) :
  compilateurs `aarch64-linux-gnu` et bibliothèques arm64 du multiarch.
- Vérifier les dépendances de l'exécutable (`ldd`, versions de glibc demandées) : seulement la
  glibc, libm, libdl, libpthread ; le reste (SDL3, ENet, stb, wgpu) est dans l'exécutable.
- `tools/linux/build_release.sh` affiche les bibliothèques demandées et la plus haute version
  de glibc exigée ; elle va dans `min_glibc` de `port.json`.

Fini quand : un exécutable `aarch64` qui ne demande pas de glibc plus récente que 2.35.

### Étape 4 — Premier essai sur console

- Fichier joint à une pré-version : `FunTracks-X.Y.Z-alpha-linux-arm64.tar.gz` (exécutable,
  `fun_tracks_recomp.ini` avec `engine=software`, court README d'installation).
- Message sur l'issue 9 : modèles et systèmes de telemak0 (muOS, Knulli, ROCKNIX, ArkOS…),
  journal (`SDL_Log`) à renvoyer, essais à faire : démarrage, menus, une course, manette, son,
  puis le moteur 3D sur une console avec Vulkan.

Fini quand : le jeu tourne en logiciel sur au moins une console de telemak0, retours notés ici.

### Étape 5 — Paquet PortMaster

- Dossier du port selon les règles de PortMaster (dépôt PortMaster-New), dans
  `packaging/portmaster/funtracks/` :
  - `Fun Tracks.sh` : script de lancement (`control.txt` de PortMaster, `gptokeyb` pour quitter
    par une combinaison de boutons, journal `log.txt`) ; le jeu est lancé directement : SDL prend
    Wayland si le système en a un (3D possible), KMSDRM sinon ;
  - `funtracks/` : l'exécutable `funtracks.aarch64`, le `.ini` de départ (`engine=software`, copié
    au premier lancement), et `gamedata/` pour les fichiers du jeu (fournis par le joueur, jamais
    dans le paquet) ;
  - `port.json`, `gameinfo.xml`, `README.md` du port, capture d'écran ; valeurs de `port.json`
    (`availability`, `min_glibc`) à vérifier avec le générateur de portmaster.games.
- Message clair au lancement s'il manque les fichiers du jeu.
- Proposer le port à PortMaster (demande d'ajout), après les essais de l'étape 4.

Fini quand : le paquet s'installe et se lance par PortMaster sur une console de telemak0.

### Étape 6 — 3D sur les consoles qui ont Vulkan

- Essais de telemak0 sur un système avec Vulkan et Wayland (ROCKNIX sur Panfrost, RK3566 ou plus
  puissant) : démarrage, images par seconde avec les améliorations coupées, puis une par une.
- Si besoin, réglages de départ plus légers pour ces puces (dans le `.ini` du paquet seulement).

Fini quand : on sait sur quelles consoles la 3D est jouable, et c'est écrit dans le README du port.

### Étape 7 — Publication

- Suivre `docs/RELEASE.md`, avec les fichiers Linux en plus (ARM 64 bits, et x86_64 pour les PC
  sous Linux, qui sort de l'étape 1).
- `docs/RELEASE.md`, CHANGELOG et les six README : installation Linux et PortMaster, limites.

## Suivi

- 2 novembre 2026 : étapes 1, 2 et 5 écrites sans environnement Linux (archives wgpu-native Linux,
  surface Wayland et X11, presets, scripts `tools/linux/`, paquet `packaging/portmaster/`) ; pas
  encore compilé : WSL (Ubuntu 22.04) à installer.
- 2 novembre 2026, WSL installé (Ubuntu 22.04 importé sur D:, image officielle de Canonical) :
  - compilation par **clang** (comme Android) : gcc refuse les `__cdecl` du code de 1997 ;
    `tools/linux/build_release.sh` produit `funtracks.x86_64` et `funtracks.aarch64`, qui ne
    demandent que la glibc 2.35, libm, libstdc++ et libgcc_s ; SDL3 a KMSDRM, Wayland, X11, ALSA,
    PulseAudio, PipeWire, GLES2 et Vulkan ;
  - corrections pour clang et la glibc : lecture de l'icône seulement quand elle est fournie, ENet en
    gnu11 (getaddrinfo), verrou du harnais par fcntl hors Windows ;
  - **hasard identique partout** : `rand` et `srand` de la bibliothèque C changeaient d'une
    plate-forme à l'autre (Microsoft, glibc, Android), donc les courses ; remplacés par `ft_rand` et
    `ft_srand` (platform/ft_math), la suite de Microsoft avec laquelle le jeu de 1997 était lié.
    Windows inchangé (course et menus identiques à la référence, 32 et 64 bits) ;
  - **pas de multiplication-addition fusionnée** hors MSVC (`-ffp-contract=off` pour tout le projet,
    CMakeLists.txt) : l'ARM fusionnait les calculs de la couche recomp (ft_math…), et une voiture
    s'écartait au dernier bit au tick 928 ; version ARM sous émulation (qemu) ensuite : course simple
    1 620 images identiques sur 1 620 ;
  - harnais sous Linux PC : course simple 1 618 images identiques sur 1 620, menus 857 sur 863 ;
    reste un bout de ligne (34 pixels, ligne 137) du décor des menus aux ticks 545-546, et la ligne
    MISES A JOUR, propre à Windows dans un écran de défilement ; version ARM sous émulation (qemu) :
    menus 863 sur 863 ;
  - 3D sous WSLg (Wayland) avec un Vulkan logiciel (lavapipe, sans la carte graphique) : le moteur 3D
    démarre et affiche ; sans aucune carte Vulkan, wgpu arrêtait le jeu en créant la surface :
    les cartes sont comptées d'abord, et le jeu se replie sur le moteur logiciel (choix gardé) ;
  - appareils de telemak0 : RG35XX Plus et RG35XX-H (puce H700, Mali-G31, 1 Go, 640 × 480), Knulli
    à jour avec PortMaster ; des amis sous muOS sur des consoles voisines ; pas de Vulkan en
    pratique → moteur logiciel. Les packs de textures HD (seulement utiles en 3D) ne se fabriquent
    plus qu'avec le moteur 3D choisi, au lancement ou au passage en 3D ;
  - paquet : `tools/linux/package_portmaster.py` (capture faite avec le harnais, non versionnée)
    donne `build/portmaster/funtracks/` et `funtracks.zip` ; script de lancement essayé sous WSL
    avec un faux `control.txt` (message sans fichiers du jeu, réglages de départ, lancement).

## Hors de ce plan

- 3D en OpenGL ES (wgpu sait le faire) pour les puces sans Vulkan : seulement si l'étape 6 montre
  un vrai besoin ; ces puces sont sans doute trop faibles pour la scène 3D.
- Mise à jour automatique sous Linux : PortMaster s'en charge.
