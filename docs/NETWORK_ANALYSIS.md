# Le jeu en réseau de l'original

Relevé du code repris de `FUN_WIN.EXE` (2026-10-29), avant d'écrire un plan pour le réseau de la
recomp. Sources : `game/application/multiplayer_sync.c` (0x0040CDD0-0x0040E5EA),
`platform/ft_net.c` (couche DirectPlay 0x00459E70-0x0045AE7C), `game_lifecycle_graphics.c`,
`update_race_cars.c`, `handle_race_elimination.c`, `update_and_render_main_menu.c`.

## Transport : DirectPlay

- DirectPlay 2 (`dplayx.dll`, interface `IDirectPlay2A`) : un dialogue Windows choisit le
  fournisseur (IPX, TCP/IP, modem, câble série), puis crée une session (hôte) ou en rejoint une.
  Les sessions sont reconnues par un GUID propre à Fun Tracks.
- Messages envoyés à un joueur ou à tous ; lecture sans attente. DirectPlay assure la livraison.
- Dans la recomp, `platform/ft_net.c` est un bouchon qui suit la même interface : aucune session
  n'est trouvée, aucun message ne part. Le code du jeu au-dessus est complet.

## Rôles et places

- `g_race_network_mode` : 2 sans réseau, 3 hôte, 4 invité.
- Jusqu'à 6 joueurs (table des places de la page de session pour 1 à 6 joueurs), un par poste ;
  les places restantes (8 voitures au plus) vont aux voitures de l'IA.
- Chez l'hôte, l'hôte est le participant 0 ; le joueur DirectPlay n devient le participant n + 1.
  Chez un invité, sa propre voiture est toujours l'indice 0 : son numéro est échangé avec 0
  (`ft_app_swap_zero_and_selected_session_entry_index`).
- L'hôte choisit le mode, le circuit, la difficulté et les obstacles. Le championnat est grisé en
  réseau ; en mode temps limite, une voiture par joueur seulement.

## Avant la course : quatre étapes

| Étape | Hôte | Invité |
|---|---|---|
| 1 (toutes les 6 images) | numéro de chaque joueur (message 1), réglages et participants (6 : nombre, ordre, voitures, commandes, noms, circuit, mode, difficulté, obstacles) | attend son numéro, envoie sa voiture et son nom (7) |
| 2 | fin de l'échange (8) | recopie les réglages reçus, index échangés ; passe au message 8 |
| 3 | attend le « chargé » de tous (9), répond « tous prêts » (10) | envoie 9 toutes les 6 images jusqu'au 10 |
| 4 | attend « prêt à partir » de tous (3), donne le départ (4) | envoie 3 toutes les 11 images jusqu'au 4 |

## Pendant la course : l'état des voitures, à chaque image

- Message 5 (`FtNetCarSyncPacket`, environ 200 octets) : position et assiette, cap, vitesses,
  braquage, adhérence, force motrice, choc, dérapages, temps de course, place et arrivée, turbo,
  plus un événement de voiture et un événement de partie.
- Topologie en étoile : chaque invité envoie sa seule voiture à l'hôte ; l'hôte envoie l'état de
  **toutes** les voitures (les siennes, l'IA et celles des invités) à chaque invité.
- L'hôte calcule l'IA. Un invité ne simule que sa voiture.
- Voiture distante : son état est recopié tel quel à réception (pas de prédiction, pas de
  lissage, pas de rattrapage). Entre deux paquets, sa position avance seulement par sa vitesse
  (`ft_sim_integrate_car_planar_position`) ; la voiture est marquée `is_network_driven`.
- Les deux dernières positions reçues sont gardées, sans être utilisées pour interpoler.
- Temps de course de l'hôte recopié dans les voitures distantes (`g_ghost_frame_time`).

## Événements de partie

Portés par le paquet 5 (`pending_event_code`) :
- 3 : élimination d'une voiture (mode poursuite), décidée par l'hôte ;
- 100 : l'hôte quitte ; 101 : l'hôte relance la course ; 102 : un participant quitte.
- En réseau, la pause n'arrête pas la partie (seul le jeu sans réseau se fige).

## Ce que cela implique pour la recomp

- Le code de la partie est là et reste juste : il suffit d'un transport moderne derrière
  `ft_net.h`.
- Le modèle d'origine suppose un réseau local : aucune prédiction ni compensation de latence,
  messages volumineux à chaque image (environ 200 octets × voitures × 60/s chez l'hôte). Sur
  Internet, les voitures distantes sauteraient d'une position à l'autre.
- DirectPlay et son dialogue Windows n'existent plus : il faut un salon dans les menus du jeu
  (créer, rejoindre par adresse ou découverte sur le réseau local), sous Windows et Android.
- La simulation calcule exactement la même chose partout (32 et 64 bits, Android) : un futur
  modèle à entrées partagées (lockstep) est possible, mais ce n'est pas celui de l'original.
