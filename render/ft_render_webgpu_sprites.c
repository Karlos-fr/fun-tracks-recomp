/**
 * @file ft_render_webgpu_sprites.c
 * @brief Interface du jeu tracée par WebGPU en mode 3D : les sprites (textes, compteurs, jauges,
 * cadres) que le jeu copie après le décor, posés sur la scène 3D.
 *
 * Origine : FUN_WIN.EXE 0x00465CE5 (noyau de copie d'un sprite) et 0x00468DA0 (sprite tourné).
 * Le noyau écrit table[texel × 256 + pixel à l'écran], ce qui fait à la fois la transparence
 * (texel 0 : le pixel reste) et la translucidité (vitres des compteurs) : chaque ligne de la
 * table est ajustée en une couleur c et une transparence a, posées en c + (1 - a) × écran.
 * Chaque sprite est un rectangle (deux triangles) texturé par sa page, découpé au rectangle de
 * découpe du jeu par un ciseau.
 *
 * Pack de textures (docs/TEXTURE_PACKS_PLAN.md) : un sprite dont l'image d'origine est remplacée par le
 * pack est lu dans l'atlas de ces images, à la résolution de l'écran ; l'image remplace la couleur et
 * garde la translucidité d'origine (sa propre transparence s'y ajoute, et sert seule là où l'original
 * est transparent).
 */
#include "render/ft_render_webgpu_sprites.h"
#include "render/ft_render_resources.h"
#include "render/ft_render_texture_pack.h"
#include "render/ft_render_webgpu_atlas.h"

#include "render/ft_render_scene.h"

#include <SDL3/SDL.h>
#include <stddef.h>
#include <string.h>

/** Nombre de pages (256 × 256) gardées sur la carte graphique pour les sprites. */
#define MAX_SPRITE_PAGES 64
/** Nombre de tables de mélange gardées (256 lignes ajustées chacune). */
#define MAX_SPRITE_TABLES 8
/** Taille d'une page en octets. */
#define SPRITE_PAGE_BYTES (256u * 256u)

/** Sommet d'un sprite : position dans l'image du jeu, texel, page (16 bits bas) et table (haut),
 *  rectangle source (premier et dernier texel lus, en u puis v). */
typedef struct SpriteVertex {
    float position[2];
    float texel[2];
    uint32_t page_table;
    float bounds[4];
    float atlas[2];        /* Place dans l'atlas des images du pack (0 à 1), si atlas_info. */
    float atlas_bounds[4]; /* Rectangle de l'image du sprite dans l'atlas (0 à 1), à lire sans en sortir. */
    uint32_t atlas_info;   /* Couche de l'atlas plus un (0 : image d'origine), bit 16 : image transparente,
                              bit 17 : image du pack seule, bit 18 : rectangle plein de couleur color. */
    float color[4];        /* Couleur d'un rectangle plein (bit 18 de atlas_info). */
} SpriteVertex;

/** Taille de l'image du jeu pour le shader. */
typedef struct SpriteFrame {
    float image_size[2];
    float unused[2];
} SpriteFrame;

static WGPUDevice s_device;
static WGPUQueue s_queue;
static WGPURenderPipeline s_pipeline;
static WGPUBindGroupLayout s_layout;
static WGPUBindGroup s_bind_group;
static WGPUBuffer s_frame_buffer;
static WGPUBuffer s_material_buffer;
static WGPUBuffer s_vertex_buffer;
static WGPUTexture s_page_texture;
/** Pages du jeu rangées dans les couches de s_page_texture (NULL : couche libre), et leur zone
 *  déclarée (ft_render_resources) : la couche se libère avec elle. */
static const unsigned char *s_pages[MAX_SPRITE_PAGES];
static int s_page_resources[MAX_SPRITE_PAGES];
static int s_page_count;
/** Tables du jeu ajustées dans s_material_buffer (NULL : place libre), leur zone, et la palette de
 *  cet ajustement. */
static const unsigned char *s_tables[MAX_SPRITE_TABLES];
static int s_table_resources[MAX_SPRITE_TABLES];
static int s_table_count;
static uint32_t s_material_palette[256];
/** Empreinte du contenu de chaque table et rang de la palette de son ajustement : une table n'est
 *  relue que dans l'image qui s'en sert (celle d'une course finie est libérée) et réajustée si son
 *  contenu ou la palette a changé. */
static uint32_t s_table_hashes[MAX_SPRITE_TABLES];
static unsigned s_table_palette_serials[MAX_SPRITE_TABLES];
static unsigned s_palette_serial;
static float s_materials[MAX_SPRITE_TABLES * 256][4];
static SpriteVertex s_vertices[FT_RENDER_SCENE_MAX_SPRITES * 6];
/** Filtrage lissé des images du pack. */
static WGPUSampler s_pack_sampler;
/** Texture d'une couche, liée à la place de l'atlas des images du pack tant qu'il n'existe pas. */
static WGPUTexture s_no_pack_texture;
/** Pages du jeu (pour la liaison) et numéro de la texture de l'atlas du groupe lié. */
static WGPUTextureView s_page_view;
static unsigned s_bound_atlas_serial;

