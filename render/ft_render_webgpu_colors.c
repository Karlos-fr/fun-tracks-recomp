/**
 * @file ft_render_webgpu_colors.c
 * @brief Pages de texture en couleurs vraies et leurs niveaux réduits (voir ft_render_webgpu_colors.h).
 *
 * Origine : aucune ; ajout de la recomp (docs/GRAPHICS_PLAN.md, étape 2).
 */
#include "render/ft_render_webgpu_colors.h"
#include "render/ft_render_texture_pack.h"
#include "render/ft_render_webgpu_compress.h"

#include <SDL3/SDL.h>
#include <string.h>

/** Côté d'une page de texture, en texels. */
#define PAGE_SIZE 256
/** Octets d'une page de texture du jeu. */
#define PAGE_BYTES (PAGE_SIZE * PAGE_SIZE)
/** Niveaux d'une page : 256, 128... jusqu'à 1 texel. */
#define LEVEL_COUNT 9
/** Format de la texture en couleurs vraies : sRGB, que la carte graphique décode pour filtrer. */
#define COLOR_FORMAT WGPUTextureFormat_RGBA8UnormSrgb
/** Plus grand côté des pages d'un pack gardées en couleurs (carte sans BC) : 22 Mio par page. */
#define MAX_COLOR_PACK_SIZE 2048

/**
 * @brief Niveaux d'une page d'un côté donné, chacun moitié du précédent, jusqu'à un texel.
 * @param size Côté de la page en texels.
 * @return Nombre de niveaux.
 */
static int level_count(int size)
{
    int count = 1;

    while (size > 1) {
        size /= 2;
        ++count;
    }
    return count;
}

/*
 * Conversion : un triangle couvre la page ; chaque pixel prend le numéro de couleur de la page et sa
 * couleur dans la palette de la vue, rendue en lumière linéaire (le format sRGB l'encode à l'écriture).
 * L'instance porte la page (10 bits bas) et la vue.
 */
/** Shader WGSL de la conversion des pages par la palette. */
static const char s_page_shader_source[] =
    "@group(0) @binding(2) var<storage, read> palette: array<u32>;\n"
    "@group(1) @binding(0) var pages: texture_2d_array<u32>;\n"
    "struct PageOutput { @builtin(position) position: vec4f, @location(0) @interpolate(flat) info: u32 };\n"
    "@vertex fn vertex_page(@builtin(vertex_index) index: u32, @builtin(instance_index) info: u32)\n"
    "    -> PageOutput {\n"
    "    let corner = vec2f(f32((index << 1u) & 2u), f32(index & 2u));\n"
    "    var output: PageOutput;\n"
    "    output.position = vec4f(corner * 2.0 - 1.0, 0.0, 1.0);\n"
    "    output.info = info;\n"
    "    return output;\n"
    "}\n"
    "fn to_linear(value: vec3f) -> vec3f {\n"
    "    return select(pow((value + 0.055) / 1.055, vec3f(2.4)), value / 12.92, value <= vec3f(0.04045));\n"
    "}\n"
    "@fragment fn fragment_page(input: PageOutput) -> @location(0) vec4f {\n"
    "    let index = textureLoad(pages, vec2i(input.position.xy), i32(input.info & 1023u), 0).r;\n"
    "    let color = palette[(input.info >> 10u) * 256u + index];\n"
    "    let rgb = vec3f(f32((color >> 16u) & 255u), f32((color >> 8u) & 255u), f32(color & 255u)) / 255.0;\n"
    "    return vec4f(to_linear(rgb), 1.0);\n"
    "}\n";

/*
 * Réduction : chaque texel d'un niveau est la moyenne des quatre texels du niveau précédent, lus en
 * lumière linéaire (décodés du sRGB), pondérée par leur opacité : un texel transparent (place d'une page
 * d'un pack sans image) n'assombrit pas ses voisins. Pour des texels opaques, c'est la moyenne simple.
 */
/** Shader WGSL de la réduction d'un niveau. */
static const char s_reduce_shader_source[] =
    "@group(0) @binding(0) var source: texture_2d<f32>;\n"
    "@vertex fn vertex_reduce(@builtin(vertex_index) index: u32) -> @builtin(position) vec4f {\n"
    "    let corner = vec2f(f32((index << 1u) & 2u), f32(index & 2u));\n"
    "    return vec4f(corner * 2.0 - 1.0, 0.0, 1.0);\n"
    "}\n"
    "@fragment fn fragment_reduce(@builtin(position) position: vec4f) -> @location(0) vec4f {\n"
    "    let texel = vec2i(position.xy) * 2;\n"
    "    let a = textureLoad(source, texel, 0);\n"
    "    let b = textureLoad(source, texel + vec2i(1, 0), 0);\n"
    "    let c = textureLoad(source, texel + vec2i(0, 1), 0);\n"
    "    let d = textureLoad(source, texel + vec2i(1, 1), 0);\n"
    "    let weight = a.a + b.a + c.a + d.a;\n"
    "    if (weight <= 0.0) {\n"
    "        return vec4f(0.0);\n"
    "    }\n"
    "    return vec4f((a.rgb * a.a + b.rgb * b.a + c.rgb * c.a + d.rgb * d.a) / weight, weight * 0.25);\n"
    "}\n";

/*
 * Mise à taille d'une image d'un pack dans un rectangle d'une couche (la fenêtre du tracé) : chaque texel
 * lit l'image au même endroit relatif, en filtrage lissé (lumière linéaire).
 */
