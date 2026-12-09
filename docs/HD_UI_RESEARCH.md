# Recherche : reconstruction HD des glyphes bitmap

Recherche du 2026-11-02, après le rejet des premiers B. Les essais maison ne satisfont pas la
fidélité demandée. Ne pas traiter leur présence dans le dépôt comme une validation.

## Méthodes trouvées dans les sources primaires

### DiffVG : la piste la plus proche de notre boucle

[Article et démonstrations des auteurs](https://people.csail.mit.edu/tzumao/diffvg/)
et [code officiel](https://github.com/BachiLi/diffvg).

DiffVG fournit un rasteriseur différentiable : une erreur mesurée sur l'image rendue peut servir à
optimiser les points de courbes, couleurs et paramètres continus du SVG. Le dépôt fournit
`apps/refine_svg.py` pour améliorer un SVG existant par rapport à une image cible.

Déduction pour notre cas : c'est une base plus appropriée que le déplacement de quelques groupes de
contours par différences finies utilisé dans les essais précédents. Il faudrait inclure la réduction
native et le fond de capsule dans la fonction de rendu, et ajouter des contraintes de régularité et de
topologie. La méthode n'est pas encore installée ni exécutée dans ce dépôt ; aucun résultat DiffVG
n'est revendiqué. Elle ne constitue pas une garantie de zéro écart ni d'unicité du dessin HD.

### Potrace : initialiser des contours de glyphes

[Projet et documentation officiels](https://potrace.sourceforge.net/).

Potrace transforme des bitmaps en contours vectoriels lisses. Son utilitaire Mkbitmap prépare les
images en niveaux de gris ou en couleur avant le tracé. Cette combinaison mérite un essai comme
initialisation, en séparant correctement face, noir opaque et fond de capsule.

La [documentation FontForge sur l'autotrace](https://fontforge.org/docs/techref/autotrace.html) décrit
l'import de bitmaps en calque de fond puis leur tracé par Potrace ou AutoTrace. Le
[tutoriel FontForge](https://github.com/fontforge/fontforge/blob/master/doc/sphinx/tutorial/editexample8.rst)
prévient que les très petits bitmaps sont de mauvaises références pour un autotrace direct.
Le B de 13 × 15 est précisément un cas difficile ; l'agrandir seul n'ajoute pas de détail original.

Potrace n'a pas encore été exécuté dans ces essais ; les essais existants utilisent VTracer.

### Kopf–Lischinski : dé-pixelisation adaptée au pixel art

[Depixelizing Pixel Art, SIGGRAPH 2011](https://johanneskopf.de/publications/pixelart/).

L'algorithme résout les ambiguïtés de connexion entre pixels, puis ajuste des splines aux contours.
C'est une autre piste pour conserver les petits motifs et les ouvertures. Son intérêt pour nos glyphes
anticrénelés doit être testé : il ne suffit pas de remplacer les pixels par des courbes de couleur.
L'algorithme original n'a pas été exécuté ici.

## Essai réellement réalisé : IA générative

- Outil : `image_gen.imagegen`, mode intégré, édition à partir du B original agrandi au plus proche
  voisin ; aucune des versions SVG maison n'a servi de référence.
- Fichier : `assets/hd_ui/experiments/red_lite/glyph_0042_ai_trial_v1.png`.
- Prompt complet : fichier voisin `glyph_0042_ai_trial_v1.prompt.json`.
- PNG RGBA transparent, 1159 × 1358, conservé exactement comme généré.
- Consigne : retirer la pixellisation et le fond rouge, conserver la petite boucle haute, la grande
  boucle basse, l'épaisseur et la position dans la cellule.

Constat visuel : contours plus propres que les essais de tracé maison, mais proportions, espacements,
couleur et texture changés. Il s'agit d'une proposition raster, pas d'une reconstruction vectorielle.

Contrôle sans recadrage ni recalage : réduction du canvas complet dans la cellule de 13 × 15, sur le
même fond indépendant que les autres essais. L'enveloppe SVG de mesure contient le PNG ; elle n'est
pas présentée comme un tracé vectoriel.

| Mesure native | Essai IA |
|---|---:|
| Pixels RGB différents | 169 / 195 |
| Erreur absolue RGB moyenne | 29,25 / 255 |
| Pixels différents après palette SYS.COL | 136 / 195 |
| Égalité exacte | Non |

Rapport complet : `assets/hd_ui/experiments/red_lite/glyph_0042_ai_trial_v1_roundtrip.json`.
Comparaison : `assets/hd_ui/previews/red_lite/glyph_0042_ai_trial_v1_comparison.png`.

## Suite de travail proposée

Tester une initialisation Potrace des contours, puis DiffVG avec contraintes de forme et fonction de
réduction native explicite. L'IA peut proposer une esquisse visuelle, mais le test effectué ne respecte
pas les pixels originaux et ne remplace pas la validation utilisateur. Aucun autre glyphe ne doit être
produit avant la validation du B.
