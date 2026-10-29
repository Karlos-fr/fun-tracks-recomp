# Analyse du rendu original 3dfx : pluie et lumière

**Suite : [passe complète du pipeline et des ressources](GLIDE_RENDER_FULL_AUDIT.md).**

Reprise le 2026-10-29, à la demande du joueur. But : comprendre les différences de rendu avec
`FUN_WIN.EXE`, puis décider ce que la recomp doit reproduire. Cette phase étudie les originaux ;
elle ne modifie ni la simulation ni le moteur graphique de la recomp.

## Résultat de cette première reprise

**Une différence de dessin des gouttes est établie dans le binaire.** Le chemin de pluie 3dfx utilise
des segments anticrénelés, un dégradé bleu-blanc et un mélange additif. La version logicielle tire
ses couleurs et ses mélanges de tables indexées. La différence ne se réduit donc pas à la résolution.

**La présence d'un nouvel éclairage dynamique dans le 3dfx n'est pas démontrée.** Plusieurs modes de
mélange sont identifiés ; il faut encore relier les objets de lumière à leurs commandes. Un halo qui
éclaircit l'image ne prouve pas que la lumière éclaire le décor ou les voitures.

Aucune comparaison visuelle ni exécution du 3dfx n'a été faite pendant cette phase. Les conclusions
ci-dessous portent sur le code statique, pas encore sur le résultat mesuré à l'écran.

## Originaux et preuves

- EXE étudié : `C:/Jeux/ABWFR/FunTracks/fun_3dfx.exe`, 642 560 octets.
- SHA-256 : `dd1897c5f62c9cce90f6895b2610d37dc4bff5134f02de4cbf046e6cf3123643`.
- La copie de `D:/VibeCoding/FT/Install/fun_3dfx.exe` a la même empreinte.
- Reprise de l'inventaire du 25 octobre : `reference/decomp/fun_3dfx/PLAN.md`, `ROUTINES.csv` et ASM.
- Contrôle contre l'EXE actuel : **120 734 instructions/lignes ASM, 434 471 octets comparés,
  aucun écart**. Cela valide le contenu relu, pas toutes les frontières de routines de l'inventaire.
- Nouveau relevé : **35 imports Glide, 110 sites d'appel distincts dans 52 routines candidates**.
  Il résout aussi les appels directs aux petits relais d'import ; son périmètre dépasse celui du
  premier classement. Les appels passant par un registre ne sont pas résolus.
- Preuves générées : [glide_calls.json](glide_calls.json).
- Outil : [tools/analysis/analyze_3dfx_render.py](../../../tools/analysis/analyze_3dfx_render.py),
  dépendances Python `pefile` et `capstone`. Il refuse une autre empreinte d'EXE : les adresses
  du répartiteur sont propres à cette version.

Reproduction depuis la racine :

```powershell
python tools/analysis/analyze_3dfx_render.py --exe C:/Jeux/ABWFR/FunTracks/fun_3dfx.exe
```

Les appariements de l'inventaire précédent restent des hypothèses. Un compilateur différent,
l'inlining ou une routine modifiée peuvent tromper une comparaison de forme.

## Pluie : chaîne relevée

| Étape | Adresse 3dfx | Observation |
|---|---|---|
| Construction des faces météo | `0x0043395B–0x00433995`, dans `0x004336A0` | Mode 1 : faces de type 13, deux indices de sommets, constantes `0x7700` et `0x7B00` et table d'ombrage. On retrouve la signature de la pluie logicielle. |
| Répartiteur des commandes | `0x00450D30` | Table de 125 entrées à `0x004513B8`, destinations à `0x00451364`. La commande 13 va à `0x00450E97`. |
| Branche de la commande 13 | `0x00450E97–0x00450EBA` | Les positions sont transmises à `0x00451780` ; couleurs imposées : `0x000000FF` et `0x00FFFFFF`. |
| Couleurs des deux extrémités | `0x0045181D–0x00451935` | Décomposition des couleurs en R, G et B : bleu `(0,0,255)` et blanc `(255,255,255)`. |
| Source couleur et alpha | `0x004517FD–0x00451811` | Combinaison couleur 2 (RGB interpolé), source alpha 1 (alpha interpolé), mélange additif. |
| Opacité des sommets | `0x0045188C`, `0x004518C2`, `0x00451943` | `0x43000000`, soit le flottant 128, est placé dans l'alpha des deux sommets. |
| Dessin | `0x00451947` | Appel de `grAADrawLine` par le relais `0x0046B69C`. |

La liaison entre les faces de météo et les commandes doit encore être suivie entièrement dans la
projection 3dfx ; les deux extrémités de cette chaîne sont déjà identifiées. Le type 13 et les
constantes de construction sont également présents dans
`game/simulation/update_weather_object.c`, fonction `rebuild_weather_faces`.

Le mélange RGB sélectionné est `source × alpha + destination`, avec saturation finale du matériel.
Cela explique pourquoi cette voie peut faire paraître les gouttes lumineuses. C'est une déduction
du traitement, à confirmer visuellement pour la largeur, la densité, la couleur finale et l'intensité.
La couverture des bords par l'anticrénelage fait varier l'alpha effectif.

