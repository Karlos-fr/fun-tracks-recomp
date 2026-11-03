/**
 * @file software_rasterizer_command_list.c
 * @brief Distributeur des listes de commandes du rastériseur, en C (étapes 8.2 et 8.6).
 *
 * Il remplace l'appel direct du distributeur assembleur par 0x004380D0 et 0x0040C5F0 ; harnais exact.
 *
 * Vérification (32 bits) : avec la variable d'environnement FT_RASTER_VERIFY (chemin d'un
 * journal), chaque commande d'un type porté en C est aussi tracée par le noyau assembleur
 * d'origine ; les deux images sont comparées et chaque écart est noté dans le journal avec la
 * commande. L'image de l'assembleur est gardée : le harnais reste exact pendant la vérification.
 */
#include "render/software/raster/software_rasterizer_command_list.h"
#include "game/data/kernel_workspaces.h"

#include "render/ft_render.h"
#include "render/ft_render_primitives.h"
#include "render/ft_render_resources.h"
#include "render/software/ft_render_flat.h"
#include "render/software/ft_render_gouraud.h"
#include "render/software/ft_render_line.h"
#include "render/software/ft_render_textured.h"
#include "render/software/ft_render_tint.h"
#include "render/software/raster/software_triangle_rasterizer.h"

#include <float.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

/* Rétablit la double précision du coprocesseur x87 (Windows 32 bits) ; sans objet ailleurs, où
 * les calculs flottants passent par SSE2 ou par les registres ARM. */
#if defined(_MSC_VER) && defined(_M_IX86)
#define FT_RESTORE_DOUBLE_PRECISION() _controlfp(_PC_53, _MCW_PC)
#else
#define FT_RESTORE_DOUBLE_PRECISION() ((void)0)
#endif
#include <string.h>

/**
 * @brief Recomp : en mode 3D, marque dans le calque d'interface les pixels qu'une commande
 * d'interface vient d'écrire, en la traçant une seconde fois, avec la même découpe, dans le masque
 * de couverture. Les sprites et triangles texturés de l'interface vont au moteur GPU ; restent les
 * aplats (remplissage, triangle d'une couleur).
 * @param target Image et découpe où la commande vient d'être tracée.
 * @param record Commande tracée (premier mot : son type).
 */
static void cover_command(const FtRenderFlatTarget *target, const uint32_t *record)
{
    FtRenderFlatTarget coverage = *target;
    unsigned char value;
    int32_t xy[6];
    int vertex;

    coverage.pixels = ft_render_interface_coverage(target->pixels, target->pitch, &value);
    if (coverage.pixels == NULL) {
        return;
    }
    if (record[0] == FT_RENDER_COMMAND_FILL) {
        ft_render_fill_clip_rectangle(&coverage, value);
    } else if (record[0] == FT_RENDER_COMMAND_FLAT_TRIANGLE) {
        const FtRenderCommandFlatTriangle *triangle = (const FtRenderCommandFlatTriangle *)record;

        for (vertex = 0; vertex < 3; ++vertex) {
            xy[vertex * 2] = triangle->vertices[vertex].position.x_fixed8;
            xy[vertex * 2 + 1] = triangle->vertices[vertex].position.y_fixed8;
        }
        ft_render_draw_flat_triangle(&coverage, xy, value);
    }
}

#if defined(_M_IX86)
extern int ft_raster_dispatch_commands(void);

/**
 * @brief Passe une liste au distributeur assembleur (ESI = liste ; il garde tous les registres).
 * @param list Liste de commandes.
 * @return Le résultat du distributeur : 0, ou -1 sur un type inconnu.
 */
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
/**
 * @brief 64 bits (étape 8.6, en cours) : pas de distributeur assembleur ; les types sans version en C ne sont
 *        pas tracés.
 * @param list Liste de commandes : seule sa découpe est posée.
 * @return 0.
 */