/** Shader WGSL de la mise à taille d'une image d'un pack. */
static const char s_resize_shader_source[] =
    "@group(0) @binding(0) var source: texture_2d<f32>;\n"
    "@group(0) @binding(1) var image_sampler: sampler;\n"
    "struct ResizeOutput { @builtin(position) position: vec4f, @location(0) place: vec2f };\n"
    "@vertex fn vertex_resize(@builtin(vertex_index) index: u32) -> ResizeOutput {\n"
    "    let corner = vec2f(f32((index << 1u) & 2u), f32(index & 2u));\n"
    "    var output: ResizeOutput;\n"
    "    output.position = vec4f(corner.x * 2.0 - 1.0, corner.y * 2.0 - 1.0, 0.0, 1.0);\n"
    "    output.place = vec2f(corner.x, 1.0 - corner.y);\n"
    "    return output;\n"
    "}\n"
    /* Image réduite : moyenne de la zone qu'un texel couvre (au plus 8 × 8 lectures lissées), pondérée par
     * l'opacité pour que le fond transparent n'assombrisse pas les bords. */
    "@fragment fn fragment_resize(input: ResizeOutput) -> @location(0) vec4f {\n"
    "    let size = vec2f(textureDimensions(source));\n"
    "    let footprint = (abs(dpdx(input.place)) + abs(dpdy(input.place))) * size;\n"
    "    let steps = vec2i(clamp(ceil(footprint), vec2f(1.0), vec2f(8.0)));\n"
    "    var sum = vec4f(0.0);\n"
    "    for (var y = 0; y < steps.y; y++) {\n"
    "        for (var x = 0; x < steps.x; x++) {\n"
    "            let offset = (vec2f(f32(x), f32(y)) + 0.5) / vec2f(steps) - 0.5;\n"
    "            let color = textureSampleLevel(source, image_sampler, input.place + offset * footprint / size, 0.0);\n"
    "            sum += vec4f(color.rgb * color.a, color.a);\n"
    "        }\n"
    "    }\n"
    "    if (sum.a <= 0.0) {\n"
    "        return vec4f(0.0);\n"
    "    }\n"
    "    return vec4f(sum.rgb / sum.a, sum.a / f32(steps.x * steps.y));\n"
    "}\n";

static WGPUDevice s_device;
static WGPUQueue s_queue;
/** Conversion d'une page par la palette (niveau 0). */
static WGPURenderPipeline s_page_pipeline;
/** Réduction d'un niveau d'une page. */
static WGPURenderPipeline s_reduce_pipeline;
/** Mise à taille d'une image d'un pack dans sa couche. */
static WGPURenderPipeline s_resize_pipeline;
/** Disposition du groupe 1 de la conversion : les pages du jeu (R8Uint). */
static WGPUBindGroupLayout s_source_layout;
/** Disposition du groupe 0 de la réduction : le niveau précédent. */
static WGPUBindGroupLayout s_reduce_layout;
/** Disposition du groupe 0 de la mise à taille : l'image et son filtrage. */
static WGPUBindGroupLayout s_resize_layout;
/** Filtrage lissé de la mise à taille. */
static WGPUSampler s_smooth_sampler;

/**
 * @brief Chaîne WebGPU d'une chaîne C.
 * @param text Chaîne terminée par un zéro.
 * @return Vue de la chaîne, longueur à calculer par WebGPU.
 */
static WGPUStringView string_view(const char *text)
{
    WGPUStringView view;

    view.data = text;
    view.length = WGPU_STRLEN;
    return view;
}

/**
 * @brief Pipeline d'un triangle qui couvre sa cible, sans tampon de sommets ni profondeur.
 * @param source Shader WGSL.
 * @param vertex_entry Point d'entrée du traitement des sommets.
 * @param fragment_entry Point d'entrée du traitement des pixels.
 * @param layouts Dispositions des groupes de liaisons.
 * @param layout_count Nombre de dispositions.
 * @return Le pipeline, ou NULL en cas d'échec.
 */
static WGPURenderPipeline create_cover_pipeline(const char *source, const char *vertex_entry,
                                                const char *fragment_entry, const WGPUBindGroupLayout *layouts,
                                                int layout_count)
{
    WGPUShaderSourceWGSL wgsl = WGPU_SHADER_SOURCE_WGSL_INIT;
    WGPUShaderModuleDescriptor module_descriptor = WGPU_SHADER_MODULE_DESCRIPTOR_INIT;
    WGPUPipelineLayoutDescriptor layout_descriptor = WGPU_PIPELINE_LAYOUT_DESCRIPTOR_INIT;
    WGPUColorTargetState target = WGPU_COLOR_TARGET_STATE_INIT;
    WGPUFragmentState fragment = WGPU_FRAGMENT_STATE_INIT;
    WGPURenderPipelineDescriptor pipeline_descriptor = WGPU_RENDER_PIPELINE_DESCRIPTOR_INIT;
    WGPUShaderModule module;
    WGPUPipelineLayout pipeline_layout;
    WGPURenderPipeline pipeline;

    wgsl.code = string_view(source);
    module_descriptor.nextInChain = &wgsl.chain;
    module = wgpuDeviceCreateShaderModule(s_device, &module_descriptor);
    if (module == NULL) {
        return NULL;
    }
    layout_descriptor.bindGroupLayoutCount = (size_t)layout_count;
    layout_descriptor.bindGroupLayouts = layouts;
    pipeline_layout = wgpuDeviceCreatePipelineLayout(s_device, &layout_descriptor);
    target.format = COLOR_FORMAT;
    fragment.module = module;
    fragment.entryPoint = string_view(fragment_entry);
    fragment.targetCount = 1;
    fragment.targets = &target;
    pipeline_descriptor.layout = pipeline_layout;
    pipeline_descriptor.vertex.module = module;
    pipeline_descriptor.vertex.entryPoint = string_view(vertex_entry);
    pipeline_descriptor.primitive.topology = WGPUPrimitiveTopology_TriangleList;
    pipeline_descriptor.fragment = &fragment;
    pipeline = wgpuDeviceCreateRenderPipeline(s_device, &pipeline_descriptor);
    wgpuPipelineLayoutRelease(pipeline_layout);
    wgpuShaderModuleRelease(module);
    return pipeline;
}

