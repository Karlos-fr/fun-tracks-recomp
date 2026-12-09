# Plan des polices et capsules HD

## Consigne de production mise à jour

### Sources maîtresses par famille, avant de poursuivre les glyphes

Vérification du 2026-11-02 : les six variantes des lettres de menu partagent la même hauteur de
15 pixels et les mêmes largeurs sur les codes communs. `bluedark` possède en plus le code `|`.
Il faut reconstruire un tracé maître par caractère, puis décliner les états et couleurs ; ne pas
refaire six fois le même B. Aucune source alphabétique LFT plus grande n'a été trouvée dans cette
installation : `small`, `mini` et `RESULT` ont respectivement des cellules de 12, 8 et 10 pixels.

Les groupes de chiffres possèdent des sources plus grandes : `POS_H` (66 pixels, `/123456` seulement),
`SPEED_H` (29 pixels, dix chiffres à segments), `YELLOW_H` (24 pixels, chiffres et ponctuation).
Utiliser la plus grande source de chaque groupe comme référence principale. Les chiffres à segments
ne partagent pas le dessin des chiffres ordinaires. Pour les autres groupes, vérifier la parenté des
contours avant de décider qu'ils exigent des tracés indépendants ; les petites tailles peuvent aussi
comporter des ajustements de dessin aux pixels. Une source numérique de 66 pixels ne fournit pas de B.

Audit : `assets/hd_ui/inventory/font_families.json` ; planche comparative des caractères communs :
`assets/hd_ui/references/font_families_comparison.png`. Les masques de cette planche sont des diagnostics
au seuil, pas des contours maîtres ni une preuve d'identité vectorielle.

Nouvelle méthode demandée : **image HD → réduction native → comparaison exacte → itération**.
Le critère technique cible est zéro écart sur tous les pixels RGB, avec un contrat de rendu fixé.
`tools/native_ui_roundtrip.py` exécute cette comparaison sans masque de segmentation ni seuil de
tolérance. Le fond provient du profil original de capsule, pas d'une copie du glyphe de référence.
Les résultats RGB bruts et après quantification de palette restent séparés ; l'un ne remplace pas l'autre.
`tools/fit_hd_glyph_b.py --native-rgb` conserve l'historique des améliorations d'une recherche locale
bornée. Un arrêt sur stagnation n'est jamais présenté comme un zéro ou une impossibilité globale.
L'égalité native reste une condition de reproduction du bitmap, pas une preuve d'unicité des courbes HD.
La validation visuelle de l'utilisateur reste requise.

Demande du 2026-11-02 : **traiter les glyphes un à un**. Les exports produits en lot sont isolés
dans `assets/hd_ui/drafts/` et ne constituent pas une production validée. Le A reste validé ; le B
de `red_lite` est le glyphe suivant en cours de comparaison. Ne pas convertir les états des autres
glyphes en « terminé » à partir de la seule présence d'un SVG ou d'un PNG.

Dernière consigne : **validation utilisateur de chaque glyphe avant de passer au suivant**.
Elle remplace l'autorisation temporaire de poursuivre après le seul contrôle de l'agent.
Le premier B a été refusé : ses boucles étaient égalisées. Sa proposition corrigée reste en attente.

Chaque export unitaire déclenche maintenant `tools/review_hd_glyph.py` :

- Cellule et origine identiques au bitmap original ; `viewBox` vérifié, aucun recalage automatique.
- Page HTML autonome avec calques original/SVG, opacités, volet, zoom et grille native.
- Comparaison des faces en cyan/rose et carte des parties manquantes/excédentaires.
- Rapport JSON : recouvrement, contreformes, surfaces relatives et largeurs des deux boucles.
- La détection automatique signale les écarts, sans attribuer le statut validé.

Le B refusé est conservé dans `experiments/red_lite/` et son rapport de régression dans `reviews/`.
Son rapport haute/basse était de 1,00 contre 0,40 dans le bitmap. Après correction, il est de 0,417
sur la grille native, avec les mêmes largeurs relatives de lobes que l'original (8 et 9 pixels).
Ces mesures restent dépendantes du seuil de segmentation ; le contrôle visuel décide de l'acceptation.

Le traitement courant exige `--font` et `--code`. Le mode `--draft-batch` ne sert qu'aux essais.
Conserver une source SVG propre par glyphe, sa référence, ses métriques et sa comparaison individuelle.
La progression dans les autres couleurs vient après la validation de la géométrie du caractère.