static int dispatch_with_kernel(const FtRenderCommandList *list)
{
    ft_raster_set_list_clip(list->clip_min_x, list->clip_min_y, list->clip_max_x, list->clip_max_y);
    return 0;
}
#endif

/**
 * @brief Table de mélange d'un trait de type 13 : la commande n'en garde que 32 bits d'adresse. En 32
 *        bits, c'est l'adresse ; en 64 bits, la table de couleurs déclarée qui a ces 32 bits bas.
 * @param word Mot de la commande.
 * @return La table, ou NULL si aucune table déclarée ne correspond.
 */
static const uint8_t *line_blend_table(uint32_t word)
{
#if UINTPTR_MAX == 0xFFFFFFFFu
    return (const uint8_t *)(uintptr_t)word;
#else
    return ft_render_resource_from_word(FT_RENDER_RESOURCE_COLOR_TABLE, word);
#endif
}

/**
 * @brief Trace une commande dont le type a une version en C.
 * @param list Liste de la commande.
 * @param target Image et découpe.
 * @param record Commande.
 * @return 1 si la commande est tracée, 0 si son type n'a pas de version en C.
 */
static int draw_command_in_c(const FtRenderCommandList *list, const FtRenderFlatTarget *target,
                             const uint32_t *record)
{
    int32_t xy[6];
    int vertex;

    switch (record[0]) {
    case FT_RENDER_COMMAND_SHADE_PIXEL:
        ft_render_draw_shade_pixel(target, (const FtRenderCommandShadePixel *)record, list->shade_table);
        return 1;
    case FT_RENDER_COMMAND_FLAT_LINE:
    case FT_RENDER_COMMAND_SHADED_LINE:
    case FT_RENDER_COMMAND_BLENDED_LINE: {
        const FtRenderCommandLine *line = (const FtRenderCommandLine *)record;

        ft_render_draw_line(target, line, list->shade_table,
                            record[0] == FT_RENDER_COMMAND_BLENDED_LINE ? line_blend_table(line->value) : NULL);
        return 1;
    }
    case FT_RENDER_COMMAND_SHADED_TRIANGLE:
        ft_render_draw_shaded_triangle(target, (const FtRenderCommandShadedTriangle *)record, list->shade_table);
        return 1;
    case FT_RENDER_COMMAND_TINT_PIXEL: {
        const FtRenderCommandTintPixel *tint = (const FtRenderCommandTintPixel *)record;

        ft_render_tint_pixel(target, tint->point.x_fixed8, tint->point.y_fixed8, tint->tint_table, tint->tint_row);
        return 1;
    }
    case FT_RENDER_COMMAND_FLAT_TRIANGLE: {
        const FtRenderCommandFlatTriangle *triangle = (const FtRenderCommandFlatTriangle *)record;

        for (vertex = 0; vertex < 3; ++vertex) {
            xy[vertex * 2] = triangle->vertices[vertex].position.x_fixed8;
            xy[vertex * 2 + 1] = triangle->vertices[vertex].position.y_fixed8;
        }
        ft_render_draw_flat_triangle(target, xy,
                                     ft_render_flat_shade_color(list->shade_table, triangle->shade_row,
                                                                triangle->shade_column));
        return 1;
    }
    case FT_RENDER_COMMAND_TEXTURED_TRIANGLE: {
        const FtRenderCommandTexturedTriangle *triangle = (const FtRenderCommandTexturedTriangle *)record;

        for (vertex = 0; vertex < 3; ++vertex) {
            xy[vertex * 2] = triangle->vertices[vertex].x_fixed8;
            xy[vertex * 2 + 1] = triangle->vertices[vertex].y_fixed8;
        }
        ft_render_draw_textured_triangle(target, xy, &triangle->texture_coordinates->u0, triangle->texture_page);
        return 1;
    }
    case FT_RENDER_COMMAND_BLENDED_TRIANGLE: {
        const FtRenderCommandBlendedTriangle *triangle = (const FtRenderCommandBlendedTriangle *)record;

        for (vertex = 0; vertex < 3; ++vertex) {
            xy[vertex * 2] = triangle->vertices[vertex].x_fixed8;
            xy[vertex * 2 + 1] = triangle->vertices[vertex].y_fixed8;
        }
        ft_render_draw_blended_triangle(target, xy, &triangle->texture_coordinates->u0, triangle->texture_page,
                                        triangle->blend_table);
        return 1;
    }
    case FT_RENDER_COMMAND_SPRITE_QUAD: {
        const FtRenderCommandSpriteQuad *quad = (const FtRenderCommandSpriteQuad *)record;
        const FtRenderSpriteQuadSource *source = quad->source;

        ft_render_draw_sprite_quad(target, &source->half_delta_x, &source->texture_left, quad->matrix,
                                   quad->center_x_fixed8, quad->center_y_fixed8, source->texture_page,
                                   source->blend_table);
        return 1;
    }
    case FT_RENDER_COMMAND_MASKED_TEXTURED_TRIANGLE: {
        const FtRenderCommandTexturedTriangle *triangle = (const FtRenderCommandTexturedTriangle *)record;

        for (vertex = 0; vertex < 3; ++vertex) {
            xy[vertex * 2] = triangle->vertices[vertex].x_fixed8;
            xy[vertex * 2 + 1] = triangle->vertices[vertex].y_fixed8;
        }
        ft_render_draw_masked_textured_triangle(target, xy, &triangle->texture_coordinates->u0,
                                                triangle->texture_page);
        return 1;
    }
    case FT_RENDER_COMMAND_PERSPECTIVE_TRIANGLE: {
        const FtRenderCommandPerspectiveTriangle *triangle = (const FtRenderCommandPerspectiveTriangle *)record;

        ft_raster_draw_perspective_triangle(target, &triangle->vertices[0].x_fixed8, triangle->texture_page, NULL);
        return 1;
    }
    case FT_RENDER_COMMAND_BLENDED_PERSPECTIVE_TRIANGLE: {
        const FtRenderCommandBlendedPerspectiveTriangle *blended =
            (const FtRenderCommandBlendedPerspectiveTriangle *)record;

        ft_raster_draw_perspective_triangle(target, &blended->triangle.vertices[0].x_fixed8,
                                            blended->triangle.texture_page, blended->blend_table);
        return 1;
    }
    case FT_RENDER_COMMAND_TINT_TRIANGLE: {
        const FtRenderCommandTintTriangle *triangle = (const FtRenderCommandTintTriangle *)record;

        for (vertex = 0; vertex < 3; ++vertex) {
            xy[vertex * 2] = triangle->vertices[vertex].x_fixed8;
            xy[vertex * 2 + 1] = triangle->vertices[vertex].y_fixed8;
        }
        ft_render_tint_triangle(target, xy, triangle->tint_table, triangle->tint_row);
        return 1;
    }
    default:
        return 0;
    }
}