/** @brief Prépare les pipelines de conversion et de réduction (voir ft_render_webgpu_colors.h). */
int ft_render_webgpu_colors_create(WGPUDevice device, WGPUQueue queue, WGPUBindGroupLayout frame_layout)
{
    WGPUBindGroupLayoutEntry entry = WGPU_BIND_GROUP_LAYOUT_ENTRY_INIT;
    WGPUBindGroupLayoutEntry resize_entries[2] = { WGPU_BIND_GROUP_LAYOUT_ENTRY_INIT,
                                                   WGPU_BIND_GROUP_LAYOUT_ENTRY_INIT };
    WGPUBindGroupLayoutDescriptor layout_descriptor = WGPU_BIND_GROUP_LAYOUT_DESCRIPTOR_INIT;
    WGPUSamplerDescriptor sampler_descriptor = WGPU_SAMPLER_DESCRIPTOR_INIT;
    WGPUBindGroupLayout page_layouts[2];

    ft_render_webgpu_colors_destroy();
    s_device = device;
    s_queue = queue;
    entry.binding = 0;
    entry.visibility = WGPUShaderStage_Fragment;
    entry.texture.sampleType = WGPUTextureSampleType_Uint;
    entry.texture.viewDimension = WGPUTextureViewDimension_2DArray;
    layout_descriptor.entryCount = 1;
    layout_descriptor.entries = &entry;
    s_source_layout = wgpuDeviceCreateBindGroupLayout(s_device, &layout_descriptor);
    entry.texture.sampleType = WGPUTextureSampleType_UnfilterableFloat;
    entry.texture.viewDimension = WGPUTextureViewDimension_2D;
    s_reduce_layout = wgpuDeviceCreateBindGroupLayout(s_device, &layout_descriptor);
    page_layouts[0] = frame_layout;
    page_layouts[1] = s_source_layout;
    s_page_pipeline = create_cover_pipeline(s_page_shader_source, "vertex_page", "fragment_page", page_layouts, 2);
    s_reduce_pipeline =
        create_cover_pipeline(s_reduce_shader_source, "vertex_reduce", "fragment_reduce", &s_reduce_layout, 1);
    resize_entries[0].binding = 0;
    resize_entries[0].visibility = WGPUShaderStage_Fragment;
    resize_entries[0].texture.sampleType = WGPUTextureSampleType_Float;
    resize_entries[0].texture.viewDimension = WGPUTextureViewDimension_2D;
    resize_entries[1].binding = 1;
    resize_entries[1].visibility = WGPUShaderStage_Fragment;
    resize_entries[1].sampler.type = WGPUSamplerBindingType_Filtering;
    layout_descriptor.entryCount = 2;
    layout_descriptor.entries = resize_entries;
    s_resize_layout = wgpuDeviceCreateBindGroupLayout(s_device, &layout_descriptor);
    s_resize_pipeline =
        create_cover_pipeline(s_resize_shader_source, "vertex_resize", "fragment_resize", &s_resize_layout, 1);
    sampler_descriptor.magFilter = WGPUFilterMode_Linear;
    sampler_descriptor.minFilter = WGPUFilterMode_Linear;
    s_smooth_sampler = wgpuDeviceCreateSampler(s_device, &sampler_descriptor);
    ft_render_webgpu_compress_create(s_device);
    return s_page_pipeline != NULL && s_reduce_pipeline != NULL && s_resize_pipeline != NULL &&
           s_smooth_sampler != NULL;
}

/** @brief Libère les pipelines de conversion et de réduction (voir ft_render_webgpu_colors.h). */
void ft_render_webgpu_colors_destroy(void)
{
    ft_render_texture_pack_release_images();
    ft_render_webgpu_compress_destroy();
    if (s_page_pipeline != NULL) {
        wgpuRenderPipelineRelease(s_page_pipeline);
        s_page_pipeline = NULL;
    }
    if (s_reduce_pipeline != NULL) {
        wgpuRenderPipelineRelease(s_reduce_pipeline);
        s_reduce_pipeline = NULL;
    }
    if (s_resize_pipeline != NULL) {
        wgpuRenderPipelineRelease(s_resize_pipeline);
        s_resize_pipeline = NULL;
    }
    if (s_source_layout != NULL) {
        wgpuBindGroupLayoutRelease(s_source_layout);
        s_source_layout = NULL;
    }
    if (s_reduce_layout != NULL) {
        wgpuBindGroupLayoutRelease(s_reduce_layout);
        s_reduce_layout = NULL;
    }
    if (s_resize_layout != NULL) {
        wgpuBindGroupLayoutRelease(s_resize_layout);
        s_resize_layout = NULL;
    }
    if (s_smooth_sampler != NULL) {
        wgpuSamplerRelease(s_smooth_sampler);
        s_smooth_sampler = NULL;
    }
}

/** @brief Crée la texture en couleurs vraies d'un jeu de pages (voir ft_render_webgpu_colors.h). */
int ft_render_webgpu_colors_create_pages(FtWebgpuColorPages *pages, WGPUTexture page_texture, int page_count)
{
    WGPUTextureDescriptor descriptor = WGPU_TEXTURE_DESCRIPTOR_INIT;
    WGPUTextureViewDescriptor view_descriptor = WGPU_TEXTURE_VIEW_DESCRIPTOR_INIT;
    WGPUBindGroupEntry entry = WGPU_BIND_GROUP_ENTRY_INIT;
    WGPUBindGroupDescriptor group_descriptor = WGPU_BIND_GROUP_DESCRIPTOR_INIT;
    WGPUTextureView view;

    ft_render_webgpu_colors_release_pages(pages);
    if (s_source_layout == NULL || page_texture == NULL || page_count <= 0 || page_count > FT_WEBGPU_COLOR_MAX_PAGES) {
        return 0;
    }
    descriptor.usage = WGPUTextureUsage_TextureBinding | WGPUTextureUsage_RenderAttachment;
    descriptor.dimension = WGPUTextureDimension_2D;
    descriptor.size.width = PAGE_SIZE;
    descriptor.size.height = PAGE_SIZE;
    descriptor.size.depthOrArrayLayers = (uint32_t)page_count;
    descriptor.mipLevelCount = LEVEL_COUNT;
    descriptor.format = COLOR_FORMAT;
    pages->texture = wgpuDeviceCreateTexture(s_device, &descriptor);
    if (pages->texture == NULL) {
        return 0;
    }
    ft_render_webgpu_pack_pages_init(&pages->pack, FT_TEXTURE_PACK_TEXTURES);
    view_descriptor.dimension = WGPUTextureViewDimension_2DArray;
    view_descriptor.arrayLayerCount = (uint32_t)page_count;
    view = wgpuTextureCreateView(page_texture, &view_descriptor);
    entry.binding = 0;
    entry.textureView = view;
    group_descriptor.layout = s_source_layout;
    group_descriptor.entryCount = 1;
    group_descriptor.entries = &entry;
    pages->source_group = wgpuDeviceCreateBindGroup(s_device, &group_descriptor);
    wgpuTextureViewRelease(view);
    pages->page_count = page_count;
    SDL_memset(pages->is_dirty, 1, sizeof(pages->is_dirty));
    pages->palette_view = -1;
    return pages->source_group != NULL;
}