Pour les capsules, séparer **66 blocs stockés** du nombre de tracés à créer. Les blocs doivent partager
leurs arcs, profils, symétries et parties répétées. L'audit
`assets/hd_ui/inventory/capsule_duplicates.json` compare les pixels RGBA décodés, transparence normalisée :
aucun doublon complet parmi les 66 rectangles, mais des demi-blocs strictement identiques sont présents
(notamment la moitié basse de `left_edge_14`, `left_edge_15`, `left_edge_16`). Des éléments d'un même
contour sont également répétés avec un décalage. Ne pas redessiner séparément ces éléments communs.

## Objectif et méthode validée

Reconstruire chaque glyphe et chaque composant de capsule en tracés SVG, puis exporter des PNG RGBA
avec anticrénelage. Préserver le dessin, les proportions, les épaisseurs, les espacements et les
raccords de l'interface originale. La palette du jeu sert de référence colorimétrique ; les exports
ne sont pas limités à 256 couleurs. Les couleurs intermédiaires servent notamment au lissage.

Le A de `red_lite` a été validé le 2026-11-02. Sa source est
[`assets/hd_ui/fonts/red_lite/glyph_0041.svg`](../assets/hd_ui/fonts/red_lite/glyph_0041.svg).
Il fixe la méthode : extraction du bitmap original, tracé manuel des limites géométriques,
contreformes transparentes, contour noir conservé, rasterisation directe depuis le SVG.
La première proposition IA est conservée dans `experiments/` comme essai abandonné.
La production suivante utilise la reconstruction vectorielle, sans génération d'image par IA.

## Périmètre et inventaire

Précision après vérification des fichiers le 2026-11-02 : le périmètre demandé pour les capsules et
leurs lettres concerne d'abord **six variantes de police de menu**, et non 18 dessins de polices
indépendants. `mini` et `small` sont deux polices système supplémentaires ; les dix autres fichiers
LFT sont une extension du chantier, hors des lettres des capsules. Les 18 fichiers sont bien présents
dans l'installation, mais leur nombre ne mesure pas le nombre de géométries à reconstruire.

Les huit polices chargées par `ft_app_load_system_graphics_and_fonts` constituent la première phase :

| Police | Usage | État |
|---|---|---|
| `Baltazar/data/red_lite.lft` | Entrée sélectionnée, rouge | A validé ; reste à réaliser |
| `Baltazar/data/red_dark.lft` | Entrée normale, rouge | À réaliser |
| `Baltazar/data/red_grey.lft` | Entrée désactivée, rouge | À réaliser |
| `Baltazar/data/bluelite.lft` | Valeur sélectionnée, bleu | À réaliser |
| `Baltazar/data/bluedark.lft` | Valeur normale, bleu | À réaliser |
| `Baltazar/data/bluegrey.lft` | Valeur désactivée, bleu | À réaliser |
| `fonts/mini.LFT` | Petite police du système | À réaliser |
| `fonts/small.LFT` | Petite police du système | À réaliser |

La seconde phase couvre toutes les autres polices de l'installation inventoriée : `RESULT`, `SPEED`,
`SPEED_H`, `SPEED_S`, `POS`, `POS_H`, `POS_S`, `YELLOW`, `YELLOW_H`, `YELLOW_S` dans `fonts/`.
Il y a donc 18 fichiers LFT. Chaque fichier réserve 224 codes, de 0x20 à 0xFF, soit 4032 emplacements
à examiner, et non 4032 dessins à produire : certains codes manquent, certains n'ont que des métriques,
et plusieurs variantes peuvent partager un même contour après comparaison.
La lecture effective des tables donne **666 entrées présentes** dans les 18 fichiers, dont **391**
dans les six variantes de menu. Ces nombres comprennent les éventuelles entrées sans pixels utiles
et les variantes d'un même caractère ; ils ne constituent pas un nombre de dessins indépendants.

Les inventaires initialisés se trouvent dans `assets/hd_ui/inventory/` :

- `fonts.json` : chemins source, empreintes SHA-256, hauteur et nombre de glyphes présents.
- `glyphs.csv` : une ligne par code de chaque police, dimensions, décalage source, présence et état.
- `capsules.json` : les 66 blocs de MenuBkg.dat, leurs offsets, leurs dimensions et les deux couleurs.

Les codes sont ceux des fichiers d'origine. Vérifier leur correspondance avec Unicode et les langues
du jeu avant de nommer des accents ou symboles ; ne pas supposer que chaque code est du Latin-1.
L'espace, les largeurs négatives et les glyphes absents doivent conserver leur comportement.

## Organisation des livrables

