# Conventions de code

S'appliquent à tout code écrit ou modifié dans ce dépôt. Le code importé du decomp les adopte entièrement à l'étape 4 du plan ; avant, toute entité touchée est renommée et documentée.

Langue : tout en français, identifiants compris, sans accents (ASCII) ; seuls les noms imposés par une bibliothèque extérieure (SDL, Direct3D, Vulkan, C standard) restent tels quels.

## Aucune entité anonyme

Chaque entité porte un nom qui dit son rôle. Sont interdits :
- un nom tiré d'une adresse ou d'un décalage (`g_FtObservedAbsoluteData_0054F948`, `FtAddress32 g_Ft..._4BE5F4`, `champ_34`) ;
- un accès par décalage brut à la place d'un champ (`FT_LONG_AT(base, 0x34)`, `*(long *)(p + 52)`) : la structure est déclarée et le champ nommé ;
- une structure, une union ou un `enum` sans nom, un champ sans nom ;
- une valeur magique : toute constante qui a un sens devient une constante nommée (`FT_COURSE_MAX_VOITURES`, pas `8`) ;
- un nom générique (`data`, `tmp`, `valeur`, `table1`) hors variable locale de quelques lignes.

Une entité dont le rôle n'est pas encore compris est étudiée avant d'être nommée ; le nom provisoire est interdit dans le code livré.

## Nommage

| Entité | Forme | Exemple |
|---|---|---|
| Dossier, fichier | `snake_case`, un module = un `.c` + son `.h` | `jeu/course/course_voitures.c` |
| Fonction publique | `ft_<module>_<verbe>_<objet>` | `ft_course_avancer_voitures()` |
| Fonction interne au fichier | `static`, `<verbe>_<objet>` | `static void borner_vitesse(...)` |
| Type (struct, union, enum) | `Ft<Module><Nom>` en PascalCase | `FtCourseVoiture`, `FtRenduMoteur` |
| Membre de structure | `snake_case`, unité en suffixe si utile | `vitesse_kmh`, `cap_rad`, `angle_dixiemes_deg` |
| Variable globale | `g_<module>_<nom>` | `g_course_nombre_voitures` |
| Variable `static` de fichier | `s_<nom>` | `s_compteur_images` |
| Variable locale, paramètre | `snake_case`, booléens en `est_` / `a_` | `indice_voiture`, `est_en_freinage`, `a_turbo` |
| Constante, valeur d'`enum`, macro | `FT_<MODULE>_<NOM>` | `FT_COURSE_MAX_VOITURES` |
| Type de pointeur de fonction | `Ft<Nom>Fn` | `FtRenduTracerFn` |

Règles :
- Pas d'abréviation obscure ; les unités et les repères (degrés, dixièmes de degré, virgule fixe) figurent dans le nom ou le commentaire.
- Types à taille fixe (`int32_t`, `uint8_t`) pour les données de fichier et de format ; `int`, `size_t`, `bool` ailleurs.
- Une adresse est un pointeur typé, jamais un entier (`FtAddress32` disparaît à l'étape 8).
- Pas de nom en `_t` (réservé par POSIX), pas de nom commençant par `_`.
- Pas de macro de calcul : fonction `static inline` à la place.

## Traçabilité vers l'original

Chaque entité issue du decomp garde son origine dans son commentaire (`Origine : 0x00413420 UpdateCarTrackInteraction`). La table `docs/CORRESPONDANCE_ORIGINE.csv` (générée) relie nom actuel, nom du decomp et adresse d'origine.

## Commentaires

Format Doxygen (`/** ... */`) en tête de chaque entité publique, dans le `.h` ; les entités internes ont un commentaire court dans le `.c`. Texte en français.

En-tête de fichier :

```c
/**
 * @file course_voitures.c
 * @brief Avance des voitures à chaque image : commandes, pas physique, contact avec la piste.
 *
 * Origine : FUN_WIN.EXE 0x00422680-0x00423620 (update_race_cars.c du decomp).
 */
```

Fonction :

```c
/**
 * @brief Avance toutes les voitures actives d'une image.
 * @param delta_image Temps écoulé en unités d'horloge (1/36 ms), déjà borné.
 * @return Nombre de voitures encore en course.
 * @note Lit g_course_nombre_voitures, écrit l'état des voitures.
 * Origine : 0x00422680 UpdateRaceCars.
 */
int ft_course_avancer_voitures(double delta_image);
```

Globale :

```c
/** Nombre de voitures de la course, joueur compris (1 à 8). Origine : 0x005A20C0. */
extern int g_course_nombre_voitures;
```

Type :

```c
/** Une voiture de la course. Enregistrement d'origine de 18 508 octets (décalages notés pendant le portage). */
typedef struct FtCourseVoiture {
    double position_x;   /**< Unités du monde ; +0x00 dans l'enregistrement d'origine. */
    ...
} FtCourseVoiture;
```

Règles :
- Le commentaire dit le rôle, les unités, les invariants et les effets de bord ; pas la paraphrase du code.
- Une particularité héritée de 1997 (débordement, valeur surprenante, comportement étrange) est signalée par `Bizarrerie d'origine :` avec sa justification.
- Un commentaire faux est corrigé ou supprimé avec le code qu'il décrit.

## Mise en forme

`clang-format` (fichier `.clang-format` du dépôt : 4 espaces, 100 colonnes, accolades sur la même ligne) et `clang-tidy` en CI ; avertissements traités comme erreurs dans le code nouveau. Une vérification de CI refuse les noms interdits (`ObservedAbsoluteData`, `FT_LONG_AT`, `champ_` suivi de chiffres, nom contenant une adresse hexadécimale).
