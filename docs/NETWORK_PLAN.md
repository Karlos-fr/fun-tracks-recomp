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

### Étape 2 — Salon dans les menus

- Le dialogue DirectPlay est remplacé par une page en capsules (`menu_pills`), ouverte par
  MULTI JOUEURS → RÉSEAU : CRÉER UNE PARTIE, REJOINDRE (parties du réseau local, ou adresse saisie),
  nom du joueur.
- La page de session d'origine (joueurs connectés, attente de l'hôte) reste celle du jeu.
- Saisie de l'adresse au clavier et à la manette (clavier à l'écran simple).

Fini quand : créer et rejoindre se fait sans ligne de commande, sur Windows et Android.

### Étape 3 — Réseau local fidèle

- Course complète à 2, 3 et 6 postes sur le réseau local (PC et console Android) : les quatre modes
  autorisés par l'original, élimination en poursuite, arrivée, résultats, relance par l'hôte,
  départ d'un joueur ou de l'hôte.
- Pause en réseau comme l'original (la partie continue).

Fini quand : ces cas passent entre deux PC et entre un PC et la console.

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

### Étape 5 — Finitions et documentation

- Messages clairs : partie introuvable, version différente, hôte parti, port fermé.
- `docs/SETTINGS.md` (port, nom du joueur), README (jouer en réseau, ouvrir le port), CHANGELOG.

## Suite, dans une autre session : un site pour publier et rejoindre des parties

Un site web, avec un petit service à côté :
- **liste des parties** : l'hôte publie sa partie (nom, circuit, places libres, version) ; les
  joueurs la voient sur le site et dans le salon du jeu, et la rejoignent sans échanger d'adresse ;
- **mise en relation** : le service donne à chacun l'adresse publique de l'autre pour que la
  connexion traverse les box (perçage UDP) ; un relais seulement en dernier recours.
Le jeu par adresse reste possible sans le site. Un serveur qui calcule la course n'est pas prévu :
le modèle de l'original (l'hôte calcule) suffit entre amis.

## Hors de ce plan

- Plusieurs joueurs sur un même poste en réseau (écran partagé + réseau).
- Serveur qui calcule la course à la place de l'hôte.
- Compatibilité avec le `FUN_WIN.EXE` d'origine (DirectPlay).
