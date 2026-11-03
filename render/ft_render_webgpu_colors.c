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
 * @brief Niveaux d'une page agrandie : ceux d'une page, plus un par doublement.
 * @param scale Agrandissement (1, 2 ou 4).
 * @return Nombre de niveaux jusqu'à un texel.
 */
static int level_count(int scale)
{
    return LEVEL_COUNT + (scale >= 4 ? 2 : scale >= 2 ? 1 : 0);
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
/*
 * Agrandissement (pages HD sans image du pack) : chaque texel prend celui de la page d'origine qui le
 * contient (au plus proche : le dessin d'origine est gardé) ; l'instance porte l'agrandissement.
 */
/** Shader WGSL de la réduction d'un niveau et de l'agrandissement d'une page. */
static const char s_reduce_shader_source[] =
    "@group(0) @binding(0) var source: texture_2d<f32>;\n"
    "struct UpscaleOutput { @builtin(position) position: vec4f, @location(0) @interpolate(flat) scale: u32 };\n"
    "@vertex fn vertex_upscale(@builtin(vertex_index) index: u32, @builtin(instance_index) scale: u32)\n"
    "    -> UpscaleOutput {\n"
    "    let corner = vec2f(f32((index << 1u) & 2u), f32(index & 2u));\n"
    "    var output: UpscaleOutput;\n"
    "    output.position = vec4f(corner * 2.0 - 1.0, 0.0, 1.0);\n"
    "    output.scale = scale;\n"
    "    return output;\n"
    "}\n"
    "@fragment fn fragment_upscale(input: UpscaleOutput) -> @location(0) vec4f {\n"
    "    return textureLoad(source, vec2i(input.position.xy) / i32(input.scale), 0);\n"
    "}\n"
    "@vertex fn vertex_reduce(@builtin(vertex_index) index: u32) -> @builtin(position) vec4f {\n"
    "    let corner = vec2f(f32((index << 1u) & 2u), f32(index & 2u));\n"
    "    return vec4f(corner * 2.0 - 1.0, 0.0, 1.0);\n"
    "}\n"
    "@fragment fn fragment_reduce(@builtin(position) position: vec4f) -> @location(0) vec4f {\n"
    "    let texel = vec2i(position.xy) * 2;\n"
    "    return (textureLoad(source, texel, 0) + textureLoad(source, texel + vec2i(1, 0), 0)\n"
    "        + textureLoad(source, texel + vec2i(0, 1), 0) + textureLoad(source, texel + vec2i(1, 1), 0)) * 0.25;\n"
    "}\n";

static WGPUDevice s_device;
static WGPUQueue s_queue;
/** Conversion d'une page par la palette (niveau 0). */
static WGPURenderPipeline s_page_pipeline;
/** Réduction d'un niveau d'une page. */
static WGPURenderPipeline s_reduce_pipeline;
/** Agrandissement d'une page (pages HD sans image du pack). */
static WGPURenderPipeline s_upscale_pipeline;
/** Disposition du groupe 1 de la conversion : les pages du jeu (R8Uint). */
static WGPUBindGroupLayout s_source_layout;
/** Disposition du groupe 0 de la réduction : le niveau précédent. */
static WGPUBindGroupLayout s_reduce_layout;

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
    WGPUBindGroupLayoutDescriptor layout_descriptor = WGPU_BIND_GROUP_LAYOUT_DESCRIPTOR_INIT;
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
    s_upscale_pipeline =
        create_cover_pipeline(s_reduce_shader_source, "vertex_upscale", "fragment_upscale", &s_reduce_layout, 1);
    return s_page_pipeline != NULL && s_reduce_pipeline != NULL && s_upscale_pipeline != NULL;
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
    if (s_upscale_pipeline != NULL) {
        wgpuRenderPipelineRelease(s_upscale_pipeline);
        s_upscale_pipeline = NULL;
    }
    if (s_source_layout != NULL) {
        wgpuBindGroupLayoutRelease(s_source_layout);
        s_source_layout = NULL;
    }
    if (s_reduce_layout != NULL) {
        wgpuBindGroupLayoutRelease(s_reduce_layout);
        s_reduce_layout = NULL;
    }
}