/** @brief Libère la texture en couleurs vraies d'un jeu de pages (voir ft_render_webgpu_colors.h). */
void ft_render_webgpu_colors_release_pages(FtWebgpuColorPages *pages)
{
    if (pages->source_group != NULL) {
        wgpuBindGroupRelease(pages->source_group);
    }
    if (pages->texture != NULL) {
        wgpuTextureRelease(pages->texture);
    }
    ft_render_webgpu_pack_pages_release(&pages->pack);
    SDL_memset(pages, 0, sizeof(*pages));
    pages->palette_view = -1;
}

/** @brief Vue de la texture en couleurs vraies (voir ft_render_webgpu_colors.h). */
WGPUTextureView ft_render_webgpu_colors_create_view(const FtWebgpuColorPages *pages)
{
    WGPUTextureViewDescriptor view_descriptor = WGPU_TEXTURE_VIEW_DESCRIPTOR_INIT;

    if (pages->texture == NULL) {
        return NULL;
    }
    view_descriptor.dimension = WGPUTextureViewDimension_2DArray;
    view_descriptor.arrayLayerCount = (uint32_t)pages->page_count;
    view_descriptor.mipLevelCount = LEVEL_COUNT;
    return wgpuTextureCreateView(pages->texture, &view_descriptor);
}

static uint32_t hash_words(const uint8_t *bytes, size_t size, uint32_t hash);

/** @brief Prépare des pages d'un pack, vides (voir ft_render_webgpu_colors.h). */
void ft_render_webgpu_pack_pages_init(FtWebgpuPackPages *pack, int kind)
{
    unsigned serial = pack->texture_serial;

    ft_render_webgpu_pack_pages_release(pack);
    SDL_memset(pack, 0, sizeof(*pack));
    pack->kind = kind;
    pack->texture_serial = serial + 1u;
    pack->are_layers_changed = 1;
}

/**
 * @brief Libère la texture des pages d'un pack ; les images notées sont gardées.
 * @param pack Pages du pack.
 */
static void release_pack_texture(FtWebgpuPackPages *pack)
{
    if (pack->texture != NULL) {
        wgpuTextureRelease(pack->texture);
        pack->texture = NULL;
        pack->capacity = 0;
        ++pack->texture_serial;
    }
    if (pack->assembly != NULL) {
        wgpuTextureRelease(pack->assembly);
        pack->assembly = NULL;
    }
    if (pack->size != 0) {
        SDL_memset(pack->layers, 0, sizeof(pack->layers));
        SDL_memset(pack->filled, 0, sizeof(pack->filled));
        pack->size = 0;
        pack->are_layers_changed = 1;
    }
}

/** @brief Libère la texture des pages d'un pack et ses images notées (voir ft_render_webgpu_colors.h). */
void ft_render_webgpu_pack_pages_release(FtWebgpuPackPages *pack)
{
    release_pack_texture(pack);
    SDL_free(pack->blocks);
    pack->blocks = NULL;
    SDL_memset(pack->block_counts, 0, sizeof(pack->block_counts));
    SDL_memset(pack->wanted, 0, sizeof(pack->wanted));
}

/** @brief Note les images du pack d'une page (voir ft_render_webgpu_colors.h). */
void ft_render_webgpu_pack_pages_note(FtWebgpuPackPages *pack, int page, const FtTexturePackBlock *blocks, int count)
{
    uint32_t wanted = 0u;

    if (page < 0 || page >= FT_WEBGPU_COLOR_MAX_PAGES) {
        return;
    }
    count = SDL_min(count, FT_TEXTURE_PACK_MAX_PAGE_BLOCKS);
    if (count > 0 && pack->blocks == NULL) {
        pack->blocks = (FtTexturePackBlock *)SDL_malloc(FT_WEBGPU_COLOR_MAX_PAGES * FT_TEXTURE_PACK_MAX_PAGE_BLOCKS *
                                                        sizeof(FtTexturePackBlock));
        if (pack->blocks == NULL) {
            count = 0;
        }
    }
    if (count > 0) {
        SDL_memcpy(pack->blocks + page * FT_TEXTURE_PACK_MAX_PAGE_BLOCKS, blocks,
                   (size_t)count * sizeof(FtTexturePackBlock));
        /* Empreinte des images et de leurs rectangles, jamais nulle : la couche est refaite quand elle change
         * (texture réécrite par le jeu, autre fichier à la même place). */
        wanted = hash_words((const uint8_t *)blocks, (size_t)count * sizeof(FtTexturePackBlock), 2166136261u) | 1u;
    }
    pack->block_counts[page] = (uint8_t)count;
    pack->wanted[page] = wanted;
    /* Une page que le pack ne remplace plus (contenu changé : eau animée) rend sa couche. */
    if (pack->layers[page] != 0u && wanted == 0u) {
        pack->layers[page] = 0u;
        pack->filled[page] = 0u;
        pack->are_layers_changed = 1;
    }
}

/** @brief Vue des pages d'un pack (voir ft_render_webgpu_colors.h). */
WGPUTextureView ft_render_webgpu_pack_pages_create_view(const FtWebgpuPackPages *pack)
{
    WGPUTextureViewDescriptor view_descriptor = WGPU_TEXTURE_VIEW_DESCRIPTOR_INIT;

    if (pack->texture == NULL) {
        return NULL;
    }
    view_descriptor.dimension = WGPUTextureViewDimension_2DArray;
    view_descriptor.arrayLayerCount = (uint32_t)pack->capacity;
    view_descriptor.mipLevelCount = (uint32_t)level_count(pack->size);
    return wgpuTextureCreateView(pack->texture, &view_descriptor);
}

/**
 * @brief Empreinte d'un bloc d'octets, mot de 32 bits par mot (FNV-1a sur les mots).
 * @param bytes Premier octet.
 * @param size Taille en octets (multiple de 4).
 * @param hash Empreinte de départ.
 * @return Empreinte.
 */
static uint32_t hash_words(const uint8_t *bytes, size_t size, uint32_t hash)
{
    size_t index;

    for (index = 0; index + 4 <= size; index += 4) {
        uint32_t word;

        SDL_memcpy(&word, bytes + index, sizeof(word));
        hash = (hash ^ word) * 16777619u;
    }
    return hash;
}