Autre point retrouvé : `0x00433844–0x00433854` prépare une transformation de palette avec les
composantes **34, 34, 49**. Le chemin logiciel `darken_palette_for_rain` utilise le même triplet.
La météo peut donc assombrir globalement le paysage tout en dessinant des gouttes additives.
Le poids exact de cette transformation, son transfert aux textures et son effet en écran partagé
restent à vérifier.

## Lumière : modes prouvés, usages à relier

L'ordre des paramètres ci-dessous est celui des arguments C, inverse de l'ordre des `push` x86.
Les facteurs sont ceux des composantes RGB ; les deux derniers arguments règlent l'alpha de sortie.

| Réglage | Routine | Arguments de `grAlphaBlendFunction` | Effet RGB |
|---|---|---|---|
| Opaque | `0x00451540` | `(4,0,4,0)` | Source remplace l'image |
| Transparence | `0x00451630` | `(1,5,4,0)` | `source × alpha + image × (1 − alpha)` |
| Additif | `0x00451960` | `(1,4,4,0)` | `source × alpha + image` |
| Assombrissement | `0x00451EC0` | `(0,6,4,0)` | `image × (1 − couleur source)` |

Ces voies sont utilisées par plusieurs routines de triangles et sprites : par exemple
`0x00451C20` et `0x00452900` sélectionnent l'additif ; `0x00451D70` sélectionne l'assombrissement.
Leur association à un phare ou un halo précis n'est pas encore prouvée.

Les imports contiennent aussi `guColorCombineFunction`, `guAlphaSource`, `grConstantColorValue`
et des triangles avec découpe. Les appels de combinaison observés choisissent notamment couleur
constante, couleur interpolée et texture seule. Ils ne suffisent pas à affirmer qu'un calcul de
lumière par sommet ou qu'un éclairage dynamique supplémentaire existe pour toute la scène.
Aucun import `grFog*` n'est présent ; cela n'exclut pas un brouillard calculé par le jeu lui-même.

Le précédent appariement propose `0x0042E690` pour `UpdateLightningObject` du logiciel
(`0x00430300`). Il doit être vérifié avant d'en tirer des conclusions sur l'éclair et son flash.

## À distinguer de la recomp actuelle

[`render/ft_render_webgpu_particles.c`](../../../render/ft_render_webgpu_particles.c) porte « Origine : aucune ; ajout de la recomp » : pluie
éclairée par les sources modernes, gouttes sur l'objectif et autres améliorations ne constituent pas
une preuve du comportement 3dfx de 1997. Il faut comparer séparément :

1. original logiciel ;
2. original 3dfx, configuration Glide documentée ;
3. recomp sans effets modernes ajoutés ;
4. recomp avec ces effets, seulement après la comparaison de fidélité.

Les gouttes **dans le monde**, leurs impacts **sur le sol** et les gouttes **sur l'objectif** doivent
avoir des lignes séparées dans le bilan. Les premières sont repérées ici ; les deux autres ne sont
pas encore établies dans l'original 3dfx.

## Plan de poursuite

| État | Travail | Critère de fin |
|---|---|---|
| Fait | Identifier l'original et vérifier l'ASM hérité | Empreinte, comparaison des octets et outil reproductible |
| Fait | Relever les appels Glide et les modes de mélange | Adresses, arguments et contexte dans le JSON |
| Fait en partie | Suivre la pluie du producteur jusqu'au dessin | Construction et dessin repérés ; finir le passage projection → commande, puis traduire le trajet complet en pseudocode documenté |
| À faire | Cartographier les lumières | Pour chaque phare, halo, étoile de turbo, lampadaire et éclair : objet, type de face, commande, mélange, couleur/alpha et influence éventuelle sur le décor |
| À faire | Comparer palettes et textures | Relever la conversion vers le GPU, les changements météo/flash et distinguer couleur peinte, modulation et lumière ajoutée |
| À faire | Faire les captures comparables | Même version des données, circuit, secteur météo, voiture et caméra ; noter résolution et identité/configuration du wrapper Glide ou de la carte d'origine |
| À faire | Mesurer et documenter les écarts | Gros plans des gouttes et halos, densité, largeur, couleur, transparence, clignotement et zones affectées |
| À faire | Proposer les adaptations de la recomp | Une modification par effet avec preuve d'origine ; effets modernes conservés comme choix explicites ; harnais logiciel inchangé |

La prochaine étape utile est **la fin du trajet pluie, puis la carte des objets lumineux**, avant de
modifier le rendu moderne. Une décompilation complète de tout l'EXE n'est pas nécessaire pour cela.
Pour les captures, identifier d'abord un secteur où la météo d'origine est réellement active ; ne
pas substituer l'option météo ajoutée par la recomp à cette condition.

## Références de l'API

- [Manuel officiel Glide 2.2, édition du 22 mai 1997](https://www.gamers.org/dEngine/xf3D/glide/glideref.htm) :
  `grAADrawLine`, interpolation de l'alpha et facteurs du mélange.
- [En-tête Glide distribué dans les sources 3dfx, archive Debian](https://sources.debian.org/src/glide/2002.04.10ds1-11/glide3x/h5/glide3/src/glide.h/) :
  valeurs numériques des constantes de couleur, alpha et mélange ; les signatures et le comportement
  utilisés ici sont recoupés avec le manuel Glide 2.2. L'en-tête archivé est plus récent que le jeu.
