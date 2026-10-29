# Plan des reflets en espace écran

Demande du joueur (2026-10-29) : des reflets photoréalistes sur la route mouillée et l'eau, sans grain.
La méthode actuelle (`fragment_reflect`, `ft_render_webgpu_post.c`) additionne 25 points pris au hasard
au-dessus de chaque pixel mouillé, en ne gardant que le très clair : des traînées de lumière, mais pas
un vrai reflet (pas de décor sombre, pas de distance, du grain). Méthode retenue : **reflets en espace
écran** (« SSR »), celle des jeux de course actuels.

## Principe

Pour chaque pixel mouillé (route, bas-côtés plats, flaques, eau), on part de sa position par rapport à
la caméra, on suit le rayon réfléchi par la surface de l'eau (verticale, le film d'eau étant à plat), et
on avance pas à pas en reprojetant chaque point dans l'image ; dès que le rayon passe derrière ce qui est
tracé à cet endroit, on a touché le décor : sa couleur est le reflet. Rien touché (rayon hors de l'image,
vers le ciel) : la couleur du ciel. Sur l'asphalte, le reflet est flouté et étiré verticalement
(traînées) ; dans les flaques et sur l'eau, il reste net ; les ronds de pluie le troublent.

## Ce que le code impose

- La scène est tracée vue par vue ; chaque passe efface la profondeur commune et ne la garde pas
  (`ft_render_webgpu_scene_draw`). En course, une vue (deux en écran partagé, côte à côte).
- La couleur de la scène est dans la texture intermédiaire de la chaîne (`ft_render_webgpu_post.c`) ;
  l'alpha y marque déjà le sol mouillé et l'eau (`apply_light`).
- La projection de chaque vue (lignes de la rotation, projection, fenêtre) est dans le tampon des vues
  (`GpuView`), en coordonnées relatives à la caméra.
- MSAA : la scène est tracée à quatre échantillons puis ramenée à un ; les cibles ajoutées suivent.

## Étape 1 — Position de chaque pixel

- Deuxième cible de couleur des passes de la scène (format `rgba16float`, à la taille de la surface) :
  position du pixel par rapport à la caméra (xyz) et rang de sa vue plus un (w ; 0 : pas de scène,
  interface ou fond). Effacée une fois par image, gardée d'une vue à l'autre (chaque vue n'écrit que sa
  fenêtre).
- Écrite par les faces opaques seulement (les faces mélangées, les particules et les halos ne la
  touchent pas : on ne reflète pas la pluie).
- Version MSAA : résolue comme la couleur.
- Vue de contrôle (variable d'environnement) : la distance en niveaux de gris.

Fini quand : image de contrôle juste sur Snake Island, une vue et deux vues ; harnais égal (logiciel non
touché) ; coût mesuré.

Réalisation (2026-10-29) : pipelines du tracé des vues et des particules en quatre variantes (MSAA, cible
des positions ; `create_pipeline_set`), la cible des positions n'étant écrite que par
`fragment_opaque_positions` (faces opaques) et seulement avec REFLETS sur COMPLETS : les autres réglages
ne paient rien. Cible `rgba16float` effacée à la première vue, gardée ensuite ; résolue avec la couleur
en MSAA. Fenêtres des vues dans un tampon à part (`ft_render_webgpu_scene_viewports`). Vue de contrôle :
`FT_RENDER_SSR_VIEW=1` (distance en niveaux de gris), juste de nuit et de jour sur Snake Island. L'écran
partagé (deux vues) n'est pas essayé : écarté par le joueur (2026-10-29).

## Étape 2 — Passe des reflets

- Nouvelle passe sur l'image (remplace `fragment_reflect` pour la valeur COMPLETS, voir l'étape 4) :
  lit la couleur de la scène, son alpha (sol mouillé, eau), la cible de positions et le tampon des vues.
- Rayon réfléchi : direction de la caméra au pixel, réfléchie sur la verticale. Marche de 24 à 32 pas
  de longueur croissante dans la fenêtre de la vue du pixel, puis affinage par dichotomie (4 pas) au
  premier passage derrière le décor ; épaisseur admise pour ne pas toucher le dessous des objets.
