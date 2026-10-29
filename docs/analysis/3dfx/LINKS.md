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

## Effets (points 1 à 3) : mêmes rectangles, mélange choisi à l'émission

**Atlas.** Le code des effets est commun aux deux jeux (routines appariées) : un effet lit le même
rectangle dans `DIVSPR.TEX` (logiciel) et dans `DIVSPR.TFX` (3dfx). Charger les TFX à la place des
TEX donne donc, par construction, ce que montre le 3dfx pour chaque effet ; aucune table « case →
effet » n'est nécessaire. Pages des atlas communs (table de chargement `0x004704B0`, et
`g_race_level_texture_addresses` de la recomp) : 0 menus, 1 voitures, 2 DIVSPR, 3 LIGHT, 4 SMOKE,
5 fumée sombre (`SMOKE.TFX` aussi dans le 3dfx), 6 BOOM, 7 EXSMOKE ; le circuit à partir de 8.

**Codes de faces 24 à 29**, propres au 3dfx (le logiciel s'arrête à 23) : la table des producteurs
`0x0048FA80` (une adresse par code) range en 24 `0x004503C0` (triangle texturé additif), 25
`0x004506C0`, 26 `0x004508A0` (sprite additif), 27 `0x00450A70` (sprite assombrissant), 28
`0x0044F0F0` (triangle d'une couleur additif), 29 `0x0044F370` (assombrissant).

Le 3dfx écrit ces codes à l'émission des effets, dans un champ que sa structure des objets
dynamiques a en plus de celle du logiciel :

| Routine 3dfx | Équivalent logiciel (recomp) | Code 3dfx | Logiciel |
|---|---|---|---|
| `0x0042C470`, `0x0042C7D0` | `UpdateTransparentSpriteObject(Alt)` (`0x0042E2E0`, `0x0042E5A0`) | 26 si la page du sprite est 4 (fumée), 27 si 5 (fumée sombre), 7 sinon | 7 |
| `0x0042D070` | `UpdateDynamicWorldObjectType3` (`0x0042ED60`) | 26 | sprite |
| `0x004427B0` | `EmitActiveCarParticleEffects` (`0x00443760`) | 26 | sprite |
| `0x004336A0` | construction des faces météo (`0x00434C50`) | 26 pour la neige (mode 2) ; 13 pour la pluie | 7 / 13 |
| `0x0042E020` | `UpdateFlyingPartsObject` (`0x0042FC80`) | 28 | — |
| `0x0041C8B0` | `LoadGhostCarRecording` (`0x00420230`) | 28 (faces de la voiture fantôme) | — |

**Conséquence pour la recomp** : la règle peut être posée dans le rendu 3D, sans toucher à la
simulation ni au harnais : pour les sprites, selon la page d'atlas (fumée additive, fumée sombre
assombrissante, étincelles, particules et neige additives, explosions en transparence).
`DIVSPR.TFX` diffère de son TEX à l'endroit des flèches jaunes (disque blanc, tuile brune) : c'est ce
que le 3dfx affiche à cet endroit, et la substitution le reproduit.

## Reste à établir

- Voiture fantôme et débris (code 28) : relier les faces concernées dans le rendu de la recomp.
