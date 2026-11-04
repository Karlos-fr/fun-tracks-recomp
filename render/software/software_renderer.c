/**
 * @file software_renderer.c
 * @brief Rendu logiciel : état, vue, envoi et tracé des ressources (0x00456F90-0x00457546).
 */
/*
 * Software renderer callback registration, configuration and submission.
 *
 * Probable original compilation unit: 0x00456F90-0x00457547
 * Compiler profile: MSVC 4.2 /O2
 */
#include <math.h>
#include "platform/ft_math.h"
#include <stddef.h>

#include "render/software/software_renderer.h"
#include "render/software/ft_render_sprite.h"
#include "render/ft_render.h"
#include "render/ft_render_scene.h"

/**
 * @brief Recomp (étape 10) : en mode 3D, l'interface copiée après le décor (textes, compteurs, jauges) va au
 *        moteur GPU, qui la pose sur la scène avec la position, la découpe et la table de mélange du noyau de
 *        copie (0x00465CE5, ou 0x00468DA0 pour un sprite tourné).
 * @param target Image visée et sa découpe.
 * @param x_fixed8 Abscisse, en 256e de pixel.
 * @param y_fixed8 Ordonnée, en 256e de pixel.
 * @param source Image du sprite.
 * @param matrix Matrice de rotation et d'échelle (16.16), ou NULL pour un sprite droit.
 * @param is_menu Non nul pour un sprite tracé dans une image des menus : il attend sa recopie dans
 *        l'image affichée (ft_render_add_menu_sprite), ses coordonnées partant de son coin haut gauche.
 */
static void queue_interface_sprite(const FtRenderSpriteTarget *target, int32_t x_fixed8, int32_t y_fixed8,
                                   const FtRenderSpriteSource *source, const int32_t *matrix, int is_menu)
{
    FtRenderSceneSprite sprite;
    /* L'image visée peut commencer plus bas et plus à droite que l'image du monde (bande du jeu dans la
     * grande image des menus) : le sprite se décale d'autant. */
    int column = 0;
    int row = 0;
    int corner;

    sprite.page = (const unsigned char *)((uintptr_t)source->page & ~(uintptr_t)0xFFFF);
    sprite.table = (const unsigned char *)((uintptr_t)source->blend_table & ~(uintptr_t)0xFFFF);
    sprite.image = -1;
    sprite.image_width = 0.0f;
    sprite.image_height = 0.0f;
    sprite.color = -1;
    if (!is_menu) {
        ft_render_interface_sprite_origin(target->pixels, &column, &row);
    }
    sprite.clip.left = target->left + column;
    sprite.clip.top = target->top + row;
    sprite.clip.right = target->right - 1 + column;
    sprite.clip.bottom = target->bottom - 1 + row;
    if (matrix == NULL) {
        /* Comme le noyau : coin haut gauche entier, largeur et hauteur en texels entiers. */
        int32_t x = (int32_t)((uint32_t)x_fixed8 - (uint32_t)source->hotspot_x_fixed8) >> 8;
        int32_t y = (int32_t)((uint32_t)y_fixed8 - (uint32_t)source->hotspot_y_fixed8) >> 8;
        int32_t width = (source->right_fixed8 >> 8) - (source->left_fixed8 >> 8);
        int32_t height = (source->bottom_fixed8 >> 8) - (source->top_fixed8 >> 8);
        float u = (float)((source->left_fixed8 >> 8) & 0xFF);
        float v = (float)((source->top_fixed8 >> 8) & 0xFF);

        if (width <= 0 || height <= 0) {
            return;
        }
        for (corner = 0; corner < 4; ++corner) {
            int right = corner & 1;
            int bottom = corner >> 1;

            sprite.x[corner] = (float)(x + (right ? width : 0));
            sprite.y[corner] = (float)(y + (bottom ? height : 0));
            sprite.u[corner] = u + (float)(right ? width : 0);
            sprite.v[corner] = v + (float)(bottom ? height : 0);
        }
    } else {
        /* Comme le noyau des sprites tournés : coins par la matrice (en 65536e) depuis le point
         * d'accroche, bord droit et bas rentrés d'un seizième de texel. */
        double m0 = (double)matrix[0] / 65536.0;
        double m1 = (double)matrix[1] / 65536.0;
        double m2 = (double)matrix[2] / 65536.0;
        double m3 = (double)matrix[3] / 65536.0;
        double hotspot_x = (double)source->hotspot_x_fixed8 / 256.0;
        double hotspot_y = (double)source->hotspot_y_fixed8 / 256.0;
        double width = (double)(source->right_fixed8 - 16 - source->left_fixed8) / 256.0;
        double height = (double)(source->bottom_fixed8 - 16 - source->top_fixed8) / 256.0;
        double origin_x = (double)x_fixed8 / 256.0 - hotspot_x * m0 - hotspot_y * m2;
        double origin_y = (double)y_fixed8 / 256.0 - hotspot_x * m1 - hotspot_y * m3;

        for (corner = 0; corner < 4; ++corner) {
            double right = (double)(corner & 1);
            double bottom = (double)(corner >> 1);

            sprite.x[corner] = (float)(origin_x + right * width * m0 + bottom * height * m2);
            sprite.y[corner] = (float)(origin_y + right * width * m1 + bottom * height * m3);
            sprite.u[corner] = (float)((double)source->left_fixed8 / 256.0 + right * width);
            sprite.v[corner] = (float)((double)source->top_fixed8 / 256.0 + bottom * height);
        }
    }
    if (is_menu) {
        /* Point de départ : le coin haut gauche du sprite, qui suit les recopies de l'image. */
        int left = (int)floorf(fminf(fminf(sprite.x[0], sprite.x[1]), fminf(sprite.x[2], sprite.x[3])));
        int top = (int)floorf(fminf(fminf(sprite.y[0], sprite.y[1]), fminf(sprite.y[2], sprite.y[3])));

        column = -left;
        row = -top;
        sprite.clip.left += column;
        sprite.clip.right += column;
        sprite.clip.top += row;
        sprite.clip.bottom += row;
        for (corner = 0; corner < 4; ++corner) {
            sprite.x[corner] += (float)column;
            sprite.y[corner] += (float)row;
        }
        ft_render_add_menu_sprite(&sprite, target->pixels + (ptrdiff_t)top * target->pitch + left, target->pitch);
        return;
    }
    for (corner = 0; corner < 4; ++corner) {
        sprite.x[corner] += (float)column;
        sprite.y[corner] += (float)row;
    }
    ft_render_scene_add_sprite(&sprite);
}

