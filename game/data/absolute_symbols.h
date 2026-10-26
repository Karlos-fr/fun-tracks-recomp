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

extern int32_t g_raster_edge_rows_allocated; /* 0x004B3CDC, proven */
#ifndef FT_DEBUG_LOG_SWITCHES_DEFINED
#define FT_DEBUG_LOG_SWITCHES_DEFINED
/* Debug log switches, three bytes in a row (0x004BAC80). */
typedef struct FtDebugLogSwitches {
    unsigned char enabled;
    unsigned char console_output;
    unsigned char file_output;
} FtDebugLogSwitches;
#endif
extern uint8_t g_render_lookup_span_carry; /** 0x004BAD58, proven_role_not_named */
extern uint32_t g_render_lookup_span_step; /** 0x004BAD5C, proven_role_not_named */
extern uint8_t *g_render_lookup_span_source; /** 0x004BAD60, proven_role_not_named */
extern uint8_t *g_render_lookup_span_table; /** 0x004BAD64, proven_role_not_named */
extern uint8_t g_render_sample_span_carry; /** 0x004BAEF4, proven_role_not_named */
extern uint32_t g_render_sample_span_step; /** 0x004BAEF8, proven_role_not_named */
extern uint8_t *g_render_sample_span_source; /* 0x004BAEFC, proven_role_not_named */

#endif /* FUNTRACKS_ABSOLUTE_SYMBOLS_H */
