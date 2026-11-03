/**
 * @file ft_render_webgpu_colors.c
 * @brief Pages de texture en couleurs vraies et leurs niveaux réduits (voir ft_render_webgpu_colors.h).
 *
 * Origine : aucune ; ajout de la recomp (docs/GRAPHICS_PLAN.md, étape 2).
 */
#include "render/ft_render_webgpu_colors.h"
#include "render/ft_render_texture_pack.h"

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
 * lumière linéaire (décodés du sRGB).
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
    "    return (textureLoad(source, texel, 0) + textureLoad(source, texel + vec2i(1, 0), 0)\n"
    "        + textureLoad(source, texel + vec2i(0, 1), 0) + textureLoad(source, texel + vec2i(1, 1), 0)) * 0.25;\n"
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
    "@fragment fn fragment_resize(input: ResizeOutput) -> @location(0) vec4f {\n"
    "    return textureSampleLevel(source, image_sampler, input.place, 0.0);\n"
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
    return s_page_pipeline != NULL && s_reduce_pipeline != NULL && s_resize_pipeline != NULL &&
           s_smooth_sampler != NULL;
}

/** @brief Libère les pipelines de conversion et de réduction (voir ft_render_webgpu_colors.h). */
void ft_render_webgpu_colors_destroy(void)
{
    ft_render_texture_pack_release_images();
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

/** @brief Prépare des pages d'un pack, vides (voir ft_render_webgpu_colors.h). */
void ft_render_webgpu_pack_pages_init(FtWebgpuPackPages *pack, int kind)
{
    unsigned serial = pack->texture_serial;

    ft_render_webgpu_pack_pages_release(pack);
    SDL_memset(pack, 0, sizeof(*pack));
    pack->kind = kind;
    SDL_memset(pack->images, 0xff, sizeof(pack->images));
    pack->texture_serial = serial + 1u;
    pack->are_layers_changed = 1;
}

/** @brief Libère la texture des pages d'un pack (voir ft_render_webgpu_colors.h). */
void ft_render_webgpu_pack_pages_release(FtWebgpuPackPages *pack)
{
    if (pack->texture != NULL) {
        wgpuTextureRelease(pack->texture);
        pack->texture = NULL;
        pack->capacity = 0;
        ++pack->texture_serial;
    }
    if (pack->size != 0) {
        SDL_memset(pack->layers, 0, sizeof(pack->layers));
        SDL_memset(pack->is_filled, 0, sizeof(pack->is_filled));
        pack->size = 0;
        pack->are_layers_changed = 1;
    }
}

/** @brief Note le contenu d'une page (voir ft_render_webgpu_colors.h). */
void ft_render_webgpu_pack_pages_note(FtWebgpuPackPages *pack, int page, int image)
{
    if (page < 0 || page >= FT_WEBGPU_COLOR_MAX_PAGES) {
        return;
    }
    pack->images[page] = image;
    /* Une page que le pack ne remplace plus (contenu changé : eau animée) rend sa couche. */
    if (pack->layers[page] != 0u && image < 0) {
        pack->layers[page] = 0u;
        pack->is_filled[page] = 0;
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
            pages->page_hashes[page] = hash;
            pages->is_dirty[page] = 1;
            /* Contenu changé : l'image du pack de la page est à retrouver (fichier et rang). */
            ft_render_webgpu_pack_pages_note(&pages->pack, page, ft_render_texture_pack_page_image(base + start));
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

/** @brief Met une image dans un rectangle d'une couche (voir ft_render_webgpu_colors.h). */
void ft_render_webgpu_colors_draw_image(WGPUCommandEncoder encoder, WGPUTexture texture, int layer, int x, int y,
                                        int width, int height, const uint8_t *pixels, int image_width,
                                        int image_height)
{
    WGPUTextureDescriptor descriptor = WGPU_TEXTURE_DESCRIPTOR_INIT;
    WGPUTexelCopyTextureInfo destination = WGPU_TEXEL_COPY_TEXTURE_INFO_INIT;
    WGPUTexelCopyBufferLayout layout = WGPU_TEXEL_COPY_BUFFER_LAYOUT_INIT;
    WGPUExtent3D extent = WGPU_EXTENT_3D_INIT;
    WGPUBindGroupEntry entries[2] = { WGPU_BIND_GROUP_ENTRY_INIT, WGPU_BIND_GROUP_ENTRY_INIT };
    WGPUBindGroupDescriptor group_descriptor = WGPU_BIND_GROUP_DESCRIPTOR_INIT;
    WGPURenderPassColorAttachment attachment = WGPU_RENDER_PASS_COLOR_ATTACHMENT_INIT;
    WGPURenderPassDescriptor pass_descriptor = WGPU_RENDER_PASS_DESCRIPTOR_INIT;
    WGPUTexture image;
    WGPUTextureView source;
    WGPUTextureView target;
    WGPUBindGroup group;
    WGPURenderPassEncoder pass;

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
    entries[0].binding = 0;
    entries[0].textureView = source;
    entries[1].binding = 1;
    entries[1].sampler = s_smooth_sampler;
    group_descriptor.layout = s_resize_layout;
    group_descriptor.entryCount = 2;
    group_descriptor.entries = entries;
    group = wgpuDeviceCreateBindGroup(s_device, &group_descriptor);
    target = level_view(texture, layer, 0);
    /* Le reste de la couche (autres images d'un atlas) est gardé. */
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
    wgpuTextureViewRelease(source);
    /* La carte graphique garde l'image jusqu'à la fin des commandes qui la lisent. */
    wgpuTextureRelease(image);
}

/**
 * @brief Dit si une page veut une couche : le pack a son image, et elle n'a pas déjà été trouvée
 *        illisible.
 * @param pack Pages du pack.
 * @param page Rang de la page.
 * @return Non nul si elle en veut une.
 */
static int wants_layer(const FtWebgpuPackPages *pack, int page)
{
    return pack->images[page] >= 0 && !(pack->is_filled[page] == 2 && pack->filled[page] == pack->images[page]);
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
    descriptor.usage = WGPUTextureUsage_TextureBinding | WGPUTextureUsage_RenderAttachment;
    descriptor.dimension = WGPUTextureDimension_2D;
    descriptor.size.width = (uint32_t)pack->size;
    descriptor.size.height = (uint32_t)pack->size;
    descriptor.size.depthOrArrayLayers = (uint32_t)capacity;
    descriptor.mipLevelCount = (uint32_t)level_count(pack->size);
    descriptor.format = COLOR_FORMAT;
    pack->texture = wgpuDeviceCreateTexture(s_device, &descriptor);
    pack->capacity = pack->texture != NULL ? capacity : 0;
    SDL_memset(pack->layers, 0, sizeof(pack->layers));
    SDL_memset(pack->is_filled, 0, sizeof(pack->is_filled));
    pack->are_layers_changed = 1;
    ++pack->texture_serial;
}

/** @brief Met à jour les pages d'un pack (voir ft_render_webgpu_colors.h). */
void ft_render_webgpu_pack_pages_refresh(WGPUCommandEncoder encoder, FtWebgpuPackPages *pack)
{
    int size = ft_render_texture_pack_page_size(pack->kind);
    uint8_t is_used[FT_WEBGPU_COLOR_MAX_PAGES];
    int needed = 0;
    int page;

    if (s_resize_pipeline == NULL) {
        return;
    }
    if (size != pack->size) {
        ft_render_webgpu_pack_pages_release(pack);
        pack->size = size;
    }
    if (size == 0) {
        return;
    }
    for (page = 0; page < FT_WEBGPU_COLOR_MAX_PAGES; ++page) {
        needed += pack->layers[page] != 0u || wants_layer(pack, page);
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
        const uint8_t *pixels;
        int image_size = 0;
        int image_height = 0;
        int has_alpha = 0;
        int layer;

        if (pack->layers[page] == 0u) {
            if (!wants_layer(pack, page)) {
                continue;
            }
            for (layer = 0; layer < pack->capacity && is_used[layer]; ++layer) {
            }
            if (layer == pack->capacity) {
                continue;
            }
            is_used[layer] = 1;
            pack->layers[page] = (uint32_t)layer + 1u;
            pack->is_filled[page] = 0;
            pack->are_layers_changed = 1;
        }
        /* L'image du pack ne dépend pas de la palette : une page dont seule la palette a changé (course
         * de démo des menus, éclairs) la garde, sans relire ni décoder le fichier à chaque image. */
        if (pack->is_filled[page] == 1 && pack->filled[page] == pack->images[page]) {
            continue;
        }
        layer = (int)(pack->layers[page] & 0xffffu) - 1;
        pixels = ft_render_texture_pack_load(pack->images[page], &image_size, &image_height, &has_alpha);
        pack->filled[page] = pack->images[page];
        if (pixels == NULL) {
            /* Image illisible : la page reste d'origine, sans relire le fichier à chaque image. */
            pack->is_filled[page] = 2;
            pack->layers[page] = 0u;
            is_used[layer] = 0;
            pack->are_layers_changed = 1;
            continue;
        }
        ft_render_webgpu_colors_draw_image(encoder, pack->texture, layer, 0, 0, pack->size, pack->size, pixels,
                                           image_size, image_height);
        reduce_levels(encoder, pack->texture, layer, level_count(pack->size));
        pack->is_filled[page] = 1;
        pack->layers[page] = (uint32_t)(layer + 1) | (has_alpha ? 0x10000u : 0u);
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
