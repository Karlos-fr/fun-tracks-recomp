# Plan : une lumière photoréaliste et une météo réglable

But : rapprocher le rendu 3D d'une photo (lumière, ombres, couleurs, ciel), et tout régler dans
OPTIONS → ATMOSPHÈRE.

## Constat (1er novembre 2026)

- La lumière d'ambiance est très forte (55 à 70 % selon le circuit) et le soleil faible (60 %) :
  l'ombre est presque aussi claire que le soleil, l'image paraît plate
  (`render/ft_render_lights.c`, `apply_light` dans `render/ft_render_webgpu_scene.c`).
- Le soleil est haut (40 à 45°, 50° au moins en mode JOUR) : ombres courtes.
- Une seule lecture de la carte d'ombre (`sun_shadow`) : bord d'ombre net partout.
- L'ambiance est grise et la même dans toutes les directions.
- L'image de la scène est en 8 bits : pas de lumière au-dessus du blanc, donc ni rendu film
  (tone mapping) ni halo (bloom) possibles tels quels.
- Pas de lune, pas de rayons de lumière, pas de réglage des nuages, de la pluie ni du vent.

## Référence visée

Captures de « Ignition UDS PC Remake - Blender 2.71 » (@Oosystem, YouTube), même vue de dessus :
soleil franc et couleurs vives, ombres nettes, sombres et bleutées ; fort relief sur la route, la
terre et les rochers, avec de petits reflets ; rochers lissés, creux assombris ; voitures brillantes.
Notre rendu au même endroit : image terne, ombres à peine visibles, relief faible et réservé au sol,
rochers à facettes plates.

## Principes

- **Couche recomp, rendu 3D seul** ; le moteur logiciel et le harnais ne changent pas.
- **La valeur 0 de chaque nouveau réglage garde l'image d'avant.**
- Chaque réglage est une ligne du menu ATMOSPHÈRE (six langues) et une clé de
  `fun_tracks_recomp.ini` (docs/SETTINGS.md).
- **Même code sur Windows et Android** ; morceaux de shader sous 4 095 caractères ; vérifier le coût
  sur la console Android à chaque étape.
- Chaque étape se valide par des captures avant/après sur plusieurs circuits.

## Réglages ajoutés au menu ATMOSPHÈRE

