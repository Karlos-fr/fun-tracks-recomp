# Passe complète du pipeline de rendu 3dfx

Analyse du 29 octobre 2026. Ce document élargit la [première reprise pluie/lumière](GLIDE_RENDER_ANALYSIS.md)
à toutes les familles du pipeline. **Le 3dfx change à la fois les ressources, les commandes et le
dessin des pixels. Une recherche limitée à la pluie et aux lumières aurait laissé de gros écarts.**

## Périmètre effectivement parcouru

L'EXE étudié est `C:/Jeux/ABWFR/FunTracks/fun_3dfx.exe`, empreinte SHA-256
`dd1897c5f62c9cce90f6895b2610d37dc4bff5134f02de4cbf046e6cf3123643`.

- Les **125 entrées** du répartiteur sont relevées : **20 actives**, 105 vont à la branche qui passe
  à la commande suivante. Tous les types actifs ont une primitive et un mélange identifiés.
- Les **35 imports Glide** sont couverts par **110 sites d'appel dans 52 routines**.
- Un second balayage des signatures d'appel sur toute `.text`, indépendant des frontières des
  routines, retrouve les mêmes 110 sites : aucun candidat direct Glide laissé hors inventaire.
- Une propagation des pointeurs d'import par registre a été ajoutée, avec jonction conservatrice
  des branches. Elle ne trouve aucun appel Glide supplémentaire. Les deux appels par registre
  présents dans l'initialisation graphique sont `GetSystemMetrics`, pas Glide.
- Le premier contrôle de l'ASM couvre 120 734 instructions/lignes, 434 471 octets, sans écart.
- Les **13 fichiers TFX** de cette installation ont été inventoriés. Les cinq atlas communs
  explicitement référencés dans la table de chargement et les neuf pages de compléments des
  sept circuits ont été rendus et inspectés avec leur palette.

C'est une **passe statique du pipeline et des ressources** : pas une décompilation complète de
l'EXE, ni une validation de chaque effet en course. Les commandes observées dans le code peuvent
être rares ou conditionnelles. Aucune capture comparée des deux jeux en cours d'exécution n'a été
produite pendant cette passe. Les images de travail sont des rendus des atlas, pas des captures.

## Résultats par domaine

« Établi » signifie qu'un appel, ses paramètres, une transformation ou une ressource ont été
relevés. « À mesurer » signifie que l'apparence finale ou la fréquence en partie n'est pas validée.

