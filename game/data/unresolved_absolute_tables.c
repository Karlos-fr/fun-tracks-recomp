/**
 * @file unresolved_absolute_tables.c
 * @brief Tables de l'original dont le module propriétaire n'est pas établi.
 *
 * Chaque bloc garde la taille complète observée dans l'original ; aucune frontière de fichier
 * d'origine n'est affirmée.
 */
#include "game/data/unresolved_absolute_tables.h"
#include "render/software/sprite_descriptor.h"
#include "game/data/global_data_links.h"



/** Vignettes 51 x 44 des voitures tirées des graphismes système, dessinées à côté du nom de chaque joueur réseau. */
/* Origine : 0x004BE7D0 g_FtOpaqueZeroFillRegion_004BE7D0+0x0. */
FtSoftwareRendererResourceHandle *g_menu_car_icons[12];

/* Origine : 0x00525E50 g_FtOpaqueZeroFillRegion_00525E50. */
/** Sons de la météo (pluie, orage), un identifiant de voix par caméra. */
int32_t g_sim_weather_sound_handles[2];





/* Origine : 0x0054F9F0 g_FtOpaqueZeroFillRegion_0054F9F0. */
/** Tables de direction des voitures (mots de 16 bits), remplies au départ de la course. */
uint8_t g_sim_car_direction_tables[13200];




/* Origine : 0x005A2070 g_FtOpaqueZeroFillRegion_005A2070. */
/** Minuteurs des emplacements de l'interface (dix mots), puis leurs limites (dix mots, 100 au
 *  départ). */
uint8_t g_race_hud_slot_timers[80];



/* Blocs contigus observés en entier ; aucune frontière de fichier d'origine n'est affirmée.
 * Boîtes englobantes : huit emplacements de 200, 4 × 2080, 120 et 60 octets. */

/* Origine : 0x00527F80 g_FtObservedAbsoluteData_00527F80. */
/** Boîtes englobantes particulières des voitures : huit emplacements de 200 octets. */
unsigned char g_sim_car_special_bounds[1600];

/* Origine : 0x005537D0 g_FtObservedAbsoluteData_005537D0. */
/** Maillages des roues des voitures : huit voitures de quatre roues de 2 080 octets, à partir de
 *  l'octet 8. */
unsigned char g_sim_car_wheel_meshes[66560];

/* Origine : 0x0058C4E0 g_FtObservedAbsoluteData_0058C4E0. */
/** Boîtes englobantes des ombres des voitures : huit emplacements de 120 octets. */
unsigned char g_sim_car_shadow_bounds[960];

/* Origine : 0x00553010 g_PerCarRecordProcessed. */
/** 1 pour chaque voiture dont le meilleur temps est déjà inscrit (remis à 0 au départ). */
int32_t g_race_is_best_time_recorded[8];


