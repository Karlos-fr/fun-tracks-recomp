/**
 * @file active_car_surface_effect.c
 * @brief Effets de surface sous les voitures ; les routines sont dans dynamic_world_simulation.
 */
#include "game/simulation/dynamic_world_object.h"
#include "game/base_types.h"
#include "game/simulation/active_car_surface_effect.h"


/* Régions de texture des sprites d'effet de surface : 36 valeurs du bloc
 * 0x00497FD8-0x00498067 (multiples de 64) ; les commandes d'effet passent
 * son adresse. */

/* Origine : 0x005C2100 g_FtDynamicEffectCommand. */
FtDynamicWorldObject g_sim_dynamic_effect_request;