Les quantités se règlent par un **curseur** (barre et repère dans la capsule de valeur, nombre à
côté ; gauche et droite le déplacent d'un pas) : relief, hauteur et direction du soleil, nuages,
pluie, vent, douceur des ombres, halo, rayons, exposition. Les modes restent des choix (lumière,
moment, type de météo, ciel). Dans le fichier de réglages, un curseur range un nombre.

| Ligne | Clé | Valeurs |
|---|---|---|
| LUMIÈRE | `light_balance` | `soft` (d'avant), `realistic` |
| HAUTEUR DU SOLEIL | `sun_height` | curseur, 0 (celle du circuit) à 85° ; la nuit, hauteur de la lune |
| DIRECTION DU SOLEIL | `sun_direction` | curseur, 0 à 345° de plus que celle du circuit |
| OMBRES DOUCES | `soft_shadows` | curseur, 0 (nettes) à 100 |
| RENDU FILM | `film_look` | `no`, `yes` |
| HALO | `bloom` | curseur, 0 à 100 (avec le rendu film) |
| RAYONS LUMINEUX | `god_rays` | curseur, 0 à 100 (avec le ciel) |
| OCCLUSION | `ambient_occlusion` | curseur, 0 à 100 |
| NUAGES | `clouds` | curseur, 0 (ceux de la météo) puis couverture de 10 à 100 % (avec le ciel) |
| FORCE DE LA PLUIE | `rain_amount` | curseur, 0 (celle d'origine) puis de la bruine au déluge (pluie ou orage) |
| VENT | `wind` | curseur, 0 à 100 |
| RELIEF (options graphiques) | `relief` | curseur, 0 à 100 (40 : celui d'avant) |

La lune n'a pas de réglage : elle est dans le ciel la nuit, avec le ciel.

## Étapes

### Étape 1 — Soleil et lumière

- LUMIÈRE RÉALISTE : toute la lumière se déduit de la hauteur du soleil, comme dans la réalité,
  au lieu des réglages fixes de chaque circuit :
  - soleil haut : lumière blanche et forte, ombres courtes et bleutées ;
  - soleil bas : lumière dorée puis orangée, plus faible, ombres longues ;
  - ambiance venue du ciel (bleutée, plus forte quand le soleil est haut, plus chaude au coucher)
    et du sol (lumière du soleil renvoyée, par le bas), selon l'orientation de chaque face.
  Le moment (jour, crépuscule) n'est plus qu'une hauteur de soleil ; la nuit garde sa lune.
- HAUTEUR et DIRECTION DU SOLEIL : remplacent celles du circuit et du moment (sauf la nuit) ; la
  lumière, le ciel, les ombres et les reflets suivent.

Fini quand : en lumière réaliste, le rendu de la référence tient à toutes les hauteurs et
directions du soleil, sur les sept circuits, sans zone brûlée ni bouchée.

**Fait (2026-11-01).** `set_realistic_light` (`render/ft_render_lights.c`) : couleur du soleil, ambiance
du ciel et du sol (`ambient_sky`, `ambient_ground`, mêlées selon la normale dans `apply_light`) et
exposition (le sol plat au soleil reçoit 1,15 à toutes les hauteurs, force du soleil bornée à 2).
Vérifié au Canada, du soleil haut au soleil rasant ; les autres circuits restent à revoir.

### Étape 1 bis — Relief fort

- Valeur FORT de la ligne RELIEF des options graphiques (`relief=strong`) : relief tiré des
  textures plus marqué, aussi sur le décor, avec un petit reflet du soleil sur les bosses.

Fini quand : route, terre et rochers ont le grain en volume de la référence, sans scintiller.

**Fait (2026-11-01).** La ligne RELIEF est devenue un curseur (`effects.x`) : à 40, le relief d'avant ;
au-delà, gain du relief jusqu'à 10, décor compris, petit reflet du soleil sur les bosses et grain
fin du sol tiré d'un bruit fixe dans le monde, effacé au loin.

### Étape 2 — Ombres douces

- Plusieurs lectures de la carte d'ombre autour du point (filtrage PCF), sur une largeur qui
  grandit avec la distance entre l'objet et l'ombre (pénombre).

Fini quand : les ombres sont nettes au pied des objets et floues plus loin, sans escalier.

**Fait (2026-11-01).** `sun_shadow` : recherche des obstacles (8 lectures), pénombre selon leur
hauteur, 12 comparaisons lissées en spirale ; à 0, la lecture unique d'avant.

**Ombres en cascade (2026-11-02).** Une haute falaise portait une ombre qui s'allongeait quand la
caméra approchait : la carte, centrée sur la caméra, coupait la falaise côté soleil (1 500 unités
de profondeur) et sur les côtés (1 600 unités). Désormais :

- profondeur de 20 000 unités côté soleil et 3 000 au-delà ;
- deux cascades de 2 048 texels : une fine de 1 000 unités autour de la caméra (un texel par
  unité), une large de 4 000 (`vertex_shadow_far`), fondues de 75 à 95 % de la fine ; la large
  s'efface sur son dernier dixième ;
- même centre, calé sur les texels de la cascade large : rien ne scintille quand la caméra avance ;
- pénombre de même largeur dans le monde aux deux cascades, biais 2,5 fois plus fort au loin.

### Étape 3 — Rendu film et halo

- Image de la scène en virgule flottante (16 bits) : la lumière peut dépasser le blanc.
- RENDU FILM : courbe de couleurs façon cinéma (ACES) à la fin, avant l'anticrénelage.
- HALO : ce qui dépasse le blanc (soleil, phares, lampadaires, reflets) déborde en flou autour.

Fini quand : soleil et phares éclatent sans tout blanchir, les couleurs restent naturelles.

**Fait autrement (2026-11-01).** L'image reste en 8 bits : la courbe ACES (`film`) est appliquée dans
le shader de la scène, sur la lumière avant qu'elle ne soit bornée (faces, flaques, ciel) ; le halo
est une passe sur l'image (`render/ft_render_webgpu_light.c` : seuil de luminance 0,72, flou à
mi-résolution en deux passes), avant l'anticrénelage et sous l'interface.

### Étape 4 — La lune

- Disque de lune avec sa phase dans le ciel de nuit, halo léger ; la lumière de la nuit vient de sa
  direction ; l'eau et les flaques la reflètent.

**Fait (2026-11-01).** Dans `sky_color` : disque gibbeux aux mers sombres, halo, voilé par les
nuages, non assombri par le multiplicateur du ciel de nuit ; HAUTEUR DU SOLEIL règle sa hauteur.
En lumière réaliste, clair de lune renforcé. Le 2026-11-02, curseur PHASE DE LA LUNE (`moon_phase`) :
part éclairée du disque par dixièmes, gibbeuse d'origine (terminateur dans `ambient_ground.w`).

### Étape 5 — Météo réglable

- NUAGES : quantité de nuages du ciel, du ciel clair au couvert ; le soleil se voile sous les
  nuages (lumière directe plus faible, ombres plus douces).
- FORCE DE LA PLUIE : nombre de gouttes, flaques et impacts (avec une pluie ajoutée).
- VENT : pluie inclinée, nuages qui dérivent plus vite, gerbes poussées.

**Fait (2026-11-01).** `ft_render_lights_wind`, `_rain_amount`, `_cloud_cover` : vent dans une
direction fixe du monde (50 unités par seconde et par cran) pour la pluie, la neige, les gerbes et
la dérive des nuages (`grade.yz`) ; nombre de gouttes de 0,15 à 2,6 fois celui d'origine (4 000
au plus par vue) ; couverture au-delà de 0,6 qui grise le ciel, au-delà de 0,35 qui voile le soleil.
Le 2026-11-02, la force de la pluie (`grade.w`) règle aussi les impacts au sol (trois couches de
gouttes par unité, jusqu'à six, dans `rain_ripple` et son double de `ft_render_webgpu_ssr.c`) et la
taille des flaques (seuil de `puddle_cover` décalé de ±0,06).

### Étape 6 — Rayons de lumière

- Passe sur l'image : depuis la position du soleil à l'écran, flou en étoile du ciel visible ; les
  décors et les voitures découpent des rayons. Effacés si le soleil est caché ou derrière la caméra.
  décors et les voitures découpent des rayons. Effacés si le soleil est caché ou derrière la caméra.

**Fait (2026-11-01).** Marche de 32 pas vers le soleil projeté, sur la cible des positions (pas de
surface = ciel), lueur limitée aux abords du soleil. En vue de dessus, le soleil sort de l'image :
les rayons ne se voient qu'en caméra basse face au soleil.

### Étape 7 — Occlusion ambiante

- Passe sur l'image (SSAO, à partir des profondeurs) : les recoins, le pied des murs et le dessous
  des voitures s'assombrissent ; appliquée à l'ambiance seulement.
  des voitures s'assombrissent ; appliquée à l'ambiance seulement.

**Fait autrement (2026-11-01).** À partir de la cible des positions (écrite aussi sans les reflets
complets quand l'occlusion ou les rayons sont demandés) : normale des voisins, douze voisins en
spirale dans 25 unités du monde ; appliquée à toute la couleur (pas seulement à l'ambiance), à
mi-résolution, adoucie au mélange.