/* Origine : 0x00456F90 RegisterSoftwareRendererCallbacks. */
/* Recomp (étape 8.3) : la table d'appels du rendu logiciel n'est plus remplie (graphics_dispatch.c
 * appelle les routines directement) ; restent les préparations. */
/**
 * @brief Recomp (étape 8.3) : la table d'appels du rendu logiciel n'est plus remplie (graphics_dispatch.c
 *        appelle les routines directement) (voir software_renderer.h).
 */
int32_t ft_render_register_software_renderer_callbacks(void)
{
    ft_render_initialize_software_renderer_resource_handle_pool();
    return 1;
}

/* Origine : 0x00457050 SoftwareRendererCallback00. */
/** @brief Rappel vide du rendu logiciel (voir software_renderer.h). */
int32_t ft_render_software_renderer_callback00(void) { return 1; }

/* Origine : 0x00457060 SoftwareRendererCallback04. */
/** @brief Rappel vide du rendu logiciel (voir software_renderer.h). */
int32_t ft_render_software_renderer_callback04(void) { return 1; }


/* Origine : 0x00457090 ConfigureSoftwareRendererState. */
/** @brief Pose l'image, son pas, ses dimensions et ses bits par pixel (voir software_renderer.h). */
int32_t ft_render_configure_software_renderer_state(
    uint8_t *buffer, uint32_t pitch, uint32_t width,
    uint32_t height, uint32_t bits_per_pixel)
{
    g_software_renderer_buffer = buffer;
    g_software_renderer_pitch = pitch;
    g_software_renderer_width = width;
    g_software_renderer_height = height;
    g_software_renderer_bits_per_pixel = bits_per_pixel;

    g_software_renderer_viewport_left = 0;
    g_software_renderer_viewport_left_fixed8 = 0;
    g_software_renderer_viewport_top = 0;
    g_software_renderer_viewport_top_fixed8 = 0;
    g_software_renderer_viewport_right = width;
    g_software_renderer_viewport_right_fixed8 = width << 8;
    g_software_renderer_viewport_bottom = height;
    g_software_renderer_viewport_bottom_fixed8 = height << 8;

    g_render_mirror_viewport_left = 0;
    g_render_mirror_viewport_top = 0;
    g_render_mirror_viewport_right = width;
    g_render_mirror_viewport_bottom = height;
    g_render_mirror_viewport_left_fixed8 = 0;
    g_render_mirror_viewport_top_fixed8 = 0;
    g_render_mirror_viewport_right_fixed8 = g_software_renderer_viewport_right_fixed8;
    g_render_mirror_viewport_bottom_fixed8 = g_software_renderer_viewport_bottom_fixed8;
    g_render_mirror_buffer = buffer;
    g_render_mirror_pitch = pitch;
    g_render_mirror_height = height;
    return 1;
}


