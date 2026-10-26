/**
 * @file car_simulation_runtime.c
 * @brief Données de la simulation des voitures partagées par plusieurs fichiers d'origine ; aucune
 * routine.
 *
 * Profil du compilateur d'origine : MSVC 4.2 /O2 /G5.
 */
#include "simulation/car_simulation_runtime.h"
#include "reconstruction/global_data_links.h"

/**
 * Maillages de voiture modifiables, un par voiture (11 x 8000 octets) : nombre de sommets, nombre
 * de faces, puis les données ; reçoivent la copie aplatie de la voiture écrasée.
 */
/* Origine : 0x0058C8B0 g_FtCarMeshBufferAnchor. */
uint32_t g_sim_car_mesh_buffers[22000];

/** Images à attendre avant de pouvoir rejouer le son de bosse (15 après chaque son). */
/* Origine : 0x005A20D0 g_FtObservedAbsoluteData_005A20D0. */
int32_t g_sim_bump_sound_cooldown;
