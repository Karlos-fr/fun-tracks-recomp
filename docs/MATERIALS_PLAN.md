# Plan : matières, reflets, route mouillée et relief

Suite du plan graphique (docs/GRAPHICS_PLAN.md). Aujourd'hui, l'éclairage dynamique (étapes 7 et 8)
rend toutes les surfaces mates : une carrosserie, l'eau et l'asphalte renvoient la lumière de la même
façon, et la pluie ne mouille rien. Ce plan ajoute la brillance selon la matière, la route mouillée
sous la pluie, puis le relief des textures.

## Règles

- Rendu seulement : rien n'entre dans le jeu, ses traces ne changent pas.
- Chaque amélioration est une ligne des options graphiques, coupée par défaut ; coupée, le banc
  d'essai reste égal.
- Elles demandent l'éclairage dynamique (sans lumière calculée, pas de reflet ni de relief) : lignes
  grisées sans lui.
- Même code sur PC et Android ; shaders en morceaux de moins de 4 095 caractères.
- Chaque étape se juge sur une vidéo de course envoyée au joueur (jour et nuit, sec et pluie) avant de
  passer à la suivante.

## Ce que le code impose

- Pas de matière dans les données du jeu. Trois indices existent : les voitures sont des objets à part
  (étiquettes 100 et plus) ; l'eau a des textures animées (pages refaites à chaque image) ; chaque face
  du circuit porte un genre dans les 16 bits hauts de son premier mot, lu par la collision
  (`track_geometry_loading.c`), dont le sens reste à relever.
- Les normales viennent des dérivées de la position : faces plates, comme le jeu. Le relief devra
  perturber cette normale.
- Les lumières sont déjà là : soleil par circuit, jusqu'à 48 sources par vue (phares, feux,
  lampadaires). Il manque la part brillante de la lumière (le reflet).
- La météo ajoutée (étape 6) est un réglage du rendu : la route mouillée peut la suivre sans toucher
  au jeu.

## Étape 0 — Relevé des matières

- Lire le sens du genre des faces du circuit (route, bas-côté, herbe, eau, mur... d'après la collision
  et les sons de roulement) et le croiser avec les pages de texture de chaque circuit.
- En tirer une table versionnée par circuit, comme celle des soleils (`ft_render_lights.c`) : chaque
  page de texture rangée dans une matière : asphalte, eau, roche ou terre, végétation, métal ou verre,
  peint (panneaux, marquages, banderoles).
- Une capture « fausses couleurs » (une couleur par matière) par circuit, pour vérifier la table.

Fini quand : chaque circuit a sa table, vérifiée sur sa capture.

Réalisation (2026-10-28) : pas de table par circuit, les données du jeu suffisent. Le genre des faces
relevé à l'écran (vue de contrôle) : 0 la route sur tous les circuits essayés (Snake Island, Tokyo, Yodel
Peaks, Lost Ruins), 79 ce qui ne se touche pas (palmiers, poteaux, portiques), d'autres valeurs pour
les bas-côtés, falaises et murs (90, 80...). Matières (`enum SceneMaterial`, bits 24 à 31 du champ
`page` des sommets, posées à la conversion des maillages) : route (genre 0), sol (autres faces du
circuit), décor (genre 79, objets mobiles), carrosserie (étiquettes 100 et plus), roues (210). L'eau
n'a pas de genre propre : ce sont les pages de texture qui changent d'un envoi à l'autre (empreinte
d'un octet sur 61 à chaque envoi, liste par jeu de textures, groupe 1, liaison 3). La mer de Snake
Island n'est pas en 3D (fond d'image du jeu) : elle ne brille pas. Vue de contrôle :
`FT_RENDER_MATERIAL_VIEW=tout` (une couleur par matière, l'eau à part) ou `=<n>` (la seule matière ou le
seul genre n allumé).

## Étape 1 — Reflets selon la matière

Ligne **REFLETS : NON / OUI** (`reflets`).

- Une brillance par matière : carrosseries vernies (reflet net du soleil et des phares), eau très
  brillante, métal et verre brillants, asphalte un peu, roche, terre et végétation mates.
- Le reflet de chaque lumière : soleil et sources ponctuelles (phares, lampadaires) ; la nuit, les
  phares font briller les carrosseries qu'ils éclairent.

Fini quand : vidéos jour et nuit validées par le joueur ; banc égal en NON ; coût mesuré.

Réalisation (2026-10-28) : ligne REFLETS (NON / OUI) après OMBRES, grisée sans l'éclairage dynamique.
Chaque face reçoit une force, une finesse et une clarté selon sa matière (`surface_gloss`) : carrosserie
0,7 et 80, eau 1 et 150, route 0,12 et 24, sol et décor presque mats. Reflet du soleil (moitié entre
lumière et regard, à l'ombre près) et de chaque source ponctuelle (finesse réduite : des taches plus
larges), pesé par un Fresnel simple (plus fort de loin). Drapeau en service dans `shadow_info.w` de la
vue (bit 1), place libre du tampon des vues.