/* Origine : 0x00457150 SetSoftwareRendererViewport. */
/** @brief Pose la vue, bornée à l'image (voir software_renderer.h). */
int32_t ft_render_set_software_renderer_viewport(int32_t left, int32_t top, int32_t right, int32_t bottom)
{
    if (left < 0 || top < 0 || right <= left || bottom <= top ||
        right > (int32_t)g_software_renderer_width ||
        bottom > ((int32_t)g_software_renderer_height &&
                  !(int32_t)g_software_renderer_height ?
                  0 : (int32_t)g_software_renderer_height)) {
        return 0;
    }

    g_software_renderer_viewport_left = left;
    g_software_renderer_viewport_left_fixed8 = (uint32_t)left << 8;
    g_software_renderer_viewport_top = top;
    g_software_renderer_viewport_top_fixed8 = (uint32_t)top << 8;
    g_software_renderer_viewport_right = right;
    g_software_renderer_viewport_right_fixed8 = (uint32_t)right << 8;
    g_software_renderer_viewport_bottom = bottom;
    g_software_renderer_viewport_bottom_fixed8 = (uint32_t)bottom << 8;

    g_render_mirror_viewport_left = left;
    g_render_mirror_viewport_top = top;
    g_render_mirror_viewport_right = right;
    g_render_mirror_viewport_bottom = bottom;
    g_render_mirror_viewport_left_fixed8 = g_software_renderer_viewport_left_fixed8;
    g_render_mirror_viewport_top_fixed8 = g_software_renderer_viewport_top_fixed8;
    g_render_mirror_viewport_right_fixed8 = g_software_renderer_viewport_right_fixed8;
    g_render_mirror_viewport_bottom_fixed8 = g_software_renderer_viewport_bottom_fixed8;
    return 1;
}

/* Origine : 0x004572E0 SubmitSoftwareRendererResource. */
/**
 * @brief Trace une ressource à une position, avec une transformation facultative
 *        (voir software_renderer.h).
 */
int32_t ft_render_submit_software_renderer_resource(
    const FtSoftwareRendererResourceHandle *resource, const int32_t *position,
    const FtSoftwareRendererTransform *transform)
{
    double angle;
    int32_t fixed_scale;
    int32_t cosine;

    g_software_renderer_submission_scratch.position = position;
    g_software_renderer_submission_scratch.transform = 0;
    g_software_renderer_submission_scratch.resource = resource;
    if (transform != 0) {
        fixed_scale = (int32_t)(transform->scale_00 * g_software_renderer_fixed_transform_scale);
        angle = transform->angle_04;
        cosine = (int32_t)(ft_cos(angle) * fixed_scale);
        g_software_renderer_fixed_transform.cosine_00 = cosine;
        g_software_renderer_fixed_transform.sine_04 = (int32_t)(ft_sin(angle) * fixed_scale);
        g_software_renderer_fixed_transform.sine_08 = g_software_renderer_fixed_transform.sine_04;
        g_software_renderer_submission_scratch.transform = &g_software_renderer_fixed_transform;
        g_software_renderer_fixed_transform.cosine_0c = cosine;
    }
    g_software_renderer_current_list_entry = &g_software_renderer_submission_scratch;
    ft_render_rasterize_current_software_renderer_resource();
    return 1;
}

