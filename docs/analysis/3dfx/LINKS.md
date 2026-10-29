# Liens établis dans le code 3dfx (plan 3DFX, étape 2)

Lecture de l'ASM de `fun_3dfx.exe` (inventaire du sous-module `reference/decomp/fun_3dfx`), pour les
points du [plan](../../3DFX_PLAN.md) qui demandaient un lien avant de coder.

## Compléments des circuits (point 6) : cases de texture redessinées

Au chargement d'un circuit, la routine `0x00413ED0` lit le `.TFX` du circuit (chemin `0x0048A4E0`,
lecture `0x00454960`) puis appelle `0x00415460` une fois par case :

```
copier_case(atlas_du_circuit = [0x0053A300], case_atlas, tfx, case_tfx)
```

`0x00415460` recopie une case de 64 × 64 pixels du TFX par-dessus une case de 64 × 64 de l'atlas
du circuit (son `.TEX` en mémoire, avant l'envoi au matériel). Une case `n` est rangée 4 par ligne
de 256 pixels, 16 par page de 256 × 256 : ligne `(n / 4) × 64`, colonne `(n % 4) × 64`. Le TFX d'un
circuit est une suite de ces cases (16 Ko = 4 cases).

**Les compléments ne sont donc pas des textures en plus : ce sont des cases de l'atlas du circuit
redessinées**, que les faces du décor utilisent déjà. La recomp peut faire la même substitution au
chargement des pages du circuit, sans toucher aux faces.

Cases remplacées (case de l'atlas ← case du TFX), dans l'ordre des appels :

| Circuit (rang) | TFX | Cases de l'atlas |
|---|---|---|
| Moosejaw Falls (0) | `CANADA.TFX`, 4 cases | 0x55, 0x56, 0x57, 0x58 |
| Gold Rush (1) | `USA.TFX`, 14 cases | 0xAC, 0xAD, 0xAE, 0xAF, 0xB4, 0xB5, 0xB6, 0xB7, 0x4A, 0x52, 0x5B, 0x61, 0x88, 0xAB |
| Snake Island (2) | `CARIB.TFX`, 20 cases | 0x00, 0x28, 0x16 à 0x23, 0x2F, 0x25, 0x26, 0x27 |
| Lost Ruins (3) | `BRAZIL.TFX`, 22 cases | 0xA6, 0x55 à 0x67, 0x9B, 0x9C |
| Yodel Peaks (4) | `AUSTRIA.TFX`, 7 cases | 0x1D, 0x1E, 0x1F, 0x23, 0x20, 0x21, 0x22 |
| Cape Thor (5) | `ICELAND.TFX`, 8 cases | 0x4B, 0x98, 0x7F, 0x80, 0x47, 0x48, 0x49, 0x4A |
| Tokyo Bullet (6) | `JAPAN.TFX`, 3 cases | 0x20, 0x21, 0x22 |

La case `k` du TFX va dans la `k`-ième case de la liste. Le rang du circuit est lu en `[0x0053A1C4]` ;
le circuit 0 est le cas par défaut de la chaîne de comparaisons. Contrôle : le nombre de cases
copiées tient dans la taille de chaque TFX (4, 14 ≤ 16, 20, 22 ≤ 24, 7 ≤ 8, 8, 3 ≤ 4).

## Matériaux par région (point 7) : les images des menus

La table `0x0048BE40` (16 pages × 16 cases de 64 × 64 : mode et alpha) n'est lue que par
`0x004497B0`, appelé par `0x00449570` sur les blocs `li02` du lecteur de scripts des menus (paire
de `FUN_WIN` `0x0040FF20` ; dans la recomp, `ft_app_load_li02_record_table`). Elle choisit, pour
chaque image des pages de menu, son tracé : 1 opaque (commande 117), 2 découpe (118), 3 alpha (119),
4 additif (124) avec son alpha ; au-delà de la page 15, opaque. **Elle ne concerne pas le décor des
circuits** : c'est un réglage des menus.

## Reste à établir

- Point 3 : quelle case de `DIVSPR.TFX` et de `LIGHT.TFX` sert à quel effet (turbo, repères,
  phares, éclats) ; la disposition de DIVSPR diffère de son TEX (flèches absentes, disque blanc et
  tuile brune en plus).
