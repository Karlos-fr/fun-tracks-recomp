# Plan : retours de joueurs (3 points) et noyaux du rastériseur à porter en C

Date : 2026-11-03. Point de retour : le dernier commit de `menu-demo`.

## Constat de départ

Le retour de joueur contenait trois points :

1. ajouter un balancement de la caisse, comme dans la version DOS : roulis dans les virages et
   tangage au freinage et à l'accélération ;
2. les menus sont trop petits sur un grand écran ;
3. sur Moosejaw Falls, la pluie ne s'affiche pas sur la partie en terre (segments 46 à 119).

### Cause du point 3 (prouvée)

- La simulation est fidèle. La condition d'ajout des gouttes (`0.0 > g_dynamic_world_object_distance_gate_value`)
  est celle de l'assembleur de 0x00434840 (`fldz ; fcomp [0x54F980] ; test ah, 0x41`). La valeur vaut
  -1 pendant la course. Les gouttes sont bien ajoutées au maillage de la météo, l'assombrissement en
  est la preuve.
- **Rendu logiciel 64 bits** : chaque goutte devient une commande de tracé de **type 13** (trait
  translucide dégradé). Ce noyau n'existe qu'en assembleur 32 bits. En 64 bits, les types sans
  version en C ne sont pas tracés (`dispatch_with_kernel`, `software_rasterizer_command_list.c`).
  Mesure faite sur le build 32 bits avec `FT_RASTER_VERIFY` sur Moosejaw : 443 342 commandes de
  type 13.
- **Moteur 3D** : la face 13 n'est tracée qu'avec le réglage « pluie 3DFX ». Avec la météo
  « originale », les gouttes du jeu ne sont pas dessinées du tout.
- Les options de météo ne sont pas en cause. Elles ajoutent leurs propres particules, mais elles ne
  touchent ni `g_race_speed_range_rule_mode` ni le maillage des gouttes.

### Noyaux du rastériseur sans version C

Voici la table d'origine des commandes (`g_raster_command_handlers`). Les types 0, 2, 7, 15 et 17
à 22 sont déjà portés.

| Type | Noyau d'origine | Rôle | Face qui l'émet | Vu en jeu |
|------|-----------------|------|-----------------|-----------|
| 1  | `ft_raster_command_1` (software_rasterizer_dispatch_entries_asm.asm) | un pixel d'une couleur de la table d'ombrage | face 1 | non (Moosejaw) |
| 11 | `ft_raster_command_11` (software_triangle_rasterizer_block_asm.asm) | trait d'une couleur | face 11 | non |
| 12 | `ft_raster_command_12` (software_rasterizer_textured_span_block_asm.asm) | trait dégradé (ligne de la table d'ombrage) | face 12 | non |
| 13 | `ft_raster_command_13` (software_rasterizer_command_dispatcher_asm.asm) | trait translucide dégradé (table de mélange) | face 13 = **gouttes de pluie** | **oui** |
| 16 | `ft_raster_command_16` (software_rasterizer_dispatch_block_asm.asm) | triangle dégradé (Gouraud) | face 16 (ombres à 0 : couleur unie) | non |

Les types 11, 12 et 13 ont le même tracé. C'est un trait coupé en tranches, avec la même découpe
aux bords ; seule la façon de poser un pixel change. Une seule fonction C suffit donc pour les
trois.

## Étapes

### A. Noyaux en C (rendu logiciel, 32 et 64 bits)

1. Créer `render/software/ft_render_line.c/.h` pour les types 1, 11, 12 et 13 :
   - le tracé en tranches et la découpe sont repris à l'identique (rapport `div` 32 bits décalé
     d'un bit, `imul` pour le haut du produit, compteurs et pas sur 16 bits, accumulateur qui part
     de 0x7FFF) ;
   - la teinte d'un pixel dépend du type :
     - type 11 : une couleur fixe ;
     - type 12 : `table d'ombrage[ligne × 256 + octet haut de l'ombre]` ;
     - type 13 : `table de mélange[octet haut de l'ombre × 256 + pixel à l'écran]`.