/** @brief Note le contenu des pages et leur palette (voir ft_render_webgpu_colors.h). */
void ft_render_webgpu_colors_note_pages(FtWebgpuColorPages *pages, const uint8_t *base, int page_count,
                                        size_t available_bytes, int palette_view, const uint32_t *palette)
{
    uint32_t palette_hash = hash_words((const uint8_t *)palette, 256 * sizeof(uint32_t), 2166136261u);
    int page;

    if (pages->texture == NULL) {
        return;
    }
    if (palette_hash != pages->palette_hash || palette_view != pages->palette_view) {
        pages->palette_hash = palette_hash;
        pages->palette_view = palette_view;
        SDL_memset(pages->is_dirty, 1, sizeof(pages->is_dirty));
    }
    if (page_count > pages->page_count) {
        page_count = pages->page_count;
    }
    for (page = 0; page < page_count; ++page) {
        size_t start = (size_t)page * PAGE_BYTES;
        size_t size = start < available_bytes ? SDL_min((size_t)PAGE_BYTES, available_bytes - start) : 0;
        uint32_t hash = ft_render_texture_pack_hash(base + start, size);

        if (hash != pages->page_hashes[page]) {
            FtTexturePackBlock blocks[FT_TEXTURE_PACK_MAX_PAGE_BLOCKS];
            int count = ft_render_texture_pack_page_blocks(base + start, blocks, FT_TEXTURE_PACK_MAX_PAGE_BLOCKS);

            pages->page_hashes[page] = hash;
            pages->is_dirty[page] = 1;
            /* Contenu changé : les images du pack de la page sont à retrouver (fichier, rang, textures). */
            ft_render_webgpu_pack_pages_note(&pages->pack, page, blocks, count);
        }
    }
}

/**
 * @brief Vue d'un niveau d'une page d'une texture de pages (couleurs vraies ou HD).
 * @param texture Texture de pages.
 * @param page Rang de la page.
 * @param level Niveau (0 : 256 × 256).
 * @return Vue à libérer par l'appelant.
 */
static WGPUTextureView level_view(WGPUTexture texture, int page, int level)
{
    WGPUTextureViewDescriptor view_descriptor = WGPU_TEXTURE_VIEW_DESCRIPTOR_INIT;

    view_descriptor.dimension = WGPUTextureViewDimension_2D;
    view_descriptor.baseMipLevel = (uint32_t)level;
    view_descriptor.mipLevelCount = 1;
    view_descriptor.baseArrayLayer = (uint32_t)page;
    view_descriptor.arrayLayerCount = 1;
    return wgpuTextureCreateView(texture, &view_descriptor);
}

/**
 * @brief Commence une passe qui écrit tout un niveau d'une page.
 * @param encoder Encodeur de commandes.
 * @param target Vue du niveau écrit.
 * @return La passe, à terminer par l'appelant.
 */
static WGPURenderPassEncoder begin_level_pass(WGPUCommandEncoder encoder, WGPUTextureView target)
{
    WGPURenderPassColorAttachment attachment = WGPU_RENDER_PASS_COLOR_ATTACHMENT_INIT;
    WGPURenderPassDescriptor pass_descriptor = WGPU_RENDER_PASS_DESCRIPTOR_INIT;

    attachment.view = target;
    attachment.loadOp = WGPULoadOp_Clear;
    attachment.storeOp = WGPUStoreOp_Store;
    pass_descriptor.colorAttachmentCount = 1;
    pass_descriptor.colorAttachments = &attachment;
    return wgpuCommandEncoderBeginRenderPass(encoder, &pass_descriptor);
}

/**
 * @brief Passe d'un triangle qui couvre un niveau d'une page, dont la source est un autre niveau.
 * @param encoder Encodeur de commandes.
 * @param pipeline Réduction ou agrandissement.
 * @param source Vue lue (niveau précédent, ou page d'origine).
 * @param target Vue écrite.
 * @param instance Instance du tracé (agrandissement pour l'agrandissement, 0 sinon).
 */
static void cover_level(WGPUCommandEncoder encoder, WGPURenderPipeline pipeline, WGPUTextureView source,
                        WGPUTextureView target, uint32_t instance)
{
    WGPUBindGroupEntry entry = WGPU_BIND_GROUP_ENTRY_INIT;
    WGPUBindGroupDescriptor group_descriptor = WGPU_BIND_GROUP_DESCRIPTOR_INIT;
    WGPUBindGroup group;
    WGPURenderPassEncoder pass;

    entry.binding = 0;
    entry.textureView = source;
    group_descriptor.layout = s_reduce_layout;
    group_descriptor.entryCount = 1;
    group_descriptor.entries = &entry;
    group = wgpuDeviceCreateBindGroup(s_device, &group_descriptor);
    pass = begin_level_pass(encoder, target);
    wgpuRenderPassEncoderSetPipeline(pass, pipeline);
    wgpuRenderPassEncoderSetBindGroup(pass, 0, group, 0, NULL);
    wgpuRenderPassEncoderDraw(pass, 3, 1, 0, instance);
    wgpuRenderPassEncoderEnd(pass);
    wgpuRenderPassEncoderRelease(pass);
    wgpuBindGroupRelease(group);
}

/**
 * @brief Calcule les niveaux réduits d'une page, du niveau 1 au dernier.
 * @param encoder Encodeur de commandes.
 * @param texture Texture de pages (couleurs vraies ou HD), niveau 0 déjà rempli.
 * @param page Rang de la page.
 * @param levels Nombre de niveaux de la texture.
 */
static void reduce_levels(WGPUCommandEncoder encoder, WGPUTexture texture, int page, int levels)
{
    int level;

    for (level = 1; level < levels; ++level) {
        WGPUTextureView source = level_view(texture, page, level - 1);
        WGPUTextureView target = level_view(texture, page, level);

        cover_level(encoder, s_reduce_pipeline, source, target, 0);
        wgpuTextureViewRelease(target);
        wgpuTextureViewRelease(source);
    }
}

/** @brief Niveaux d'une couche d'un côté donné (voir ft_render_webgpu_colors.h). */
int ft_render_webgpu_colors_level_count(int size)
{
    return level_count(size);
}

/** @brief Calcule les niveaux réduits d'une couche (voir ft_render_webgpu_colors.h). */
void ft_render_webgpu_colors_reduce(WGPUCommandEncoder encoder, WGPUTexture texture, int layer, int levels)
{
    reduce_levels(encoder, texture, layer, levels);
}

/**
 * @brief Met une image (vue 2D d'une texture sRGB) dans un rectangle du niveau 0 d'une couche, à la taille
 *        du rectangle (filtrage lissé) ; le reste de la couche est gardé.
 * @param encoder Encodeur de commandes.
 * @param texture Texture de couches au format sRGB.
 * @param layer Couche écrite.
 * @param x Coin haut gauche du rectangle.
 * @param y Coin haut gauche du rectangle.
 * @param width Taille du rectangle.
 * @param height Taille du rectangle.
 * @param source Vue de l'image.
 */
