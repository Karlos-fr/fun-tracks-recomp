# Plan du multijoueur sur un même écran (jusqu'à 6 joueurs)

Demande du joueur (2026-10-29) :
- jusqu'à 6 joueurs en même temps sur un même écran ;
- au clavier (2 joueurs au plus, une moitié de clavier chacun) ou à la manette ;
- chaque joueur choisit son appareil et ses touches, sous Windows comme sous Android ;
- un écran partagé dynamique : les joueurs proches partagent une caméra, l'écran se découpe quand ils
  s'éloignent (notes du joueur : `C:\Users\glech\Downloads\multi\splitscreen.txt`).

Choix du joueur :
- plus de 2 joueurs demande le moteur 3D ; le moteur logiciel reste à 2 joueurs, comme l'original ;
- clavier : une moitié par joueur, 2 joueurs au plus ;
- compteurs et textes de course complets dans chaque vue, même petite ;
- n'importe quel joueur met en pause, et l'appareil qui l'a fait pilote le menu ;
- l'écran partagé dynamique tout de suite, sans passer par un écran partagé fixe.

Pas de bidouille : une architecture propre, quitte à réécrire tout ce que le jeu fait pour 2 joueurs.

## Ce que le code impose aujourd'hui

**Le jeu d'origine est écrit pour 2 joueurs exactement :**
- un seul drapeau, `is_two_players` (réglages `FtSettings`, `g_race_is_two_players`) ;
- `g_race_player_view_count` vaut 1 ou 2 ;
- « humain » veut dire « voiture 0 », ou « voiture 1 » quand ils sont deux. C'est écrit en dur dans
  des dizaines d'endroits : commandes, compteurs et textes de course, éliminations, fin de course,
  banderoles d'arrivée, son (deuxième auditeur sur la voiture 1), météo par caméra (tableaux de 2),
  voiture fantôme ;
- `fun_win.btz` (format d'origine, 1431 octets) garde 2 jeux de touches, 2 appareils (`player_controls`)
  et 8 participants ;
- l'écran partagé est fait de deux moitiés côte à côte (`configure_race_viewports_and_rasterizer.c`),
  joueur 1 à droite, joueur 2 à gauche. La deuxième vue est tracée par un bloc à part dans
  `ft_app_render_race_frame` (caméra « secondaire » de la voiture 1).

**Ce qui existe déjà et sert :**
- 8 participants ;
- une caméra de poursuite par voiture (`FtSimCarCamera`) ;
- le moteur 3D trace jusqu'à 8 vues (`FT_RENDER_SCENE_MAX_VIEWS`), chacune élargie en écran large ;
- l'interface sait s'accrocher à gauche ou à droite d'une vue (`ft_render_set_interface_anchor`) ;
- chaque voiture connaît sa progression sur le circuit : segment de piste (`track_segment`) et tours.

**Les commandes :**
- `platform/ft_input.c` remplace DirectInput ;
- clavier et manettes SDL envoient tous leurs touches dans une seule file ;
- les manettes reprennent les touches du joueur 1 : toutes les manettes conduisent le joueur 1 ;
- 2 joysticks au plus côté jeu d'origine (retirés depuis : la ligne COMMANDES dit CLAVIER ou MANETTE,
  docs/SETTINGS.md) ;
- Android n'a pas de code de commandes à lui : il passe par les manettes de SDL, comme Windows.

**Le banc d'essai :** le harnais compare les parties à 1 et 2 joueurs du moteur logiciel à l'image près
(`tests/harness/baselines`). Elles doivent rester identiques après la réécriture.

## Architecture

Quatre couches, chacune avec son module et son interface. Le jeu d'origine ne lit plus les commandes ni
les vues directement ; il passe par elles.

```
appareils (platform/input)  →  joueurs locaux (game/players)  →  course (règles pour N humains)
                                                              →  réalisateur des vues (game/views)
                                                                    → moteur 3D (N vues, interface par vue)
```

### 1. Appareils — `platform/input/`