/** Shader WGSL : position dans l'image du jeu, texel de la page, ligne ajustée de la table. */
static const char s_shader_source[] =
    "struct Frame { image_size: vec2f, unused: vec2f };\n"
    "@group(0) @binding(0) var<uniform> frame: Frame;\n"
    "@group(0) @binding(1) var<storage, read> materials: array<vec4f>;\n"
    "@group(0) @binding(2) var pages: texture_2d_array<u32>;\n"
    "@group(0) @binding(3) var atlas: texture_2d_array<f32>;\n"
    "@group(0) @binding(4) var atlas_sampler: sampler;\n"
    "struct VertexInput { @location(0) position: vec2f, @location(1) texel: vec2f,\n"
    "    @location(2) page_table: u32, @location(3) bounds: vec4f, @location(4) atlas_place: vec2f,\n"
    "    @location(5) atlas_bounds: vec4f, @location(6) atlas_info: u32, @location(7) color: vec4f };\n"
    "struct VertexOutput { @builtin(position) position: vec4f, @location(0) texel: vec2f,\n"
    "    @location(1) @interpolate(flat) page_table: u32, @location(2) @interpolate(flat) bounds: vec4f,\n"
    "    @location(3) atlas_place: vec2f, @location(4) @interpolate(flat) atlas_bounds: vec4f,\n"
    "    @location(5) @interpolate(flat) atlas_info: u32, @location(6) @interpolate(flat) color: vec4f };\n"
    "@vertex fn vertex_main(input: VertexInput) -> VertexOutput {\n"
    "    var output: VertexOutput;\n"
    "    output.position = vec4f(input.position.x / frame.image_size.x * 2.0 - 1.0,\n"
    "                            1.0 - input.position.y / frame.image_size.y * 2.0, 0.0, 1.0);\n"
    "    output.texel = input.texel;\n"
    "    output.page_table = input.page_table;\n"
    "    output.bounds = input.bounds;\n"
    "    output.atlas_place = input.atlas_place;\n"
    "    output.atlas_bounds = input.atlas_bounds;\n"
    "    output.atlas_info = input.atlas_info;\n"
    "    output.color = input.color;\n"
    "    return output;\n"
    "}\n"
    /* Le texel lu reste dans le rectangle source du sprite, comme dans le noyau de copie : un
     * pixel du bord, agrandi à l'écran, lisait sinon la rangée voisine de la page (trait au-dessus
     * de « TOTAL TIME »). */
    "fn to_srgb(value: vec3f) -> vec3f {\n"
    "    return select(1.055 * pow(value, vec3f(1.0 / 2.4)) - 0.055, value * 12.92, value <= vec3f(0.0031308));\n"
    "}\n"
    "@fragment fn fragment_main(input: VertexOutput) -> @location(0) vec4f {\n"
    "    let ddx = dpdx(input.atlas_place);\n"
    "    let ddy = dpdy(input.atlas_place);\n"
    "    if ((input.atlas_info & 0x40000u) != 0u) {\n"
    "        return input.color;\n"
    "    }\n"
    "    let page = input.page_table & 0xffffu;\n"
    "    let texel = vec2i(clamp(floor(input.texel), input.bounds.xy, input.bounds.zw)) & vec2i(255);\n"
    "    let index = textureLoad(pages, texel, i32(page), 0).r;\n"
    "    let material = materials[(input.page_table >> 16u) * 256u + index];\n"
    "    if ((input.atlas_info & 0xffffu) == 0u) {\n"
    "        return material;\n"
    "    }\n"
    /* Image du pack : lue dans l'atlas, dans le rectangle du sprite, sans déborder sur ses voisines. */
    "    let point = clamp(input.atlas_place, input.atlas_bounds.xy, input.atlas_bounds.zw);\n"
    "    let image = textureSampleGrad(atlas, atlas_sampler, point, i32((input.atlas_info & 0xffffu) - 1u), ddx, ddy);\n"
    /* Opacité : celle du texel d'origine (vitres translucides des compteurs, sous lesquelles passent
     * l'aiguille et la jauge), multipliée par celle de l'image si elle en a une ; là où l'original est
     * transparent, celle de l'image seule (bords adoucis d'une lettre HD). */
    "    var alpha = material.a;\n"
    /* Sprite d'image (capsule des menus) : l'image seule. */
    "    if ((input.atlas_info & 0x20000u) != 0u) {\n"
    "        alpha = image.a;\n"
    "    } else if ((input.atlas_info & 0x10000u) != 0u) {\n"
    "        alpha = image.a * select(material.a, 1.0, material.a <= 0.0);\n"
    "    }\n"
    "    return vec4f(to_srgb(image.rgb) * alpha, alpha);\n"
    "}\n";

/**
 * @brief Chaîne WebGPU d'une chaîne C.
 * @param text Chaîne C.
 * @return La chaîne WebGPU (sans copie).
 */
static WGPUStringView string_view(const char *text)
{
    WGPUStringView view;

    view.data = text;
    view.length = WGPU_STRLEN;
    return view;
}

/**
 * @brief Tampon de la carte graphique, rempli par la file de commandes.
 * @param size Taille en octets.
 * @param usage Emplois du tampon.
 * @return Le tampon.
 */
static WGPUBuffer create_buffer(uint64_t size, WGPUBufferUsage usage)
{
    WGPUBufferDescriptor descriptor = WGPU_BUFFER_DESCRIPTOR_INIT;

    descriptor.size = size;
    descriptor.usage = usage | WGPUBufferUsage_CopyDst;
    return wgpuDeviceCreateBuffer(s_device, &descriptor);
}

