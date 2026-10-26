/**
 * @file software_rasterizer_command_list.c
 * @brief Distributeur des listes de commandes du rastériseur, en C (étape 8.2).
 *
 * Il remplace l'appel direct du distributeur assembleur par 0x004380D0 et 0x0040C5F0 ; harnais exact.
 */
#include "render/software/raster/software_rasterizer_command_list.h"
#include "game/data/kernel_workspaces.h"

#include "render/ft_render_primitives.h"
#include "render/software/ft_render_flat.h"

#include <float.h>
#include <stdint.h>

#if defined(_M_IX86)
extern int ft_raster_dispatch_commands(void);

/* Passe une liste au distributeur assembleur (ESI = liste ; il garde tous les registres). */
static int dispatch_with_kernel(const FtRenderCommandList *list)
{
    int result;

    __asm {
        push esi
        push edi
        mov esi, list
        call ft_raster_dispatch_commands
        mov result, eax
        pop edi
        pop esi
    }
    return result;
}
#else
/* 64 bits (étape 8.6, en cours) : pas de distributeur assembleur ; les types sans version en C ne
 * sont pas tracés. */
static int dispatch_with_kernel(const FtRenderCommandList *list)
{
    ft_raster_set_list_clip(list->clip_min_x, list->clip_min_y, list->clip_max_x, list->clip_max_y);
    return 0;
}
#endif

/** Trace une liste de commandes ; avec skip_scene_commands, seules les commandes de remplissage. */
static int draw_command_list(const void *list_address, int skip_scene_commands)
{
    const FtRenderCommandList *list = (const FtRenderCommandList *)list_address;
    const uint32_t *const *command;
    const uint32_t *single[2];
    FtRenderCommandList single_list;
    FtRenderFlatTarget target;

    /* Liste vide d'abord : le distributeur d'origine pose ses variables (image, découpe) que
     * d'autres routines lisent ensuite. */
    single_list = *list;
    single[0] = 0;
    single[1] = 0;
    single_list.commands = single;
    dispatch_with_kernel(&single_list);

    target.pixels = list->framebuffer;
    target.pitch = g_raster_framebuffer_pitch;
    target.clip_min_x = list->clip_min_x;
    target.clip_min_y = list->clip_min_y;
    target.clip_max_x = list->clip_max_x;
    target.clip_max_y = list->clip_max_y;
    for (command = list->commands; *command != 0; ++command) {
        const uint32_t *record = *command;

        switch (record[0]) {
        case FT_RENDER_COMMAND_FILL: {
            const FtRenderCommandFill *fill = (const FtRenderCommandFill *)record;

            ft_render_fill_clip_rectangle(&target, ft_render_fill_shade_color(list->shade_table, fill->shade_row,
                                                                              fill->shade_column_fixed8));
            break;
        }
        case FT_RENDER_COMMAND_FLAT_TRIANGLE: {
            const FtRenderCommandFlatTriangle *triangle = (const FtRenderCommandFlatTriangle *)record;
            int32_t xy[6];
            int vertex;

            if (skip_scene_commands) {
                break;
            }
            for (vertex = 0; vertex < 3; ++vertex) {
                xy[vertex * 2] = triangle->vertices[vertex].position.x_fixed8;
                xy[vertex * 2 + 1] = triangle->vertices[vertex].position.y_fixed8;
            }
            ft_render_draw_flat_triangle(&target, xy,
                                         ft_render_flat_shade_color(list->shade_table, triangle->shade_row,
                                                                    triangle->shade_column));
            break;
        }
        default:
            if (skip_scene_commands && record[0] <= 22) {
                break;
            }
            /* Autres types : une commande à la fois par le distributeur d'origine (qui rend -1
             * sur un type inconnu). */
            single[0] = record;
            if (dispatch_with_kernel(&single_list) != 0) {
                return -1;
            }
            break;
        }
    }
    return 0;
}

/**
 * Trace une liste de commandes (FtRenderCommandList : commandes, image, table d'ombrage,
 * découpe). Avec skip_scene_commands, seules les commandes de remplissage (type 0, le fond) sont
 * tracées : la carte graphique trace le reste de la scène en 3D.
 * Rend 0, ou -1 sur un type de commande inconnu (comme l'original, qui s'arrête là).
 */
int ft_raster_draw_command_list(const void *list_address, int skip_scene_commands)
{
    int result = draw_command_list(list_address, skip_scene_commands);

    /* Recomp (étape 8.3) : le tracé des triangles en perspective (0x0045390C) réinitialise le x87
     * (fninit) et le laisse en précision étendue (64 bits de mantisse) ; en 1997, toute la suite
     * du jeu, physique comprise, calculait ensuite ainsi, et le dernier bit de ses résultats
     * dépendait du code du compilateur (valeur gardée en registre ou relue en mémoire). La
     * précision double est rétablie après chaque liste : calculs identiques quel que soit le code
     * généré, en mode d'origine comme en mode 3D (où ce tracé ne passe plus) et en 64 bits (SSE). */
    _controlfp(_PC_53, _MCW_PC);
    return result;
}
