/**
 * @file ft_render_webgpu_atlas.c
 * @brief Atlas des images d'interface du pack de textures (voir ft_render_webgpu_atlas.h).
 *
 * Origine : aucune ; ajout de la recomp (docs/TEXTURE_PACKS_PLAN.md).
 */
#include "render/ft_render_webgpu_atlas.h"

#include "render/ft_render_texture_pack.h"
#include "render/ft_render_webgpu_colors.h"

#include <SDL3/SDL.h>

/** Couches de l'atlas. */
#define ATLAS_LAYERS 4
/** Niveaux réduits de chaque couche : assez pour une interface réduite à l'écran, pas au point de mêler
 *  des images voisines (marge de MARGIN pixels). */
#define ATLAS_LEVELS 4
#define MARGIN 8
/** Plus grand côté d'une image rangée : une image plus grande y est réduite. */
#define MAX_IMAGE_SIDE 1024
/** Images du pack suivies, au plus. */
#define MAX_IMAGES 8192
/** Écart des proportions toléré entre une image du pack et l'original. */
#define RATIO_TOLERANCE 0.02f

/** État d'une image du pack dans l'atlas. */
typedef struct AtlasImage {
    int state;                /**< 0 : pas encore demandée ; 1 : rangée ; 2 : refusée ou sans place. */
    FtWebgpuAtlasPlace place; /**< Sa place (état 1). */
} AtlasImage;

static WGPUDevice s_device;
static WGPUQueue s_queue;
static WGPUTexture s_texture;
static unsigned s_serial;
static unsigned s_pack_serial;
static AtlasImage *s_images;
/** Rangée en cours de chaque couche : coin de la prochaine image et hauteur de la rangée. */
static int s_cursor_x[ATLAS_LAYERS];
static int s_cursor_y[ATLAS_LAYERS];
static int s_row_height[ATLAS_LAYERS];
static int s_is_layer_changed[ATLAS_LAYERS];
/** Agrandissement de l'interface à l'écran (entier, arrondi au-dessus) pour lequel les images sont rangées. */
static int s_screen_scale = 1;

/** @brief Prépare l'atlas (voir ft_render_webgpu_atlas.h). */
int ft_render_webgpu_atlas_create(WGPUDevice device, WGPUQueue queue)
{
    s_device = device;
    s_queue = queue;
    s_pack_serial = ft_render_texture_pack_serial();
    return 1;
}

/** @brief Oublie toutes les images rangées (la texture est gardée). */
static void clear_places(void)
{
    if (s_images != NULL) {
        SDL_memset(s_images, 0, MAX_IMAGES * sizeof(AtlasImage));
    }
    SDL_zeroa(s_cursor_x);
    SDL_zeroa(s_cursor_y);
    SDL_zeroa(s_row_height);
}

/** @brief Libère l'atlas et ses images (voir ft_render_webgpu_atlas.h). */
void ft_render_webgpu_atlas_destroy(void)
{
    if (s_texture != NULL) {
        wgpuTextureRelease(s_texture);
        s_texture = NULL;
        ++s_serial;
    }
    clear_places();
    SDL_free(s_images);
    s_images = NULL;
}

/**
 * @brief Fait la texture de l'atlas.
 * @return Non nul si elle existe.
 */
static int create_texture(void)
{
    WGPUTextureDescriptor descriptor = WGPU_TEXTURE_DESCRIPTOR_INIT;

    if (s_texture != NULL) {
        return 1;
    }
    descriptor.usage = WGPUTextureUsage_TextureBinding | WGPUTextureUsage_RenderAttachment;
    descriptor.dimension = WGPUTextureDimension_2D;
    descriptor.size.width = FT_WEBGPU_ATLAS_SIZE;
    descriptor.size.height = FT_WEBGPU_ATLAS_SIZE;
    descriptor.size.depthOrArrayLayers = ATLAS_LAYERS;
    descriptor.mipLevelCount = ATLAS_LEVELS;
    descriptor.format = WGPUTextureFormat_RGBA8UnormSrgb;
    s_texture = wgpuDeviceCreateTexture(s_device, &descriptor);
    ++s_serial;
    return s_texture != NULL;
}

/**
 * @brief Trouve une place libre dans une couche, par rangées.
 * @param width Largeur voulue (marges comprises).
 * @param height Hauteur voulue.
 * @param layer Reçoit la couche.
 * @param x Reçoit le coin haut gauche.
 * @param y Reçoit le coin haut gauche.
 * @return Non nul si une place est trouvée.
 */
static int allocate(int width, int height, int *layer, int *x, int *y)
{
    int index;

    for (index = 0; index < ATLAS_LAYERS; ++index) {
        if (s_cursor_x[index] + width > FT_WEBGPU_ATLAS_SIZE) {
            s_cursor_x[index] = 0;
            s_cursor_y[index] += s_row_height[index];
            s_row_height[index] = 0;
        }
        if (s_cursor_y[index] + height <= FT_WEBGPU_ATLAS_SIZE && width <= FT_WEBGPU_ATLAS_SIZE) {
            *layer = index;
            *x = s_cursor_x[index];
            *y = s_cursor_y[index];
            s_cursor_x[index] += width;
            s_row_height[index] = SDL_max(s_row_height[index], height);
            return 1;
        }
    }
    return 0;
}