/**
 * @brief Pipeline des sprites : mélange c + (1 - a) × écran, sans profondeur.
 * @param color_format Format de la surface.
 * @return 1, ou 0 en cas d'échec.
 */
static int create_pipeline(WGPUTextureFormat color_format)
{
    WGPUShaderSourceWGSL wgsl = WGPU_SHADER_SOURCE_WGSL_INIT;
    WGPUShaderModuleDescriptor module_descriptor = WGPU_SHADER_MODULE_DESCRIPTOR_INIT;
    WGPUShaderModule module;
    WGPUBindGroupLayoutEntry entries[5] = { WGPU_BIND_GROUP_LAYOUT_ENTRY_INIT, WGPU_BIND_GROUP_LAYOUT_ENTRY_INIT,
        WGPU_BIND_GROUP_LAYOUT_ENTRY_INIT, WGPU_BIND_GROUP_LAYOUT_ENTRY_INIT, WGPU_BIND_GROUP_LAYOUT_ENTRY_INIT };
    WGPUBindGroupLayoutDescriptor layout_descriptor = WGPU_BIND_GROUP_LAYOUT_DESCRIPTOR_INIT;
    WGPUPipelineLayoutDescriptor pipeline_layout_descriptor = WGPU_PIPELINE_LAYOUT_DESCRIPTOR_INIT;
    WGPUPipelineLayout pipeline_layout;
    WGPUVertexAttribute attributes[8] = { WGPU_VERTEX_ATTRIBUTE_INIT, WGPU_VERTEX_ATTRIBUTE_INIT,
                                          WGPU_VERTEX_ATTRIBUTE_INIT, WGPU_VERTEX_ATTRIBUTE_INIT,
                                          WGPU_VERTEX_ATTRIBUTE_INIT, WGPU_VERTEX_ATTRIBUTE_INIT,
                                          WGPU_VERTEX_ATTRIBUTE_INIT, WGPU_VERTEX_ATTRIBUTE_INIT };
    WGPUVertexBufferLayout vertex_layout = WGPU_VERTEX_BUFFER_LAYOUT_INIT;
    WGPUColorTargetState target = WGPU_COLOR_TARGET_STATE_INIT;
    WGPUBlendState blend = WGPU_BLEND_STATE_INIT;
    WGPUFragmentState fragment = WGPU_FRAGMENT_STATE_INIT;
    WGPURenderPipelineDescriptor pipeline_descriptor = WGPU_RENDER_PIPELINE_DESCRIPTOR_INIT;

    wgsl.code = string_view(s_shader_source);
    module_descriptor.nextInChain = &wgsl.chain;
    module = wgpuDeviceCreateShaderModule(s_device, &module_descriptor);
    if (module == NULL) {
        return 0;
    }
    entries[0].binding = 0;
    entries[0].visibility = WGPUShaderStage_Vertex;
    entries[0].buffer.type = WGPUBufferBindingType_Uniform;
    entries[1].binding = 1;
    entries[1].visibility = WGPUShaderStage_Fragment;
    entries[1].buffer.type = WGPUBufferBindingType_ReadOnlyStorage;
    entries[2].binding = 2;
    entries[2].visibility = WGPUShaderStage_Fragment;
    entries[2].texture.sampleType = WGPUTextureSampleType_Uint;
    entries[2].texture.viewDimension = WGPUTextureViewDimension_2DArray;
    entries[3].binding = 3;
    entries[3].visibility = WGPUShaderStage_Fragment;
    entries[3].texture.sampleType = WGPUTextureSampleType_Float;
    entries[3].texture.viewDimension = WGPUTextureViewDimension_2DArray;
    entries[4].binding = 4;
    entries[4].visibility = WGPUShaderStage_Fragment;
    entries[4].sampler.type = WGPUSamplerBindingType_Filtering;
    layout_descriptor.entryCount = 5;
    layout_descriptor.entries = entries;
    s_layout = wgpuDeviceCreateBindGroupLayout(s_device, &layout_descriptor);
    pipeline_layout_descriptor.bindGroupLayoutCount = 1;
    pipeline_layout_descriptor.bindGroupLayouts = &s_layout;
    pipeline_layout = wgpuDeviceCreatePipelineLayout(s_device, &pipeline_layout_descriptor);

    attributes[0].format = WGPUVertexFormat_Float32x2;
    attributes[0].offset = 0;
    attributes[0].shaderLocation = 0;
    attributes[1].format = WGPUVertexFormat_Float32x2;
    attributes[1].offset = 8;
    attributes[1].shaderLocation = 1;
    attributes[2].format = WGPUVertexFormat_Uint32;
    attributes[2].offset = 16;
    attributes[2].shaderLocation = 2;
    attributes[3].format = WGPUVertexFormat_Float32x4;
    attributes[3].offset = 20;
    attributes[3].shaderLocation = 3;
    attributes[4].format = WGPUVertexFormat_Float32x2;
    attributes[4].offset = offsetof(SpriteVertex, atlas);
    attributes[4].shaderLocation = 4;
    attributes[5].format = WGPUVertexFormat_Float32x4;
    attributes[5].offset = offsetof(SpriteVertex, atlas_bounds);
    attributes[5].shaderLocation = 5;
    attributes[6].format = WGPUVertexFormat_Uint32;
    attributes[6].offset = offsetof(SpriteVertex, atlas_info);
    attributes[6].shaderLocation = 6;
    attributes[7].format = WGPUVertexFormat_Float32x4;
    attributes[7].offset = offsetof(SpriteVertex, color);
    attributes[7].shaderLocation = 7;
    vertex_layout.stepMode = WGPUVertexStepMode_Vertex;
    vertex_layout.arrayStride = sizeof(SpriteVertex);
    vertex_layout.attributeCount = 8;
    vertex_layout.attributes = attributes;

    blend.color.operation = WGPUBlendOperation_Add;
    blend.color.srcFactor = WGPUBlendFactor_One;
    blend.color.dstFactor = WGPUBlendFactor_OneMinusSrcAlpha;
    blend.alpha.operation = WGPUBlendOperation_Add;
    blend.alpha.srcFactor = WGPUBlendFactor_Zero;
    blend.alpha.dstFactor = WGPUBlendFactor_One;
    target.format = color_format;
    target.blend = &blend;
    fragment.module = module;
    fragment.entryPoint = string_view("fragment_main");
    fragment.targetCount = 1;
    fragment.targets = &target;
    pipeline_descriptor.layout = pipeline_layout;
    pipeline_descriptor.vertex.module = module;
    pipeline_descriptor.vertex.entryPoint = string_view("vertex_main");
    pipeline_descriptor.vertex.bufferCount = 1;
    pipeline_descriptor.vertex.buffers = &vertex_layout;
    pipeline_descriptor.primitive.topology = WGPUPrimitiveTopology_TriangleList;
    pipeline_descriptor.fragment = &fragment;
    s_pipeline = wgpuDeviceCreateRenderPipeline(s_device, &pipeline_descriptor);
    wgpuPipelineLayoutRelease(pipeline_layout);
    wgpuShaderModuleRelease(module);
    return s_pipeline != NULL;
}

