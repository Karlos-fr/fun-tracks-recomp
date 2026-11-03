# Éditions DOS/Windows : fichiers et différences

Relevé du 3 novembre 2026. Les CSV contiennent **chemin, taille en octets et SHA-256 du contenu**.
Les noms sont ceux du système de fichiers ISO 9660 ou de l'installation locale. Les comparaisons
ignorent la casse des chemins ; les empreintes comparent les octets.

## Exemplaires effectivement récupérés et inventoriés

| Exemplaire | Langues annoncées par la source | Fichiers | Inventaire |
|---|---|---:|---|
| Ignition Europe original | anglais, espagnol, italien, suédois | 488 | [CSV](editions/ignition-europe-original-cd.csv) |
| Ignition Europe réédition | anglais, espagnol, italien, suédois | 493 | [CSV](editions/ignition-europe-rerelease-cd.csv) |
| Ignition USA réédition | anglais, espagnol, italien, suédois | 507 | [CSV](editions/ignition-usa-rerelease-cd.csv) |
| Bleifuss Fun allemand | allemand | 664 | [CSV](editions/bleifuss-de-cd.csv) |
| Fun Tracks installation FR locale, enrichie | référence locale FR | 588 | [CSV](editions/fr-local-installation.csv) |

Chaque CD contient les fichiers DOS **et** Windows : ce ne sont pas deux jeux de données à
télécharger pour chaque langue. Les trois exemplaires internationaux sont annoncés multilingues,
et non quatre éditions monolingues distinctes. Le relevé des fichiers ne vérifie pas à lui seul
le choix de langue à l'exécution. Le code de la recomp contient déjà les six tables EN/DE/IT/ES/SV/FR
(voir [LANGUAGES_PLAN.md](LANGUAGES_PLAN.md)).

L'installation FR est celle indiquée par l'utilisateur : `C:/Jeux/ABWFR/FunTracks` (588 fichiers).
Elle contient un lanceur LTF, des
wrappers, des musiques converties et des fichiers de la recomp : **elle ne représente pas le
contenu exact du CD FR de l'utilisateur**. Elle ne contient ni image CD ni programme DOS.
Le lecteur E: était vide pendant le relevé. Le manifeste du CD original FR reste à ajouter
quand son lecteur ou son image sera disponible. Une autre copie locale, `D:/VibeCoding/ft_ignition`,
a également été relevée pendant la recherche ; les comparatifs livrés utilisent le chemin fourni
par l'utilisateur. Son inventaire brut est `output/edition-research/fr-user-installation.csv`.

## Points d'entrée réellement observés

| Exemplaire | Windows logiciel | DOS | Taille du programme DOS |
|---|---|---|---:|
| Ignition, les trois CD relevés | `IGN_WIN.EXE`, 915 968 octets | `IGN_DOS.BAT` → `MAINDOS.EXE` | 1 156 502 |
| Bleifuss Fun DE | `BLEI_WIN.EXE`, 914 944 octets | `BLEI_DOS.BAT` → `MAINDOS.EXE` | 1 156 374 |
| Installation FR locale | `FUN_WIN.EXE`, 915 456 octets | absent de cette installation | inconnu pour le CD FR |

Les deux BAT DOS relevés contiennent `@ maindos.exe`. Il ne faut donc pas chercher uniquement
un hypothétique `IGN_DOS.EXE` ou `BLEI_DOS.EXE`. `DOS4GW.EXE` est présent sur les quatre CD.
`DOS_INST.EXE`, `SETUP.EXE`, les DLL DSETUP et `DIRECTX/` relèvent de l'installation originale.

Les trois CD Ignition ont exactement les mêmes `IGN_WIN.EXE` et `MAINDOS.EXE` (SHA-256 identiques).
Le patch Windows 6.56 récupéré contient aussi un `Ign_win.exe` de 915 968 octets, mais son SHA-256
est **différent** : la taille seule ne permet pas de reconnaître une version.

## Différences utiles à la recomp

Référence de comparaison : CD Ignition Europe original.

| Exemplaire comparé | Chemins communs identiques | Chemins communs différents | Absents de l'exemplaire comparé | Chemins supplémentaires |
|---|---:|---:|---:|---:|
| Ignition Europe réédition | 488 | 0 | 0 | 5 |
| Ignition USA réédition | 487 | 1 | 0 | 19 |
| Bleifuss Fun DE | 470 | 9 | 9 | 185 |
| Installation FR locale | 283 | 6 | 199 | 299 |

Ces nombres couvrent tout le disque, y compris manuels, DirectX et démos annexes. Ils ne sont
pas des nombres de fichiers nécessaires au jeu. Les compléments européens sont des manuels et
Acrobat ; côté USA le seul fichier commun différent est `README.TXT`.

Pour les ressources du jeu :

- **DE** : `BALTAZAR/DATA/FUN3_0.CDP` à `FUN3_3.CDP` remplacent les quatre `IGN3_*.CDP`.
  `FUN3_1.CDP`, `FUN3_2.CDP` et `FUN3_3.CDP` font chacun 789 octets : ne pas supposer que les
  quatre morceaux ont la même durée ou le même contenu que dans Ignition.
- **DE** : contenus différents de `N_SYSGFX.PIC` et
  `BALTAZAR/DATA/SOUND/0_GRP0/3_INTRO.WAV`. `INSTALL.PIC` diffère aussi, mais sert à l'installateur.