#if defined(_M_IX86)
/** Journal de la vérification (FT_RASTER_VERIFY). */
static FILE *s_verify_log;
/** 1 : vérification active ; 0 : inactive ; -1 : variable pas encore lue. */
static int s_verify_state = -1;
/** Commandes comparées et commandes avec écart, par type. */
static unsigned long s_verify_counts[32];
static unsigned long s_verify_mismatches[32];
/** Commandes vues par type, comparées ou non. */
static unsigned long s_verify_seen[32];
/** Table de mélange de la dernière commande de type 18 (pour la variante de type 21). */
static const uint8_t *s_verify_blend_table;

/** Chemin du bilan de la vérification (journal suivi de « .bilan »). */
static char s_verify_report_path[512];

/** Réécrit le bilan de la vérification (le jeu sort sans passer par atexit). */
static void verify_report(void)
{
    FILE *report = fopen(s_verify_report_path, "w");
    uint32_t type;

    if (report == NULL) {
        return;
    }
    for (type = 0; type < 32; ++type) {
        if (s_verify_counts[type] != 0) {
            fprintf(report, "type %u : %lu commandes, %lu avec écart\n", type, s_verify_counts[type],
                    s_verify_mismatches[type]);
        } else if (s_verify_seen[type] != 0) {
            fprintf(report, "type %u : %lu commandes, non comparées\n", type, s_verify_seen[type]);
        }
    }
    fclose(report);
}