/**
 * @brief Lie les tampons et les textures du tracé : refait quand la texture des images du pack change.
 * @return Non nul si la liaison est faite.
 */
static int bind_group(void)
{
    WGPUTextureViewDescriptor view_descriptor = WGPU_TEXTURE_VIEW_DESCRIPTOR_INIT;
    WGPUBindGroupEntry entries[5] = { WGPU_BIND_GROUP_ENTRY_INIT, WGPU_BIND_GROUP_ENTRY_INIT, WGPU_BIND_GROUP_ENTRY_INIT,
                                      WGPU_BIND_GROUP_ENTRY_INIT, WGPU_BIND_GROUP_ENTRY_INIT };
    WGPUBindGroupDescriptor descriptor = WGPU_BIND_GROUP_DESCRIPTOR_INIT;
    WGPUTextureView pack_view = ft_render_webgpu_atlas_create_view();
    int entry;

    if (pack_view == NULL) {
        view_descriptor.dimension = WGPUTextureViewDimension_2DArray;
        view_descriptor.arrayLayerCount = 1;
        pack_view = wgpuTextureCreateView(s_no_pack_texture, &view_descriptor);
    }
    if (s_bind_group != NULL) {
        wgpuBindGroupRelease(s_bind_group);
    }
    entries[0].buffer = s_frame_buffer;
    entries[0].size = sizeof(SpriteFrame);
    entries[1].buffer = s_material_buffer;
    entries[1].size = sizeof(s_materials);
    entries[2].textureView = s_page_view;
    entries[3].textureView = pack_view;
    entries[4].sampler = s_pack_sampler;
    for (entry = 0; entry < 5; ++entry) {
        entries[entry].binding = (uint32_t)entry;
    }
    descriptor.layout = s_layout;
    descriptor.entryCount = 5;
    descriptor.entries = entries;
    s_bind_group = wgpuDeviceCreateBindGroup(s_device, &descriptor);
    wgpuTextureViewRelease(pack_view);
    s_bound_atlas_serial = ft_render_webgpu_atlas_serial();
    return s_bind_group != NULL;
}

/**
 * @brief Prépare le tracé des sprites (pipeline, pages, tables).
 * @param device Périphérique WebGPU.
 * @param queue File de commandes.
 * @param color_format Format de la surface de la fenêtre.
 * @return 1 en cas de succès, 0 sinon.
 */