- **FR locale** : les quatre introductions s'appellent `FUN3_*.CDP`, avec des contenus différents
  des `IGN3_*.CDP` internationaux et des `FUN3_*.CDP` allemands. `H_SIGNS.PIC`,
  `LEVELS/USA/USA.MSH` et `LEVELS/USA/USA.PLC` diffèrent aussi. Leur provenance exacte doit être
  contrôlée sur le CD FR avant d'en faire une règle générale de localisation.
- **FR locale** : pas de `LEVELS/USA/USA0.PIC`, `USA1.PIC`, `USA2.PIC`, contrairement aux CD
  internationaux relevés. `FLAGGOR.PIC`, `INSTALL.PIC` et le `SMALL.LFT` placé à la racine sont
  également absents. Une absence dans une installation moderne n'établit pas une absence du CD.
- **3dfx** : l'installation FR possède des atlas `GENERAL/*.TFX` et `LEVELS/*/*.TFX` absents
  des quatre CD relevés. Garder ces ressources comme une capacité optionnelle à détecter,
  indépendamment de la langue des menus.

La recomp possède déjà un repli `FUN3_*` / `IGN3_*` dans
`game/application/menu_text_tables.c`. Les différences relevées ne justifient pas de simplement
renommer tous les fichiers : certains contenus diffèrent réellement. Ce relevé ne modifie pas
le moteur et ne constitue pas un test de compatibilité en jeu.

Outils de comparaison livrés :

- [Tous les fichiers, toutes les éditions](editions/all-files.csv).
- [Matrice des ressources](editions/asset-compatibility.csv), avec présence et identité par rapport
  à l'original Europe. Elle inclut les ressources repérées par dossier/extension, pas une trace
  des fichiers effectivement ouverts par le moteur.
- [Différences exhaustives en JSON](editions/comparison.json).
- Dans `docs/editions/`, un `*-files.txt` par exemplaire fournit uniquement les chemins.

## Patches et variantes supplémentaires

Les [annonces historiques de Patches Scrolls](https://www.patches-scrolls.com/whatsold1997.php)
documentent les patches Windows **6.56** `ign_win.zip`, `fun_win.zip`, `blei_win.zip`, ainsi que
les patches **3dfx Release 2** `ign3dfx2.zip`, `fun3dfx2.zip`, `ble3dfx2.zip`.
La page corrige explicitement son ancienne attribution erronée de `fun_win.zip` : il est français.

Seul `ign_win.zip` a effectivement été téléchargé et inspecté dans cette recherche, depuis
[Apajalista](https://www.apajalista.net/id?id=41266). Son inventaire est
`output/edition-research/ign_win.zip.csv`. Il contient `Ign_win.exe` et `FILE_ID.DIZ` ; ce dernier
indique la version 6.56. Les liens des cinq autres patches ont renvoyé une page HTML à la place
d'un ZIP : ils sont **repérés, pas récupérés ni inventoriés**. Le `fun_3dfx.exe` présent dans
l'installation FR est inventorié, mais sa provenance et sa révision ne sont pas certifiées ici.

Les éditions Steam/GOG font l'objet d'un [relevé complémentaire](DIGITAL_EDITION_FILE_INVENTORY.md),
qui distingue les manifestes publics des fichiers effectivement récupérés. Les démos et les
éventuelles localisations de tiers n'ont pas été récupérées dans ce lot.

## Conservation et provenance

Les binaires sont conservés localement dans **`data/edition-research/`**, déjà exclu de Git.
Les inventaires et cette note ne redistribuent pas les données du jeu.

- [Images internationales](https://archive.org/details/ignition-pc-redump) : extraction de la
  piste de données de l'Europe original et de la réédition USA, sans télécharger les pistes
  audio. Le ZIP Europe réédition a été téléchargé intégralement, puis son BIN extrait.
- [Image allemande](https://archive.org/details/BLEIFUSSFUN) : récupération des 160 778 016
  premiers octets, correspondant au volume ISO déclaré (68 358 secteurs de 2 352 octets).
  C'est une **portion de l'image BIN**, suffisante pour les fichiers, pas un dump CD complet.
- Les CUE internationaux décrivent aussi des pistes audio qui ne sont pas présentes localement.
  Ne pas monter ces ensembles comme des copies complètes prêtes à jouer avec la musique.
- Les noms « original » / « réédition » et les langues viennent du catalogue de l'archive.
  Aucune validation indépendante contre le DAT Redump n'a été effectuée.
- Le SHA-1 du ZIP Europe réédition correspond à la valeur publiée par l'archive :
  `f7722dbeb81900eea0436db5931277f76373ae65`. Les extractions ZIP ont également vérifié leur CRC.
  Les SHA-256 des fichiers sont calculés localement ; aucun ancien exécutable n'a été lancé.

Les métadonnées de provenance, empreintes des téléchargements, observations des binaires et
échecs de récupération des patches sont dans `output/edition-research/`.

Pour inventorier le CD FR monté ou son installation, avec Python 3.11 ou supérieur :

```powershell
python tools/inventory_game_edition.py E:/ docs/editions/fr-original-cd.csv
```

Pour une image ISO 9660 `.iso` ou une piste BIN Mode 1/2352 :

```powershell
python tools/inventory_game_edition.py 'chemin/vers/piste-donnees.bin' docs/editions/fr-original-cd.csv
```

Le script inventorie les fichiers du volume de données, pas les pistes CD audio, et n'installe
ni n'exécute le jeu.
