# Plan : le jeu en réseau

But : jouer à plusieurs postes, d'abord sur le réseau local comme en 1997, puis par Internet, sous
Windows et Android, avec le code de partie de l'original. Analyse de départ :
[NETWORK_ANALYSIS.md](NETWORK_ANALYSIS.md).

## Principes

- **Le code de la partie reste celui de l'original** (`multiplayer_sync.c`, `game_lifecycle_graphics.c`) :
  mêmes messages, mêmes étapes, même topologie en étoile (l'hôte calcule l'IA et renvoie toutes les
  voitures). Seul le transport change, derrière `platform/ft_net.h`, dont l'interface suit déjà
  DirectPlay.
- **Le moteur logiciel et le harnais restent identiques** : sans réseau, rien ne change.
- **Même code sous Windows et Android.**
- Les ajouts modernes (lissage, salon) sont dans la couche recomp, pas dans le code d'origine.

## Choix techniques

- **Transport : UDP, avec la bibliothèque ENet** (licence MIT, petite, utilisée par de nombreux jeux) :
  messages fiables et ordonnés pour l'échange avant la course et les événements, non fiables pour
  l'état des voitures à chaque image, connexion, déconnexion et délai d'expiration. Récupérée par
  `FetchContent` comme SDL ; elle compile pour Windows et Android.
- **Port** : 17970 par défaut, réglable (`network_port` dans le fichier de réglages).
- **Découverte sur le réseau local** : l'hôte répond à une diffusion UDP (nom de la partie, nombre
  de joueurs, circuit, version) ; le salon liste les parties trouvées.
- **Par Internet** : rejoindre par adresse (IP ou nom) et port ; l'hôte ouvre son port sur sa box.
  Pas de serveur central ni de relais dans ce plan.
- **Version** : une partie n'accepte que la même version de la recomp et les mêmes données du jeu
  (empreinte des fichiers de circuit), vérifiées à la connexion.

## Étapes

### Étape 1 — Transport réel derrière `ft_net.h`

- ENet ajouté au build (Windows 32 et 64 bits, Android).
- `ft_net.c` : créer une partie (hôte), rejoindre une adresse, liste des joueurs, envoi fiable ou
  non selon le type de message (5 : non fiable ; les autres : fiables), réception, départ d'un
  joueur (événement 102), départ de l'hôte (100).
- Permission `INTERNET` dans le manifeste Android.
- Outil de test : deux exemplaires du jeu sur le même PC (hôte et invité en `127.0.0.1`), pilotés par
  le harnais (commandes de scénario `host` et `join <adresse>`).

Fini quand : deux exemplaires sur le même PC passent les quatre étapes de l'original et font une
course ensemble, chacun voyant la voiture de l'autre.

**Fait (2026-10-29).** `python tools/net/net_games.py --game <jeu> --host
tools/net/scenarios/host_race.txt --guest tools/net/scenarios/guest_race.txt --output <dossier> --3d`
: l'invité joue sur une copie du jeu (chaque poste a son `fun_win.btz`) ; la commande `autopilot`
ne sert qu'à l'hôte, car chez un invité les voitures de l'IA sont conduites par l'hôte.

### Étape 2 — Salon dans les menus

- Le dialogue DirectPlay est remplacé par une page en capsules (`menu_pills`), ouverte par
  MULTI JOUEURS → RÉSEAU : CRÉER UNE PARTIE, REJOINDRE (parties du réseau local, ou adresse saisie),
  nom du joueur.
- La page de session d'origine (joueurs connectés, attente de l'hôte) reste celle du jeu.
- Saisie de l'adresse au clavier et à la manette (clavier à l'écran simple).

Fini quand : créer et rejoindre se fait sans ligne de commande, sur Windows et Android.