static void draw_view(WGPUCommandEncoder encoder, WGPUTexture texture, int layer, int x, int y, int width, int height,
                      WGPUTextureView source)
{
    WGPUBindGroupEntry entries[2] = { WGPU_BIND_GROUP_ENTRY_INIT, WGPU_BIND_GROUP_ENTRY_INIT };
    WGPUBindGroupDescriptor group_descriptor = WGPU_BIND_GROUP_DESCRIPTOR_INIT;
    WGPURenderPassColorAttachment attachment = WGPU_RENDER_PASS_COLOR_ATTACHMENT_INIT;
    WGPURenderPassDescriptor pass_descriptor = WGPU_RENDER_PASS_DESCRIPTOR_INIT;
    WGPUTextureView target;
    WGPUBindGroup group;
    WGPURenderPassEncoder pass;

    entries[0].binding = 0;
    entries[0].textureView = source;
    entries[1].binding = 1;
    entries[1].sampler = s_smooth_sampler;
    group_descriptor.layout = s_resize_layout;
    group_descriptor.entryCount = 2;
    group_descriptor.entries = entries;
    group = wgpuDeviceCreateBindGroup(s_device, &group_descriptor);
    target = level_view(texture, layer, 0);
    /* Le reste de la couche (autres images d'un atlas, autres textures d'une page) est gardé. */
    attachment.view = target;
    attachment.loadOp = WGPULoadOp_Load;
    attachment.storeOp = WGPUStoreOp_Store;
    pass_descriptor.colorAttachmentCount = 1;
    pass_descriptor.colorAttachments = &attachment;
    pass = wgpuCommandEncoderBeginRenderPass(encoder, &pass_descriptor);
    wgpuRenderPassEncoderSetViewport(pass, (float)x, (float)y, (float)width, (float)height, 0.0f, 1.0f);
    wgpuRenderPassEncoderSetPipeline(pass, s_resize_pipeline);
    wgpuRenderPassEncoderSetBindGroup(pass, 0, group, 0, NULL);
    wgpuRenderPassEncoderDraw(pass, 3, 1, 0, 0);
    wgpuRenderPassEncoderEnd(pass);
    wgpuRenderPassEncoderRelease(pass);
    wgpuTextureViewRelease(target);
    wgpuBindGroupRelease(group);
}

/** @brief Met une image dans un rectangle d'une couche (voir ft_render_webgpu_colors.h). */
void ft_render_webgpu_colors_draw_image(WGPUCommandEncoder encoder, WGPUTexture texture, int layer, int x, int y,
                                        int width, int height, const uint8_t *pixels, int image_width,
                                        int image_height)
{
    WGPUTextureDescriptor descriptor = WGPU_TEXTURE_DESCRIPTOR_INIT;
    WGPUTexelCopyTextureInfo destination = WGPU_TEXEL_COPY_TEXTURE_INFO_INIT;
    WGPUTexelCopyBufferLayout layout = WGPU_TEXEL_COPY_BUFFER_LAYOUT_INIT;
    WGPUExtent3D extent = WGPU_EXTENT_3D_INIT;
    WGPUTexture image;
    WGPUTextureView source;

    if (s_resize_pipeline == NULL || texture == NULL || width <= 0 || height <= 0) {
        return;
    }
    descriptor.usage = WGPUTextureUsage_TextureBinding | WGPUTextureUsage_CopyDst;
    descriptor.dimension = WGPUTextureDimension_2D;
    descriptor.size.width = (uint32_t)image_width;
    descriptor.size.height = (uint32_t)image_height;
    descriptor.size.depthOrArrayLayers = 1;
    descriptor.format = COLOR_FORMAT;
    image = wgpuDeviceCreateTexture(s_device, &descriptor);
    if (image == NULL) {
        return;
    }
    destination.texture = image;
    layout.bytesPerRow = (uint32_t)image_width * 4u;
    layout.rowsPerImage = (uint32_t)image_height;
    extent.width = (uint32_t)image_width;
    extent.height = (uint32_t)image_height;
    extent.depthOrArrayLayers = 1;
    wgpuQueueWriteTexture(s_queue, &destination, pixels, (size_t)image_width * (size_t)image_height * 4u, &layout,
                          &extent);
    source = wgpuTextureCreateView(image, NULL);
    draw_view(encoder, texture, layer, x, y, width, height, source);
    wgpuTextureViewRelease(source);
    /* La carte graphique garde l'image jusqu'à la fin des commandes qui la lisent. */
    wgpuTextureRelease(image);
}

/**
 * @brief Refait la texture des pages d'un pack avec plus de couches ; toutes les pages sont à remettre.
 * @param pack Pages du pack.
 * @param capacity Couches voulues.
 */
static void grow_pack_texture(FtWebgpuPackPages *pack, int capacity)
{
    WGPUTextureDescriptor descriptor = WGPU_TEXTURE_DESCRIPTOR_INIT;

    if (pack->texture != NULL) {
        wgpuTextureRelease(pack->texture);
    }
    /* Compressées, les pages sont assemblées en couleurs dans une autre texture, puis copiées bloc à bloc. */
    descriptor.usage = WGPUTextureUsage_TextureBinding |
                       (pack->is_compressed ? WGPUTextureUsage_CopyDst | WGPUTextureUsage_CopySrc
                                            : WGPUTextureUsage_RenderAttachment);
    descriptor.dimension = WGPUTextureDimension_2D;
    descriptor.size.width = (uint32_t)pack->size;
    descriptor.size.height = (uint32_t)pack->size;
    descriptor.size.depthOrArrayLayers = (uint32_t)capacity;
    descriptor.mipLevelCount = (uint32_t)level_count(pack->size);
    descriptor.format = pack->is_compressed ? FT_WEBGPU_COMPRESSED_FORMAT : COLOR_FORMAT;
    pack->texture = wgpuDeviceCreateTexture(s_device, &descriptor);
    pack->capacity = pack->texture != NULL ? capacity : 0;
    SDL_memset(pack->layers, 0, sizeof(pack->layers));
    SDL_memset(pack->filled, 0, sizeof(pack->filled));
    pack->are_layers_changed = 1;
    ++pack->texture_serial;
}

