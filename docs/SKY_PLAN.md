# Plan : un ciel pour le rendu 3D

But : un vrai ciel derrière le décor du rendu 3D, et des reflets qui s'en servent (flaques, route
mouillée, mer, carrosseries), pour un rendu de pluie dans l'esprit de Driveclub.

## Constat

- Le jeu de 1997 n'a pas de ciel : sa caméra haute ne montre presque jamais l'horizon, et le fond
  de chaque vue est rempli d'une seule couleur de la palette (`FtRenderSceneView.background`, ou
  rien). En 3D, dès que la caméra descend (visualiseur, écran large, caméra basse), on voit ce fond,
  souvent noir.
- Les reflets en espace écran (docs/SSR_PLAN.md) ne trouvent rien vers le haut : là où leur rayon
  sort de l'image, l'eau garde un « ciel » calculé dans son seul matériau
  (`sky_light`, `puddle_water`), sans rapport avec ce qui est montré.
- La lumière de chaque circuit existe déjà (`ft_render_lights_sun` : direction et couleur du soleil,
  ambiance, multiplicateur du ciel la nuit), avec le moment de la journée
  (`FT_RENDER_OPTION_TIME_OF_DAY`) et la météo ajoutée (`FT_RENDER_OPTION_WEATHER`).

## Principes

- **Couche recomp, rendu 3D seul** : le moteur logiciel et le harnais restent identiques ; sans
  l'option, le fond d'origine est gardé.
- **Un seul ciel pour tout** : le même calcul dessine le fond et sert aux reflets, pour qu'un reflet
  ait toujours la couleur de ce qu'on verrait en levant la caméra.
- **Procédural, sans image ajoutée** : dégradé, nuages et étoiles calculés dans le shader, réglés
  par circuit dans une table (comme les soleils), donc rien à fournir ni à distribuer.
- **Même code sur Windows et Android**, morceaux de shader sous 4 095 caractères.

## Étapes

### Étape 1 — Le ciel derrière le décor

- Une passe plein écran avant le décor, dans chaque vue de course : direction de chaque pixel
  tirée de la caméra de la vue, dégradé zénith → horizon, soleil (disque et halo) dans sa
  direction, nuages en couches (bruit fixe, qui dérivent lentement).
- Teintes tirées du soleil du circuit et du moment de la journée : jour, crépuscule (horizon
  chaud), nuit (bleu très sombre, étoiles, sans soleil).
- Météo : pluie et orage → ciel couvert gris, nuages denses et bas, soleil caché ; neige → couvert
  clair ; orage → éclairs qui éclairent les nuages.
- Option ciel (OUI / NON) dans les options 3D ; NON garde le fond d'origine.

Fini quand : sur chaque circuit, en caméra basse, un ciel cohérent avec l'éclairage remplace le
fond noir, de jour, au crépuscule, de nuit et sous la pluie.

**Fait (2026-10-30).** `sky_color` (`render/ft_render_webgpu_scene.c`) : dégradé, soleil caché par
les nuages, nuages en couches sur un plafond, étoiles de nuit ; couleurs par circuit et par moment
dans `ft_render_lights.c` (`set_sky_colors`), couvert de la météo dans `set_view_sky`. Le fond des
vues de course le prend (`fragment_fill`). Réglage `sky` (OUI / ORIGINE). Vérifié en caméra basse
sur les sept circuits, de jour, au crépuscule, de nuit et sous la pluie.

### Étape 2 — Les reflets s'en servent

- Une fonction de ciel commune au décor (`sky_color(direction)`) : l'eau, la route mouillée et les
  carrosseries prennent ce ciel là où elles reflètent vers le haut, au lieu des couleurs inventées
  de leurs matériaux.