| Domaine | Traitement 3dfx relevé | Différence ou conséquence | Preuve principale |
|---|---|---|---|
| Ressources des effets | `DIVSPR.TFX`, `LIGHT.TFX`, `SMOKE.TFX`, `BOOM.TFX`, `EXSMOKE.TFX` | Textures distinctes des TEX logiciels ; changer seulement les shaders ne suffit pas | Table `0x004704B0`, chargeur `0x00409CE0` |
| Fumée | L'atlas TFX affiche des formes grises douces ; le TEX apparaît coloré et plus dur avec la palette de référence | Établi sur les atlas ; transparence finale à mesurer | `GENERAL/Smoke.tfx`, branches sprites |
| Fumée sombre | Les cases 4 et 5 de la table de chargement visent toutes deux `SMOKE.TFX` | Ne pas supposer que le 3dfx emploie `Darksmok.tfx` parce que le fichier existe | Chaînes à `0x00470578` et `0x004705AA` |
| Explosions et fin d'explosion | Les deux atlas dédiés TFX diffèrent des TEX, jusque dans les étapes de dissipation | Établi sur les images des atlas ; ordre/rythme des images à comparer en jeu | `Boom.tfx`, `Exsmoke.tfx` |
| Étoiles, marqueurs, petits sprites | `DIVSPR.TFX` change des couleurs et dégradés, notamment des étoiles et disques bleus | Famille plus large que les seuls phares ; attribuer chaque case à un événement reste à faire | `Divspr.tfx` et chargement commun |
| Halos et éclats | `LIGHT.TFX` contient des halos et éclats différents ; voie additive disponible | Différence de ressources établie ; émission réelle de lumière sur le décor non établie | `Light.tfx`, commandes 24/26/28 |
| Compléments des circuits | Un `.TFX` supplémentaire est référencé pour chaque circuit, en plus des `.TEX` | Nuages, eau, feuillage, grilles, drapeaux et autres morceaux de décor sont concernés | Format de chemin à `0x0048A4E0`, chargeur à `0x00414DA0` |
| Filtrage | Minification et grossissement configurés à 1, bilinéaire | Lissage dès le moteur original, différent de la copie d'un texel logiciel | `0x00450CCB–0x00450CEA` |
| Niveaux de texture | Allocation 256×256, LOD petit/grand égaux, mode mipmap 0 et mélange LOD 0 | Cette voie d'envoi n'active pas de chaîne de mipmaps matérielle ; ne pas attribuer automatiquement au 3dfx les mipmaps modernes | `0x00450C80` |
| Répétition des textures | Les deux modes de bord sont à 0, répétition | Comportement des bords à conserver, pas une découpe systématique à la bordure | Allocation Glide |
| Perspective | Commandes 17/18/19/24 : trois divisions réciproques et coordonnées de texture pondérées | La commande 17 n'a pas le même parcours que son homonyme affine du logiciel | `0x00451EE0` et variantes |
| Variante affine | Commandes 117/118/119/124 : pas de divisions réciproques, poids de texture constants à 1 | Le 3dfx garde deux familles ; tout rendre en perspective peut aussi être infidèle | `0x004534D0` et variantes ; producteurs `0x004497B0`, `0x00449C40` |
| Matériaux par région d'atlas | Une grille 4×4 de cases de 64×64 sélectionne un mode et un alpha, pour les pages inférieures à 16 dans ce producteur | Le traitement n'est pas une propriété uniforme de toute la page | `0x00449950`, table de 256 mots à `0x0048BE40` |
| Transparence | Modes alpha, additif et assombrissement distincts | Les tables indexées arbitraires du logiciel sont remplacées par des opérations RGB choisies | Routines `0x00451630`, `0x00451960`, `0x00451EC0` |
| Découpe des textures | Clé chromatique réglée sur la première couleur de la palette | Établi : comparaison de couleur côté Glide, pas simplement un test d'indice logiciel ; bords et couleurs répétées à mesurer | `0x00452291–0x0045229E` |
| Ombres | Commande 20 : remappage de certains indices, table couleur, alpha 127, triangle en mélange alpha | Pas une reproduction littérale de la transformation indexée de l'écran ; aucun nouveau système de shadow maps démontré | `0x00450F12–0x00450F81` |
| Sprites | Rectangles à deux triangles, variantes alpha/additive/assombrissement | Couverture, bords et mélanges peuvent différer des blits indexés | Commandes 7/26/27, `0x00452C60`, `0x00452F30`, `0x00453200` |
| Points et lignes | `grAADrawPoint` et `grAADrawLine` | Emploi des API AA ; l'effet des bords dépend du mélange et de la source alpha. Aucune preuve d'anticrénelage global | `0x00451460`, `0x00451560`, `0x00451650`, `0x00451780` |
| Pluie | Ligne interpolée bleu-blanc, alpha des sommets 128, mélange additif | Gouttes potentiellement plus lumineuses ; densité, largeur et composition finale à mesurer | Commande 13, `0x00451780` |
| Neige et autres particules | La famille de sprites/mélanges existe, avec ressources changées | Le rendu exact de chaque particule doit être associé à sa case et sa commande ; ne pas se limiter à la pluie | Familles 7/26/27 et atlas |
| Profondeur | Initialisation : mode 0, écriture 0, comparaison 7 ; aucun autre appel explicite de ces réglages | **Le tampon de profondeur est désactivé dans la configuration explicite relevée.** Un Z-buffer moderne ne reproduit pas ce choix | `0x0045975D–0x0045976D` |
| Faces arrière | Culling Glide désactivé | Ne pas remplacer les choix du producteur CPU par un culling matériel supposé équivalent | `0x00459772–0x00459774` |
| Découpe et coordonnées | Fenêtre Glide par vue et triangles avec découpe ; coordonnées décalées de 4 bits puis multipliées par 1/16 | Quantification à 1/16 pixel dans ces préparations ; règles de bord distinctes possibles | Répartiteur `0x00450D30`, primitives et constante `0x0046DC98` |
| Palettes et couleurs | Tables RGB565 pour les accès CPU, RGB pour les commandes et palette GPU | L'image n'est plus seulement un plan d'indices 8 bits ; arrondis, dégradés et mélanges changent | `0x00459C10` |
| Matériel et palette | Selon une branche matérielle, texture palettisée P8 ou conversion RGB332 | La même édition 3dfx peut perdre des couleurs différemment selon sa configuration | `0x00450C40`, `0x00450C80`, indicateur `0x00621E40` |
| Interface, menus, vidéos | Mélange de commandes GPU et accès CPU au tampon RGB565 | Toute l'interface n'est pas convertie en textures lissées : textes, vidéos, transitions doivent être vérifiés séparément | `0x00406730`, `0x004458A0`, `0x004559A0`, `0x00459AD0` |
| Présentation et synchronisation | Échanges de tampons, attente GPU et retrace ; deux tampons couleur demandés, zéro auxiliaire | Différences possibles de latence et rythme de présentation, indépendantes de la simulation | `0x00459726`, `0x00459790`, `0x00459AB0`, `0x00405FB0` |