/**
 * @brief Lit FT_RASTER_VERIFY une fois.
 * @return 1 si la vérification est active.
 */
static int verify_enabled(void)
{
    if (s_verify_state < 0) {
        const char *path = getenv("FT_RASTER_VERIFY");

        s_verify_state = 0;
        if (path != NULL && path[0] != '\0') {
            s_verify_log = fopen(path, "w");
            if (s_verify_log != NULL) {
                s_verify_state = 1;
                snprintf(s_verify_report_path, sizeof(s_verify_report_path), "%s.bilan", path);
            }
        }
    }
    return s_verify_state;
}

/**
 * @brief Trace une commande en C dans l'image puis la remet, la trace par l'assembleur, et note dans le
 *        journal un écart dans le rectangle de découpe.
 * @param list Liste de la commande.
 * @param single_list Liste d'une seule commande, pour l'assembleur.
 * @param single Commandes de single_list.
 * @param target Image et découpe.
 * @param record Commande.
 * @return Le résultat de l'assembleur.
 */
static int verify_command(const FtRenderCommandList *list, const FtRenderCommandList *single_list,
                          const uint32_t **single, const FtRenderFlatTarget *target, const uint32_t *record)
{
    static uint8_t *saved;
    static uint8_t *drawn;
    static size_t capacity;
    size_t first = (size_t)target->clip_min_y * (size_t)target->pitch;
    size_t size = (size_t)(target->clip_max_y - target->clip_min_y + 1) * (size_t)target->pitch;
    uint32_t type = record[0] & 31u;
    int result;
    size_t index;

    if (size > capacity) {
        free(saved);
        free(drawn);
        saved = (uint8_t *)malloc(size);
        drawn = (uint8_t *)malloc(size);
        capacity = size;
    }
    /* Le noyau d'origine du type 20 laisse le coprocesseur en précision étendue : les deux tracés
     * partent ici de la double précision, celle du C. */
    FT_RESTORE_DOUBLE_PRECISION();
    memcpy(saved, target->pixels + first, size);
    draw_command_in_c(list, target, record);
    memcpy(drawn, target->pixels + first, size);
    memcpy(target->pixels + first, saved, size);
    single[0] = record;
    FT_RESTORE_DOUBLE_PRECISION();
    result = dispatch_with_kernel(single_list);
    FT_RESTORE_DOUBLE_PRECISION();
    ++s_verify_counts[type];
    for (index = 0; index < size; ++index) {
        if (drawn[index] != target->pixels[first + index]) {
            int word;

            if (s_verify_mismatches[type]++ < 50) {
                fprintf(s_verify_log, "type %u : écart en (%d, %d), C %u, assembleur %u ; commande", record[0],
                        (int)(index % (size_t)target->pitch), target->clip_min_y + (int)(index / (size_t)target->pitch),
                        drawn[index], target->pixels[first + index]);
                for (word = 0; word < 24; ++word) {
                    fprintf(s_verify_log, " %08X", record[word]);
                }
                fprintf(s_verify_log, "\n");
                fflush(s_verify_log);
            }
            break;
        }
    }
    return result;
}

/**
 * @brief Types que le harnais ne rencontre pas : chaque type 17 est aussi comparé en type 22, chaque type
 *        20 en type 21, chaque type 13 en types 11 et 12, chaque type 2 en type 1 et chaque type 15 en
 *        type 16 (ombres tirées des sommets), sur une copie de la commande ; l'image est remise ensuite.
 * @param list Liste de la commande.
 * @param single_list Liste d'une seule commande, pour l'assembleur.
 * @param single Commandes de single_list.
 * @param target Image et découpe.
 * @param record Commande.
 */