/* Origine : 0x004574A0 RasterizeCurrentSoftwareRendererResource. */
/** Trace la ressource en cours. */
void ft_render_rasterize_current_software_renderer_resource(void)
{
    struct FtSoftwareRendererPosition {
        int32_t x;
        int32_t y;
    } position;
    FtRendererResourceDescriptor descriptor;
    const FtSoftwareRendererSubmissionEntry *entry;
    const FtSoftwareRendererResourceHandle *resource;
    /* Adresse des pixels dans leur page d'images (alignée sur 64 Kio) : l'octet bas donne la
     * colonne, l'octet suivant la ligne. */
    uintptr_t source_address;

    entry = g_software_renderer_current_list_entry;
    g_software_renderer_blit_command.position_04 = entry->position;
    g_software_renderer_blit_command.transform_0c = entry->transform;

    resource = entry->resource;
    ft_render_copy_renderer_resource_descriptor_by_index(&descriptor, (int32_t)resource->resource_id);

    position.x = resource->origin_x;
    g_software_renderer_blit_parameters.destination_x_00 = position.x;
    position.y = resource->origin_y;
    g_software_renderer_blit_parameters.destination_y_04 = position.y;
    source_address = (uintptr_t)descriptor.data;
    g_software_renderer_blit_parameters.source_left_fixed8_08 = (int32_t)((source_address & 0xffu) << 8);
    g_software_renderer_blit_parameters.source_top_fixed8_0c = (int32_t)(source_address & 0xff00u);
    g_software_renderer_blit_parameters.source_right_fixed8_10 =
        (descriptor.row_bytes << 8) + g_software_renderer_blit_parameters.source_left_fixed8_08;
    g_software_renderer_blit_parameters.source_bottom_fixed8_14 =
        (descriptor.row_count << 8) + g_software_renderer_blit_parameters.source_top_fixed8_0c;
    g_software_renderer_blit_parameters.source_page_18 = (const uint8_t *)(source_address & ~(uintptr_t)0xffff);
    g_software_renderer_blit_parameters.color_lookup_1c = g_render_active_color_lookup_table;

    /* Recomp (étape 8.2) : la copie est en C (render/software), vérifiée contre le noyau
     * 0x00465CE5 et, pour les sprites tournés, contre la chaîne 0x00468DA0 par tests/units. */
    {
        FtRenderSpriteTarget target;
        FtRenderSpriteSource source;
        const int32_t *sprite_position = g_software_renderer_blit_command.position_04;
        /* Les quatre mots de la rotation, dans l'ordre du noyau d'origine. */
        const int32_t *matrix = (const int32_t *)g_software_renderer_blit_command.transform_0c;

        target.pixels = g_render_mirror_buffer;
        target.pitch = (int32_t)g_render_mirror_pitch;
        target.left = g_render_mirror_viewport_left;
        target.top = g_render_mirror_viewport_top;
        target.right = g_render_mirror_viewport_right;
        target.bottom = g_render_mirror_viewport_bottom;
        source.hotspot_x_fixed8 = g_software_renderer_blit_parameters.destination_x_00;
        source.hotspot_y_fixed8 = g_software_renderer_blit_parameters.destination_y_04;
        source.left_fixed8 = g_software_renderer_blit_parameters.source_left_fixed8_08;
        source.top_fixed8 = g_software_renderer_blit_parameters.source_top_fixed8_0c;
        source.right_fixed8 = g_software_renderer_blit_parameters.source_right_fixed8_10;
        source.bottom_fixed8 = g_software_renderer_blit_parameters.source_bottom_fixed8_14;
        source.page = g_software_renderer_blit_parameters.source_page_18;
        source.blend_table = g_software_renderer_blit_parameters.color_lookup_1c;
        if (ft_render_takes_interface_sprite(target.pixels)) {
            queue_interface_sprite(&target, sprite_position[0], sprite_position[1], &source, matrix, 0);
            return;
        }
        /* Recomp : menus tracés par la carte graphique avec un pack de textures (docs/TEXTURE_PACKS_PLAN.md). */
        if (ft_render_takes_menu_sprite(target.pixels, target.pitch)) {
            queue_interface_sprite(&target, sprite_position[0], sprite_position[1], &source, matrix, 1);
            return;
        }
        if (matrix == 0) {
            ft_render_blit_sprite(&target, sprite_position[0], sprite_position[1], &source);
        } else {
            ft_render_blit_rotated_sprite(&target, sprite_position[0], sprite_position[1], &source, matrix);
        }
    }
}


/* Origine : 0x005C8080 g_FtRendererMirrorViewportTopFixed8. */
uint32_t g_render_mirror_viewport_top_fixed8;

/* Origine : 0x005C8094 g_FtRendererMirrorViewportBottomFixed8. */
uint32_t g_render_mirror_viewport_bottom_fixed8;

/* Origine : 0x005C809C g_FtRendererMirrorViewportLeftFixed8. */
uint32_t g_render_mirror_viewport_left_fixed8;

