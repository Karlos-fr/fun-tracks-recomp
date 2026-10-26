/**
 * @file absolute_symbols.h
 * @brief Déclarations partagées de globales de l'original, héritées du decomp.
 *
 * Généré à l'origine depuis les preuves de symboles du decomp, ce fichier n'est plus généré :
 * il ne garde que les déclarations encore employées (les autres ont été retirées à l'étape 4).
 * Chaque globale est définie dans le fichier de son module ; l'adresse d'origine et l'état de
 * la preuve suivent chaque déclaration.
 */
#ifndef FUNTRACKS_ABSOLUTE_SYMBOLS_H
#define FUNTRACKS_ABSOLUTE_SYMBOLS_H

#include "game/base_types.h"
#include "game/simulation/car.h"
#include "game/world/world.h"
#include "render/world/world_scene.h"
#include "render/software/resource_memory.h"
#include "game/application/menu_object_records.h"
#include "render/software/software_render_parameters.h"

/** 1 une fois les tables d'arêtes du rastériseur allouées (0x004B3CDC). */
extern int32_t g_raster_edge_rows_allocated;
#ifndef FT_DEBUG_LOG_SWITCHES_DEFINED
#define FT_DEBUG_LOG_SWITCHES_DEFINED
/** Interrupteurs du journal de mise au point, trois octets consécutifs (0x004BAC80). */
typedef struct FtDebugLogSwitches {
    unsigned char enabled;
    unsigned char console_output;
    unsigned char file_output;
} FtDebugLogSwitches;
#endif

#endif /* FUNTRACKS_ABSOLUTE_SYMBOLS_H */