Renfort (2026-10-29), après le bilan : carrosserie en vernis fin (0,45 et 220, plus 0,15 mouillée) au lieu
d'une large tache blanche.

## Étape 2 — Route mouillée

Pas de ligne à part : avec REFLETS, la pluie et l'orage ajoutés mouillent le sol.

- Sol mouillé : plus sombre, et bien plus brillant ; les reflets des phares et des lampadaires
  s'allongent vers la caméra sur l'asphalte, comme sur une vraie route de nuit sous la pluie.
- Flaques : zones plus lisses, presque des miroirs, fixes dans le monde.
- Les carrosseries et le décor mouillés brillent un peu plus.

Fini quand : course de nuit sous la pluie (Snake Island, Tokyo) validée par le joueur ; banc égal sans
pluie ajoutée.

Réalisation (2026-10-28) : avec REFLETS, la pluie et l'orage ajoutés donnent une humidité 1 (la neige
0,3), dans `sky.w` de la vue. Sol mouillé : route très brillante (1 et 90) et plus sombre sous le ciel
et le soleil (clarté 0,45), la lumière des phares et des lampadaires y restant vive et leurs reflets
trois fois plus forts ; il renvoie aussi la lumière du ciel (un quart, pesé par le Fresnel), d'autant
plus qu'il est vu de loin (sombre la nuit). Flaques sur la route et les bas-côtés plats :
bruit fixe dans le monde (plan x, z ; la position de la caméra est ajoutée à la vue, champ `camera`, aussi
déclaré par le shader des particules), seuil adouci (0,55 à 0,63) ; presque des miroirs, plus sombres. Essais : un
reflet du ciel trop fort donnait un voile laiteux de jour ; l'humidité qui fonçait aussi la lumière des
phares éteignait la route de nuit. La pluie d'origine d'un circuit ne mouille pas (le jeu ne la déclare
pas au rendu). Scénario `tests/render/reflets_pluie_nuit.txt`.

Renfort (2026-10-29) : route mouillée bien plus brillante (2,5 et 90), bas-côtés plats 1 ; le surcroît
de brillance ne touche que la route et le sol (sur les pneus et les carrosseries, il faisait des blocs
blancs). L'eau fonce aussi la lumière des phares et des lampadaires (moins que celle du ciel) : sur
l'asphalte mouillé, la lumière se voit surtout par ses reflets (étape 3).

## Étape 3 — Reflet du décor

- Sur l'eau et la route mouillée, le reflet de la scène elle-même (voitures, lampadaires, décor), pris
  dans l'image déjà tracée.
- Plus coûteux et sujet à des défauts aux bords de l'écran : on ne le fait que si l'étape 2 paraît
  encore trop pauvre.

Décision (2026-10-28) : pas fait. La scène est tracée vue par vue, chaque passe effaçant sa profondeur
(non gardée) : un reflet pris dans l'image demanderait de garder et relire la profondeur de chaque vue et
une passe de plus, pour des défauts aux bords de l'écran. Le reflet du ciel et les flaques de l'étape 2
suffisent à donner la route mouillée.

Réalisation (2026-10-29), décision revue : le joueur ne voyait pas de différence. Sans profondeur à garder :
la scène écrit dans la couche alpha de l'image la part mouillée de chaque pixel (route et sol plats, plus
dans les flaques), puis une passe sur l'image entière (`fragment_reflect`, render/ft_render_webgpu_post.c)
ajoute à chaque pixel mouillé ce qu'il voit au-dessus de lui à l'écran, de plus en plus loin (écarts
croissants, du centième au tiers de la hauteur, avec un léger tremblé horizontal), en ne gardant que le
très clair et sec : phares, feux, lampadaires, poteaux éclairés. On obtient les longues traînées verticales
d'une route de nuit sous la pluie. La passe ne tourne que s'il pleut avec REFLETS ; le HUD n'est pas touché.

Reflets en espace écran (2026-10-29) : REFLETS sur COMPLETS remplace ces traînées par de vrais reflets
du décor, suivis dans l'image avec la position de chaque pixel (docs/SSR_PLAN.md).

Suite (2026-10-29) :

- Route sans facettes : sur le sol mouillé et à plat, le reflet (soleil, ciel, phares) et la lumière des
  phares suivent la verticale (un film d'eau), et non la pente de chaque grande face. Les flaques
  utilisent un hachage en entiers : le sinus de grand argument perdait sa précision loin de l'origine et
  découpait leurs bords en escalier.
- Eau : les faces dont le jeu fait glisser la texture (ses enregistrements d'animation des maillages,
  0x00401F00) sont déclarées au rendu après leur reconstruction (`ft_app_declare_water_faces`) : matière
  eau, miroir à plat, peu éclairée par les phares. Leurs maillages sont relus à chaque image (le
  glissement est suivi) et reconvertis à chaque déclaration. Sur Snake Island, ce sont les 868 faces de la
  mer ; la rivière du départ est du sol peint, laissée telle quelle (pas de détection par la couleur).
- Passe des reflets : marquage dans l'alpha, de 1 à 0,5 sol mouillé, sous 0,5 eau ; l'eau renvoie aussi
  le décor sombre. Elle tourne dès que REFLETS est actif.
- Impacts de pluie : ligne à part IMPACTS DE PLUIE (`impacts_pluie`), bit 4 de `shadow_info.w`, avec
  REFLETS et une pluie ou un orage ajoutés. Méthode de l'effet Pluie de codex-glass (goutte par case,
  instant et place au hasard, anneau qui s'élargit et s'efface), rendue plus réaliste : taille au hasard,
  onde rapide puis ralentie, deux ou trois crêtes fines, effacée au loin ; elle incline le miroir.
  Horloge : `camera.w` de la vue.
