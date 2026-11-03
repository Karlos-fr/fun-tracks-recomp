# Plan : une recomp compatible avec toutes les éditions du jeu

Date : 2026-11-03. Point de départ : issue 10 (telemak0) et les relevés de Codex :
`EDITION_FILE_INVENTORY.md` (quatre CD : Ignition Europe original, Europe réédition, USA réédition,
Bleifuss Fun allemand, plus l'installation FR locale) et `DIGITAL_EDITION_FILE_INVENTORY.md` (GOG
1.0 et gog-2, installateur extrait et vérifié ; Steam, liste publique du dépôt 577991).

## Constat

### Fichiers que la recomp ouvre réellement

Mesuré par une trace des accès de `ft_fs` : menus, une course sur chacun des 7 circuits, une course à
6 joueurs, une course en 3D avec les options 3DFX et les textures HD. 267 fichiers ouverts ; seuls
ceux-ci changent d'un exemplaire à l'autre, les autres sont identiques partout (nom et contenu).

| Fichier | FR (installation) | DE | International (3 CD) |
|---|---|---|---|
| `Baltazar\data\FUN3_0..3.CDP` | présents | présents, contenu différent | absents : `IGN3_0..3.CDP` |
| `Baltazar\data\Sound\0_grp0\3_intro.wav` | = | différent | = |
| `N_SYSGFX.PIC` | = | différent | = |
| `H_SIGNS.PIC` | référence | différent | différent |
| `LEVELS\USA\USA.MSH`, `USA.PLC` | référence | différents | différents |
| `GENERAL\*.TFX`, `LEVELS\*\*.TFX` (patch 3dfx) | présents | absents | absents |

### Noms ouverts par les exécutables d'origine

| | `FUN_WIN.EXE` (FR) | `BLEI_WIN.EXE` (DE) | `IGN_WIN.EXE` (international) | `MAINDOS.EXE` (DOS, tous les CD) |
|---|---|---|---|---|
| Réglages et records | `fun_win.btz` | `fun_win.btz` | `ign_win.btz` | `ign_dos.btz` |
| Introductions | `FUN3_*.CDP` | `FUN3_*.CDP` | `IGN3_*.CDP` | `IGN3_*.CDP` |
| Fond animé des menus | `default.psq`, `test.pfm` | idem | idem | `default2.psq`, `test2.pfm` |

### Steam et GOG

- Les deux paquets installent **la version DOS** (`MAINDOS.EXE`, `IGN_DOS.BAT`, DOSBox), en anglais,
  italien, espagnol et suédois. Le dossier déployé a `DEFAULT2.PSQ` et `TEST2.PFM`, pas `Default.psq`
  ni `test.pfm` : c'est très probablement le cas de telemak0.
- Le CD entier est là, dans une **image** : `game.gog` (BIN brut, Mode 1/2352, ISO 9660), décrite par
  `game.ins`, une feuille `.cue` dont les pistes audio pointent vers `MUSIC\TrackNN.ogg`. Les 488
  fichiers de `game.gog` sont identiques à ceux du CD Ignition Europe original, `IGN_WIN.EXE`,
  `DEFAULT.PSQ` et `TEST.PFM` compris.
- Croisé avec les 236 fichiers ouverts par la recomp dans les traces, le dossier GOG déployé n'est
  incomplet que pour : `default.psq`, `test.pfm` (dans l'image), les introductions `FUN3_*` (les
  `IGN3_*` sont présentes) et les atlas `.TFX` du patch 3dfx (facultatifs). La musique est présente
  (`MUSIC\Track02.ogg` à `Track08.ogg`).
- Steam a le même contenu sous `ignition/`, plus un DOSBox ancien et `IGN_DOS.BTZ` ; ses empreintes ne
  sont pas publiques, donc à vérifier sur une installation réelle.
- Aucun paquet ne contient le patch 3dfx.

### Ce que cela veut dire

- Les éditions ne diffèrent que par **des noms**, **des contenus localisés sous le même nom**, **la
  présence de certaines ressources** et **l'endroit où se trouvent les données** (dossier installé,
  CD, image de CD, pistes audio). La recomp n'exige jamais l'exécutable d'origine.
- Les contenus localisés sous le même nom ne demandent rien : chaque édition charge les siens, et les
  textures HD sont faites à partir des pages présentes (nommées par leur empreinte).
- Aujourd'hui, la recomp ne connaît qu'une forme : une installation Windows complète, avec la musique
  en `Music\trackNN.ogg`. Le repli `FUN3_*` → `IGN3_*` est un cas particulier écrit dans le code des
  menus ; c'est ce genre de cas épars que la solution doit remplacer.

