# Steam et GOG : fichiers d'Ignition

Relevé du 3 novembre 2026, en complément des [éditions CD](EDITION_FILE_INVENTORY.md).
Périmètre principal : distributions Windows et leurs données DOS. Les paquets macOS/Linux ne
sont pas inventoriés dans les tableaux ci-dessous. L'utilisateur n'a pas d'installation locale
Steam/GOG de ce jeu ; les sources et le niveau de vérification sont donc indiqués séparément.

## Langues et versions

Les catalogues officiels [Steam](https://store.steampowered.com/app/577990/Ignition/) et
[GOG](https://www.gog.com/en/game/ignition) annoncent anglais, italien, espagnol et suédois.
Ils n'annoncent ni français ni allemand. Il s'agit d'un jeu multilingue, pas de quatre jeux de
données monolingues. Le dépôt GOG principal porte une étiquette technique `en-US` ; cette
étiquette ne contredit pas le choix des quatre langues annoncé pour le jeu.

| Distribution | Version/identifiant relevé | Date publiée | Preuve disponible |
|---|---|---|---|
| Steam Windows | dépôt `577991`, manifeste `2800999711706544689`, build `19167509` | 9 juillet 2025 | liste publique, tailles affichées |
| GOG Windows | `1.0`, build `52095477686080712` | 14 mars 2019 | manifestes officiels, tailles exactes, empreintes |
| GOG Windows ancien | `gog-2`, build `49758481900837276` | 28 décembre 2016 | manifestes officiels, tailles exactes, empreintes |

« 1.0 » et « gog-2 » sont les versions du paquet GOG ; ne pas les confondre avec le numéro du
moteur de 1997 ou le patch Windows 6.56. L'API GOG renvoyait ces deux builds publics de génération 2
pour Windows lors du relevé. Ce n'est pas une affirmation qu'aucun autre paquet historique existe.

## Listes livrées

| Liste | Nombre de fichiers | Tailles et empreintes |
|---|---:|---|
| [Steam Windows public](editions/steam-windows-577991-public.csv) | 723 | tailles affichées, souvent arrondies ; SHA-256 indisponibles |
| [GOG Windows 1.0, manifestes officiels](editions/gog-windows-1.0-official.csv) | 310 | octets exacts ; 309 MD5 de fichiers et 3 SHA-256 publiés |
| [GOG Windows gog-2, manifestes officiels](editions/gog-windows-gog-2-official.csv) | 312 | octets exacts ; 311 MD5 de fichiers |
| [GOG Windows 1.0, installateur extrait](editions/gog-windows-1.0-extracted.csv) | 431 | octets exacts et SHA-256 calculés localement |
| [Image CD interne de GOG](editions/gog-windows-1.0-internal-cd.csv) | 488 | octets exacts et SHA-256 calculés localement |

Les listes `*-files.txt` voisines contiennent uniquement les chemins. Les 810 entrées annoncées
sur la page du dépôt Steam comprennent **723 fichiers et 87 dossiers**. Le manifeste GOG 1.0
principal contient 305 fichiers ; les dépôts de métadonnées GOG et de support en ajoutent cinq.
La dépendance DOSBox séparée n'est pas incluse dans ce décompte du manifeste GOG du produit.

Les MD5 proviennent d'un chunk unique couvrant tout le fichier. `game.gog` possède 38 chunks :
sa colonne MD5 reste vide, car concaténer les MD5 de ses chunks ne donne pas l'empreinte du fichier.
Les SHA-256 officiels sont présents pour `MAINDOS.EXE`, `DOS4GW.EXE` et `IGN_DOS.BAT`.
Ces trois fichiers correspondent par SHA-256 à ceux du CD Ignition Europe original inventorié.

## Organisation utile à la recomp

Steam range le jeu sous `ignition/` ; les chemins GOG du dépôt principal sont relatifs à la
racine du jeu. Après normalisation de ce préfixe et de la casse :

- **304 chemins communs** entre le dossier de jeu Steam et GOG ;
- dix chemins supplémentaires côté Steam : un DOSBox ancien sous `ignition/DOSBOX/`,
  `SDL.dll`, `SDL_net.dll` et `IGN_DOS.BTZ` ;
- quatre chemins supplémentaires côté GOG : icône et métadonnées `goggame-1914950878.*`.

Le détail est dans [Steam/GOG, comparaison des chemins](editions/steam-vs-gog-paths.csv).
Cette comparaison établit la présence de noms, **pas une identité des contenus Steam/GOG** :
les empreintes Steam ne sont pas accessibles dans la liste publique relevée. Les tailles
arrondies Steam ne sont pas transformées artificiellement en tailles exactes.

Les deux distributions exposent :

- `MAINDOS.EXE`, lancé par `IGN_DOS.BAT`, et `DOS4GW.EXE` ;
- `BALTAZAR/`, `CARS/`, `FONTS/`, `GENERAL/`, `LEVELS/` et les fichiers graphiques à la racine ;
- `game.gog` et `game.ins` pour le montage du CD par DOSBox ;
- `MUSIC/Track02.ogg` à `MUSIC/Track08.ogg` : sept pistes de musique.

Aucun `IGN_WIN.EXE` ni `IGN_3DFX.EXE` n'apparaît parmi les fichiers directement déployés du jeu
dans ces listes. **L'image CD interne de GOG contient bien `IGN_WIN.EXE`**, de 915 968 octets,
identique à celui du CD Europe original. La présence d'un exécutable dans l'image ne signifie
pas qu'un lanceur Windows natif est installé par le paquet. Aucun `IGN_3DFX.EXE` ne figure dans
l'inventaire de cette image : le patch 3dfx reste une variante distincte.
Les ressources Windows originales ne sont pas nécessaires au lancement de la recomp ; ce sont
les données que son chargeur doit retrouver. Les fichiers DOSBox, lanceurs et métadonnées de
boutique ne doivent pas devenir des prérequis du port.

Les données multilingues restent compatibles avec le choix de langue de la recomp déjà
présent dans le code. Une détection du paquet ne doit pas imposer l'anglais à partir du seul
nom « Ignition » ou de l'étiquette technique `en-US` du dépôt GOG.

## Comparaison des données GOG avec le CD

Le [comparatif des empreintes officielles GOG/CD Europe](editions/gog-official-vs-europe-cd.csv)
trouve **294 fichiers communs, tous identiques** : 291 comparaisons MD5 et trois comparaisons
SHA-256. Les seize autres chemins du manifeste GOG 1.0 n'ont pas de correspondant sous le même
nom dans le manifeste du CD ; cela inclut la musique convertie, l'image, les configurations et
les métadonnées du paquet.

Cette première vérification compare les fichiers dont les noms sont communs dans le dossier
déployé. **La lecture effective de `game.gog` établit ensuite que ses 488 fichiers ISO 9660
sont tous identiques par SHA-256 aux 488 fichiers du CD Europe original**. Cela inclut les
installateurs de 1997, DirectX et les fichiers non déployés comme `FLAGGOR.PIC`, `SMALL.LFT`,
`LEVELS/USA/USA0.PIC`, `USA1.PIC` et `USA2.PIC`. Cette conclusion porte sur les fichiers du
volume de données, pas sur une comparaison des pistes audio ou de tous les octets des images.

Entre les deux builds GOG, les ressources communes du jeu conservent les mêmes tailles et MD5
publiés. Les 38 chunks de `game.gog` ont aussi la même séquence d'empreintes dans les deux builds.
Les changements observés concernent les métadonnées et l'intégration Galaxy : le paquet
ancien possède notamment `galaxy_ignition_2.0.0.2.exe` et `goggame-1914950878.dll`, absents des
manifestes du build 1.0. Les fichiers de support DOSBox sont conservés dans les CSV avec une
colonne `scope` distincte ; ils ne sont pas des traductions du jeu.

## Sources et limites

- Catalogue officiel Steam et [liste publique du dépôt](https://steamdb.info/depot/577991/).
  Aucun binaire Steam n'a été téléchargé et aucun SHA-256 Steam n'est inventé.
- [API officielle GOG des builds Windows](https://content-system.gog.com/products/1914950878/os/windows/builds?generation=2),
  puis manifestes JSON décompressés du CDN officiel GOG. Les URL exactes, identifiants de builds
  et de dépôts figurent dans [digital-provenance.json](editions/digital-provenance.json).
- Les sources brutes et relevés de cette recherche sont dans `output/edition-research/`.
  Les données binaires sont conservées sous `data/edition-research/`, exclu de Git.

L'[installateur GOG archivé](https://archive.org/details/setup_ignition_1.0_28044)
`setup_ignition_1.0_(28044).exe` a effectivement été récupéré (453 854 720 octets), puis extrait
avec innoextract 1.9 sans lancer l'installateur du jeu. Son SHA-1 correspond à celui de l'archive :
`84572fb7684d4dc206b09d6b7e1b01ff46bdb919`. Surtout, les **310 fichiers du manifeste officiel GOG
1.0 ont été retrouvés et vérifiés** dans cette extraction : tailles, MD5/SHA-256 publiés et,
pour `game.gog`, les 38 MD5 de chunks. Le [détail de validation](editions/gog-official-vs-extracted.csv)
donne aussi le SHA-256 calculé de chaque fichier. Les fichiers marqués `support` sont extraits
sous `__support/app/`, à distinguer du dossier de jeu.

L'extraction comporte 431 fichiers car elle inclut également DOSBox, des outils GOG et des
fichiers temporaires d'installation. Elle ne représente pas exactement l'arborescence après
exécution de l'installateur. Elle se trouve dans
`data/edition-research/gog-windows-1.0-extracted/`. L'image interne est le fichier `game.gog`
de ce dossier ; les musiques sont dans `MUSIC/`.

Les différences de noms, tailles et empreintes sont établies par les sources indiquées.
Aucun lancement de partie ni test de rendu avec les données Steam n'a été effectué.