2. Créer `render/software/ft_render_gouraud.c/.h` pour le type 16. Il faut reproduire exactement
   trois choses :
   - les mots de 16 bits qui se chevauchent (partie fractionnaire et partie entière des bords) ;
   - la table des inverses (`65536 / i - 1`) ;
   - la retenue reportée d'un pixel au suivant (`adc` sur une ombre tournée de 8 bits), la ligne
     étant tracée de droite à gauche.
3. Brancher ces noyaux dans `draw_command_in_c`. Le distributeur assembleur ne sert plus qu'à la
   vérification en 32 bits.
4. Table de mélange du type 13 en 64 bits : la face ne porte qu'un mot de 32 bits, l'adresse est
   tronquée. Il faut la retrouver dans le registre des ressources avec
   `ft_render_resource_from_word(kind, mot)`, parmi les tables de couleurs déclarées (la table SHD
   y est déjà). En 32 bits, le mot est déjà l'adresse.
5. Vérification en 32 bits avec `FT_RASTER_VERIFY` :
   - ajouter les types 1, 11, 12, 13 et 16 à la comparaison entre le C et l'assembleur ;
   - comme le jeu n'émet pas les autres types, `verify_variants` les fabrique à partir de
     commandes réelles :
     - chaque type 13 est aussi comparé en types 11 et 12 ;
     - chaque type 2 en type 1 ;
     - chaque type 15 en type 16, avec des ombres non nulles et variées ;
   - critère : 0 écart sur Moosejaw, puis sur une course de chaque circuit.
6. Inventaire des faces sur tous les circuits : faire une course par circuit avec la vérification,
   et noter dans ce plan les types réellement émis.

### B. Moteur 3D

La 3D ne passe pas par ces noyaux : elle dessine les faces elle-même
(`ft_render_webgpu_scene.c`). Elle n'a donc pas besoin de leur code, mais elle doit dessiner les
mêmes faces.

1. Face 13 (gouttes du jeu) : la tracer aussi avec la météo « originale », sous forme de trait
   translucide fin, aux couleurs des lignes de la table de mélange (ombre 0x77 → 0x7B). Le tracé
   « 3DFX » actuel reste disponible comme variante.
2. Faces 1, 11, 12 et 16 : les ajouter (point, trait, triangle dégradé) seulement si l'étape A6
   montre qu'un circuit les émet. Sinon, on note dans ce plan qu'elles sont absentes des données.
3. Vérifier que la météo choisie (pluie ajoutée, orage) ne double pas les gouttes du jeu. La
   pluie ajoutée par les options garde sa propre règle, déjà en place.

### C. Taille des menus (point 2)

1. Nouvelle option : **TAILLE DES MENUS** (ORIGINALE / GRANDE / PLEIN ÉCRAN), dans les options
   d'affichage :
   - clé dans les réglages ;
   - textes dans les six langues ;
   - documentation dans `docs/SETTINGS.md`.
2. Le menu de 320 × 200 est agrandi par `apply_menu_image_scale`
   (`update_and_render_main_menu.c`) :
   - ORIGINALE : la taille actuelle (celle du 640 × 480) ;
   - GRANDE : un facteur entier de plus ;
   - PLEIN ÉCRAN : le plus grand facteur qui tient dans la fenêtre, en gardant les proportions.
3. Contrôler avec des captures en 1280 × 720, 1920 × 1080 et 2560 × 1440, dans les deux moteurs.

### D. Balancement de la caisse (point 1)

1. Nouvelle option : **SUSPENSION** (NON / OUI), purement visuelle, dans le moteur 3D :
   - la simulation et les courses en réseau ne changent pas ;
   - les courses restent identiques d'une plateforme à l'autre.