```text
assets/hd_ui/
  fonts/<font_name>/glyph_<source_code_on_four_hex_digits>.svg
  fonts/<font_name>/glyph_<source_code_on_four_hex_digits>.png
  capsules/<red_or_blue>/<block_id>.svg
  capsules/<red_or_blue>/<block_id>.png
  references/<font_or_capsule_name>/...
  previews/<font_or_capsule_name>/...
  inventory/...
  experiments/...
```

Le nom `glyph_0041` désigne ici le code source 0x41, pas une promesse générale d'encodage Unicode.
Conserver le repère logique original dans chaque `viewBox`. Pour un export de facteur N, toutes les
positions et dimensions sont multipliées par N, sans recadrage automatique. Les métriques d'avance,
les marges, la ligne de base et le décalage d'origine restent des données distinctes des pixels PNG.
Les contours d'un glyphe ne doivent pas être coupés par sa cellule ; documenter tout débordement.

Le PNG du A validé est une référence de présentation à facteur 80. Définir les facteurs de production
après mesure des tailles à l'écran et des limites de textures ; ne pas imposer des atlas à facteur 80
à toutes les polices. Garder les SVG comme sources maîtresses et générer les exports par lot.

## Étape 1 — Références complètes

- [x] Enregistrer le A vectoriel validé, son PNG transparent, son aperçu et ses références bitmap.
- [x] Inventorier les 18 polices et les 66 blocs de capsules avec leurs empreintes source.
- [ ] Préparer un outil d'extraction reproductible prenant le dossier du jeu en argument.
- [ ] Extraire chaque glyphe présent dans sa palette effective ; conserver les métriques originales.
- [ ] Produire des planches de référence par police, avec code source et agrandissement sans lissage.
- [ ] Vérifier l'encodage, les accents, la ponctuation, les chiffres et les symboles de navigation.
- [ ] Comparer les contours des six variantes rouge/bleu avant de décider lesquels mutualiser.

## Étape 2 — Chaque glyphe, une source contrôlée

Traiter `red_lite` en premier : B à Z, puis chiffres, ponctuation, accents, minuscules et autres codes
présents. Le A sert de référence de méthode, pas de gabarit imposé aux formes particulières.
Continuer avec les cinq autres variantes, puis `mini` et `small`. Terminer avec les dix polices de la
seconde phase. Pour chaque police, suivre tous les codes présents de l'inventaire jusqu'à clôture.

Pour chaque glyphe :

1. Lire le bitmap et ses métriques ; identifier face, contour, contreformes et pixels de fond.
2. Reconstruire les lignes droites et courbes utiles avec peu de points de contrôle. Interpréter les
   marches du bitmap comme l'échantillonnage d'une courbe, sans décalquer les escaliers.
3. Garder la forme propre au caractère : largeur, inclinaison, sommet, terminaisons, contreformes et
   épaisseur du contour. Aucune substitution par une police moderne.
4. Retirer le fond rouge ou bleu, conserver le noir opaque, ouvrir les contreformes avec alpha nul.
5. Exporter depuis le SVG avec un moteur et des dimensions documentés, sans agrandir un PNG précédent.
6. Comparer à l'original en superposition, à petite taille et en grand ; contrôler également les mots.
7. Enregistrer le SVG, le PNG, les métriques et un aperçu, puis actualiser l'état dans `glyphs.csv`.

Si deux variantes ont exactement le même dessin, partager la géométrie et appliquer des couleurs
distinctes lors de l'export. Les six sorties restent identifiées séparément. Vérifier leur apparence
sur les deux couleurs de capsule ; supprimer les franges héritées du fond bitmap.

## Étape 3 — Chaque image de capsule

Le rendu actuel assemble des blocs, plutôt qu'une image de bouton complète. Il faut préserver les
raccords des lignes voisines, y compris les transitions entre rouge et bleu.

Le total de **66 blocs stockés** est confirmé par la taille exacte de `MenuBkg.dat` :
`4 × 16 × 19 + 27 × 32 × 19 + 31 × 32 × 19 + 4 × 16 × 19 + 24 = 37720 octets`.
Les 66 tableaux de pixels sont distincts octet par octet. Ce sont cependant des morceaux et variantes
de raccord, pas 66 capsules complètes ni nécessairement 66 tracés manuels indépendants. Les 132 exports
rouges/bleus envisagés sont un choix de production ; le fichier original ne contient qu'un jeu de
66 blocs, la version bleue étant obtenue par conversion des couleurs.

