# Plan : images fluides au-delà de 36 par seconde

But : en 3D, des voitures et une caméra fluides à 60, 120 ou 144 images par seconde, selon l'écran,
sans rien changer à la course.

## Principe

Méthode standard des moteurs de jeu d'aujourd'hui (pas de temps fixe et interpolation du rendu) :

- **calculer** : le jeu reste celui de 1997, 36 pas par seconde ; physique, IA, records, fantômes,
  réseau et harnais inchangés ;
- **dessiner** : entre deux pas, le moteur 3D redessine la scène avec la caméra et les objets mobiles
  placés entre leur position du pas précédent et celle du pas actuel, au prorata du temps écoulé.

Rien d'autre : pas de seconde simulation, pas de prédiction, pas de changement dans le code de 1997.

## Constat (2 novembre 2026)

- La boucle de course (`game/application/game_lifecycle_graphics.c`) ne fait un pas, et ne dessine,
  que quand 1/36 s s'est écoulé (`frame_delta ≥ 1.0`) ; sinon elle attend sans rien dessiner.
- À chaque pas, le jeu donne au moteur 3D la scène de chaque vue (`render/ft_render_scene.h`) : une
  caméra (position, trois angles) et des objets (maillage, position, angles) ; leur marque dit ce
  qu'ils sont : décor fixe (moins de 100), voiture (100 + rang), objet mobile (200), roue (210).
- Le jeu présente déjà chaque image avec un pas de retard (il présente avant de simuler) : les images
  entre deux pas comblent cet intervalle, sans retard de plus.

## Étapes

### Étape 1 — Garder la scène précédente

- `render/ft_render_scene.c` : à la fin d'une image de course, garder une copie des vues (caméra) et
  des objets mobiles (marques 100 et plus : position et angles) ; c'est la scène précédente de
  l'image suivante.

Fini quand : la scène précédente est disponible pour chaque vue, sans changer l'image d'aujourd'hui.

### Étape 2 — La scène entre deux pas

- `ft_render_scene_blend(t)` : copie de la scène actuelle avec, pour `t` de 0 à 1,
  - la caméra entre ses deux positions (angles par le plus court chemin) ;
  - chaque objet mobile entre ses deux positions, retrouvé d'un pas à l'autre : voiture par son
    rang, roue et objet mobile par maillage et ordre d'apparition ;
  - le reste tel quel : décor fixe, objet présent dans un seul des deux pas.
- Pas d'intermédiaire pour une vue dont la caméra saute (changement de caméra, vue arrière, voiture
  remise en piste) : un seuil sur le déplacement de la caméra.

Fini quand : `t = 1` redonne exactement la scène actuelle.

### Étape 3 — Dessiner entre deux pas

- `ft_render_present_between(t)` (`render/ft_render.c`) : le moteur 3D redessine la dernière image
  avec la scène mélangée ; l'image 2D du jeu (interface, compteur) reste la même.
- Boucle de course et course de démo des menus (`game/application/menu_demo.c`) : quand le jeu
  attend son pas suivant, appel avec `t = frame_delta`.
- Cadence : avec la synchronisation verticale, une image par rafraîchissement de l'écran ; sans elle,
  pas plus vite que l'écran (attente jusqu'au rafraîchissement suivant).

Fini quand : le compteur d'images (FPS) dépasse 36 en 3D, avec une course identique.

### Étape 4 — L'option

- Ligne IMAGES FLUIDES des options graphiques (clé `smooth_frames`, `yes` ou `no`), en 3D
  seulement, grisée en logiciel ; textes dans les six langues ; `docs/SETTINGS.md`.
- Ignorée sous le harnais (images fixes d'un essai à l'autre).

### Étape 5 — Vérifications

- Harnais : toutes les références inchangées (course, menus).
- 3D logicielle sûre (`FT_WEBGPU_SOFTWARE=1`) : vidéo d'une course, option oui et non.
- Sur la carte graphique de l'utilisateur, seulement avec son accord : fluidité et images par seconde.

## Ce qui reste à 36 par seconde

