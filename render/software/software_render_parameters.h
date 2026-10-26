/*
 * Recomp : bloc des paramètres du rendu logiciel, 0x00498710-0x0049872F dans l'original.
 *
 * Le jeu passe l'adresse de son premier mot au rastériseur
 * (ft_app_process_software_render_command_stream, vues du menu), qui lit les huit mots à la suite.
 * Le decomp les définit en huit globales dont MSVC 4.2 gardait l'ordre ; un compilateur
 * moderne les sépare (les valeurs nulles vont en .bss) : elles forment donc une structure.
 */
#ifndef FT_SOFTWARE_RENDER_PARAMETERS_H
#define FT_SOFTWARE_RENDER_PARAMETERS_H

#include "game/base_types.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct FtSoftwareRenderParameters {
    void **command_list;                /* 0x00498710, commandes à tracer (liste terminée par 0) */
    uint8_t *workspace_a;               /* 0x00498714, image où tracer */
    uint8_t *workspace_b;               /* 0x00498718 */
    uint8_t *level_shadow_data;         /* 0x0049871C, table d'ombrage */
    int32_t viewport_left;              /* 0x00498720 */
    int32_t viewport_top;               /* 0x00498724 */
    int32_t viewport_right;             /* 0x00498728 */
    int32_t viewport_bottom;            /* 0x0049872C */
} FtSoftwareRenderParameters;

extern FtSoftwareRenderParameters g_software_render_parameters;

#ifdef __cplusplus
}
#endif

#endif /* FT_SOFTWARE_RENDER_PARAMETERS_H */