- **Inventaire des appareils** (`ft_input_devices`) :
  - le clavier compte pour deux appareils, moitié gauche et moitié droite ;
  - chaque manette SDL est un appareil, reconnu par son identifiant (GUID et numéro d'instance) ;
  - branchements et débranchements suivis en direct (`SDL_EVENT_GAMEPAD_ADDED` et `_REMOVED`) ;
  - même code sous Windows et Android.
- **État propre à chaque appareil** :
  - touches et boutons enfoncés, axes analogiques ;
  - lus à chaque pas du jeu, sans file commune.
- **Suppression du raccourci actuel** : aujourd'hui, la recomp transforme chaque bouton de manette en
  touche du clavier du joueur 1 (`set_race_gamepad_keys`, file commune de `ft_input.c`), d'où toutes les
  manettes conduisent le joueur 1. Ce mécanisme est retiré, pas contourné : une manette n'envoie plus de
  touches, chaque joueur lit les actions de son appareil et de lui seul.
- **Saisie d'une touche** pour la configuration : le prochain bouton, axe ou touche d'un appareil donné.
- Le chemin d'origine (file de touches DIK des menus, joysticks émulés) reste pour les menus du jeu,
  alimenté par l'inventaire.

### 2. Joueurs locaux — `game/players/`

- **Table des joueurs** (`ft_local_players`), 6 places au plus. Chaque joueur a :
  - son appareil ;
  - ses commandes ;
  - son nom ;
  - sa voiture et sa boîte (manuelle ou automatique) ;
  - l'accélération automatique, oui ou non ;
  - sa voiture en course.
- **Actions** (`ft_player_actions`) : accélérer, freiner, gauche, droite (ou axe de direction), vitesse
  plus, vitesse moins, turbo, regard arrière, pause. Pour chaque appareil, une valeur par action : 0 à 1,
  ou -1 à 1 pour la direction. La conduite du jeu lit ces actions, plus jamais des touches.
- **Commandes par défaut selon le genre d'appareil** :
  - moitié gauche du clavier ;
  - moitié droite du clavier (touches d'origine du joueur 1) ;
  - manette : gâchettes pour accélérer et freiner, stick gauche, boutons pour les vitesses, le turbo et
    le regard arrière.
- **Rejoindre la partie** : écran « Appuyez sur un bouton pour rejoindre ». Chaque appareil qui appuie
  prend la première place libre. On quitte sa place par un bouton tenu. Pas de souris, donc la même
  chose sous Android.
- **Configuration des commandes d'un joueur** : un seul écran, ouvert depuis trois endroits :
  1. menu principal : OPTIONS → JOUEURS → joueur 1 à 6, pour tout régler à l'avance ;
  2. écran « rejoindre » : un joueur qui vient de prendre sa place l'ouvre avec un bouton de son
     appareil ; les autres attendent ou se configurent en même temps ;
  3. menu de pause : ligne JOUEURS, pour changer un bouton sans quitter la course.

  L'écran contient :
  - **Appareil** : moitié gauche du clavier, moitié droite, ou une manette désignée par son nom. Le
    joueur peut aussi appuyer sur un bouton de l'appareil voulu pour le choisir ;
  - **une ligne par action** : accélérer, freiner, gauche, droite, vitesse plus, vitesse moins, turbo,
    regard arrière, pause. On choisit la ligne, puis on appuie sur la touche ou le bouton voulu ;
    une touche déjà prise par un autre joueur est refusée (son nom est affiché) ;
  - **Commandes par défaut**, pour revenir à celles de l'appareil ;
  - **Boîte** (manuelle ou automatique) et **accélération automatique**.

  Seul l'appareil du joueur règle ses propres touches : une manette ne change pas celles d'un autre
  joueur. Les touches du clavier se règlent au clavier ; une manette peut toujours ouvrir l'écran et
  choisir l'appareil.
- **Choix du véhicule** : après l'écran « rejoindre », un écran partagé en autant de cadres que de
  joueurs (dispositions de 1 à 6, comme en course), un cadre par joueur, à sa couleur :
  - chaque cadre montre l'image de la voiture des menus d'origine, son nom et sa fiche ;
  - chaque joueur fait défiler les voitures avec gauche et droite de son appareil, tous en même temps ;
  - il valide avec son bouton de validation : son cadre affiche PRÊT ; retour annule ;
  - deux joueurs peuvent prendre la même voiture ;
  - la course part quand tous les joueurs sont prêts ; les places restantes (8 voitures au plus) vont
    aux voitures du jeu, choisies comme dans l'original ;
  - chaque joueur retrouve la dernière voiture qu'il a choisie (gardée dans l'ini) ;
  - à 1 et 2 joueurs en moteur logiciel, les pages d'origine (VOITURE JOUEUR 1, VOITURE JOUEUR 2)
    restent telles quelles.
- **Mode de jeu et circuit** : les quatre modes du jeu d'origine, les mêmes en solo et à plusieurs
  (page MODE DE JEU, `g_menu_game_mode_items`). L'original ne grise le championnat qu'en jeu en
  réseau (validation de MULTIJOUEUR : `is_enabled = choix ^ 1`) ; en écran partagé, les quatre modes
  restent ouverts :
  1. **Championnat** : les circuits les uns après les autres depuis le premier, points cumulés ; pas
     de choix de circuit ;
  2. **Course simple** : un circuit au choix parmi les 7 ;
  3. **Contre la montre** : un circuit au choix, les humains seuls (pas de voitures du jeu ; voiture
     fantôme seulement en solo) ;
  4. **Poursuite** : un circuit au choix ; à chaque tour, la voiture la plus en retard est éliminée
     (explosion), jusqu'au dernier.

  Mode et circuit sont communs à tous : ils sont choisis une fois, avant le choix des véhicules, par le
  joueur dont l'appareil pilote les menus (celui qui a ouvert MULTIJOUEUR), sur les pages d'origine
  (MODE DE JEU, CIRCUIT) ; les autres voient le choix. Ordre : nombre de joueurs et « rejoindre » →
  mode → circuit (sauf championnat) → véhicules (chacun le sien) → course. Règles à N humains :
  - championnat : classement et points de chaque joueur, écran de fin de championnat avec tous les
    joueurs ;
  - contre la montre : N humains sur la piste, chacun son chrono ;
  - poursuite : un joueur éliminé, ou qui a fini une course, sort du regroupement des vues ; sa vue suit
    alors le joueur encore en course le plus proche (ou disparaît quand tous les humains sont arrêtés).
- **Sauvegarde** dans `fun_tracks_recomp.ini` (`player1_device` à `player6_device`, une clé par action,
  `players`) : c'est la source de vérité. `fun_win.btz` garde son format d'origine. Les champs des
  joueurs 1 et 2 y sont recopiés pour que le jeu d'origine et ses menus restent cohérents.

### 3. Course pour N humains

- **Une seule question à la place des « voiture 0 ou 1 »** : `ft_race_local_player_of_car(car)`
  répond « tel joueur, ou personne ». Elle remplace tous les tests écrits en dur :
  - commandes ;
  - compteurs et textes de course ;
  - éliminations et fin de course (la course finit quand tous les humains ont fini) ;
  - banderoles d'arrivée (une par joueur) ;
  - messages minutés (envoyés à la vue du joueur concerné) ;
  - voiture fantôme (aucune dès 2 humains, comme l'original).
- **Participants** : 8 voitures au plus ; jusqu'à 6 humains, le reste en voitures du jeu (IA).
- **Son** :
  - chaque bruit est entendu depuis le joueur le plus proche de sa source ;
  - les moteurs des joueurs sont toujours entendus ;
  - un seul mélange, sans écho entre les vues.
- **Météo** : les tableaux « par caméra » prennent la taille du nombre de vues.
- **À 1 et 2 joueurs sur le moteur logiciel**, ces règles doivent donner exactement les mêmes images que
  le jeu d'origine. Le harnais le vérifie.

### 4. Réalisateur des vues — `game/views/`

Il décide à chaque image combien de vues tracer, où les placer et quelle caméra donner à chacune.

**Regroupement des joueurs :**
- deux joueurs se rejoignent quand leur écart de progression sur le circuit est petit et qu'ils sont
  vraiment proches dans l'espace ; la progression seule évite de réunir deux voitures l'une sur un pont,
  l'autre dessous ;
- **un groupe n'existe que si une caméra peut cadrer lisiblement toutes ses voitures** : recul et angle
  de vue bornés ; au-delà, le groupe se sépare ;
- 3 voitures par groupe en temps normal ; 4 à 6 seulement si elles sont très serrées (départ,
  carambolage) ;
- **seuils différents pour se rejoindre et se séparer**, et un court délai (environ 0,5 s pour se
  séparer, 0,8 s pour se rejoindre) : pas de clignotement ;
- tout est calculé à partir de l'état du jeu, donc reproductible.

**Caméra d'un groupe :**
- elle vise le centre des voitures du groupe, dans le sens de la course ;
- elle recule et ouvre l'angle juste assez pour toutes les cadrer, dans les bornes ;
- elle évite le décor comme la caméra de poursuite du jeu ;
- le regard arrière d'un joueur seul dans sa vue garde la caméra arrière d'origine ;
- les mouvements sont amortis : aucun saut quand un joueur rejoint ou quitte le groupe.

**Disposition de l'écran :**
- une disposition par nombre de vues, comme dans les notes :
  - 1 vue : plein écran ;
  - 2 vues : côte à côte ;
  - 3 vues : 2 en haut, 1 en bas ;
  - 4 vues : 2 × 2 ;
  - 5 vues : 3 + 2 ;
  - 6 vues : 3 × 2 ;
- les vues gardent leur place autant que possible d'une disposition à la suivante ;
- **transitions** :
  - quand un groupe se sépare, sa vue se partage, et la frontière se trace du côté où part le joueur ;
  - quand deux groupes se rejoignent, la frontière disparaît ;
  - ces fondus sont dessinés par le moteur 3D (masque par vue), pas par des coupes brutales.

**Interface par vue :**
- chaque vue reçoit les compteurs et textes complets de son joueur, ou de chaque joueur de son groupe.
  Le jeu les dessine pour une demi-image de 320 × 200 ;
- **le moteur 3D trace l'interface de chaque joueur dans son propre calque**, à l'échelle de sa vue,
  avec les accroches gauche, droite et centre déjà en place ;
- une vue de groupe montre les compteurs de chacun de ses joueurs (petits cadres aux couleurs des
  joueurs, en coin) ;
- au-dessus de chaque voiture humaine : un repère au numéro et à la couleur du joueur, pour se
  retrouver dans une vue commune.

**Moteur logiciel :** à 1 et 2 joueurs, les vues d'origine (moitiés fixes), sans regroupement. Au-delà,
le choix de plus de 2 joueurs est grisé.

### 5. Moteur 3D

- N vues de taille quelconque : déjà possible, au-delà des moitiés d'aujourd'hui.
- Un calque d'interface par vue.
- Masques des transitions entre vues.
- **Coût** : chaque vue est une scène entière. Il faut un budget par vue :
  - carte des ombres partagée quand les vues sont proches, sinon plus petite ;
  - reflets complets coupés en écran partagé, comme aujourd'hui ;
  - lampes limitées par vue.
- Mesures à 2, 4 et 6 vues avec le compteur FPS.

## Étapes

### Étape 1 — Appareils

- `platform/input` : inventaire, état par appareil, branchements en direct, saisie.
- Retrait du raccourci « manette → touches du joueur 1 » (`set_race_gamepad_keys`, file commune) :
  les manettes passent par l'inventaire seulement.
- Harnais : commandes de scénario pour un appareil simulé (`device <n> press <bouton>`, axes), pour
  rejouer des parties à plusieurs.

Fini quand :
- deux manettes et les deux moitiés du clavier sont vues comme 4 appareils distincts ;
- débrancher puis rebrancher une manette la retrouve ;
- harnais égal (1 et 2 joueurs).

### Étape 2 — Joueurs locaux et actions

- `game/players` : table, actions, commandes par défaut, sauvegarde ini, recopie dans `fun_win.btz`.
- La conduite des voitures humaines lit les actions de leur joueur, plus les touches.

Fini quand :
- à 2 joueurs, chaque appareil conduit sa voiture ;
- le fichier ini garde appareils et touches ;
- harnais égal.

### Étape 3 — Course pour N humains

- Remplacer chaque « voiture 0 ou 1 » par `ft_race_local_player_of_car` : commandes, compteurs et textes
  de course, éliminations, fin de course, banderoles, messages, fantôme, son, météo.
- Course de 3 à 6 humains (avec une seule vue tant que l'étape 4 n'est pas faite).

Fini quand :
- une course à 6 joueurs simulés par le harnais va jusqu'au bout, avec le bon classement et la bonne fin ;
- harnais égal à 1 et 2 joueurs.

### Étape 4 — Réalisateur des vues

- Regroupement, caméra de groupe, dispositions 1 à 6, interface par vue (calques), repères des
  joueurs ; transitions en fondu.
- Le bloc « deuxième vue » de `ft_app_render_race_frame` est remplacé par une boucle sur les vues
  du réalisateur.

Fini quand :
- départ à 6 : une vue commune ;
- le peloton s'étire : les vues se séparent sans clignoter ;
- regroupement : elles se rejoignent ;
- captures du banc de rendu à 2, 3, 4 et 6 vues ;
- FPS mesurés.

### Étape 5 — Menus

- Page MULTIJOUEUR : nombre de joueurs (1 à 6 en 3D, 1 à 2 en logiciel) et écran « rejoindre ».
- Mode de jeu et circuit : pages d'origine, choisis une fois pour tous (voir « Mode de jeu et circuit »).
- Choix du véhicule : un cadre par joueur, tous en même temps (voir « Choix du véhicule »).
- Configuration des commandes d'un joueur : un écran, ouvert depuis OPTIONS → JOUEURS, l'écran
  « rejoindre » et la pause (voir « Configuration des commandes d'un joueur ») ; à la manette, sous
  Windows et Android.
- Pause : ouverte par n'importe quel joueur, pilotée par son appareil ; ligne JOUEURS.
- Textes dans les six langues (`menu_captions.c`, `ft_text`).

Fini quand :
- tout le parcours (rejoindre, choisir sa voiture, configurer, courir, pause) se fait à la manette
  seule, sur Windows et sur la console Android ;
- les menus du jeu d'origine sont inchangés à 1 et 2 joueurs.

### Étape 6 — Budget de rendu et finitions

- Budget par vue (ombres, lampes, effets), mesures à 6 vues.
- Repères, son.
- `docs/SETTINGS.md`, README, CHANGELOG.

Fait :
- ombres : la carte a deux couches de 2048 ; jusqu'à deux vues ombrées, une couche chacune, au-delà
  une tuile de 1024 par vue (huit tuiles) : toutes les vues ont leur ombre, sans mémoire de plus
  (avant, les vues 3 à 6 n'en avaient pas) ;
- les vues de course, qui ne se recouvrent jamais, sont tracées en une seule passe : l'image est
  chargée, rangée et ramenée de ses échantillons (MSAA) une fois, quel que soit le nombre de vues ;
- ce qui reste fait par vue l'est par nature : objets vus et projetés par chaque caméra, ombre
  autour de chaque caméra (deux vues séparées sont loin l'une de l'autre). Maillages, textures et
  matières sont communs ;
- sources de lumière : une table par vue (128 au plus), son : un auditeur par joueur (étape 3) ;
- couleurs des joueurs : écartées (choix de l'utilisateur, fidélité à l'original) ;
- repères « J1 » à « J6 » (absents de l'original, utiles dans une vue commune) : discrets et à
  l'échelle de la perspective, plus petits au loin ;
- mesure : `FT_RENDER_STATS=<fichier>` écrit le temps moyen par image selon le nombre de vues.
- transitions : la disposition change d'un coup (plus de fenêtres qui glissent : elles laissaient des
  trous noirs et se chevauchaient) ; la caméra de groupe, amortie, adoucit le passage.

Mesures (Windows, 32 bits, Vulkan, 1280 × 720, course à six sur Snake Island, images par seconde) :

| Vues | Réglages par défaut | Tous les effets | Tous les effets + MSAA ×4 |
|---|---|---|---|
| 1 | 119 | 97 | – |
| 2 | 102 | 83 | 75 |
| 3 | 98 | 82 | 77 |
| 4 | 87 | 71 | 64 |
| 6 | 77 | 61 | 55 (49 avec une passe par vue) |

« Tous les effets » : éclairage dynamique, ombres détaillées, reflets complets, nuit, pluie, impacts
de pluie, relief. Chaque vue de plus coûte environ 1 ms.

## Ce qui ne change pas

- Le jeu à 1 et 2 joueurs sur le moteur logiciel : mêmes images, même son, même format de
  `fun_win.btz`.
- Le réseau : hors de ce plan (coquille vide aujourd'hui, voir `BACKLOG.md`).