static void verify_variants(const FtRenderCommandList *list, const FtRenderCommandList *single_list,
                            const uint32_t **single, const FtRenderFlatTarget *target, const uint32_t *record)
{
    static uint8_t *before;
    static size_t capacity;
    size_t first = (size_t)target->clip_min_y * (size_t)target->pitch;
    size_t size = (size_t)(target->clip_max_y - target->clip_min_y + 1) * (size_t)target->pitch;

    if (record[0] == FT_RENDER_COMMAND_BLENDED_TRIANGLE) {
        s_verify_blend_table = ((const FtRenderCommandBlendedTriangle *)record)->blend_table;
        return;
    }
    if (size > capacity) {
        free(before);
        before = (uint8_t *)malloc(size);
        capacity = size;
    }
    memcpy(before, target->pixels + first, size);
    if (record[0] == FT_RENDER_COMMAND_TEXTURED_TRIANGLE) {
        FtRenderCommandTexturedTriangle masked = *(const FtRenderCommandTexturedTriangle *)record;

        masked.type = FT_RENDER_COMMAND_MASKED_TEXTURED_TRIANGLE;
        verify_command(list, single_list, single, target, (const uint32_t *)&masked);
    } else if (record[0] == FT_RENDER_COMMAND_PERSPECTIVE_TRIANGLE && s_verify_blend_table != NULL) {
        FtRenderCommandBlendedPerspectiveTriangle blended;

        blended.triangle = *(const FtRenderCommandPerspectiveTriangle *)record;
        blended.triangle.type = FT_RENDER_COMMAND_BLENDED_PERSPECTIVE_TRIANGLE;
        blended.blend_table = s_verify_blend_table;
        verify_command(list, single_list, single, target, (const uint32_t *)&blended);
    } else if (record[0] == FT_RENDER_COMMAND_BLENDED_LINE) {
        FtRenderCommandLine line = *(const FtRenderCommandLine *)record;

        /* Ligne de la table d'ombrage et ombres variées, tirées des extrémités. */
        line.value = (uint32_t)(line.ends[0].position.x_fixed8 >> 8) & 0xFFu;
        line.shade_start = (line.ends[0].position.y_fixed8 * 7) & 0xFFFF;
        line.shade_end = (line.ends[1].position.x_fixed8 * 5) & 0xFFFF;
        line.type = FT_RENDER_COMMAND_FLAT_LINE;
        verify_command(list, single_list, single, target, (const uint32_t *)&line);
        line.type = FT_RENDER_COMMAND_SHADED_LINE;
        verify_command(list, single_list, single, target, (const uint32_t *)&line);
    } else if (record[0] == FT_RENDER_COMMAND_TINT_PIXEL) {
        const FtRenderCommandTintPixel *tint = (const FtRenderCommandTintPixel *)record;
        FtRenderCommandShadePixel pixel;

        pixel.type = FT_RENDER_COMMAND_SHADE_PIXEL;
        pixel.point = tint->point;
        pixel.unused = 0;
        pixel.shade_row = tint->tint_row;
        pixel.shade_column = (uint32_t)tint->point.x_fixed8;
        verify_command(list, single_list, single, target, (const uint32_t *)&pixel);
    } else if (record[0] == FT_RENDER_COMMAND_FLAT_TRIANGLE) {
        const FtRenderCommandFlatTriangle *flat = (const FtRenderCommandFlatTriangle *)record;
        FtRenderCommandShadedTriangle shaded;
        int vertex;

        shaded.type = FT_RENDER_COMMAND_SHADED_TRIANGLE;
        for (vertex = 0; vertex < 3; ++vertex) {
            shaded.vertices[vertex].position = flat->vertices[vertex].position;
            shaded.vertices[vertex].unused = 0;
            shaded.vertices[vertex].shade = ((flat->vertices[vertex].position.x_fixed8 >> 8) * 97 +
                                             (flat->vertices[vertex].position.y_fixed8 >> 8) * 31 + vertex * 4000) &
                                            0xFFFF;
        }
        shaded.shade_row = flat->shade_row;
        verify_command(list, single_list, single, target, (const uint32_t *)&shaded);
    }
    memcpy(target->pixels + first, before, size);
}
#endif

