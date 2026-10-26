/**
 * @file world_object_slot_pool.c
 * @brief Stockage de l'anneau des traces de pneus : objets spatiaux et géométries.
 *
 * Les traces de pneus (écrites par process_active_car_effect_set0.c) occupent un anneau de
 * FT_SIM_SKID_MARK_COUNT emplacements : chacun a un objet spatial (FtAnimatedObjectTransform, 32 octets en 32 bits)
 * (g_sim_skid_mark_spatial_slots, alloué dans l'arène par ft_sim_initialize_skid_mark_pool) et une
 * géométrie de 196 octets (g_sim_skid_mark_geometry). g_sim_skid_mark_next_index désigne
 * l'emplacement réécrit par la prochaine trace.
 */
#include "game/simulation/world_object_pools.h"
#include "game/simulation/world_object_slot_pool.h"

/* Prochain emplacement de l'anneau des traces de pneus (0 à 699, revient à 0).
 * Origine : 0x005532F0 g_FtWorldObjectSlotCountByOffset5532F0. */
int32_t g_sim_skid_mark_next_index;
/* Objets spatiaux des traces de pneus, 700 × 32 octets pris dans l'arène de course.
 * Origine : 0x00563CEC g_FtWorldObjectSlotRecordsByOffset563CEC. */
FtAnimatedObjectTransform *g_sim_skid_mark_spatial_slots;
/* Géométries des traces de pneus, 700 × 196 octets (sommets et faces lus par le rendu du monde).
 * Origine : 0x00568C40 g_FtWorldObjectSharedBoundsByOffset568C40. */
uint8_t g_sim_skid_mark_geometry[FT_SIM_SKID_MARK_GEOMETRY_STORAGE_SIZE];
