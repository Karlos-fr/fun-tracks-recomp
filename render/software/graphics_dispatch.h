/**
 * @file graphics_dispatch.h
 * @brief Appels du dorsal graphique et du rendu logiciel.
 */
#ifndef FUNTRACKS_GRAPHICS_DISPATCH_H
#define FUNTRACKS_GRAPHICS_DISPATCH_H
#include "platform/engine/graphics.h"
#include "render/software/software_renderer.h"
#include "render/software/sprite_descriptor.h"
#include "platform/engine/graphics_backend.h"

/**
 * @brief Vide un enregistrement de surface et le range dans une réserve.
 * @param record Enregistrement de surface.
 * @param pool Réserve qui le reçoit.
 */
static __inline void initialize_direct_draw_surface_record(
    FtGraphicsSurfaceRecord *record,
    uint32_t pool)
{
    record->active = 0;
    record->restore_pending = 0;
    record->locked = 0;
    record->lock_mode = 0;
    record->lock_address = 0;
    record->pixels = 0;
    record->pitch_bytes = 0;
    record->width = 0;
    record->height = 0;
    record->color_depth = 0;
    record->pool = pool;
    record->surface = 0;
}


/**
 * @brief Prépare les réserves des enregistrements de surfaces.
 * @return 1.
 */
int32_t ft_render_initialize_direct_draw_surface_record_pools(void);
/* Types nommés par leur étiquette : en-têtes qui s'incluent mutuellement. */
struct FtSoftwareRendererTransform;
struct FtRendererResourceDescriptor;
struct FtSoftwareRendererConfig;
/**
 * @brief Recomp (étape 8.3) : le jeu remplissait ici deux tables d'appels (dorsal graphique, rendu logiciel)
 *        que les routines suivantes appelaient avec des mots de 32 bits. Il n'y a qu'un dorsal depuis l'étape
 *        6 : elles appellent directement leur routine, avec ses vrais types.
 * @param backend Dorsal demandé (0 : le rendu logiciel, le seul).
 * @return 1 pour le dorsal 0, 0 sinon.
 */
int ft_render_configure_graphics_backend(int backend);
/**
 * @brief Copie des pixels 8 bits de la mémoire vers une surface (case 0x18).
 * @param source Pixels d'origine.
 * @param source_pitch Longueur d'une ligne d'origine, en octets.
 * @param source_x Abscisse de départ dans l'origine.
 * @param source_y Ordonnée de départ dans l'origine.
 * @param width Largeur copiée.
 * @param height Hauteur copiée.
 * @param surface Surface de destination.
 * @param destination_x Abscisse dans la surface.
 * @param destination_y Ordonnée dans la surface.
 * @return 1, ou 0 en cas d'échec.
 */
int32_t ft_render_copy_pixels_to_graphics_surface(
    unsigned char *source,
    int32_t source_pitch,
    int32_t source_x,
    int32_t source_y,
    int32_t width,
    int32_t height,
    FtGraphicsSurfaceRecord *surface,
    int32_t destination_x,
    int32_t destination_y);
/**
 * @brief Efface une surface (case 0x1C).
 * @param surface Surface effacée.
 * @return 1, ou 0 en cas d'échec.
 */
int32_t ft_render_clear_graphics_surface(FtGraphicsSurfaceRecord *surface);
/**
 * @brief Ouvre l'affichage.
 * @return Non nul en cas de succès, 0 en cas d'échec.
 */
int ft_render_initialize_graphics_backend(void);
/**
 * @brief Recrée les surfaces et la palette du dorsal graphique (case 0x08 :
 *        ft_platform_reinitialize_graphics_display).
 * @return 1, ou 0 en cas d'échec.
 */
int32_t ft_render_reinitialize_graphics_backend(void);
/**
 * @brief Ferme l'affichage.
 * @return Non nul en cas de succès, 0 en cas d'échec.
 */
int ft_render_shutdown_graphics_backend(void);
/**
 * @brief Envoie une palette de 256 couleurs RGB au dorsal (case 0x30), ou la recopie là où
 *        ft_render_redirect_graphics_palette la détourne.
 * @param palette_rgb Palette (768 octets).
 * @return 1, ou 0 en cas d'échec.
 */
int32_t ft_render_upload_graphics_palette(const uint8_t *palette_rgb);
/**
 * @brief Recomp (docs/MENU_DEMO_PLAN.md) : les palettes envoyées ensuite vont dans une mémoire au lieu de
 *        l'affichage (course de démo des menus).
 * @param palette_rgb Mémoire de 768 octets, ou NULL pour revenir à l'affichage.
 */
void ft_render_redirect_graphics_palette(uint8_t *palette_rgb);
/**
 * @brief Rétablit les surfaces graphiques perdues.
 * @return 1, ou 0 en cas d'échec.
 */
int ft_render_restore_graphics_surfaces(void);
/**
 * @brief Affiche un tampon arrière (case 0x20).
 * @param surface Tampon affiché.
 * @return 1, ou 0 en cas d'échec.
 */
int32_t ft_render_flip_graphics_surface(FtGraphicsSurfaceRecord *surface);
/**
 * @brief Image où trace le rendu logiciel (case 0x10).
 * @param buffer Pixels de l'image.
 * @param pitch Longueur d'une ligne, en octets.
 * @param width Largeur, en pixels.
 * @param height Hauteur, en pixels.
 * @param bits_per_pixel Profondeur (8).
 * @return 1, ou 0 si l'image est refusée.
 */
int32_t ft_render_configure_software_render_target(
    uint8_t *buffer,
    uint32_t pitch,
    uint32_t width,
    uint32_t height,
    uint32_t bits_per_pixel);
/**
 * @brief Fixe la fenêtre de tracé du rendu logiciel (case 0x14).
 * @param left Bord gauche.
 * @param top Bord haut.
 * @param right Bord droit.
 * @param bottom Bord bas.
 * @return 1.
 */
int32_t ft_render_set_software_viewport(int32_t left, int32_t top, int32_t right, int32_t bottom);
/**
 * @brief Trace une image du rendu logiciel à une position, avec une transformation facultative (case 0x1C).
 * @param resource Image du rendu logiciel.
 * @param position Position (x, y en 256e de pixel).
 * @param transform Transformation, ou NULL.
 * @return 1, ou 0 si rien n'est tracé.
 */
int32_t ft_render_draw_software_resource(const FtSoftwareRendererResourceHandle *resource, const int32_t *position,
                                         const struct FtSoftwareRendererTransform *transform);
/**
 * @brief Crée, met à jour ou libère une poignée d'image du rendu logiciel (case 0x20).
 * @param descriptor Description de l'image (NULL pour libérer).
 * @param handle Poignée existante, ou NULL pour en créer une.
 * @return La poignée.
 */
FtSoftwareRendererResourceHandle *ft_render_manage_software_resource_handle(const FtSpriteDescriptor *descriptor,
                                                                            FtSoftwareRendererResourceHandle *handle);

/** Largeur de l'affichage (pixels). */
extern int32_t g_graphics_width;
/** Hauteur de l'affichage (pixels). */
extern int32_t g_graphics_height;
/** Bits par pixel de l'affichage. */
extern int32_t g_graphics_color_depth;
/** Nombre de tampons arrière demandés à DirectDraw en plein écran (1 à 4). Origine : 0x004BA6E4. */
extern int32_t g_graphics_back_buffer_count;
/** Surfaces DirectDraw du moteur. Origine : 0x0050E688. */
extern FtGraphicsSurfaceRecords g_graphics_surface_records;

#endif