int ft_render_webgpu_sprites_create(WGPUDevice device, WGPUQueue queue, WGPUTextureFormat color_format)
{
    WGPUTextureDescriptor texture_descriptor = WGPU_TEXTURE_DESCRIPTOR_INIT;
    WGPUTextureViewDescriptor view_descriptor = WGPU_TEXTURE_VIEW_DESCRIPTOR_INIT;
    WGPUSamplerDescriptor sampler_descriptor = WGPU_SAMPLER_DESCRIPTOR_INIT;

    s_device = device;
    s_queue = queue;
    s_page_count = 0;
    s_table_count = 0;
    if (!create_pipeline(color_format)) {
        return 0;
    }
    s_frame_buffer = create_buffer(sizeof(SpriteFrame), WGPUBufferUsage_Uniform);
    s_material_buffer = create_buffer(sizeof(s_materials), WGPUBufferUsage_Storage);
    s_vertex_buffer = create_buffer(sizeof(s_vertices), WGPUBufferUsage_Vertex);
    texture_descriptor.usage = WGPUTextureUsage_TextureBinding | WGPUTextureUsage_CopyDst;
    texture_descriptor.dimension = WGPUTextureDimension_2D;
    texture_descriptor.size.width = 256;
    texture_descriptor.size.height = 256;
    texture_descriptor.size.depthOrArrayLayers = MAX_SPRITE_PAGES;
    texture_descriptor.format = WGPUTextureFormat_R8Uint;
    s_page_texture = wgpuDeviceCreateTexture(s_device, &texture_descriptor);
    view_descriptor.dimension = WGPUTextureViewDimension_2DArray;
    view_descriptor.arrayLayerCount = MAX_SPRITE_PAGES;
    s_page_view = wgpuTextureCreateView(s_page_texture, &view_descriptor);
    texture_descriptor.usage = WGPUTextureUsage_TextureBinding;
    texture_descriptor.size.width = 1;
    texture_descriptor.size.height = 1;
    texture_descriptor.size.depthOrArrayLayers = 1;
    texture_descriptor.format = WGPUTextureFormat_RGBA8UnormSrgb;
    s_no_pack_texture = wgpuDeviceCreateTexture(s_device, &texture_descriptor);
    sampler_descriptor.magFilter = WGPUFilterMode_Linear;
    sampler_descriptor.minFilter = WGPUFilterMode_Linear;
    sampler_descriptor.mipmapFilter = WGPUMipmapFilterMode_Linear;
    s_pack_sampler = wgpuDeviceCreateSampler(s_device, &sampler_descriptor);
    return ft_render_webgpu_atlas_create(s_device, s_queue) && s_frame_buffer != NULL &&
           s_material_buffer != NULL && s_vertex_buffer != NULL && s_page_texture != NULL &&
           s_no_pack_texture != NULL && s_pack_sampler != NULL && bind_group();
}

/** @brief Libère le pipeline, les pages et les tables. */
void ft_render_webgpu_sprites_destroy(void)
{
    if (s_bind_group != NULL) {
        wgpuBindGroupRelease(s_bind_group);
        s_bind_group = NULL;
    }
    ft_render_webgpu_atlas_destroy();
    if (s_page_view != NULL) {
        wgpuTextureViewRelease(s_page_view);
        s_page_view = NULL;
    }
    if (s_no_pack_texture != NULL) {
        wgpuTextureRelease(s_no_pack_texture);
        s_no_pack_texture = NULL;
    }
    if (s_pack_sampler != NULL) {
        wgpuSamplerRelease(s_pack_sampler);
        s_pack_sampler = NULL;
    }
    if (s_page_texture != NULL) {
        wgpuTextureRelease(s_page_texture);
        s_page_texture = NULL;
    }
    if (s_vertex_buffer != NULL) {
        wgpuBufferRelease(s_vertex_buffer);
        s_vertex_buffer = NULL;
    }
    if (s_material_buffer != NULL) {
        wgpuBufferRelease(s_material_buffer);
        s_material_buffer = NULL;
    }
    if (s_frame_buffer != NULL) {
        wgpuBufferRelease(s_frame_buffer);
        s_frame_buffer = NULL;
    }
    if (s_pipeline != NULL) {
        wgpuRenderPipelineRelease(s_pipeline);
        s_pipeline = NULL;
    }
    if (s_layout != NULL) {
        wgpuBindGroupLayoutRelease(s_layout);
        s_layout = NULL;
    }
    s_page_count = 0;
    s_table_count = 0;
}

/**
 * @brief Couche de la page (ajoutée à sa première rencontre).
 * @param page Page de sprite.
 * @return Le rang de la couche, ou -1 si toutes sont prises.
 */
static int find_page(const unsigned char *page)
{
    int resource = ft_render_resource_find(FT_RENDER_RESOURCE_IMAGE_PAGE, page, SPRITE_PAGE_BYTES, NULL);
    int index;
    int slot = -1;

    if (resource < 0) {
        return -1; /* Page hors du registre d'images : pas lue. */
    }
    for (index = 0; index < s_page_count; ++index) {
        if (s_pages[index] == page) {
            return index;
        }
        if (s_pages[index] == NULL && slot < 0) {
            slot = index;
        }
    }
    if (slot < 0) {
        if (s_page_count == MAX_SPRITE_PAGES) {
            return -1;
        }
        slot = s_page_count++;
    }
    s_pages[slot] = page;
    s_page_resources[slot] = resource;
    return slot;
}

/** @brief Oublie les pages et tables tirées d'une zone libérée (voir ft_render_webgpu_sprites.h). */
void ft_render_webgpu_sprites_forget_resource(int resource)
{
    int index;

    for (index = 0; index < s_page_count; ++index) {
        if (s_pages[index] != NULL && (resource < 0 || s_page_resources[index] == resource)) {
            s_pages[index] = NULL;
        }
    }
    for (index = 0; index < s_table_count; ++index) {
        if (s_tables[index] != NULL && (resource < 0 || s_table_resources[index] == resource)) {
            s_tables[index] = NULL;
        }
    }
    while (s_page_count > 0 && s_pages[s_page_count - 1] == NULL) {
        --s_page_count;
    }
    while (s_table_count > 0 && s_tables[s_table_count - 1] == NULL) {
        --s_table_count;
    }
}

/**
 * @brief Envoie une page à la carte graphique (son contenu peut changer d'une image à l'autre).
 * @param layer Rang de la couche.
 */