/* Origine : 0x005C80A0 g_FtRendererMirrorViewportRightFixed8. */
uint32_t g_render_mirror_viewport_right_fixed8;

/* Origine : 0x005C8098 g_FtRendererMirrorPitch. */
uint32_t g_render_mirror_pitch;

/* Origine : 0x005C8090 g_FtRendererMirrorViewportLeft. */
int32_t g_render_mirror_viewport_left;

/* Origine : 0x0050ED20 g_FtSoftwareRendererViewportLeft. */
int32_t g_software_renderer_viewport_left;

/* Origine : 0x0050ED24 g_FtSoftwareRendererViewportTop. */
int32_t g_software_renderer_viewport_top;

/* Origine : 0x0050ED28 g_FtSoftwareRendererViewportRight. */
int32_t g_software_renderer_viewport_right;

/* Origine : 0x0050ED2C g_FtSoftwareRendererWidth. */
uint32_t g_software_renderer_width;

/* Origine : 0x0050ED30 g_FtSoftwareRendererViewportBottom. */
int32_t g_software_renderer_viewport_bottom;

/* Origine : 0x0050ED38 g_FtSoftwareRendererHeight. */
uint32_t g_software_renderer_height;

/* Origine : 0x005C80A4 g_FtRendererMirrorBuffer. */
uint8_t *g_render_mirror_buffer;

/* La table de couleurs active termine le bloc non initialisé de ce fichier. */
/* Origine : 0x005C80A8 g_FtActiveColorLookupTableByOffset5C80A8. */
uint8_t *g_render_active_color_lookup_table;
/* Données initialisées de ce fichier, dans l'ordre de l'original (0x004BA6FC-0x004BA78B). */
/* Origine : 0x004BA6F0 g_FtSoftwareRendererBuffer. */
uint8_t *g_software_renderer_buffer = 0;

/* Origine : 0x004BA700 g_FtSoftwareRendererSubmissionScratch. */
FtSoftwareRendererSubmissionEntry g_software_renderer_submission_scratch = { 0 };


/* Origine : 0x004BA750 g_FtSoftwareRendererBlitParameters. */
FtSoftwareRendererBlitParameters g_software_renderer_blit_parameters = { 0 };

/* Origine : 0x004BA770 g_FtSoftwareRendererBlitCommand. */
FtSoftwareRendererBlitCommand g_software_renderer_blit_command = {
    4u,
    0,
    &g_software_renderer_blit_parameters,
    0
};


/* Origine : 0x0050EBF0 g_FtSoftwareRendererViewportLeftFixed8. */
uint32_t g_software_renderer_viewport_left_fixed8;

/* Origine : 0x0050EBF8 g_FtSoftwareRendererViewportRightFixed8. */
uint32_t g_software_renderer_viewport_right_fixed8;

/* Origine : 0x0050EC00 g_FtSoftwareRendererViewportTopFixed8. */
uint32_t g_software_renderer_viewport_top_fixed8;

/* Origine : 0x0050EC04 g_FtSoftwareRendererViewportBottomFixed8. */
uint32_t g_software_renderer_viewport_bottom_fixed8;

/* Origine : 0x0050ED34 g_FtSoftwareRendererBitsPerPixel. */
uint32_t g_software_renderer_bits_per_pixel;

/* Origine : 0x005C8084 g_FtRendererMirrorViewportBottom. */
int32_t g_render_mirror_viewport_bottom;

/* Origine : 0x005C8088 g_FtRendererMirrorViewportTop. */
int32_t g_render_mirror_viewport_top;

/* Origine : 0x005C808C g_FtRendererMirrorViewportRight. */
int32_t g_render_mirror_viewport_right;

/* Origine : 0x005C807C g_FtRendererMirrorHeight. */
uint32_t g_render_mirror_height;

/* Origine : 0x0050EBF4 g_FtSoftwareRendererPitch. */
uint32_t g_software_renderer_pitch;

/* Origine : 0x0050EBFC g_FtSoftwareRendererCurrentListEntry. */
const FtSoftwareRendererSubmissionEntry *g_software_renderer_current_list_entry;

/* Origine : 0x0047AED8 g_FtSoftwareRendererFixedTransformScale. */
const float g_software_renderer_fixed_transform_scale = 65536.0f;

/* Origine : 0x0050EC10 g_FtSoftwareRendererFixedTransform. */
FtSoftwareRendererFixedTransform g_software_renderer_fixed_transform;