/** @brief Crée la texture en couleurs vraies d'un jeu de pages (voir ft_render_webgpu_colors.h). */
int ft_render_webgpu_colors_create_pages(FtWebgpuColorPages *pages, WGPUTexture page_texture, int page_count,
                                         int hd_scale)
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
    if (hd_scale == 2 || hd_scale == 4) {
        /* Les images du pack y sont copiées ; les autres pages y sont agrandies. */
        descriptor.usage = WGPUTextureUsage_TextureBinding | WGPUTextureUsage_RenderAttachment | WGPUTextureUsage_CopyDst;
        descriptor.size.width = (uint32_t)(PAGE_SIZE * hd_scale);
        descriptor.size.height = (uint32_t)(PAGE_SIZE * hd_scale);
        descriptor.mipLevelCount = (uint32_t)level_count(hd_scale);
        pages->hd_texture = wgpuDeviceCreateTexture(s_device, &descriptor);
        pages->hd_scale = pages->hd_texture != NULL ? hd_scale : 0;
    }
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
    if (pages->hd_texture != NULL) {
        wgpuTextureRelease(pages->hd_texture);
    }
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

/** @brief Vue de la texture HD (voir ft_render_webgpu_colors.h). */
WGPUTextureView ft_render_webgpu_colors_create_hd_view(const FtWebgpuColorPages *pages)
{
    WGPUTextureViewDescriptor view_descriptor = WGPU_TEXTURE_VIEW_DESCRIPTOR_INIT;

    if (pages->hd_texture == NULL) {
        return NULL;
    }
    view_descriptor.dimension = WGPUTextureViewDimension_2DArray;
    view_descriptor.arrayLayerCount = (uint32_t)pages->page_count;
    view_descriptor.mipLevelCount = (uint32_t)level_count(pages->hd_scale);
    return wgpuTextureCreateView(pages->hd_texture, &view_descriptor);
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

/**
 * @brief Remplit le niveau 0 d'une page HD : l'image du pack, ou la page en couleurs vraies agrandie.
 * @param encoder Encodeur de commandes.
 * @param pages Pages en couleurs vraies, dont la page de rang page vient d'être convertie ; note si la
 *        page HD tient l'image du pack.
 * @param page Rang de la page.
 */
static void fill_hd_page(WGPUCommandEncoder encoder, FtWebgpuColorPages *pages, int page)
{
    uint32_t size = (uint32_t)(PAGE_SIZE * pages->hd_scale);
    const uint8_t *pixels = ft_render_texture_pack_load(pages->page_hashes[page], pages->hd_scale);

    if (pixels != NULL) {
        WGPUTexelCopyTextureInfo destination = WGPU_TEXEL_COPY_TEXTURE_INFO_INIT;
        WGPUTexelCopyBufferLayout layout = WGPU_TEXEL_COPY_BUFFER_LAYOUT_INIT;
        WGPUExtent3D extent = WGPU_EXTENT_3D_INIT;

        destination.texture = pages->hd_texture;
        destination.origin.z = (uint32_t)page;
        layout.bytesPerRow = size * 4u;
        layout.rowsPerImage = size;
        extent.width = size;
        extent.height = size;
        extent.depthOrArrayLayers = 1;
        wgpuQueueWriteTexture(s_queue, &destination, pixels, (size_t)size * size * 4u, &layout, &extent);
        pages->pack_hashes[page] = pages->page_hashes[page];
        pages->has_pack_image[page] = 1;
    } else {
        pages->has_pack_image[page] = 0;
        WGPUTextureView source = level_view(pages->texture, page, 0);
        WGPUTextureView target = level_view(pages->hd_texture, page, 0);

        cover_level(encoder, s_upscale_pipeline, source, target, (uint32_t)pages->hd_scale);
        wgpuTextureViewRelease(target);
        wgpuTextureViewRelease(source);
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
        /* L'image du pack ne dépend pas de la palette : une page dont seule la palette a changé (course
         * de démo des menus, éclairs) la garde, sans relire ni décoder le fichier à chaque image. */
        if (pages->hd_texture != NULL &&
            !(pages->has_pack_image[page] && pages->pack_hashes[page] == pages->page_hashes[page])) {
            fill_hd_page(encoder, pages, page);
            reduce_levels(encoder, pages->hd_texture, page, level_count(pages->hd_scale));
        }
    }
}