/**
 * @brief Texture d'assemblage des pages compressées : une couche en couleurs, au côté des pages.
 * @param pack Pages du pack.
 * @return Non nul si elle existe.
 */
static int ensure_assembly(FtWebgpuPackPages *pack)
{
    WGPUTextureDescriptor descriptor = WGPU_TEXTURE_DESCRIPTOR_INIT;

    if (pack->assembly != NULL) {
        return 1;
    }
    descriptor.usage = WGPUTextureUsage_TextureBinding | WGPUTextureUsage_RenderAttachment;
    descriptor.dimension = WGPUTextureDimension_2D;
    descriptor.size.width = (uint32_t)pack->size;
    descriptor.size.height = (uint32_t)pack->size;
    descriptor.size.depthOrArrayLayers = 1;
    descriptor.mipLevelCount = (uint32_t)level_count(pack->size);
    descriptor.format = COLOR_FORMAT;
    pack->assembly = wgpuDeviceCreateTexture(s_device, &descriptor);
    return pack->assembly != NULL;
}

/**
 * @brief Vide le niveau 0 d'une couche : transparent partout.
 * @param encoder Encodeur de commandes.
 * @param texture Texture de couches.
 * @param layer Couche vidée.
 */
static void clear_layer(WGPUCommandEncoder encoder, WGPUTexture texture, int layer)
{
    WGPUTextureView target = level_view(texture, layer, 0);
    WGPURenderPassEncoder pass = begin_level_pass(encoder, target);

    wgpuRenderPassEncoderEnd(pass);
    wgpuRenderPassEncoderRelease(pass);
    wgpuTextureViewRelease(target);
}

/**
 * @brief Met les images du pack d'une page dans une couche, chacune dans son rectangle, transparent
 *        ailleurs (le tracé y lit la page d'origine), puis calcule ses niveaux réduits.
 * @param encoder Encodeur de commandes.
 * @param pack Pages du pack.
 * @param page Rang de la page.
 * @param target Texture écrite (pages en couleurs, ou assemblage d'une page compressée).
 * @param target_layer Couche écrite.
 * @return Non nul si une image du pack a des pixels transparents.
 */
static int assemble_pack_layer(WGPUCommandEncoder encoder, FtWebgpuPackPages *pack, int page, WGPUTexture target,
                               int target_layer)
{
    const FtTexturePackBlock *blocks = pack->blocks + page * FT_TEXTURE_PACK_MAX_PAGE_BLOCKS;
    int images[FT_TEXTURE_PACK_MAX_PAGE_BLOCKS];
    int has_alpha = 0;
    int index;

    /* Les images de la page sont décodées d'un coup, en parallèle. */
    for (index = 0; index < pack->block_counts[page]; ++index) {
        images[index] = blocks[index].image;
    }
    ft_render_texture_pack_preload(images, pack->block_counts[page]);
    clear_layer(encoder, target, target_layer);
    for (index = 0; index < pack->block_counts[page]; ++index) {
        const FtTexturePackBlock *block = &blocks[index];
        int image_width = 0;
        int image_height = 0;
        int image_alpha = 0;
        const uint8_t *pixels = ft_render_texture_pack_load(block->image, &image_width, &image_height, &image_alpha);

        /* Image illisible : son rectangle reste transparent, d'origine au tracé. */
        if (pixels == NULL) {
            continue;
        }
        ft_render_webgpu_colors_draw_image(encoder, target, target_layer, block->x * pack->size / 256,
                                           block->y * pack->size / 256, block->width * pack->size / 256,
                                           block->height * pack->size / 256, pixels, image_width, image_height);
        has_alpha |= image_alpha;
    }
    reduce_levels(encoder, target, target_layer, level_count(pack->size));
    return has_alpha;
}

/**
 * @brief Nom du fichier du cache d'une page compressée : empreinte de son côté, de ses images (chemin,
 *        taille et date des fichiers) et de leurs rectangles.
 * @param pack Pages du pack.
 * @param page Rang de la page.
 * @param name Reçoit le nom (32 octets).
 */
static void cache_name(const FtWebgpuPackPages *pack, int page, char *name)
{
    const FtTexturePackBlock *blocks = pack->blocks + page * FT_TEXTURE_PACK_MAX_PAGE_BLOCKS;
    uint64_t hash = 14695981039346656037u ^ (uint64_t)pack->size;
    int index;

    for (index = 0; index < pack->block_counts[page]; ++index) {
        uint64_t parts[3];
        int part;

        parts[0] = ft_render_texture_pack_image_stamp(blocks[index].image);
        parts[1] = ((uint64_t)(uint32_t)blocks[index].x << 32) | (uint32_t)blocks[index].y;
        parts[2] = ((uint64_t)(uint32_t)blocks[index].width << 32) | (uint32_t)blocks[index].height;
        for (part = 0; part < 3; ++part) {
            hash = (hash ^ parts[part]) * 1099511628211u;
        }
    }
    SDL_snprintf(name, 32, "%016llx.bc3", (unsigned long long)hash);
}

/**
 * @brief Remplit une couche compressée : relue du cache du pack si la page y est, sinon assemblée,
 *        compressée, puis relue et gardée dans le cache (une fois : les chargements suivants ne décodent
 *        plus aucune image). Le dernier octet du fichier dit si la page a des pixels transparents.
 * Ses commandes partent tout de suite, dans leur propre envoi : la couche est relue aussitôt.
 * @param pack Pages du pack.
 * @param page Rang de la page.
 * @param layer Couche de la page.
 * @return Non nul si une image du pack a des pixels transparents.
 */