| Famille | Nombre | Taille logique par bloc | Offset de départ |
|---|---:|---|---:|
| Coins haut/bas, gauche/droite | 4 | 16 × 19 | 0 |
| Bords gauches | 27 | 32 × 19 | 1216 |
| Bords droits | 31 | 32 × 19 | 17632 |
| Blocs éloignés et de recouvrement | 4 | 16 × 19 | 36480 |
| Profil du remplissage central | 1 profil de 24 lignes | largeur extensible | 37696 |

- [ ] Extraire les 66 blocs en inversant les lignes comme la primitive actuelle ; index 0 transparent.
- [ ] Produire les références rouges, puis bleues avec la table de correspondance de
  `ft_gfx_load_menu_background_data`, en utilisant la palette effective de l'interface.
- [ ] Reconstruire les quatre coins, puis les 27 bords gauches et les 31 bords droits.
- [ ] Reconstruire `left_far`, `right_far`, `left_overlap`, `right_overlap`.
- [ ] Reconstruire le profil des 24 lignes de remplissage, avec une partie centrale extensible.
- [ ] Exporter les 66 blocs pour chaque couleur : 132 PNG et leurs SVG, plus deux profils de remplissage.
- [ ] Conserver les 66 entrées dans le suivi même si une symétrie permet de partager les tracés.
- [ ] Préserver le partage du bloc en 10 lignes hautes et 9 basses : le moteur peut appliquer une
  couleur différente à chaque moitié selon les lignes voisines. Prévoir cette composition en RGBA.
- [ ] Vérifier une capsule isolée courte et longue, les raccords alignés, tous les décalages voisins,
  les recouvrements et les transitions rouge/bleu dans les deux sens.

Chaque bloc avance séparément dans `capsules.json`. Les SVG doivent avoir des limites et tangentes
communes aux raccords ; exporter sur une grille cohérente pour éviter une couture d'un pixel.

## Étape 4 — Export, planches et validation

- [ ] Fixer une version du rasteriseur SVG, les facteurs d'export et le traitement de l'alpha.
- [ ] Générer un manifeste de production : chemin, source, dimensions logiques, dimensions PNG,
  avance du glyphe, position dans l'atlas et état de validation.
- [ ] Créer les atlas avec marges suffisantes pour le filtrage ; garder l'alpha des contreformes et
  le contour noir. Éviter les halos rouges, bleus ou noirs au filtrage et au changement d'échelle.
- [ ] Produire les planches original/vectoriel et des menus complets dans les langues prises en charge.
- [ ] Contrôler visuellement chaque caractère et chaque variante ; vérifier en priorité les accents,
  les formes proches, les petites tailles et les symboles de défilement.
- [ ] Vérifier la correspondance entre inventaires et exports : aucune ressource présente oubliée,
  aucun fichier manquant, dimensions cohérentes, SVG sans bitmap incorporé ni police externe.

Une ressource est terminée lorsque son SVG est contrôlé, son PNG transparent correctement exporté,
ses métriques conservées et son rendu vérifié dans une composition représentative. Une police est
terminée lorsque chaque code présent a un état final justifié, y compris les codes sans pixels.

## Étape 5 — Chargement HD dans le moteur, chantier suivant

Les fichiers de ce dossier ne sont pas encore utilisés par le jeu. La production artistique et leur
intégration doivent rester vérifiables séparément.

- [ ] Ajouter un chargement de ressources RGBA facultatives par police et par bloc, avec retour aux
  ressources originales lorsque la substitution manque ou est désactivée.
- [ ] Conserver les mesures de texte et la grille logique de 19 pixels des menus.
- [ ] Dessiner les éléments HD à la résolution finale de l'interface ; éviter de les réduire d'abord
  dans le framebuffer indexé basse définition, ce qui annulerait le bénéfice du travail.
- [ ] Préserver l'ordre de composition : capsules, éventuels curseurs, puis textes ; contour noir
  opaque, transparence extérieure et contreformes correctes devant le décor 3D.
- [ ] Adapter les régions voisines et les changements de couleur à la composition RGBA.
- [ ] Vérifier les chemins de rendu pris en charge, plusieurs résolutions, le défilement, les états
  sélectionnés/grisés, les textes longs et le retour aux ressources originales.

## État initial

Seul le A `red_lite` est reconstruit et validé. Les autres glyphes et tous les composants de capsule
restent à produire. Les inventaires décrivent l'installation inspectée le 2026-11-02 ; leurs empreintes
permettront de détecter une autre édition du jeu avant d'appliquer ses métriques ou ses palettes.
