# Plan : les différences de la version 3dfx

But : offrir, en 3D, chaque différence de rendu de l'édition 3dfx de 1997 (`fun_3dfx.exe`), une par
une, dans un sous-menu « 3DFX », et le vérifier par comparaison avec l'original 3dfx qui tourne.

Sources : les relevés de Codex, dans `docs/analysis/3dfx/` : la
[première reprise pluie et lumière](analysis/3dfx/GLIDE_RENDER_ANALYSIS.md), la
[passe complète du pipeline](analysis/3dfx/GLIDE_RENDER_FULL_AUDIT.md) et leurs preuves (JSON, CSV),
régénérées par les outils de `tools/analysis/` (voir la passe complète). C'est une lecture statique de l'exe : rien n'y a encore été vu à l'écran.

## Vérifié de mon côté (2026-10-29)

- `fun_3dfx.exe` de notre dossier de jeu a l'empreinte étudiée par Codex
  (`dd1897c5…3123643`, 642 560 octets) : ses adresses valent pour nous.
- Les 13 fichiers `.TFX` sont présents : 6 dans `GENERAL` (`Boom`, `Darksmok`, `Divspr`, `Exsmoke`,
  `Light`, `Smoke`, 64 Ko chacun) et un par circuit dans `LEVELS` (16 à 96 Ko).
- Rendus avec la palette du Canada (outil de Codex, sorties hors du dépôt), les atlas confirment ses
  constats :
  - les TFX communs sont dessinés pour un vrai mélange de couleurs : halos en dégradé jaune-blanc,
    étoiles et disques bleus lumineux, fumée grise douce, explosions incandescentes ; les TEX du jeu
    logiciel sont tramés pour ses tables de palette ;
  - **DIVSPR n'a pas la même disposition** : les flèches jaunes du TEX n'y sont pas, un disque blanc
    et une tuile brune apparaissent. Chaque case doit être reliée à son effet par le code 3dfx, pas
    par sa position ;
  - les TFX des circuits sont des compléments : nuages (tous sauf Carib, Japan, USA), feuillage et
    bannières (Brazil), eau et escalier (Carib), grilles et grillages (Austria, Carib, Iceland, Japan,
    USA), drapeaux à damier (Iceland, USA).