## Ressources : ce qui change réellement

Le chargeur à `0x00409CE0` parcourt **huit chemins espacés de 50 octets**, lit leurs fichiers puis
les envoie page par page à `0x00450C80`. Sa table contient :

| Case | Ressource |
|---|---|
| 0 | `baltazar/data/textures/CANADA.TEX` |
| 1 | `cars/CARS.TEX` |
| 2 | `general/DIVSPR.TFX` |
| 3 | `general/LIGHT.TFX` |
| 4 | `general/SMOKE.TFX` |
| 5 | `general/SMOKE.TFX` |
| 6 | `general/BOOM.TFX` |
| 7 | `general/EXSMOKE.TFX` |

La planche de travail `build/analysis-3dfx/effect_atlases.png` compare les cinq fichiers TFX
référencés à leurs TEX correspondants avec la palette du Canada. Elle montre des changements de
couleur, de dégradé et de dessin. Les cinq comparaisons comportent respectivement :

| Atlas | Taille TEX / TFX | Octets différents aux mêmes positions |
|---|---|---|
| BOOM | 65 536 / 65 536 | 14 760 |
| DIVSPR | 65 536 / 65 536 | 8 909 |
| EXSMOKE | 65 536 / 65 536 | 21 332 |
| LIGHT | 65 536 / 65 536 | 35 759 |
| SMOKE | 65 536 / 65 536 | 19 912 |

Ces comptes sont un contrôle brut, pas une mesure de différence visuelle en course. La palette du
Canada permet cette inspection mais ne remplace pas toutes les palettes des circuits. Le fichier
`Darksmok.tfx` existe également ; il n'est pas nommé par cette table de chargement. Sa seule présence
ne prouve pas son utilisation.

Les sept compléments de circuit vont de 16 384 à 98 304 octets. La planche
`build/analysis-3dfx/track_effect_atlases.png` couvre leurs **neuf pages**, complétées en noir pour
les dernières pages incomplètes. Elle révèle notamment de l'eau et des grilles sur Carib, des
nuages sur plusieurs circuits, du feuillage sur Brazil et des éléments de drapeau/grillage.
Ces TFX ne remplacent pas tout le grand atlas TEX du circuit : le binaire référence **les deux**.
Les associations exactes aux faces et animations demandent encore des traces de chargement.

Les images dérivées des données du jeu restent dans `build/`, ignoré par Git. Seuls les outils,
les adresses, les statistiques et les empreintes sont destinés au dépôt.

## Toutes les commandes actives