- Couleur du reflet : la scène au point touché ; estompée vers les bords de l'image et vers le ciel ;
  rien touché : le ciel de la vue (couleur du fond et du moment).
- Mélange : force du reflet donnée par l'alpha (sol mouillé moins fort que l'eau) et par un Fresnel
  (plus fort de loin), comme les reflets du ciel actuels (`apply_light`).

Fini quand : images de nuit et de jour (Snake Island, premier circuit) : voitures, poteaux, lampadaires
et décor reflétés au bon endroit, sans grain ; validées par le joueur.

Réalisation (2026-10-29) : `render/ft_render_webgpu_ssr.c`, appelé par la chaîne des passes sur l'image
(`ft_render_webgpu_post_apply`) quand REFLETS vaut COMPLETS. Marche de 24 pas (longueur croissante de 15 %,
le premier de 1,5 % de la distance du pixel), épaisseur admise trois pas, 4 dichotomies ; estompé sur 8 %
de la hauteur de la vue aux bords et au bout de la marche ; force : part mouillée × Fresnel (de 0,55 à 1)
× part des rayons qui touchent. Constat en route : avec la caméra haute du jeu, un miroir parfait ne
montre presque rien (seul le bas des voitures, juste sous elles) ; d'où l'éventail de l'étape 3.

## Étape 3 — Asphalte, flaques, eau

- Asphalte mouillé : reflet flouté (lectures voisines) et étiré verticalement, d'autant plus que
  l'objet reflété est loin du sol (traînées des routes de nuit).
- Flaques et eau : reflet net ; troublé par les ronds de pluie (pente déjà calculée, à transmettre par
  la cible de positions ou une cible de plus).
- Coût réglé : passe à mi-résolution puis agrandie si besoin (mesure en 2560 × 1440).

Fini quand : vidéo de démo nuit et jour validée par le joueur.

Réalisation (2026-10-29) : sur l'asphalte rugueux, neuf rayons en éventail (normale inclinée vers l'avant
ou l'arrière, 0,1 radian de l'un à l'autre, angles fixes : pas de grain) ; le reflet est écrit à part
(`rgba16float`, couleur × force), puis une passe de mélange le floute en hauteur (onze lectures sur 1 % de
la hauteur) : traînées lisses ; flaques et eau, un rayon et pas de flou. Calcul à mi-résolution, agrandi
au mélange. Coût (Snake Island, réglages du joueur, course entière) : 1280 × 720, 46,5 s contre 44,8 s
avec OUI ; 2560 × 1440, 77,9 s contre 59,7 s (111 s à pleine résolution). Ronds de pluie : la passe de
mélange recalcule leur pente comme le tracé 3D (même bruit fixe dans le monde, même horloge de la vue) et
décale la lecture du reflet dans les flaques et sur l'eau (2 % de la hauteur de l'image au plus).

## Étape 4 — Ligne REFLETS

- REFLETS : NON / OUI / COMPLETS (`reflets` : `non`, `oui`, `complets` ; l'ancien `oui` garde les
  traînées actuelles, moins chères). COMPLETS : la passe de l'étape 2 et 3.
- Textes dans les six langues ; page OPTIONS du menu pause.

Réalisation (2026-10-29) : valeur COMPLETS (`FT_TEXT_MENU_REFLECTIONS_FULL`, six langues) ; la page
OPTIONS du menu pause la propose d'elle-même (mêmes lignes que les options graphiques).

## Étape 5 — Bilan

- Coût mesuré (1280 × 720 et 2560 × 1440) ; console Android si joignable.
- `tools/check.ps1`, plan des matières (étape 3) et changelog à jour, commit.

## Limites connues de la méthode

- Ce qui n'est pas à l'écran ne se reflète pas (dessous des voitures, objets hors champ) : le reflet
  s'estompe vers le ciel aux bords.
- Les objets fins (poteaux) peuvent se refléter avec des trous quand le pas de la marche les saute ;
  l'affinage par dichotomie les limite.