- Le `glide2x.dll` du dossier se déclare pilote officiel 3dfx (Glide 2.61, Voodoo3). D'après le
  joueur, `fun_3dfx.exe` se lance pourtant tel quel sur ce PC : à confirmer à l'étape 1, et à noter
  (ce qui rend réellement l'image Glide fait partie de la référence).

## Ce qu'on peut intégrer

« Prouvé » : relevé dans le code par Codex, avec adresse. « À établir » : il manque un lien avant de
coder. Chaque ligne devient une option du sous-menu 3DFX (voir plus bas).

| # | Différence | État | Ce que fait la recomp |
|---|---|---|---|
| 1 | **Atlas d'effets TFX** : fumée, fumée sombre (la case 5 charge aussi `SMOKE.TFX`), explosions, fin d'explosion, halos et éclats | Prouvé (table de chargement `0x004704B0`, chargeur `0x00409CE0`) | Charger les TFX à la place des TEX pour ces effets, en vraies couleurs |
| 2 | **Mélanges en vraies couleurs** des sprites et triangles : transparence, additif, assombrissement | Prouvé (routines `0x00451630`, `0x00451960`, `0x00451EC0` ; commandes 7, 19, 24, 26, 27, 28, 29, 119, 124) | Remplacer, pour ces commandes, la table de mélange de palette par l'opération du GPU |
| 3 | **Étoiles, disques et petits sprites** de DIVSPR (turbo, repères…) | Prouvé pour l'atlas ; **à établir** : quelle case sert à quel effet | Table case → effet tirée du code 3dfx, puis même voie que 1 et 2 |
| 4 | **Pluie** : segments du bleu au blanc, alpha 128, additifs | Prouvé (commande 13, `0x00451780`) ; largeur et densité à mesurer | Tracé des gouttes de la météo d'origine en lignes additives dégradées |
| 5 | **Ombres** en triangles semi-transparents (alpha 127, couleurs remappées) au lieu de l'assombrissement par table | Prouvé (commande 20, `0x00450F12–0x00450F81`) | Ombres d'origine (pas nos shadow maps) en mélange alpha |
| 6 | **Compléments des circuits** : nuages, feuillage, eau, grilles, drapeaux | Prouvé : cases de 64 × 64 de l'atlas du circuit redessinées, recopiées au chargement ([liens](analysis/3dfx/LINKS.md)) | Même substitution des cases au chargement des pages du circuit |
| 7 | **Matériau par région** : grille de 4×4 cases de 64×64 par page, mode (découpe, alpha, additif) et alpha | Prouvé : images des pages de menu seulement ([liens](analysis/3dfx/LINKS.md)) | Mode par case des images des menus |
| 8 | **Découpe chromatique** sur la première couleur de la palette (commandes 18, 118) | Prouvé (`0x00452291`) | Déjà proche (couleur 0 transparente) ; vérifier les bords avec le filtrage |
| 9 | **Filtrage bilinéaire sans mipmaps** | Prouvé (`0x00450CCB`, `0x00450C80`) | Existe déjà : FILTRAGE lissé, MIPMAPS non. Le préréglage 3DFX les choisit |
| 10 | **Couleurs 16 bits** (RGB565 tramé du Voodoo) | Prouvé pour les tables RGB565 ; rendu à mesurer | Option d'apparence : réduction à 16 bits avec tramage, en fin d'image |

## Ce qu'on ne reprend pas, et pourquoi

- **Pas de tampon de profondeur et faces arrière non éliminées** : le 3dfx dessine dans l'ordre du jeu.
  Notre 3D reprojette la scène avec une profondeur : changer cela casserait nos vues, nos ombres et
  nos reflets, pour un gain visuel nul ou négatif.
- **Triangles affines (117/118/119/124) à côté des triangles en perspective** : le défaut des
  textures qui ondulent n'apporte rien ; la perspective partout reste.
- **Quantification des sommets à 1/16 de pixel, rythme de présentation** : invisibles ou sans intérêt.
- **Éclairage dynamique, brouillard, anticrénelage global** : non démontrés dans le 3dfx. Nos options
  modernes restent ce qu'elles sont, à part du sous-menu 3DFX.

## Sous-menu 3DFX

Une entrée « 3DFX » en fin des options graphiques ouvre une page en capsules, construite sur le
module `menu_pills` et le panneau des réglages des joueurs (à rendre générique : une page de
réglages avec ses lignes, ses valeurs et sa navigation). Grisée avec le moteur logiciel.

| Ligne | Valeurs | Différences |
|---|---|---|
| PRÉRÉGLAGE | ORIGINAL / 3DFX | Toutes les lignes ci-dessous d'un coup, plus FILTRAGE lissé et MIPMAPS non (9) |
| EFFETS | ORIGINAL / 3DFX | 1, 2 et 3 |
| OMBRES DU JEU | ORIGINAL / 3DFX | 5 |
| DÉCOR | ORIGINAL / 3DFX | 6 (et faces 19 et 23 tracées comme le 3dfx) |
| PLUIE | ORIGINAL / 3DFX | 4 |
| COULEURS | 24 BITS / 16 BITS | 10 |

Clés du fichier de réglages : `3dfx_effects`, `3dfx_rain`, `3dfx_shadows`, `3dfx_scenery`,
`3dfx_colors` (valeurs `original` / `3dfx`, et `24bit` / `16bit`), documentées dans `SETTINGS.md`.
Le moteur logiciel et le harnais restent strictement ceux de 1997.

## Comparer avec l'original 3dfx

1. **Faire tourner l'original** : `fun_3dfx.exe` tel qu'installé, depuis une copie séparée du
   dossier du jeu (l'original n'est jamais modifié). S'il ne démarre pas, un émulateur Glide 2
   moderne (nGlide ou dgVoodoo2), dont le téléchargement demande l'accord du joueur.
2. **Mêmes scènes des deux côtés** : l'original 3dfx ne suit pas le harnais. On compare donc des
   scènes figées :
   - la grille de départ de chaque circuit, puis la pause (image arrêtée) ;
   - les menus, l'aperçu des voitures, les résultats ;
   - des gros plans d'effets à l'arrêt : fumée, explosion (mode poursuite), turbo, pluie d'origine.
3. **Outils** (`tools/3dfx/`) : `original_driver.py` lance l'original depuis une copie du dossier,
   lui envoie des touches (flèches en touches virtuelles de Windows, les autres en codes de scan) et
   capture l'écran (640 × 400) ; il remet d'abord la sauvegarde de la copie à celle de l'origine,
   tout débloqué comme la commande `unlock` du harnais. `compare_grids.py` capture la grille de
   départ de chaque circuit des deux côtés (recomp en 4:3 par le banc de rendu) et les pose côte à
   côte, dans `build/3dfx/grids` (hors du dépôt). Pièges notés dans les outils : l'original reprend
   les choix des menus de `fun_win.btz`, ses listes bouclent, ses pages ignorent les touches pendant
   leur entrée, et il plante s'il est relancé trop vite.
4. **Critère** : même dessin, mêmes couleurs et même mélange à l'œil, effet par effet. Une
   différence voulue (perspective, profondeur) est notée comme telle.

## Étapes

1. **Faire tourner l'original 3dfx** (copie du dossier) et capturer les scènes de référence. Fini quand : les 7 grilles de départ, une fumée, une explosion, la pluie, en images.
2. **Établir les liens manquants** dans le code 3dfx, pour 3, 6 et 7 : cases de DIVSPR et de LIGHT
   par effet ; faces qui utilisent les TFX des circuits ; pages couvertes par la table des
   matériaux. Fini quand : une table par point, avec adresses, dans `docs/analysis/3dfx/`.
3. **Ressources** : charger les TFX (communs et circuits) dans le rendu 3D, avec leurs modes.
4. **Effets et mélanges** (1, 2, 3), puis la comparaison avec les captures de l'étape 1.
5. **Pluie** (4) et **ombres du jeu** (5), comparées.
6. **Décor des circuits** (6, 7), comparé circuit par circuit.
7. **Couleurs 16 bits** (10).
8. **Sous-menu 3DFX** et clés du fichier de réglages ; textes dans les six langues.
9. Documentation : `SETTINGS.md`, README, CHANGELOG.

Les étapes 3 à 7 commencent chacune par un essai avec la ligne à ORIGINAL : rien ne change par
rapport à aujourd'hui (banc de rendu et harnais identiques).

## Réalisé (2026-10-29)

- Étapes 1 et 2 : `tools/3dfx/original_driver.py` et `compare_grids.py` (original piloté depuis une
  copie du dossier, sauvegarde remise et tout débloqué ; recomp par le banc de rendu, 4:3) ; liens
  dans [analysis/3dfx/LINKS.md](analysis/3dfx/LINKS.md).
- Étapes 3 à 7 : `game/renderer/tfx_atlases` (atlas d'effets TFX et cases redessinées des circuits,
  au chargement d'une course) ; dans le rendu 3D, sprites additifs et assombrissants (découpe sur la
  couleur 0), faces 19 et 23 opaques découpées, gouttes de la pluie du circuit (face 13), ombres du
  jeu à moitié transparentes, passe 16 bits tramée. Réglages `3dfx_*`, en 3D seulement.
- Étape 8 : entrée 3DFX de la page OPTIONS (sous JOUEURS), page en capsules
  (aujourd'hui sous-page des réglages communs, `game/application/settings_pages.c`) (`menu_pills`) : PRÉRÉGLAGE, EFFETS, DÉCOR, PLUIE, OMBRES, COULEURS ; six langues.
- Comparaison : grilles de départ des sept circuits avec le préréglage 3DFX, côte à côte avec
  l'original 3dfx (`build/3dfx/grids`) : mer de Snake Island, feuillage et banderole de Lost Ruins,
  cônes des lampadaires de Tokyo, nuages et grilles conformes. Fumée (nuages blancs additifs) et
  neige comparées en course avec l'original.
- Pas encore comparés à l'image : la pluie de Moosejaw Falls et une explosion dans l'original. Le
  pilote des touches ne sait pas conduire l'original jusqu'à la zone de pluie (segments 46 à 119)
  ni provoquer une explosion (mode poursuite) : il faut une partie jouée à la main, captures prises
  pendant (`original_driver.py` sait capturer sans touches). La pluie de la recomp suit les
  paramètres relevés dans le code (commande 13 : couleurs bleu et blanc, alpha 128, additive).
- Écarts trouvés en chemin, corrigés : mer brunie et feuillage orangé (faces 19 au mélange du jeu),
  banderole terne et lampadaires noirs (faces 23), carré autour des éclats (couleur 0 non découpée).

Point 7 (matériaux par case) : la table `0x0048BE40` ne règle que les images des pages de menu.
Elle y donne surtout la découpe sur la couleur 0, que les menus de la recomp font déjà ; seules 4 cases
de la page 5 sont additives, sans image de menu repérée qui les lise. Les menus de l'original 3dfx et
de la recomp sont identiques à l'écran (menu principal, comparé) : pas de ligne MENUS.