| Type | Primitive | Mélange / particularité |
|---|---|---|
| 0 | Effacement | Tampon Glide |
| 1 | Point via API AA | Opaque ; lissage effectif non garanti |
| 2 | Point via API AA | Alpha ; source alpha à prendre en compte |
| 7 | Sprite à deux triangles | Alpha |
| 11 | Segment via API AA | Opaque ; lissage effectif non garanti |
| 13 | Segment à couleurs interpolées | Additif ; chemin de pluie repéré |
| 15 | Triangle d'une couleur | Opaque |
| 17 | Triangle texturé en perspective | Opaque |
| 18 | Triangle texturé en perspective | Découpe chromatique, pas le mélange de la commande 18 logicielle |
| 19 | Triangle texturé en perspective | Alpha et découpe chromatique |
| 20 | Triangle issu d'une table de teinte | Alpha, remappage des ombres |
| 24 | Triangle texturé en perspective | Additif |
| 26 | Sprite à deux triangles | Additif |
| 27 | Sprite à deux triangles | Assombrissement |
| 28 | Triangle d'une couleur | Additif |
| 29 | Triangle d'une couleur | Assombrissement |
| 117 | Triangle texturé affine | Opaque |
| 118 | Triangle texturé affine | Découpe chromatique |
| 119 | Triangle texturé affine | Alpha |
| 124 | Triangle texturé affine | Additif |

Les variantes 117/118/119/124 ne sont pas de simples entrées mortes de la table : des écritures
de ces types sont retrouvées dans `0x004497B0`, et 117/118 dans `0x00449C40`. Cela ne mesure pas
leur fréquence. Dans `0x004497B0`, la sélection peut dépendre de la région 64×64 d'une texture,
avec mode et alpha dans un mot de la table `0x0048BE40`.

Une égalité de numéro entre le logiciel et le 3dfx **ne prouve pas une égalité de sens**. Il faut
suivre le producteur, les champs de l'enregistrement puis le consommateur avant de porter une voie.
L'exemple le plus net est 18 : table de mélange logiciel d'un côté, découpe chromatique de l'autre.

## Points qui changent la stratégie de fidélité

1. **Conserver la distinction perspective/affine et l'ordre du jeu.** Le 3dfx n'implique pas un
   Z-buffer actif. La recomp utilise un tampon de profondeur et reprojette sa scène : cela peut
   corriger visuellement certains défauts tout en s'éloignant des deux originaux.
2. **Choisir les bonnes ressources.** Un mode de référence 3dfx doit considérer les TFX et leurs
   modes de composition. Appliquer du bilinéaire aux seuls TEX logiciels ne suffit pas.
3. **Distinguer texture découpée, alpha, addition et assombrissement.** Les ombres, particules et
   halos ne peuvent pas partager arbitrairement une seule approximation des tables logicielles.
4. **Garder la couche CPU visible dans l'analyse.** Menus, vidéos et effets qui écrivent directement
   dans le tampon ne suivent pas tous les réglages des triangles texturés.
5. **Séparer les ajouts modernes de la référence.** La pluie éclairée par les phares, les gouttes sur
   l'objectif, les SSR et les shadow maps de la recomp ne sont pas des preuves de fonctionnalités
   présentes dans le 3dfx original.

L'absence d'import d'une API ne suffit pas à exclure une technique réalisée sur le CPU, par des
polygones ou avec des ressources préfabriquées. Le jeu peut aussi restaurer un état Glide capturé
(`grGlideGetState` / `grGlideSetState`) : le relevé de l'initialisation ne remplace pas une trace de
ses états durant toute une partie.

Les points et lignes opaques utilisent bien des API dont le nom commence par `grAA`, mais leurs
facteurs de mélange peuvent neutraliser la couverture des bords. La pluie sélectionne explicitement
l'alpha interpolé et un mélange additif ; il faut conserver cette différence au lieu d'activer le
même lissage partout.

## Ce que cette passe ne permet pas encore de déclarer

- Aucun nouvel éclairage dynamique général, SSR, brouillard matériel ou anticrénelage global de
  scène n'est démontré par ces relevés. Les appels aux API AA et les mélanges sont prouvés ; leur nom ne garantit pas à lui seul un bord lissé.