/** @brief Agrandissement de l'interface à l'écran (voir ft_render_webgpu_atlas.h). */
void ft_render_webgpu_atlas_set_screen_scale(float scale)
{
    int wanted = SDL_max(1, (int)SDL_ceilf(scale - 0.01f));

    /* Écran plus grand : les images sont rangées de nouveau, plus grandes ; plus petit, elles restent. */
    if (wanted > s_screen_scale) {
        s_screen_scale = wanted;
        clear_places();
    }
}

/** @brief Place d'une image du pack dans l'atlas (voir ft_render_webgpu_atlas.h). */
int ft_render_webgpu_atlas_place(WGPUCommandEncoder encoder, int image, int original_width, int original_height,
                                 FtWebgpuAtlasPlace *place)
{
    AtlasImage *entry;
    const uint8_t *pixels;
    int width = 0;
    int height = 0;
    int has_alpha = 0;
    int target_width;
    int target_height;
    int layer;
    int x;
    int y;
    float ratio_x;
    float ratio_y;

    if (image < 0 || image >= MAX_IMAGES || original_width <= 0 || original_height <= 0) {
        return 0;
    }
    /* Un autre pack : ses images ont d'autres rangs. */
    if (ft_render_texture_pack_serial() != s_pack_serial) {
        s_pack_serial = ft_render_texture_pack_serial();
        clear_places();
    }
    if (s_images == NULL) {
        s_images = (AtlasImage *)SDL_calloc(MAX_IMAGES, sizeof(AtlasImage));
        if (s_images == NULL) {
            return 0;
        }
    }
    entry = &s_images[image];
    if (entry->state != 0) {
        *place = entry->place;
        return entry->state == 1;
    }
    entry->state = 2;
    pixels = ft_render_texture_pack_load(image, &width, &height, &has_alpha);
    if (pixels == NULL || !create_texture()) {
        return 0;
    }
    ratio_x = (float)width / (float)original_width;
    ratio_y = (float)height / (float)original_height;
    if (SDL_fabsf(ratio_x - ratio_y) > RATIO_TOLERANCE * SDL_max(ratio_x, ratio_y)) {
        SDL_Log("pack de textures : image de %d × %d pour un original de %d × %d, pas à l'échelle", width, height,
                original_width, original_height);
        return 0;
    }
    target_width = width;
    target_height = height;
    /* Rangée à la taille où l'écran la montre, pas plus : une lettre rendue en 1000 pixels de haut ne
     * remplit pas l'atlas pour 150 pixels à l'écran. */
    if (SDL_max(target_width, target_height) >
        SDL_min(MAX_IMAGE_SIDE, s_screen_scale * SDL_max(original_width, original_height))) {
        float scale = (float)SDL_min(MAX_IMAGE_SIDE, s_screen_scale * SDL_max(original_width, original_height)) /
                      (float)SDL_max(target_width, target_height);

        target_width = SDL_max(1, (int)((float)target_width * scale + 0.5f));
        target_height = SDL_max(1, (int)((float)target_height * scale + 0.5f));
    }
    if (!allocate(target_width + 2 * MARGIN, target_height + 2 * MARGIN, &layer, &x, &y)) {
        SDL_Log("pack de textures : atlas de l'interface plein");
        return 0;
    }
    ft_render_webgpu_colors_draw_image(encoder, s_texture, layer, x + MARGIN, y + MARGIN, target_width, target_height,
                                       pixels, width, height);
    s_is_layer_changed[layer] = 1;
    entry->state = 1;
    entry->place.layer = layer;
    entry->place.x = (float)(x + MARGIN);
    entry->place.y = (float)(y + MARGIN);
    entry->place.width = (float)target_width;
    entry->place.height = (float)target_height;
    entry->place.has_alpha = has_alpha;
    *place = entry->place;
    return 1;
}

/** @brief Calcule les niveaux réduits des couches changées (voir ft_render_webgpu_atlas.h). */
void ft_render_webgpu_atlas_finish(WGPUCommandEncoder encoder)
{
    int layer;

    for (layer = 0; layer < ATLAS_LAYERS; ++layer) {
        if (s_is_layer_changed[layer] && s_texture != NULL) {
            ft_render_webgpu_colors_reduce(encoder, s_texture, layer, ATLAS_LEVELS);
        }
        s_is_layer_changed[layer] = 0;
    }
}

/** @brief Vue de l'atlas (voir ft_render_webgpu_atlas.h). */
WGPUTextureView ft_render_webgpu_atlas_create_view(void)
{
    WGPUTextureViewDescriptor view_descriptor = WGPU_TEXTURE_VIEW_DESCRIPTOR_INIT;

    if (s_texture == NULL) {
        return NULL;
    }
    view_descriptor.dimension = WGPUTextureViewDimension_2DArray;
    view_descriptor.arrayLayerCount = ATLAS_LAYERS;
    view_descriptor.mipLevelCount = ATLAS_LEVELS;
    return wgpuTextureCreateView(s_texture, &view_descriptor);
}

/** @brief Numéro de la texture de l'atlas (voir ft_render_webgpu_atlas.h). */
unsigned ft_render_webgpu_atlas_serial(void)
{
    return s_serial;
}