static void upload_page(int layer)
{
    WGPUTexelCopyTextureInfo destination = WGPU_TEXEL_COPY_TEXTURE_INFO_INIT;
    WGPUTexelCopyBufferLayout layout = WGPU_TEXEL_COPY_BUFFER_LAYOUT_INIT;
    WGPUExtent3D size = WGPU_EXTENT_3D_INIT;

    destination.texture = s_page_texture;
    destination.origin.z = (uint32_t)layer;
    layout.bytesPerRow = 256;
    layout.rowsPerImage = 256;
    size.width = 256;
    size.height = 256;
    size.depthOrArrayLayers = 1;
    wgpuQueueWriteTexture(s_queue, &destination, (const void *)s_pages[layer], SPRITE_PAGE_BYTES, &layout, &size);
}

/**
 * @brief Ajuste les 256 lignes d'une table (ligne = texel du sprite).
 * @param slot Emplacement de la table.
 * @param palette Palette, 256 mots 0xAARRGGBB.
 */
static void fit_table(int slot, const uint32_t *palette)
{
    int row;

    for (row = 0; row < 256; ++row) {
        ft_render_webgpu_fit_blend_row(s_tables[slot] + (size_t)row * 256u, palette, s_materials[slot * 256 + row]);
    }
}

/**
 * @brief Empreinte d'une table (FNV-1a sur ses 64 Ko).
 * @param table Table.
 * @return L'empreinte.
 */
static uint32_t hash_table(const unsigned char *table)
{
    uint32_t hash = 2166136261u;
    size_t index;

    for (index = 0; index < 65536u; ++index) {
        hash = (hash ^ table[index]) * 16777619u;
    }
    return hash;
}

/**
 * @brief Emplacement de la table, ajustée si elle est nouvelle, si son contenu a changé ou si la palette a
 *        changé depuis son ajustement.
 * @param table Table.
 * @param palette Palette, 256 mots 0xAARRGGBB.
 * @param is_checked Tables déjà vérifiées dans l'image (une seule fois chacune).
 * @return L'emplacement, ou -1 si tous sont pris.
 */
static int find_table(const unsigned char *table, const uint32_t *palette, unsigned char *is_checked)
{
    int index;
    uint32_t hash;

    int resource = ft_render_resource_find(FT_RENDER_RESOURCE_COLOR_TABLE, table, 65536u, NULL);
    int slot = -1;

    if (resource < 0) {
        return -1; /* Table hors des zones déclarées : pas lue. */
    }
    for (index = 0; index < s_table_count; ++index) {
        if (s_tables[index] == table) {
            break;
        }
        if (s_tables[index] == NULL && slot < 0) {
            slot = index;
        }
    }
    if (index == s_table_count) {
        if (slot < 0) {
            if (s_table_count == MAX_SPRITE_TABLES) {
                return -1;
            }
            slot = s_table_count++;
        }
        index = slot;
        s_tables[index] = table;
        s_table_resources[index] = resource;
        s_table_palette_serials[index] = s_palette_serial - 1u;
        is_checked[index] = 0;
    }
    if (!is_checked[index]) {
        is_checked[index] = 1;
        hash = hash_table(table);
        if (hash != s_table_hashes[index] || s_table_palette_serials[index] != s_palette_serial) {
            s_table_hashes[index] = hash;
            s_table_palette_serials[index] = s_palette_serial;
            fit_table(index, palette);
        }
    }
    return index;
}

/**
 * @brief Rectangle de découpe d'un sprite dans la surface (ciseau).
 * @param clip Découpe du sprite dans l'image du jeu.
 * @param shift Décalage de son accroche, en pixels de l'image du jeu.
 * @param area Zone d'affichage.
 * @param surface_width Largeur de la surface.
 * @param surface_height Hauteur de la surface.
 * @param rect Reçoit le rectangle.
 * @return Non nul, ou 0 s'il est vide.
 */
static int sprite_scissor(const FtRenderViewport *clip, float shift, const FtRenderDisplayArea *area,
                          int surface_width, int surface_height, uint32_t rect[4])
{
    float scale_x = area->width / (float)area->image_width;
    float scale_y = area->height / (float)area->image_height;
    float left = area->x + ((float)clip->left + shift) * scale_x;
    float top = area->y + (float)clip->top * scale_y;
    float right = area->x + ((float)(clip->right + 1) + shift) * scale_x;
    float bottom = area->y + (float)(clip->bottom + 1) * scale_y;

    if (left < 0.0f) left = 0.0f;
    if (top < 0.0f) top = 0.0f;
    if (right > (float)surface_width) right = (float)surface_width;
    if (bottom > (float)surface_height) bottom = (float)surface_height;
    if (right <= left || bottom <= top) {
        return 0;
    }
    rect[0] = (uint32_t)(left + 0.5f);
    rect[1] = (uint32_t)(top + 0.5f);
    rect[2] = (uint32_t)(right + 0.5f) - rect[0];
    rect[3] = (uint32_t)(bottom + 0.5f) - rect[1];
    return rect[2] > 0 && rect[3] > 0;
}

/**
 * @brief Trace les sprites d'interface de l'image par-dessus la surface
 *        (voir ft_render_webgpu_sprites.h).
 */
