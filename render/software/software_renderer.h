/**
 * @file software_renderer.h
 * @brief Rendu logiciel : état, vue, envoi et tracé des ressources.
 */
#ifndef FUNTRACKS_SOFTWARE_RENDERER_H
#define FUNTRACKS_SOFTWARE_RENDERER_H

#include "game/base_types.h"
#include "render/software/software_renderer_resource.h"
#include "render/software/resource_memory.h"
#include "platform/engine/graphics.h"
#include "render/software/renderer.h"


/** Image du rendu logiciel. */
extern uint8_t *g_software_renderer_buffer;
/** Octets par ligne de l'image. */
extern uint32_t g_software_renderer_pitch;
/** Largeur de l'image. */
extern uint32_t g_software_renderer_width;
/** Hauteur de l'image. */
extern uint32_t g_software_renderer_height;
/** Bits par pixel de l'image. */
extern uint32_t g_software_renderer_bits_per_pixel;
/** Bord gauche de la vue. */
extern int32_t g_software_renderer_viewport_left;
/** Bord haut de la vue. */
extern int32_t g_software_renderer_viewport_top;
/** Bord droit de la vue. */
extern int32_t g_software_renderer_viewport_right;
/** Bord bas de la vue. */
extern int32_t g_software_renderer_viewport_bottom;
/** Bord gauche de la vue (× 256). */
extern uint32_t g_software_renderer_viewport_left_fixed8;
/** Bord haut de la vue (× 256). */
extern uint32_t g_software_renderer_viewport_top_fixed8;
/** Bord droit de la vue (× 256). */
extern uint32_t g_software_renderer_viewport_right_fixed8;
/** Bord bas de la vue (× 256). */
extern uint32_t g_software_renderer_viewport_bottom_fixed8;
/** Copie : hauteur de l'image. */
extern uint32_t g_render_mirror_height;
/** Copie : bord haut (× 256). */
extern uint32_t g_render_mirror_viewport_top_fixed8;
/** Copie : bord bas. */
extern int32_t g_render_mirror_viewport_bottom;
/** Copie : bord haut. */
extern int32_t g_render_mirror_viewport_top;
/** Copie : bord droit. */
extern int32_t g_render_mirror_viewport_right;
/** Copie : bord gauche. */
extern int32_t g_render_mirror_viewport_left;
/** Copie : bord bas (× 256). */
extern uint32_t g_render_mirror_viewport_bottom_fixed8;
/** Copie : octets par ligne. */
extern uint32_t g_render_mirror_pitch;
/** Copie : bord gauche (× 256). */
extern uint32_t g_render_mirror_viewport_left_fixed8;
/** Copie : bord droit (× 256). */
extern uint32_t g_render_mirror_viewport_right_fixed8;
/** Copie : image du rendu. */
extern uint8_t *g_render_mirror_buffer;

/** Échelle de la transformation en virgule fixe (65 536). */
extern const float g_software_renderer_fixed_transform_scale;
/** Ressource en cours de tracé. */
extern const struct FtSoftwareRendererSubmissionEntry *g_software_renderer_current_list_entry;
/** Table de couleurs (256 octets) appliquée par les copies d'image du rendu logiciel ; posée par le jeu avant de dessiner. Origine : 0x005C80A8. */
extern uint8_t *g_render_active_color_lookup_table;


typedef struct FtSoftwareRendererTransform {
    float scale_00;
    float angle_04;
} FtSoftwareRendererTransform;

typedef struct FtSoftwareRendererFixedTransform {
    int32_t cosine_00;
    int32_t sine_04;
    int32_t sine_08;
    int32_t cosine_0c;
} FtSoftwareRendererFixedTransform;

/* FtRendererResourceDescriptor : renderer/resource_memory.h. */

/** Une image à tracer : position (x, y en 1/256 de pixel), poignée et rotation facultative. */
typedef struct FtSoftwareRendererSubmissionEntry {
    const int32_t *position;
    const struct FtSoftwareRendererResourceHandle *resource;
    const FtSoftwareRendererFixedTransform *transform;   /**< 0 : sans rotation. */
} FtSoftwareRendererSubmissionEntry;

typedef struct FtSoftwareRendererBlitParameters {
    int32_t destination_x_00;
    int32_t destination_y_04;
    int32_t source_left_fixed8_08;
    int32_t source_top_fixed8_0c;
    int32_t source_right_fixed8_10;
    int32_t source_bottom_fixed8_14;
    const uint8_t *source_page_18;      /* page d'images (64 Kio) */
    const uint8_t *color_lookup_1c;
} FtSoftwareRendererBlitParameters;

typedef struct FtSoftwareRendererBlitCommand {
    uint32_t mode_00;
    const int32_t *position_04;
    const FtSoftwareRendererBlitParameters *parameters_08;
    const FtSoftwareRendererFixedTransform *transform_0c;
} FtSoftwareRendererBlitCommand;

/** Ressource envoyée en attente de tracé. */
extern FtSoftwareRendererSubmissionEntry g_software_renderer_submission_scratch;
/** Transformation en virgule fixe de la ressource en cours. */
extern FtSoftwareRendererFixedTransform g_software_renderer_fixed_transform;
/** Paramètres de la copie d'image. */
extern FtSoftwareRendererBlitParameters g_software_renderer_blit_parameters;
/** Commande de copie d'image (genre 4). */
extern FtSoftwareRendererBlitCommand g_software_renderer_blit_command;

/**
 * @brief Recomp (étape 8.3) : la table d'appels du rendu logiciel n'est plus remplie (graphics_dispatch.c
 *        appelle les routines directement) ; restent les préparations.
 * @return 1.
 */
int32_t ft_render_register_software_renderer_callbacks(void);
/**
 * @brief Rappel vide du rendu logiciel.
 * @return 1.
 */
int32_t ft_render_software_renderer_callback00(void);
/**
 * @brief Rappel vide du rendu logiciel.
 * @return 1.
 */
int32_t ft_render_software_renderer_callback04(void);
/**
 * @brief Pose l'image, son pas, ses dimensions et ses bits par pixel ; la vue couvre toute l'image.
 * @param buffer Pixels de l'image.
 * @param pitch Longueur d'une ligne, en octets.
 * @param width Largeur, en pixels.
 * @param height Hauteur, en pixels.
 * @param bits_per_pixel Profondeur.
 * @return 1.
 */
int32_t ft_render_configure_software_renderer_state(
    uint8_t *buffer, uint32_t pitch, uint32_t width,
    uint32_t height, uint32_t bits_per_pixel);
/**
 * @brief Pose la vue, bornée à l'image.
 * @param left Bord gauche.
 * @param top Bord haut.
 * @param right Bord droit.
 * @param bottom Bord bas.
 * @return 1.
 */
int32_t ft_render_set_software_renderer_viewport(int32_t left, int32_t top, int32_t right, int32_t bottom);
/**
 * @brief Trace une ressource à une position, avec une transformation facultative.
 * @param resource Ressource du rendu logiciel.
 * @param position Position (x, y en 256e de pixel).
 * @param transform Transformation, ou NULL.
 * @return 1, ou 0 si rien n'est tracé.
 */
int32_t ft_render_submit_software_renderer_resource(
    const struct FtSoftwareRendererResourceHandle *resource, const int32_t *position,
    const FtSoftwareRendererTransform *transform);
/** Trace la ressource en cours. */
void ft_render_rasterize_current_software_renderer_resource(void);

#endif
