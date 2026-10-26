/**
 * @file unresolved_absolute_tables.h
 * @brief Tables de l'original dont le module propriétaire n'est pas établi.
 */
#ifndef FUNTRACKS_UNRESOLVED_ABSOLUTE_TABLES_H
#define FUNTRACKS_UNRESOLVED_ABSOLUTE_TABLES_H
#include "game/base_types.h"
#include "render/software/sprite_descriptor.h"
#include "game/data/global_data_links.h"

/** Vignettes 51 x 44 des voitures tirées des graphismes système, dessinées à côté du nom de chaque joueur réseau. */
extern FtSoftwareRendererResourceHandle *g_menu_car_icons[12];
/** Sons de la météo (pluie, orage), un identifiant de voix par caméra. */
extern int32_t g_sim_weather_sound_handles[2];
/** Tables de direction des voitures (mots de 16 bits), remplies au départ de la course. */
extern uint8_t g_sim_car_direction_tables[13200];
/** Minuteurs des emplacements de l'interface (dix mots), puis leurs limites (dix mots, 100 au
 *  départ). */
extern uint8_t g_race_hud_slot_timers[80];
/** Maillage particulier d'une voiture (modèle 7) : quatre sommets reliés par trois segments, puis un
 *  sprite au dernier sommet ; 200 octets par voiture dans g_sim_car_special_bounds. */
typedef struct FtSimCarSpecialMesh {
    int32_t vertex_count;
    int32_t command_count;
    int32_t vertices[4][3];
    int32_t segments[3][4];   /* type 11, deux sommets, couleur */
    int32_t sprite[7];        /* type 7, sommet, ... */
    int32_t sprite_width;
    int32_t sprite_height;
    int32_t unused[15];
} FtSimCarSpecialMesh;

/** Boîtes englobantes particulières des voitures : huit emplacements de 200 octets. */
extern unsigned char g_sim_car_special_bounds[1600];
/** Maillages des roues des voitures : huit voitures de quatre roues de 2 080 octets, à partir de
 *  l'octet 8. */
extern unsigned char g_sim_car_wheel_meshes[66560];
/** Boîtes englobantes des ombres des voitures : huit emplacements de 120 octets. */
extern unsigned char g_sim_car_shadow_bounds[960];
/** 1 pour chaque voiture dont le meilleur temps a déjà été inscrit dans le tableau des records
 *  à la fin de la course ; remis à 0 au départ. */
extern int32_t g_race_is_best_time_recorded[8];
#endif