- L'interface (temps, compteur, positions), dessinée par le jeu dans son image.
- Les fumées et particules, dont le jeu déplace lui-même les points.
- Les objets qui entrent ou sortent du champ, choisis par le jeu à chaque pas.

Les effets du moteur 3D (pluie, eau, ondulations, ciel) suivent déjà le temps réel.

## Limite

Chaque image en plus coûte un rendu 3D complet : sur une GTX 1050 en 1600 × 900 avec anticrénelage
et reflets (environ 18 à 20 ms par image), une cinquantaine d'images par seconde au plus ; au-delà, il
faut alléger les options.

## Suivi

- 2 novembre 2026 : étapes 1 à 4 faites, sauf la course de démo des menus (la boucle de course seule).
  - Scène : `ft_render_scene_keep_shown`, `ft_render_scene_begin_between`, `ft_render_scene_end_between`
    (la scène mélangée prend la place de la scène en cours le temps d'un tracé).
  - Tracé : `ft_render_present_between` ; `ft_render_frame_steps` et `ft_render_is_step_frame` pour les
    effets du moteur 3D : ondes, scintillement, pluie et feux de freinage avancent selon les pas du jeu ;
    éclaboussures et gouttes sur l'objectif avancent avec les pas seulement.
  - Option `smooth_frames` (IMAGES FLUIDES), active par défaut : elle ne change pas l'image.
  - Vérifications : références du harnais inchangées en 32 et 64 bits (course, menus, options) ; essai
    sur la carte graphique de l'utilisateur, avec son accord, harnais à horloge réduite (retouche locale
    retirée ensuite) : 941 images intermédiaires dans une course, chacune différente de la précédente
    (décor et voitures avancés), sans plantage.
- 2 novembre 2026, ensuite, à la demande de l'utilisateur :
  - la ligne devient IMAGES/SECONDE (`frame_rate`) : 36 (une image par pas, comme en 1997), 60, 120,
    144 ou MAX (rythme de l'écran ; MAX par défaut) ; au-delà de 36, images entre deux pas, au plus à
    ce rythme ;
  - course de démo des menus fluide : les menus suivent déjà le rythme de l'écran ; ses vues montrent
    caméra et voitures entre leurs positions des deux derniers pas (`ft_render_smooth_race_views`), et
    le jeu donne le temps de jeu de chaque image des menus aux effets du moteur 3D
    (`ft_render_set_frame_time`) ;
  - essai sur la carte graphique de l'utilisateur : la démo à plus de 36 images par seconde, chaque
    image différente de la précédente, caméra et voitures avancées entre deux pas.
- 5 novembre 2026, saccade signalée (issue 8 : compteur à 60, image qui semble à 40) :
  - le jeu ne fait un pas qu'à une image de l'écran, au moins 1/36 s après le précédent : sur un écran
    à 60 Hz, toutes les deux images (1,2 pas). L'image intermédiaire était placée d'après 1/36 s (60 %
    du trajet, puis 40 % pour l'image du pas) ; elle l'est maintenant d'après la durée moyenne des
    derniers pas (`step_fraction`, course et démo des menus) ;
  - avec la synchronisation verticale, le limiteur de la ligne IMAGES/SECONDE exigeait l'écart exact
    depuis l'image précédente : réglé à 60 sur un écran à 60 Hz, l'image intermédiaire passait juste
    après le rafraîchissement visé et attendait le suivant (environ 45 images par seconde, saccadées).
    L'écart se compte maintenant en rafraîchissements entiers, l'image tracée dès le rafraîchissement
    venu ;
  - modèle de la boucle (pas, limiteur, synchronisation), irrégularité de l'avance par image : écran
    60 Hz réglé à 60, de 78 % (45 images par seconde) à 3 % (60) ; MAX, de 20 % à 3 % ; écran 144 Hz
    réglé à 60, de 21 % à 12 % (une image tous les deux rafraîchissements : 72 au plus) ;
  - reste : un réglage sous le rythme de l'écran (60 sur un écran à 120 Hz) garde des images de pas
    hors de la cadence du limiteur ; MAX est le bon choix sur un écran rapide.
