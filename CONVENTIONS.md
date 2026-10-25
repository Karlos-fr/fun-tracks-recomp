# Conventions de code

S'appliquent à tout code écrit ou modifié dans ce dépôt. Le code importé du decomp les adopte au fil des modifications (étape 3 du plan) : une entité touchée est renommée et documentée.

Langue : identifiants et commentaires du code en anglais ; documents du dépôt (plans, notes) en français.

## Nommage

| Entité | Forme | Exemple |
|---|---|---|
| Dossier, fichier | `snake_case`, un module = un `.c` + son `.h` | `game/race/race_cars.c` |
| Fonction publique | `ft_<module>_<verbe>_<objet>` | `ft_race_update_cars()` |
| Fonction interne au fichier | `static`, `<verbe>_<objet>` | `static void clamp_speed(...)` |
| Type (struct, union, enum) | `Ft<Module><Nom>` en PascalCase | `FtRaceCar`, `FtRenderBackend` |
| Membre de structure | `snake_case`, unité en suffixe si utile | `speed_kmh`, `heading_rad` |
| Variable globale | `g_<module>_<nom>` | `g_race_active_car_count` |
| Variable `static` de fichier | `s_<nom>` | `s_frame_counter` |
| Variable locale, paramètre | `snake_case`, booléens en `is_`/`has_` | `car_index`, `is_braking` |
| Constante, valeur d'`enum`, macro | `FT_<MODULE>_<NOM>` | `FT_RACE_MAX_CARS` |
| Pointeur de fonction (type) | `Ft<Nom>Fn` | `FtRenderDrawFn` |

Règles :
- Pas d'abréviation obscure ; les unités et les repères (degrés, dixièmes de degré, points fixes) apparaissent dans le nom ou le commentaire.
- Types à taille fixe (`int32_t`, `uint8_t`) pour les données de fichier et de format ; `int`, `size_t`, `bool` ailleurs.
- Une adresse est un pointeur typé, jamais un entier (`FtAddress32` disparaît, étape 7).
- Pas de nom en `_t` (réservé par POSIX), pas de nom commençant par `_`.
- Macros de calcul évitées : fonction `static inline` à la place.

## Traçabilité vers l'original

Chaque entité issue du decomp garde son origine dans son commentaire (`Original: 0x00413420 UpdateCarTrackInteraction`). La table `docs/ORIGIN_MAP.csv` (générée) relie nom actuel, nom du decomp et adresse d'origine.

## Commentaires

Format Doxygen (`/** ... */`), en tête de chaque entité publique, dans le `.h` ; les entités internes ont un commentaire court dans le `.c`.

En-tête de fichier :

```c
/**
 * @file race_cars.c
 * @brief Per-frame update of the race cars: input, physics step, track contact.
 *
 * Original: FUN_WIN.EXE 0x00422680-0x00423620 (update_race_cars.c of the decomp).
 */
```

Fonction :

```c
/**
 * @brief Advance every active car by one frame.
 * @param frame_delta Elapsed time in clock units (1/36 ms), already clamped.
 * @return Number of cars still racing.
 * @note Reads g_race_active_car_count, writes the car states.
 * Original: 0x00422680 UpdateRaceCars.
 */
int ft_race_update_cars(double frame_delta);
```

Globale :

```c
/** Number of cars in the current race, player included (1..8). Original: 0x005A20C0. */
extern int g_race_active_car_count;
```

Type :

```c
/** One car of the race. Layout of the original 18508-byte record (offsets kept while ported). */
typedef struct FtRaceCar {
    double position_x;   /**< World units; +0x00 in the original record. */
    ...
} FtRaceCar;
```

Règles :
- Le commentaire dit le rôle, les unités, les invariants et les effets de bord ; pas la paraphrase du code.
- Une particularité héritée de 1997 (débordement, valeur magique, comportement surprenant) est signalée par `Original quirk:` avec sa justification.
- Un commentaire faux est corrigé ou supprimé avec le code qu'il décrit.

## Formatage

`clang-format` (fichier `.clang-format` du dépôt, 4 espaces, 100 colonnes, accolades sur la même ligne) et `clang-tidy` en CI ; avertissements traités comme erreurs dans le code nouveau.