2. Roulis : il dépend de l'accélération latérale de la voiture (variation de son cap × vitesse).
   Il est filtré par un ressort amorti, donc sans à-coups, et borné à quelques degrés.
3. Tangage : il dépend de l'accélération longitudinale (variation de la vitesse) : l'avant plonge
   au freinage et se lève à l'accélération. Même ressort, même borne.
4. Le mouvement s'applique à la caisse seule : les roues restent au sol. Il est calculé à chaque
   pas de course et interpolé entre deux pas, comme le reste des images fluides.
5. Pour régler l'amplitude, comparer avec la version DOS (captures d'un virage et d'un freinage).

### E. Fin

1. Lancer les bancs du harnais : les images logicielles doivent rester exactes (la vérification
   des noyaux reste à 0 écart).
2. Ajouter les entrées dans la section Unreleased du CHANGELOG.
3. Commit et push seulement sur demande.

## Ordre proposé

A (corrige le point 3 en logiciel) → B1 (point 3 en 3D) → A6 et B2 → C → D → E.

## Résultats (2026-11-03)

- **A1 à A5 faits.** Les noyaux sont en C :
  - types 1, 11, 12 et 13 dans `render/software/ft_render_line.c` ;
  - type 16 dans `render/software/ft_render_gouraud.c`.
  Le registre a une nouvelle fonction, `ft_render_resource_from_word`. La vérification 32 bits donne
  0 écart sur Moosejaw : 443 342 commandes de type 13, autant de variantes en 11 et en 12,
  15 663 en type 1 et 6 517 en type 16. Les images logicielles 64 bits de Moosejaw sont identiques
  à celles du 32 bits, et la pluie y est visible.
- **A6 fait.** Une course par circuit (7 circuits), avec la vérification : 0 écart partout. Le jeu
  n'émet réellement que les types 2, 7, 15, 17, 18, 19 et 20, plus le type 13 sur Moosejaw Falls
  seulement (la pluie). Les types 1, 11, 12 et 16 n'apparaissent dans aucune donnée : ils sont
  portés et vérifiés sur des variantes, mais le jeu ne s'en sert pas.
- Au passage, le commentaire de la table des inverses était décalé d'un rang : l'entrée k vaut
  65536 / (k + 1) - 1.
- **B1 fait.** Avec la météo « originale », la 3D trace les gouttes du jeu en traits d'un pixel. Ils
  sont mélangés par la table de surimpression, de la ligne 0x77 à la ligne 0x7B, comme le rendu
  logiciel. Le réglage « pluie 3DFX » garde son tracé.
- **B2 sans objet** : aucune face 1, 11, 12 ou 16 dans les données (relevé A6).
- **B3 : règle retenue.** Une météo ajoutée (pluie, orage, neige) remplace les gouttes du jeu : il n'y
  a pas de doublon.
- **C fait.** Réglage `menu_size` (TAILLE MENUS : NORMALE, GRANDE × 1,25, TRÈS GRANDE × 1,5).
  - En 3D, l'image du menu déborde de l'écran autour d'un point fixe placé à la ligne 410 sur 480,
    pour que la page la plus longue (options d'affichage) reste entière, en 16:9 comme en 4:3.
  - Avec le moteur logiciel, l'image reste dans l'écran.
  - Contrôlé en 1920 × 1080 et 1440 × 1080.
- **D fait.** Réglage `suspension` (`render/ft_render_suspension.c`) :
  - la voiture avance selon l'axe x de son maillage ; c'est mesuré, pas supposé ;
  - l'accélération est lissée sur un pas et demi, ce qui la rend indépendante du nombre d'images par
    seconde ;
  - un ressort amorti mène la caisse, jusqu'à 7° de roulis et 5° de tangage ;
  - les roues ne bougent pas ;
  - mesure sur Snake Island : 95 % des accélérations restent sous 1,3 unité par pas².