## La solution : trois briques, une seule fois

### 1. Les sources de données (`platform/ft_fs`)

Un fichier du jeu se cherche dans une liste ordonnée de **sources** en lecture :

1. le dossier du jeu (comme aujourd'hui) ;
2. une **image de CD** trouvée dans ce dossier ou indiquée par un réglage : `.iso`, `.cue` avec ses
   `.bin`, et la paire `game.ins` / `game.gog` de GOG et Steam (une feuille `.cue` sous un autre nom),
   en Mode 1/2048 ou Mode 1/2352 ; lecteur ISO 9660 en lecture seule, dossiers et noms comparés sans
   la casse. Avec elle, une installation GOG ou Steam trouve `Default.psq`, `test.pfm` et tous les
   fichiers Windows du CD sans rien copier ;
3. un lecteur de CD physique, s'il contient le jeu (même lecteur de volume, sur le lecteur).

Les écritures (réglages, records, fantômes, textures HD) vont toujours dans le dossier du jeu. Le
reste de la recomp ne change pas : il demande des chemins du jeu, `ft_fs` les trouve.

La **musique** suit le même principe, dans `platform/ft_music` : `Music\trackNN` en `.ogg`, `.flac`,
`.mp3` ou `.wav` (GOG et Steam : `MUSIC\TrackNN.ogg`, déjà trouvé sans tenir compte de la casse), puis
les **pistes audio de la feuille `.cue`** (fichier audio désigné par la piste, ou PCM 44,1 kHz brut
dans un `.bin`), puis celles d'un CD physique si la plateforme le permet.

### 2. La table des ressources (`game/application/game_edition`)

Une **table unique**, en données, qui décrit pour chaque ressource logique ses noms possibles, dans
l'ordre de préférence, avec pour chaque variante la condition qui la rend utilisable :

| Ressource logique | Variantes, dans l'ordre |
|---|---|
| introduction n (0 à 3) | `FUN3_n.CDP`, `IGN3_n.CDP` |
| séquence du fond des menus | `default.psq`, puis `default2.psq` (format vérifié par le banc, sinon absent de la table) |
| script du fond des menus | `test.pfm`, puis `test2.pfm` (idem) |
| réglages et records | `fun_win.btz`, `ign_win.btz` (lu et réécrit sous le nom trouvé ; un nouveau fichier prend le nom de l'édition) |
| atlas 3DFX | `.TFX` ; absents : options 3DFX grisées |

Tout le code qui ouvre l'une de ces ressources passe par la table (`ft_edition_path(ressource)`) au
lieu d'écrire un nom en dur. Le repli `FUN3_*` / `IGN3_*` des menus y migre. Une nouvelle édition
(Steam, GOG, CD FR, démos) s'ajoute en complétant la table, sans toucher au reste.

### 3. La reconnaissance de l'édition (`game/application/game_edition`)

Au démarrage, après le montage des sources, l'édition est **reconnue par ses fichiers** : présence et
empreinte de quelques fichiers témoins (exécutable d'origine, `H_SIGNS.PIC`, introductions,
`MAINDOS.EXE` seul pour une installation DOS). La liste des éditions connues est **générée** à partir
des inventaires `docs/editions/*.csv` par un petit script (`tools/gen_edition_table.py`), pas écrite à
la main.

L'édition reconnue sert à : nommer un nouveau fichier de réglages comme l'édition le ferait,
renseigner le journal et le message de fichier manquant (« Ignition, CD Europe, installation DOS :
copiez ... »), et la page d'aide des README. Une édition **inconnue** n'est pas bloquée : la table des
ressources s'applique quand même, et le journal donne les fichiers témoins pour l'ajouter.

### Garde-fous

- **Le banc des éditions** (étape 5) est la preuve : chaque édition relevée est jouée par le harnais
  avant d'être déclarée prise en charge.
- **Les variantes de contenu différent** (version DOS) n'entrent dans la table que lorsque le banc a
  montré qu'elles se lisent et s'affichent correctement.
- **Aucune donnée du jeu dans Git** : les dossiers de test sont fabriqués localement à partir des
  images, dans `data/edition-research` (ignoré).
- Le harnais garde ses références actuelles (édition FR) au bit près.

## Étapes

1. **Table des ressources** : `game_edition` avec la table, `ft_edition_path`, et migration des
   noms en dur (`fun_win.btz` à trois endroits, `default.psq`, `test.pfm`, les `FUN3_*` / `IGN3_*`
   des menus). Comportement identique sur l'édition FR (harnais au bit près).
2. **Sources de données** : lecteur ISO 9660 et `.cue`/`.bin` dans `ft_fs`, montage automatique
   d'une image trouvée dans le dossier du jeu, réglage `cd_image` pour l'indiquer ; banc unitaire sur
   les images relevées.
3. **Musique** : formats `.ogg`, `.flac`, `.mp3`, `.wav`, puis pistes audio des images `.cue`.
4. **Reconnaissance de l'édition** : script de génération depuis les inventaires, détection au
   démarrage, journal, nom du fichier de réglages, message de fichier manquant adapté.
5. **Banc des éditions** : pour chaque exemplaire relevé, dossier de jeu installé fabriqué localement
   (et la même chose en lisant directement l'image de CD) ; harnais : démarrage, menus, une course par
   circuit, sans plantage ni fichier manquant ; images produites, non comparées à la référence FR.
6. **Installations DOS seules** : `default2.psq` et `test2.pfm` passés au banc ; ajoutés à la table
   s'ils conviennent, sinon message qui dit quoi copier du CD.
7. **Options 3DFX** grisées sans les atlas `.TFX`.
8. **Steam, CD FR** : inventaires complets (empreintes Steam relevées sur une installation réelle, CD
   FR), table régénérée, banc rejoué ; ajouter à la table les variantes qu'ils révèlent.
9. **Documentation** : éditions prises en charge (Fun Tracks, Ignition, Bleifuss Fun ; Windows, DOS,
   CD, image de CD, Steam, GOG), dans les six README.

## Ordre

1 → 5 (le banc, sur les éditions déjà relevées) → 2 (images de CD : c'est elle qui rend GOG et Steam
complets) et 3 → 4 → 6 → 7 → 8 → 9.

Le banc couvre dès le départ GOG, à partir de l'installateur extrait par Codex : le dossier déployé
tel quel (installation DOS, avec `game.gog` et `game.ins`). Steam suivra sur une installation réelle,
pour vérifier les contenus que la liste publique ne donne pas.

## Résultats (2026-11-03)

- **Table des ressources** : `game/application/game_edition.c`, avec `ft_game_edition_alias`,
  branchée sur `ft_fs` par `ft_fs_set_alias_handler`. Le repli des introductions des menus y a
  migré. Les variantes connues sont `fun_win.btz` ↔ `ign_win.btz`, `FUN3_*` → `IGN3_*`, et
  `default.psq` → `default2.psq`, `test.pfm` → `test2.pfm` (version DOS).
- **Sources de données** : `platform/ft_cd_image.c` lit le volume ISO 9660 d'un `.iso`, d'un `.cue`
  et de ses `.bin` (Mode 1/2048, Mode 1 et Mode 2 en 2352), et la paire `game.ins` / `game.gog`. Il
  relève aussi les pistes audio de la feuille. `ft_fs` cherche chaque fichier dans le dossier, puis
  dans l'image, sous son nom puis sous ses variantes. Les écritures vont toujours au dossier.
- **Musique** (`platform/ft_music.c`) : `Music\trackNN.ogg`, puis `.wav` (PCM 16 bits), puis les
  pistes audio de la feuille `.cue` (son brut du `.bin`, ou fichier désigné). Vérifié sur une image
  d'essai à deux pistes audio, et sur le dossier GOG (7 pistes Ogg). Le FLAC et le MP3 ne sont pas
  pris : il faudrait ajouter deux décodeurs tiers, à décider.
- **Reconnaissance** : la table est générée (`tools/gen_edition_table.py`, `game_edition_table.c`).
  Le journal du démarrage écrit, par exemple, « édition du jeu : Ignition (GOG) ». Le fichier des
  réglages est `ign_win.btz` pour Ignition.
- **Options 3DFX** : EFFETS et DÉCOR sont grisées sans les atlas `.TFX`.
- **Message de fichier manquant** : le conseil vaut pour toutes les éditions (copier les fichiers du
  CD ou son image).
- **Banc** : `tools/edition_bench.py`. 29 dossier-scénarios joués, sans plantage ni fichier manquant :
  - les quatre CD en image seule et en dossier installé ;
  - GOG tel qu'installé ;
  - GOG sans image (installation DOS seule).

  Pour chaque scénario, les images de course sont **identiques au bit près** d'une édition à l'autre.
  Le fond animé des menus de la version DOS (`default2.psq`, `test2.pfm`) se lit et s'affiche :
  c'est l'enregistrement de la version DOS, différent de celui de Windows.
- **README** des six langues : éditions prises en charge, formes d'installation et musique.
- **Reste** : Steam sur une vraie installation (empreintes non publiques), le CD FR, et une
  décision sur le FLAC et le MP3.
