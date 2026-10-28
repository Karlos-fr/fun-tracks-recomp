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

## Étape 1 — Reflets selon la matière

Ligne **REFLETS : NON / OUI** (`reflets`).

- Une brillance par matière : carrosseries vernies (reflet net du soleil et des phares), eau très
  brillante, métal et verre brillants, asphalte un peu, roche, terre et végétation mates.
- Le reflet de chaque lumière : soleil et sources ponctuelles (phares, lampadaires) ; la nuit, les
  phares font briller les carrosseries qu'ils éclairent.

Fini quand : vidéos jour et nuit validées par le joueur ; banc égal en NON ; coût mesuré.

## Étape 2 — Route mouillée

Pas de ligne à part : avec REFLETS, la pluie et l'orage ajoutés mouillent le sol.

- Sol mouillé : plus sombre, et bien plus brillant ; les reflets des phares et des lampadaires
  s'allongent vers la caméra sur l'asphalte, comme sur une vraie route de nuit sous la pluie.
- Flaques : zones plus lisses, presque des miroirs, fixes dans le monde.
- Les carrosseries et le décor mouillés brillent un peu plus.

Fini quand : course de nuit sous la pluie (Snake Island, Tokyo) validée par le joueur ; banc égal sans
pluie ajoutée.

## Étape 3 — Reflet du décor (à décider après l'étape 2)

- Sur l'eau et la route mouillée, le reflet de la scène elle-même (voitures, lampadaires, décor), pris
  dans l'image déjà tracée.
- Plus coûteux et sujet à des défauts aux bords de l'écran : on ne le fait que si l'étape 2 paraît
  encore trop pauvre.

## Étape 4 — Relief

Ligne **RELIEF : NON / OUI** (`relief`).

- Le jeu n'a pas d'information de relief : l'outil des packs (`tools/upscale_textures.py`) fabrique une
  carte de relief par page, à partir de la clarté de la texture (clair : en saillie, sombre : en creux),
  à la taille d'origine et à celle des packs HD.
- Seulement pour les matières rugueuses de l'étape 0 (roche, terre, asphalte, murs) : pas de faux relief
  sur ce qui est peint (panneaux, marquages, ombres déjà dessinées).
- Le shader incline la normale selon la carte : la lumière rasante du soleil et des phares fait
  apparaître les aspérités.

Fini quand : vidéo validée par le joueur, sans faux relief sur les panneaux ; banc égal en NON.

## Étape 5 — Bilan

- Coût sur le scénario Tokyo complet, chaque ligne seule et toutes ensemble, sur PC et sur la console.
- Changelog et notes de la prochaine alpha.

## Ordre et dépendances

| Étape | Dépend de | Change l'aspect du jeu |
|---|---|---|
| 0 Relevé des matières | — | non |
| 1 Reflets | 0, éclairage dynamique | oui |
| 2 Route mouillée | 1, météo ajoutée | oui (pluie) |
| 3 Reflet du décor | 2 | oui (optionnel) |
| 4 Relief | 0, éclairage dynamique | oui |
| 5 Bilan | toutes | non |