void ft_render_webgpu_sprites_draw(WGPUCommandEncoder encoder, WGPUTextureView color_view,
                                   int surface_width, int surface_height,
                                   const FtRenderDisplayArea *game_area, const uint32_t *palette,
                                   int wide_image_width)
{
    FtRenderDisplayArea wide_area = *game_area;
    const FtRenderDisplayArea *area = &wide_area;
    float shifts[FT_RENDER_SCENE_MAX_SPRITES];
    static const int corners[6] = { 0, 1, 2, 1, 2, 3 };
    static unsigned char s_page_uploaded[MAX_SPRITE_PAGES];
    static unsigned char s_table_checked[MAX_SPRITE_TABLES];
    const FtRenderSceneSprite *sprites;
    SpriteFrame frame;
    WGPURenderPassColorAttachment color = WGPU_RENDER_PASS_COLOR_ATTACHMENT_INIT;
    WGPURenderPassDescriptor pass_descriptor = WGPU_RENDER_PASS_DESCRIPTOR_INIT;
    WGPURenderPassEncoder pass;
    int sprite_count;
    int drawn = 0;
    int index;
    int corner;
    int layers[FT_RENDER_SCENE_MAX_SPRITES];
    FtTexturePackRegion region = { 0 };
    FtWebgpuAtlasPlace place = { 0 };
    int has_image;

    sprites = ft_render_scene_get_sprites(&sprite_count);
    if (s_pipeline == NULL || sprite_count == 0) {
        return;
    }
    if (game_area->image_height > 0) {
        ft_render_webgpu_atlas_set_screen_scale(game_area->height / (float)game_area->image_height);
    }
    /* Écran large : l'image élargie couvre la place des vues élargies ; chaque sprite y prend la
     * marge de l'image, plus le déplacement du bord de sa vue auquel il est accroché. */
    if (wide_image_width > game_area->image_width) {
        wide_area.x = game_area->wide_x;
        wide_area.width = game_area->wide_width;
        wide_area.image_width = wide_image_width;
    }
    for (index = 0; index < sprite_count; ++index) {
        shifts[index] = wide_image_width > game_area->image_width
                            ? ft_render_scene_anchor_shift(sprites[index].view, sprites[index].anchor,
                                                           game_area->image_width, wide_image_width)
                            : 0.0f;
    }
    /* Palette changée : les lignes de mélange des tables servies sont à refaire (find_table). */
    if (memcmp(s_material_palette, palette, sizeof(s_material_palette)) != 0) {
        memcpy(s_material_palette, palette, sizeof(s_material_palette));
        ++s_palette_serial;
    }
    memset(s_page_uploaded, 0, sizeof(s_page_uploaded));
    memset(s_table_checked, 0, sizeof(s_table_checked));
    for (index = 0; index < sprite_count; ++index) {
        const FtRenderSceneSprite *sprite = &sprites[index];
        /* Sprite d'image : une image du pack posée telle quelle (capsules des menus), sans page du jeu ;
         * sans image non plus, un rectangle plein d'une couleur (barres des curseurs des menus). */
        int is_solid = sprite->page == NULL && sprite->image < 0;
        int is_image = sprite->page == NULL && !is_solid;
        int layer = sprite->page == NULL ? 0 : find_page(sprite->page);
        int table = sprite->page == NULL ? 0 : find_table(sprite->table, palette, s_table_checked);

        layers[index] = -1;
        if (layer < 0 || table < 0 ||
            (is_image && !ft_render_webgpu_atlas_place(encoder, sprite->image, (int)sprite->image_width,
                                                       (int)sprite->image_height, &place))) {
            continue;
        }
        if (sprite->page != NULL && !s_page_uploaded[layer]) {
            upload_page(layer);
            s_page_uploaded[layer] = 1;
        }
        layers[index] = drawn;
        /* Rectangle source : du plus petit texel lu au dernier (bord droit et bas exclus). */
        float u_min = SDL_min(SDL_min(sprite->u[0], sprite->u[1]), SDL_min(sprite->u[2], sprite->u[3]));
        float u_max = SDL_max(SDL_max(sprite->u[0], sprite->u[1]), SDL_max(sprite->u[2], sprite->u[3]));
        float v_min = SDL_min(SDL_min(sprite->v[0], sprite->v[1]), SDL_min(sprite->v[2], sprite->v[3]));
        float v_max = SDL_max(SDL_max(sprite->v[0], sprite->v[1]), SDL_max(sprite->v[2], sprite->v[3]));
        /* Image du pack : celle d'où vient le rectangle du sprite, à sa place dans l'atlas. */
        if (is_solid) {
            has_image = 0;
        } else if (is_image) {
            /* u et v sont déjà en pixels de l'image d'origine. */
            SDL_zero(region);
            region.image = sprite->image;
            region.image_width = (int)sprite->image_width;
            region.image_height = (int)sprite->image_height;
            has_image = 1;
        } else {
            has_image = ft_render_texture_pack_region(sprite->page, (int)SDL_floorf(u_min) & 255,
                                                      (int)SDL_floorf(v_min) & 255, &region) &&
                        ft_render_webgpu_atlas_place(encoder, region.image, region.image_width,
                                                     region.image_height, &place);
        }
        for (corner = 0; corner < 6; ++corner) {
            SpriteVertex *vertex = &s_vertices[drawn * 6 + corner];
            int k = corners[corner];

            vertex->position[0] = sprite->x[k] + shifts[index];
            vertex->position[1] = sprite->y[k];
            vertex->texel[0] = sprite->u[k];
            vertex->texel[1] = sprite->v[k];
            vertex->page_table = ((uint32_t)table << 16) | (uint32_t)layer;
            vertex->bounds[0] = SDL_floorf(u_min);
            vertex->bounds[1] = SDL_floorf(v_min);
            vertex->bounds[2] = SDL_max(SDL_ceilf(u_max) - 1.0f, SDL_floorf(u_min));
            vertex->bounds[3] = SDL_max(SDL_ceilf(v_max) - 1.0f, SDL_floorf(v_min));
            if (has_image) {
                /* Pixels de l'atlas par pixel de l'image d'origine, et place d'un texel de la page. */
                float scale_x = place.width / (float)region.image_width;
                float scale_y = place.height / (float)region.image_height;
                float origin_x = place.x + (float)(region.image_x - region.column) * scale_x;
                float origin_y = place.y + (float)(region.image_y - region.row) * scale_y;

                vertex->atlas[0] = (origin_x + sprite->u[k] * scale_x) / FT_WEBGPU_ATLAS_SIZE;
                vertex->atlas[1] = (origin_y + sprite->v[k] * scale_y) / FT_WEBGPU_ATLAS_SIZE;
                vertex->atlas_bounds[0] = (origin_x + SDL_floorf(u_min) * scale_x + 0.5f) / FT_WEBGPU_ATLAS_SIZE;
                vertex->atlas_bounds[1] = (origin_y + SDL_floorf(v_min) * scale_y + 0.5f) / FT_WEBGPU_ATLAS_SIZE;
                vertex->atlas_bounds[2] = (origin_x + SDL_ceilf(u_max) * scale_x - 0.5f) / FT_WEBGPU_ATLAS_SIZE;
                vertex->atlas_bounds[3] = (origin_y + SDL_ceilf(v_max) * scale_y - 0.5f) / FT_WEBGPU_ATLAS_SIZE;
                vertex->atlas_info = (uint32_t)(place.layer + 1) | (place.has_alpha ? 0x10000u : 0u) |
                                     (is_image ? 0x20000u : 0u);
            } else {
                SDL_zeroa(vertex->atlas);
                SDL_zeroa(vertex->atlas_bounds);
                vertex->atlas_info = is_solid ? 0x40000u : 0u;
            }
            if (is_solid) {
                uint32_t rgb = s_material_palette[sprite->color & 255];

                vertex->color[0] = (float)((rgb >> 16) & 255u) / 255.0f;
                vertex->color[1] = (float)((rgb >> 8) & 255u) / 255.0f;
                vertex->color[2] = (float)(rgb & 255u) / 255.0f;
                vertex->color[3] = 1.0f;
            } else {
                SDL_zeroa(vertex->color);
            }
        }
        ++drawn;
    }
    if (drawn == 0) {
        return;
    }
    /* Atlas des images du pack : niveaux des couches remplies, liaison refaite avec sa texture. */
    ft_render_webgpu_atlas_finish(encoder);
    if (ft_render_webgpu_atlas_serial() != s_bound_atlas_serial && !bind_group()) {
        return;
    }
    frame.image_size[0] = (float)area->image_width;
    frame.image_size[1] = (float)area->image_height;
    frame.unused[0] = 0.0f;
    frame.unused[1] = 0.0f;
    wgpuQueueWriteBuffer(s_queue, s_frame_buffer, 0, &frame, sizeof(frame));
    wgpuQueueWriteBuffer(s_queue, s_material_buffer, 0, s_materials, sizeof(s_materials));
    wgpuQueueWriteBuffer(s_queue, s_vertex_buffer, 0, s_vertices, sizeof(SpriteVertex) * 6u * (size_t)drawn);

    color.view = color_view;
    color.loadOp = WGPULoadOp_Load;
    color.storeOp = WGPUStoreOp_Store;
    pass_descriptor.colorAttachmentCount = 1;
    pass_descriptor.colorAttachments = &color;
    pass = wgpuCommandEncoderBeginRenderPass(encoder, &pass_descriptor);
    wgpuRenderPassEncoderSetViewport(pass, area->x, area->y, area->width, area->height, 0.0f, 1.0f);
    wgpuRenderPassEncoderSetPipeline(pass, s_pipeline);
    wgpuRenderPassEncoderSetBindGroup(pass, 0, s_bind_group, 0, NULL);
    wgpuRenderPassEncoderSetVertexBuffer(pass, 0, s_vertex_buffer, 0, sizeof(SpriteVertex) * 6u * (size_t)drawn);
    /* Dans l'ordre du jeu, chacun découpé à son rectangle. */
    for (index = 0; index < sprite_count; ++index) {
        uint32_t rect[4];

        if (layers[index] < 0 ||
            !sprite_scissor(&sprites[index].clip, shifts[index], area, surface_width, surface_height, rect)) {
            continue;
        }
        wgpuRenderPassEncoderSetScissorRect(pass, rect[0], rect[1], rect[2], rect[3]);
        wgpuRenderPassEncoderDraw(pass, 6, 1, (uint32_t)layers[index] * 6u, 0);
    }
    wgpuRenderPassEncoderEnd(pass);
    wgpuRenderPassEncoderRelease(pass);
}