static int fill_compressed_layer(FtWebgpuPackPages *pack, int page, int layer)
{
    WGPUCommandEncoder encoder;
    WGPUCommandBuffer commands;
    int levels = level_count(pack->size);
    size_t bytes = ft_render_webgpu_compress_layer_bytes(pack->size, levels);
    char name[32];
    size_t cached_size = 0;
    uint8_t *cached;
    int has_alpha;
    int level;

    cache_name(pack, page, name);
    cached = (uint8_t *)ft_render_texture_pack_read_cache(name, &cached_size);
    if (cached != NULL && cached_size == bytes + 1) {
        ft_render_webgpu_compress_write_layer(s_queue, pack->texture, layer, pack->size, levels, cached);
        has_alpha = cached[bytes];
        ft_render_texture_pack_free_cache(cached);
        return has_alpha;
    }
    ft_render_texture_pack_free_cache(cached);
    if (!ensure_assembly(pack)) {
        return 0;
    }
    encoder = wgpuDeviceCreateCommandEncoder(s_device, NULL);
    has_alpha = assemble_pack_layer(encoder, pack, page, pack->assembly, 0);
    for (level = 0; level < levels; ++level) {
        ft_render_webgpu_compress_level(encoder, pack->assembly, pack->texture, layer, level, pack->size);
    }
    commands = wgpuCommandEncoderFinish(encoder, NULL);
    wgpuQueueSubmit(s_queue, 1, &commands);
    wgpuCommandBufferRelease(commands);
    wgpuCommandEncoderRelease(encoder);
    cached = (uint8_t *)SDL_malloc(bytes + 1);
    if (cached != NULL) {
        if (ft_render_webgpu_compress_read_layer(s_queue, pack->texture, layer, pack->size, levels, cached)) {
            cached[bytes] = (uint8_t)has_alpha;
            ft_render_texture_pack_write_cache(name, cached, bytes + 1);
        }
        SDL_free(cached);
    }
    return has_alpha;
}

/**
 * @brief Remplit la couche d'une page : ses images du pack, transparent ailleurs, et ses niveaux réduits ;
 *        compressés si la carte lit le BC.
 * @param encoder Encodeur de commandes.
 * @param pack Pages du pack.
 * @param page Rang de la page.
 * @param layer Couche de la page.
 * @return Non nul si une image du pack a des pixels transparents.
 */
static int fill_pack_layer(WGPUCommandEncoder encoder, FtWebgpuPackPages *pack, int page, int layer)
{
    return pack->is_compressed ? fill_compressed_layer(pack, page, layer)
                               : assemble_pack_layer(encoder, pack, page, pack->texture, layer);
}

/** @brief Met à jour les pages d'un pack (voir ft_render_webgpu_colors.h). */
void ft_render_webgpu_pack_pages_refresh(WGPUCommandEncoder encoder, FtWebgpuPackPages *pack)
{
    int is_compressed = ft_render_webgpu_compress_is_available();
    int size = ft_render_texture_pack_page_size(pack->kind);
    uint8_t is_used[FT_WEBGPU_COLOR_MAX_PAGES];
    int needed = 0;
    int page;

    if (s_resize_pipeline == NULL) {
        return;
    }
    /* En couleurs, quatre fois plus lourdes, les pages restent plus petites. Compressées, le côté est un
     * multiple de 4 (blocs BC). */
    size = is_compressed ? size & ~3 : SDL_min(size, MAX_COLOR_PACK_SIZE);
    if (size != pack->size || is_compressed != pack->is_compressed) {
        release_pack_texture(pack);
        pack->size = size;
        pack->is_compressed = is_compressed;
    }
    if (size == 0) {
        return;
    }
    for (page = 0; page < FT_WEBGPU_COLOR_MAX_PAGES; ++page) {
        needed += pack->layers[page] != 0u || pack->wanted[page] != 0u;
    }
    if (needed == 0) {
        return;
    }
    if (needed > pack->capacity) {
        /* Quelques couches d'avance : les pages remplacées arrivent souvent une à une. */
        grow_pack_texture(pack, SDL_min(needed + 4, FT_WEBGPU_COLOR_MAX_PAGES));
        if (pack->texture == NULL) {
            return;
        }
    }
    SDL_memset(is_used, 0, sizeof(is_used));
    for (page = 0; page < FT_WEBGPU_COLOR_MAX_PAGES; ++page) {
        if (pack->layers[page] != 0u) {
            is_used[(pack->layers[page] & 0xffffu) - 1u] = 1;
        }
    }
    for (page = 0; page < FT_WEBGPU_COLOR_MAX_PAGES; ++page) {
        int layer;

        if (pack->layers[page] == 0u) {
            if (pack->wanted[page] == 0u) {
                continue;
            }
            for (layer = 0; layer < pack->capacity && is_used[layer]; ++layer) {
            }
            if (layer == pack->capacity) {
                continue;
            }
            is_used[layer] = 1;
            pack->layers[page] = (uint32_t)layer + 1u;
            pack->filled[page] = 0u;
            pack->are_layers_changed = 1;
        }
        /* Les images du pack ne dépendent pas de la palette : une page dont seule la palette a changé (course
         * de démo des menus, éclairs) les garde, sans relire ni décoder les fichiers à chaque image. */
        if (pack->filled[page] == pack->wanted[page]) {
            continue;
        }
        layer = (int)(pack->layers[page] & 0xffffu) - 1;
        pack->layers[page] = (uint32_t)(layer + 1) |
                             (fill_pack_layer(encoder, pack, page, layer) ? 0x10000u : 0u);
        pack->filled[page] = pack->wanted[page];
        pack->are_layers_changed = 1;
    }
}

/** @brief Convertit les pages à refaire et calcule leurs niveaux (voir ft_render_webgpu_colors.h). */
void ft_render_webgpu_colors_refresh(WGPUCommandEncoder encoder, WGPUBindGroup frame_group,
                                     FtWebgpuColorPages *pages)
{
    int page;

    if (pages->texture == NULL || pages->source_group == NULL || s_page_pipeline == NULL ||
        s_reduce_pipeline == NULL || pages->palette_view < 0) {
        return;
    }
    for (page = 0; page < pages->page_count; ++page) {
        WGPUTextureView target;
        WGPURenderPassEncoder pass;

        if (!pages->is_dirty[page]) {
            continue;
        }
        pages->is_dirty[page] = 0;
        target = level_view(pages->texture, page, 0);
        pass = begin_level_pass(encoder, target);
        wgpuRenderPassEncoderSetPipeline(pass, s_page_pipeline);
        wgpuRenderPassEncoderSetBindGroup(pass, 0, frame_group, 0, NULL);
        wgpuRenderPassEncoderSetBindGroup(pass, 1, pages->source_group, 0, NULL);
        wgpuRenderPassEncoderDraw(pass, 3, 1, 0, (uint32_t)page | ((uint32_t)pages->palette_view << 10));
        wgpuRenderPassEncoderEnd(pass);
        wgpuRenderPassEncoderRelease(pass);
        wgpuTextureViewRelease(target);
        reduce_levels(encoder, pages->texture, page, LEVEL_COUNT);
    }
    ft_render_webgpu_pack_pages_refresh(encoder, &pages->pack);
}