**Fait (2026-10-29)** : `game/application/network_lobby.c` (NOM, CRÉER UNE PARTIE, ADRESSE, REJOINDRE
CETTE ADRESSE, parties du réseau local), découverte par `ft_net_discovery_*` (question diffusée sur
le port de la partie + 1, réponse de chaque hôte), saisie par `ft_window_set_text_input` et
`ft_input_read_text` (clavier de l'écran sous Android) ou à la manette. Réglages `network_port` et
`network_address` (docs/SETTINGS.md). Essais : `tools/net/net_games.py` avec les scénarios `lobby_*`,
en 3D et avec le moteur logiciel (le panneau se resserre puis défile sur l'image de 200 lignes).
Android : compilé, reste à essayer sur la console.

### Étape 3 — Réseau local fidèle

- Course complète à 2, 3 et 6 postes sur le réseau local (PC et console Android) : les quatre modes
  autorisés par l'original, élimination en poursuite, arrivée, résultats, relance par l'hôte,
  départ d'un joueur ou de l'hôte.
- Pause en réseau comme l'original (la partie continue).

Fini quand : ces cas passent entre deux PC et entre un PC et la console.

**Fait sur un PC (2026-10-29)**, plusieurs exemplaires lancés par `tools/net/net_games.py` (`--guest`
répété) : courses à 2, 3 et 6 postes ; course unique, temps limite (une voiture par joueur) et
poursuite (éliminations, l'invité éliminé attend l'hôte) — le championnat est grisé en réseau,
comme dans l'original ; arrivée et résultats ; relance par l'hôte (101) ; départ d'un invité (102)
et de l'hôte (100) ; pause d'un invité pendant que la course continue. Scénarios dans
`tools/net/scenarios`. Corrections apportées en chemin :
- ENet tourne sur un fil à lui (comme DirectPlay) : un poste qui charge un circuit ou des menus
  pendant plusieurs secondes ne perd plus sa liaison ;
- l'hôte ferme sa partie aux nouveaux joueurs dès la fin de l'échange (un retardataire restait
  bloqué), et la rouvre sur la page de session (`ft_net_set_session_open`) ;
- en 3D, la pause en réseau ne clignote plus (l'image était présentée deux fois par tour) ;
- deux lectures hors des tableaux, trouvées par AddressSanitizer : la sonde du sol d'une voiture
  distante sortie de la grille du circuit, et le seuil lu pendant un éclair dans la case qui suit
  le tableau des voitures (défaut d'origine).
**Entre un PC et la console Android (2026-10-30)**, sur le Wi-Fi de la maison : la console trouve
seule la partie du PC dans le salon et la rejoint ; choix des deux postes, page de session (ping
14 à 25 ms), course à six (deux joueurs et l'IA), chacun voyant la voiture de l'autre ; pause de la
console pendant que la course continue sur le PC ; relance par l'hôte (101) ; départ de la console
(102) et de l'hôte (100). Corrigés en chemin : une image sur deux noire sous la pause en réseau sur
la console (images plus fréquentes que l'unité de temps du jeu), l'arrêt au retour du jeu au premier
plan sous Android, les crédits qui cachaient le salon. Reste à essayer entre deux PC.

### Étape 4 — Jouer par Internet

- **Lissage des voitures distantes** (couche recomp, sans toucher à la simulation) : affichage des
  voitures distantes avec un léger retard (interpolation entre les deux derniers états reçus, déjà
  gardés par l'original), puis extrapolation courte si un paquet manque.
- **Débit** : état des voitures envoyé 30 fois par seconde au lieu de 60 si la liaison est lente ;
  paquet compacté (flottants 32 bits au lieu de 64) seulement entre deux recomps, l'original n'étant
  plus en jeu.
- Mesure de la latence et de la perte, affichées dans la page de session.
- Essai avec une latence simulée (100 et 200 ms, 2 % de perte) sur le même PC.

Fini quand : à 150 ms de latence simulée, les voitures distantes avancent sans saut visible.

**Fait (2026-10-29).** Ce qui a été fait, et en quoi cela s'écarte des idées de départ :
- **Lissage** (`game/application/remote_car_smoothing.c`) : plutôt qu'un affichage en retard, un
  décalage d'affichage par voiture distante, qui absorbe chaque correction d'un paquet puis
  s'efface en une dizaine d'images ; un replacement (plus de 400 unités) est montré tel quel. La
  simulation n'est pas touchée : la position décalée ne sert qu'à placer les objets de la voiture.
- **Débit** (`platform/ft_net.c`) : sur une liaison lente (aller-retour de plus de 80 ms ou plus de
  2 % de pertes), l'état de chaque voiture part 30 fois par seconde, le plus récent seulement. Au
  lieu de flottants 32 bits, les paquets sont compressés par ENet (codeur d'intervalle) : les
  valeurs restent exactes. Un état qui porte un événement de partie part avec garantie.
- **Mesure** : aller-retour et pertes de la liaison la plus faible sous le circuit, sur la page de
  session (`ft_net_get_link_quality`).
- **Essais** : commandes `net_delay` et `net_loss` du harnais (simulateur dans `ft_net.c`),
  scénarios `host_internet` et `guest_internet`, mesure par `tools/net/remote_motion.py` (position
  simulée dans la trace, position affichée dans `motion.txt` avec `FT_NET_MOTION_LOG=1`). Voiture
  de l'hôte vue chez l'invité, images irrégulières (pas d'image s'écartant de plus de 100 % des pas
  voisins) : voiture locale 1 ; réseau local 85 simulées, 3 affichées ; 150 ms et 2 % de pertes
  205 simulées et 4 sauts, 1 affichée et aucun saut ; 200 ms, 253 simulées, 3 affichées.
- En chemin : l'attente du départ (étape 3 de la synchronisation) montre l'écran d'attente au lieu
  de tourner à vide pendant un aller-retour.

### Étape 5 — Finitions et documentation

- Messages clairs : partie introuvable, version différente, hôte parti, port fermé.
- `docs/SETTINGS.md` (port, nom du joueur), README (jouer en réseau, ouvrir le port), CHANGELOG.

**Fait (2026-10-29).** Le transport donne la raison d'un échec (`ft_net_last_failure`) ; le salon
revient alors avec un message à la place de l'aide : PARTIE INTROUVABLE (aucune réponse : adresse,
port ou box), PARTIE COMMENCÉE (refus de l'hôte : course lancée ou partie pleine), AUTRE VERSION
(l'invité donne sa version au bonjour ; une autre est refusée), PORT DÉJÀ PRIS (créer). L'HÔTE EST
PARTI ramène au salon un invité qui attendait sur la page de session ; en course, un hôte disparu
sans prévenir compte comme un hôte qui quitte (message d'origine, retour au menu). Une liaison
muette est perdue en 3 à 8 secondes. Le nom du joueur est celui du joueur 1 des menus (pas de
réglage à part) ; port et dernière adresse : `docs/SETTINGS.md`. README : « Jeu en réseau ».

## Hors de ce plan

- Plusieurs joueurs sur un même poste en réseau (écran partagé + réseau).
- Site pour publier et rejoindre des parties en ligne (voir `BACKLOG.md`).
- Serveur qui calcule la course à la place de l'hôte.
- Compatibilité avec le `FUN_WIN.EXE` d'origine (DirectPlay).