/**
 * @brief Trace une liste de commandes.
 * @param list_address Liste (FtRenderCommandList).
 * @param skip_scene_commands Non nul : seules les commandes de remplissage sont tracées.
 * @return 0, ou -1 sur un type de commande inconnu.
 */
static int draw_command_list(const void *list_address, int skip_scene_commands)
{
    const FtRenderCommandList *list = (const FtRenderCommandList *)list_address;
    const uint32_t *const *command;
    const uint32_t *single[2];
    FtRenderCommandList single_list;
    FtRenderFlatTarget target;
    int verified = 0;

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
#if defined(_M_IX86)
    /* La table d'une liste précédente peut avoir été libérée. */
    s_verify_blend_table = NULL;
#endif
    for (command = list->commands; *command != 0; ++command) {
        const uint32_t *record = *command;

        if (record[0] == FT_RENDER_COMMAND_FILL) {
            const FtRenderCommandFill *fill = (const FtRenderCommandFill *)record;

            ft_render_fill_clip_rectangle(&target, ft_render_fill_shade_color(list->shade_table, fill->shade_row,
                                                                              fill->shade_column_fixed8));
            if (!skip_scene_commands) {
                cover_command(&target, record);
            }
            continue;
        }
        if (skip_scene_commands && record[0] <= 22) {
            continue;
        }
#if defined(_M_IX86)
        if (verify_enabled()) {
            ++s_verify_seen[record[0] & 31u];
            verified = 1;
        }
        /* Types portés en 8.6, comparés à l'assembleur sur demande. */
        if ((record[0] == FT_RENDER_COMMAND_SHADE_PIXEL || record[0] == FT_RENDER_COMMAND_FLAT_LINE ||
             record[0] == FT_RENDER_COMMAND_SHADED_LINE || record[0] == FT_RENDER_COMMAND_BLENDED_LINE ||
             record[0] == FT_RENDER_COMMAND_SHADED_TRIANGLE || record[0] == FT_RENDER_COMMAND_FLAT_TRIANGLE ||
             record[0] == FT_RENDER_COMMAND_TINT_PIXEL || record[0] == FT_RENDER_COMMAND_TINT_TRIANGLE ||
             record[0] == FT_RENDER_COMMAND_TEXTURED_TRIANGLE || record[0] == FT_RENDER_COMMAND_BLENDED_TRIANGLE ||
             record[0] == FT_RENDER_COMMAND_SPRITE_QUAD || record[0] == FT_RENDER_COMMAND_PERSPECTIVE_TRIANGLE ||
             record[0] == FT_RENDER_COMMAND_BLENDED_PERSPECTIVE_TRIANGLE ||
             record[0] == FT_RENDER_COMMAND_MASKED_TEXTURED_TRIANGLE) &&
            verify_enabled()) {
            verify_variants(list, &single_list, single, &target, record);
            if (verify_command(list, &single_list, single, &target, record) != 0) {
                return -1;
            }
            verified = 1;
            continue;
        }
#endif
        if (draw_command_in_c(list, &target, record)) {
            cover_command(&target, record);
            continue;
        }
        /* Autres types : une commande à la fois par le distributeur d'origine (qui rend -1 sur un
         * type inconnu). */
        single[0] = record;
        if (dispatch_with_kernel(&single_list) != 0) {
            return -1;
        }
    }
#if defined(_M_IX86)
    if (verified) {
        verify_report();
    }
#else
    (void)verified;
#endif
    return 0;
}

/**
 * @brief Trace une liste de commandes (FtRenderCommandList : commandes, image, table d'ombrage, découpe)
 *        (voir software_rasterizer_command_list.h).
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
    FT_RESTORE_DOUBLE_PRECISION();
    return result;
}