- Reflets en espace écran : un rayon qui ne touche rien ou sort de l'image prend la couleur du ciel
  dans sa direction (plus de trou sombre au bord de l'image ou vers le haut).

Fini quand : flaques, mer et voitures reflètent le ciel qu'on voit, en caméra de jeu et en caméra
basse, sans coupure au bord de l'image.

**Fait (2026-10-30).** Avec le ciel, le reflet du ciel des matériaux (sol mouillé, eau, flaques) est
`sky_color` dans la direction réfléchie, et les carrosseries le reflètent un peu. Les reflets en
espace écran gardent leur dosage : là où leur rayon ne touche rien, ce ciel reste visible dessous.

### Étape 3 — Les flaques (reprise de docs/PUDDLES_DEMO_PLAN.md)

- Reprendre l'eau des flaques (`puddle_water`) sur ce ciel : teintes, force du miroir vu d'en
  haut, frange d'asphalte trempé.
- Corriger les flaques coupées en ligne droite (cause encore inconnue au 30 octobre).
- Décider du sort des cuvettes creusées : garder leur géométrie si elle se voit, sinon s'en tenir au
  contour fixe dans le monde.
- Comparer avec les images de référence de Driveclub sous la pluie (caméra basse et caméra de jeu).

Fini quand : sous la pluie, la route montre des flaques qui reflètent ciel et décor, dans l'esprit
des images de référence, sans coût excessif sur la console Android.

**Fait (2026-10-30).** Les flaques sont celles du jeu normal sous la pluie et l'orage ajoutés, avec
les reflets (bit 8 de `shadow_info.w`) : contour fixe dans le monde (`puddle_shape`), eau en miroir
du ciel et du décor (`puddle_water`), frange d'asphalte trempé (`puddle_cover`). Les lignes droites
venaient du hachage du bruit (`noise_hash`, x et y multipliés puis combinés, laisse des alignements) :
le contour a le sien (`shape_hash`). Les cuvettes creusées (docs/PUDDLES_DEMO_PLAN.md) restent un
mode de démonstration (`FT_RENDER_PUDDLE_DEMO`) : en caméra de jeu, leur creux ne se voit pas, le
contour suffit. Console Odin 2 : 35 images par seconde en course avec les reflets complets, avec ou
sans pluie, flaques et ciel (le plafond vient des reflets en espace écran, pas des flaques).

### Étape 4 — Un sous-menu ATMOSPHÈRE

- Les lignes MÉTÉO, MÉTÉO SUR LA CAMÉRA, IMPACTS DE PLUIE, MOMENT et CIEL quittent les options
  graphiques pour un sous-menu ATMOSPHÈRE, fait comme le sous-menu 3DFX (une entrée qui l'ouvre,
  mêmes capsules, Échap pour revenir).
- Les lignes grisées restent celles qui n'ont pas d'effet (le ciel, le moment demandent l'éclairage
  dynamique).

Fini quand : le ciel s'active depuis le sous-menu, au clavier et à la manette, et le réglage est
gardé dans le fichier de réglages.

**Fait (2026-10-30).** `game/application/options_atmosphere_menu.c`, entrée ATMOSPHÈRE de la page
OPTIONS (3D) ; les réglages de l'atmosphère suivent ceux des options graphiques dans
`FtRenderOption` (`FT_RENDER_OPTION_FIRST_ATMOSPHERE`), sauvés par `ft_render_option_set` comme les
autres. Les lignes quittent aussi le menu des options du rendu de la pause. Essayé dans le jeu (sans
le harnais, qui n'écrit pas les réglages) : CIEL passé à OUI écrit `sky=yes`, et la page le montre
encore après relance.

### Étape 5 — Éclaboussures dans les flaques

- Une voiture qui roule dans une flaque (contour fixe du sol, même calcul que le shader, sur le CPU)
  projette de l'eau : gerbes latérales des roues, traînée en arrière, gouttes qui retombent et
  rebondissent ; force selon la vitesse ; rien au pas.
- Particules du rendu 3D (comme la pluie ajoutée), éclairées par le ciel et les phares ; pas
  d'effet sur la course ni sur le moteur logiciel.
- Toutes les voitures, la voiture du joueur comme les autres.

Fini quand : en caméra de jeu et en caméra basse, une voiture lancée dans une flaque fait une
gerbe d'eau crédible, qui naît dans la flaque et retombe, sans coût excessif sur la console.

**Fait (2026-10-30).** `render/ft_render_splashes.c` : vitesse de chaque voiture tirée de son
déplacement, contour des flaques recalculé sur le processeur comme dans le shader, gerbe par roue
(nappe de côté et traînée relevée, gouttes qui retombent et rebondissent une fois) et voile de
bruine qui grossit derrière les roues ; tracé par les particules (gouttes en traits éclairés comme la
pluie, bruine en disques flous, forme 5). Au plus 1 600 éclaboussures en vol. Console Odin 2, en
course sur Snake Island sous la pluie (accélérateur tenu par `sendevent` sur la manette) : gerbes et
voile derrière les voitures qui traversent les flaques, 35 images par seconde comme sans elles.

## Hors de ce plan

- Ciel photographique (images de ciel) ou nuages en volume.
- Reflets de ce qui est hors de l'image autre que le ciel (sondes d'environnement).