- Le lien de chaque cellule d'atlas à un phare, un turbo, un lampadaire ou un effet précis n'est pas
  entièrement établi. Il ne faut pas transformer des noms supposés en symboles canoniques.
- Les différences de géométrie, de placement, de fréquence d'animation, de caméra, de découpe proche
  et de sélection des niveaux de détail doivent encore être mesurées sur des scènes identiques.
- La couleur finale dépend du matériel ou du wrapper, de la palette, du filtrage et de l'ordre de
  dessin. Les planches d'atlas ne prouvent pas le résultat final d'une course.

Ces limites sont enregistrées dans la matrice ; elles ne sont pas présentées comme des différences
absentes ou déjà corrigées.

## Vérifications et livrables

- [Inventaire détaillé du pipeline](pipeline_inventory.json) : appels, extraits ASM,
  constantes, table de matériaux et limites.
- [Les 125 commandes](commands.csv), dont les 20 actives et leurs primitives.
- [Les 52 routines qui appellent Glide](rendering_routines.csv), toutes classées par
  domaine (primitives, cache d'état, textures, palettes, initialisation, présentation, interface).
- [Les ressources et empreintes](assets.json), avec les huit cases du chargeur commun.
- Outils `tools/analysis/analyze_3dfx_pipeline.py` et `tools/analysis/analyze_3dfx_assets.py` ;
  Python avec `pefile`, `capstone`, et `Pillow` pour les planches facultatives.

```powershell
python tools/analysis/analyze_3dfx_pipeline.py --exe C:/Jeux/ABWFR/FunTracks/fun_3dfx.exe
python tools/analysis/analyze_3dfx_assets.py --game C:/Jeux/ABWFR/FunTracks --preview build/analysis-3dfx/effect_atlases.png --track-preview build/analysis-3dfx/track_effect_atlases.png
```

Les deux outils refusent une autre empreinte d'EXE. Le décodage des appels a été recoupé avec le
relevé précédent ; le balayage brut indépendant ne trouve aucun site direct supplémentaire.
La propagation d'import par registre a été exercée sur un cas résolvable et un branchement ambigu.
Les sorties des deux copies locales de l'EXE peuvent être comparées pour vérifier leur stabilité.
Aucun code du jeu, aucun original ni réglage de l'installation n'est modifié par cette passe.

## Validation visuelle à mener après l'inventaire

La prochaine passe doit rejouer les **deux originaux** avec les mêmes données et documenter le
wrapper ou le matériel 3dfx. La matrice minimale est : les sept circuits, effets désactivés puis
actifs selon les possibilités du jeu original, course simple et écran partagé, menus, aperçu de
voiture, HUD, pause, résultats et vidéos/transitions. Capturer spécialement nuages, eau, feuillage,
grillages, fumée claire/sombre, explosions, neige, pluie, halos, ombres et bords des textures.

Pour chaque case : mêmes secteur, voiture, caméra et état d'animation ; relever l'ordre, les
commandes, les textures, la palette et les états Glide, puis comparer les images. Les originaux
n'ont pas une garantie de trajectoire identique au dernier bit : privilégier aussi des scènes fixes
et des captures contrôlées. Le harnais de la recomp ne pilote pas à lui seul l'original 3dfx.

Cette validation décidera des changements à porter. Elle n'est pas remplacée par un réglage météo
ou nuit ajouté récemment à la recomp.

## Sources de l'API

Les adresses et arguments viennent de l'EXE. Le sens des états est recoupé avec le
[manuel Glide 2.2](https://www.gamers.org/dEngine/xf3D/glide/glideref.htm), le
[guide de programmation 2.2](https://www.gamers.org/dEngine/xf3D/glide/glidepgm.htm) pour la signature
de `guTexAllocateMemory`, et les
[constantes des sources 3dfx archivées](https://sources.debian.org/src/glide/2002.04.10ds1-11/glide3x/h5/glide3/src/glide.h/).
Cet en-tête plus récent ne sert pas à interpréter les valeurs LOD de Glide 2 : l'allocation égale
ses deux bornes et désactive explicitement le mipmapping, ce qui suffit au constat fait ici.