- Pluie : chaque goutte prend la lumière ambiante et celle des sources de la vue (tampon des lumières lu
  par les particules) ; floue et transparente de près, effilée, longueur et force variées.

## Étape 4 — Relief

Ligne **RELIEF : NON / OUI** (`relief`).

- Le jeu n'a pas d'information de relief : l'outil des packs (`tools/upscale_textures.py`, retiré depuis) fabriquait une
  carte de relief par page, à partir de la clarté de la texture (clair : en saillie, sombre : en creux),
  à la taille d'origine et à celle des packs HD.
- Seulement pour les matières rugueuses de l'étape 0 (roche, terre, asphalte, murs) : pas de faux relief
  sur ce qui est peint (panneaux, marquages, ombres déjà dessinées).
- Le shader incline la normale selon la carte : la lumière rasante du soleil et des phares fait
  apparaître les aspérités.

Fini quand : vidéo validée par le joueur, sans faux relief sur les panneaux ; banc égal en NON.

Réalisation (2026-10-28) : ligne RELIEF (NON / OUI) après REFLETS, grisée sans l'éclairage dynamique.
Pas de carte fabriquée par l'outil : la clarté de la texture affichée tient lieu de hauteur, et sa pente
à l'écran incline la normale (gradient de surface, d'après Mikkelsen, « Bump Mapping Unparametrized
Surfaces on the GPU », 2010). Même effet, sans fichier à produire, avec ou sans pack HD. Seulement sur la
route et le sol (matières de l'étape 0) : ni décor (panneaux, palmiers), ni voitures. Force réglée à
l'œil (7 unités du monde pour toute la clarté) : au-delà, des stries aux bords des texels. Drapeau :
bit 2 de `shadow_info.w`. Scénario `tests/render/relief.txt`.

Renfort (2026-10-29) : la pente se prend dans la texture elle-même (différences centrales entre texels
voisins de la page en couleurs vraies, au pas du niveau de mipmap vu, donc sans stries et effacée au loin)
et se porte dans le repère de la face (repère cotangent, Schüler 2013). L'ombrage du relief s'applique en
plus de celui déjà peint dans les textures (rapport borné entre 0,5 et 1,5) : la roche prend un vrai
volume.

## Étape 5 — Bilan

- Coût sur le scénario Tokyo complet, chaque ligne seule et toutes ensemble, sur PC et sur la console.
- Changelog et notes de la prochaine alpha.

Réalisation (2026-10-28) :

- Le jeu n'a pas changé : `tools/check.ps1` passe (traces 32 et 64 bits identiques aux références ; la
  ligne de menu en plus ne change pas la référence `menus_display_options`).
- Coût sur PC, scénario Tokyo complet, trois essais (médiane) : réglages par défaut 14,8 s ; éclairage
  dynamique et pluie 14,8 s ; avec reflets et relief en plus 15,0 s, environ 1 % : rien à couper par
  défaut sur PC. La console Android est restée injoignable (adb « offline ») : son coût reste à mesurer,
  les lignes y sont coupées par défaut comme partout.
- Vidéos comparatives envoyées au joueur (nuit sous la pluie avec et sans reflets ; crépuscule avec et
  sans relief) : les effets sont réels (sur une même image, 172 000 pixels changent avec les reflets,
  77 000 avec le relief) mais discrets à l'œil ; renforcés le 2026-10-29 (étapes 1 à 4, « Renfort »),
  vidéo de démo nuit et jour sous la pluie validée par le joueur.
- Vu en route sur la vidéo de nuit : les phares d'une voiture qui sortait de l'écran par l'arrière
  s'éteignaient d'un coup ; corrigé (docs/GRAPHICS_PLAN.md, étape 8, correctifs).
- Changelog : section « Unreleased » du dépôt des releases.

## Ordre et dépendances

| Étape | Dépend de | Change l'aspect du jeu |
|---|---|---|
| 0 Relevé des matières | — | non |
| 1 Reflets | 0, éclairage dynamique | oui |
| 2 Route mouillée | 1, météo ajoutée | oui (pluie) |
| 3 Reflet du décor | 2 | oui (pluie) |
| 4 Relief | 0, éclairage dynamique | oui |
| 5 Bilan | toutes | non |
