/**
 * @file ft_render_webgpu_compress.c
 * @brief Compression des textures en BC3 par la carte graphique (voir ft_render_webgpu_compress.h).
 *
 * Origine : aucune ; ajout de la recomp (docs/TEXTURE_PACKS_PLAN.md).
 */
#include "render/ft_render_webgpu_compress.h"

#include <SDL3/SDL.h>
#include <webgpu/wgpu.h>

/** Octets d'un bloc BC3 (4 × 4 texels) et texels de son côté. */
#define BLOCK_BYTES 16u
#define BLOCK_SIDE 4
/** Côté des groupes de calcul, en blocs. */
#define GROUP_SIDE 8

/*
 * Un fil par bloc : lit ses 16 texels (encodés en sRGB, comme les décode la carte), cherche les extrêmes,
 * puis écrit le bloc BC3 : opacité (deux valeurs de 8 bits, 16 indices de 3 bits, mode à 8 niveaux) et
 * couleur (deux couleurs 5:6:5, la plus claire d'abord pour le mode à 4 couleurs, 16 indices de 2 bits).
 * Les lignes de blocs sont espacées d'un multiple de 16 blocs (256 octets par ligne pour la copie vers la
 * texture).
 */
/** Shader WGSL de la compression d'un niveau. */
static const char s_shader_source[] =
    "@group(0) @binding(0) var source: texture_2d<f32>;\n"
    "@group(0) @binding(1) var<storage, read_write> blocks: array<vec4u>;\n"
    "fn to_srgb(value: vec3f) -> vec3f {\n"
    "    return select(1.055 * pow(value, vec3f(1.0 / 2.4)) - 0.055, value * 12.92, value <= vec3f(0.0031308));\n"
    "}\n"
    "fn pack565(color: vec3f) -> u32 {\n"
    "    let q = vec3u(round(clamp(color, vec3f(0.0), vec3f(1.0)) * vec3f(31.0, 63.0, 31.0)));\n"
    "    return (q.x << 11u) | (q.y << 5u) | q.z;\n"
    "}\n"
    "fn unpack565(value: u32) -> vec3f {\n"
    "    return vec3f(f32((value >> 11u) & 31u) / 31.0, f32((value >> 5u) & 63u) / 63.0, f32(value & 31u) / 31.0);\n"
    "}\n"
    "@compute @workgroup_size(8, 8) fn compress(@builtin(global_invocation_id) id: vec3u) {\n"
    "    let size = textureDimensions(source);\n"
    "    let block_count = (size + vec2u(3u)) / 4u;\n"
    "    if (id.x >= block_count.x || id.y >= block_count.y) {\n"
    "        return;\n"
    "    }\n"
    "    var texels: array<vec4f, 16>;\n"
    "    var low = vec4f(1.0);\n"
    "    var high = vec4f(0.0);\n"
    "    for (var i = 0u; i < 16u; i++) {\n"
    "        let place = min(id.xy * 4u + vec2u(i & 3u, i >> 2u), size - vec2u(1u));\n"
    "        let texel = textureLoad(source, place, 0);\n"
    "        let color = vec4f(to_srgb(texel.rgb), texel.a);\n"
    "        texels[i] = color;\n"
    "        low = min(low, color);\n"
    "        high = max(high, color);\n"
    "    }\n"
    /* Couleurs extrêmes rentrées d'un seizième : moins d'erreur sur les texels du milieu. */
    "    let inset = (high.rgb - low.rgb) / 16.0;\n"
    "    let color0 = pack565(high.rgb - inset);\n"
    "    let color1 = pack565(low.rgb + inset);\n"
    "    let end0 = unpack565(color0);\n"
    "    let end1 = unpack565(color1);\n"
    "    let axis = end0 - end1;\n"
    "    let length2 = dot(axis, axis);\n"
    "    let alpha0 = u32(round(high.a * 255.0));\n"
    "    let alpha1 = u32(round(low.a * 255.0));\n"
    "    var color_bits = 0u;\n"
    "    var alpha_low = 0u;\n"
    "    var alpha_high = 0u;\n"
    "    for (var i = 0u; i < 16u; i++) {\n"
    /* Couleur : 0 et 1 les extrêmes, 2 aux deux tiers vers 0, 3 au tiers. */
    "        var index = 0u;\n"
    "        if (color0 > color1 && length2 > 0.0) {\n"
    "            let t = u32(round(clamp(dot(texels[i].rgb - end1, axis) / length2, 0.0, 1.0) * 3.0));\n"
    "            index = select(select(select(1u, 3u, t == 1u), 2u, t == 2u), 0u, t == 3u);\n"
    "        }\n"
    "        color_bits |= index << (2u * i);\n"
    /* Opacité : 0 et 1 les extrêmes, 2 à 7 de 0 vers 1 par septièmes. */
    "        var level = 0u;\n"
    "        if (alpha0 > alpha1) {\n"
    "            let t = u32(round(clamp((texels[i].a - low.a) / (high.a - low.a), 0.0, 1.0) * 7.0));\n"
    "            level = select(select(8u - t, 1u, t == 0u), 0u, t == 7u);\n"
    "        }\n"
    "        let shift = 3u * i;\n"
    "        if (shift < 32u) {\n"
    "            alpha_low |= level << shift;\n"
    "            if (shift > 29u) {\n"
    "                alpha_high |= level >> (32u - shift);\n"
    "            }\n"
    "        } else {\n"
    "            alpha_high |= level << (shift - 32u);\n"
    "        }\n"
    "    }\n"
    "    let stride = (block_count.x + 15u) / 16u * 16u;\n"
    "    blocks[id.y * stride + id.x] = vec4u(alpha0 | (alpha1 << 8u) | (alpha_low << 16u),\n"
    "                                           (alpha_low >> 16u) | (alpha_high << 16u),\n"
    "                                           color0 | (color1 << 16u), color_bits);\n"
    "}\n";

static WGPUDevice s_device;
static WGPUComputePipeline s_pipeline;
static WGPUBindGroupLayout s_layout;
/** Blocs compressés d'un niveau, avant leur copie dans la texture, et sa taille. */
static WGPUBuffer s_blocks;
static uint64_t s_blocks_size;

/** @brief Prépare la compression (voir ft_render_webgpu_compress.h). */
void ft_render_webgpu_compress_create(WGPUDevice device)
{
    WGPUShaderSourceWGSL wgsl = WGPU_SHADER_SOURCE_WGSL_INIT;
    WGPUShaderModuleDescriptor module_descriptor = WGPU_SHADER_MODULE_DESCRIPTOR_INIT;
    WGPUComputePipelineDescriptor descriptor = WGPU_COMPUTE_PIPELINE_DESCRIPTOR_INIT;
    WGPUShaderModule module;

    ft_render_webgpu_compress_destroy();
    if (!wgpuDeviceHasFeature(device, WGPUFeatureName_TextureCompressionBC)) {
        SDL_Log("WebGPU : pas de textures BC, pages des packs en couleurs");
        return;
    }
    s_device = device;
    wgsl.code.data = s_shader_source;
    wgsl.code.length = WGPU_STRLEN;
    module_descriptor.nextInChain = &wgsl.chain;
    module = wgpuDeviceCreateShaderModule(s_device, &module_descriptor);
    if (module == NULL) {
        return;
    }
    descriptor.compute.module = module;
    descriptor.compute.entryPoint.data = "compress";
    descriptor.compute.entryPoint.length = WGPU_STRLEN;
    s_pipeline = wgpuDeviceCreateComputePipeline(s_device, &descriptor);
    wgpuShaderModuleRelease(module);
    if (s_pipeline != NULL) {
        s_layout = wgpuComputePipelineGetBindGroupLayout(s_pipeline, 0);
    }
}

/** @brief Libère la compression (voir ft_render_webgpu_compress.h). */
void ft_render_webgpu_compress_destroy(void)
{
    if (s_blocks != NULL) {
        wgpuBufferRelease(s_blocks);
        s_blocks = NULL;
        s_blocks_size = 0;
    }
    if (s_layout != NULL) {
        wgpuBindGroupLayoutRelease(s_layout);
        s_layout = NULL;
    }
    if (s_pipeline != NULL) {
        wgpuComputePipelineRelease(s_pipeline);
        s_pipeline = NULL;
    }
    s_device = NULL;
}

/** @brief Dit si la compression est possible (voir ft_render_webgpu_compress.h). */
int ft_render_webgpu_compress_is_available(void)
{
    return s_pipeline != NULL && s_layout != NULL;
}

/**
 * @brief Tampon d'au moins une taille donnée pour les blocs d'un niveau (refait plus grand si besoin).
 * @param size Octets voulus.
 * @return Non nul si le tampon existe.
 */
static int ensure_blocks(uint64_t size)
{
    WGPUBufferDescriptor descriptor = WGPU_BUFFER_DESCRIPTOR_INIT;

    if (s_blocks != NULL && s_blocks_size >= size) {
        return 1;
    }
    if (s_blocks != NULL) {
        wgpuBufferRelease(s_blocks);
    }
    descriptor.usage = WGPUBufferUsage_Storage | WGPUBufferUsage_CopySrc;
    descriptor.size = size;
    s_blocks = wgpuDeviceCreateBuffer(s_device, &descriptor);
    s_blocks_size = s_blocks != NULL ? size : 0;
    return s_blocks != NULL;
}

/**
 * @brief Blocs d'un côté d'un niveau.
 * @param size Côté du niveau 0.
 * @param level Niveau.
 * @return Blocs de 4 texels (un au moins).
 */
static uint32_t level_blocks(int size, int level)
{
    return (uint32_t)(SDL_max(1, size >> level) + BLOCK_SIDE - 1) / BLOCK_SIDE;
}

/** @brief Octets d'une couche BC3 (voir ft_render_webgpu_compress.h). */
size_t ft_render_webgpu_compress_layer_bytes(int size, int levels)
{
    size_t bytes = 0;
    int level;

    for (level = 0; level < levels; ++level) {
        bytes += (size_t)level_blocks(size, level) * level_blocks(size, level) * BLOCK_BYTES;
    }
    return bytes;
}

/**
 * @brief Note la fin de la mise en mémoire d'un tampon (rappel de wgpuBufferMapAsync).
 * @param status Résultat.
 * @param message Message d'erreur.
 * @param userdata1 Reçoit 1 en cas de succès, -1 sinon (int).
 * @param userdata2 Inutilisé.
 */
static void on_mapped(WGPUMapAsyncStatus status, WGPUStringView message, void *userdata1, void *userdata2)
{
    (void)message;
    (void)userdata2;
    *(int *)userdata1 = status == WGPUMapAsyncStatus_Success ? 1 : -1;
}

/** @brief Relit une couche BC3 entière (voir ft_render_webgpu_compress.h). */
int ft_render_webgpu_compress_read_layer(WGPUQueue queue, WGPUTexture texture, int layer, int size, int levels,
                                         void *data)
{
    WGPUBufferDescriptor buffer_descriptor = WGPU_BUFFER_DESCRIPTOR_INIT;
    WGPUBufferMapCallbackInfo callback = WGPU_BUFFER_MAP_CALLBACK_INFO_INIT;
    WGPUCommandEncoder encoder;
    WGPUCommandBuffer commands;
    WGPUBuffer buffer;
    uint64_t offsets[16];
    uint64_t total = 0;
    int is_mapped = 0;
    int level;

    if (s_device == NULL || levels > (int)SDL_arraysize(offsets)) {
        return 0;
    }
    /* Lignes de blocs espacées de 256 octets dans le tampon, comme le veut la copie. */
    for (level = 0; level < levels; ++level) {
        uint32_t blocks = level_blocks(size, level);

        offsets[level] = total;
        total += (uint64_t)((blocks * BLOCK_BYTES + 255u) & ~255u) * blocks;
    }
    buffer_descriptor.usage = WGPUBufferUsage_MapRead | WGPUBufferUsage_CopyDst;
    buffer_descriptor.size = total;
    buffer = wgpuDeviceCreateBuffer(s_device, &buffer_descriptor);
    if (buffer == NULL) {
        return 0;
    }
    encoder = wgpuDeviceCreateCommandEncoder(s_device, NULL);
    for (level = 0; level < levels; ++level) {
        WGPUTexelCopyTextureInfo source = WGPU_TEXEL_COPY_TEXTURE_INFO_INIT;
        WGPUTexelCopyBufferInfo destination = WGPU_TEXEL_COPY_BUFFER_INFO_INIT;
        WGPUExtent3D extent = WGPU_EXTENT_3D_INIT;
        uint32_t blocks = level_blocks(size, level);

        source.texture = texture;
        source.mipLevel = (uint32_t)level;
        source.origin.z = (uint32_t)layer;
        destination.buffer = buffer;
        destination.layout.offset = offsets[level];
        destination.layout.bytesPerRow = (blocks * BLOCK_BYTES + 255u) & ~255u;
        destination.layout.rowsPerImage = blocks;
        extent.width = blocks * BLOCK_SIDE;
        extent.height = blocks * BLOCK_SIDE;
        extent.depthOrArrayLayers = 1;
        wgpuCommandEncoderCopyTextureToBuffer(encoder, &source, &destination, &extent);
    }
    commands = wgpuCommandEncoderFinish(encoder, NULL);
    wgpuQueueSubmit(queue, 1, &commands);
    wgpuCommandBufferRelease(commands);
    wgpuCommandEncoderRelease(encoder);
    callback.mode = WGPUCallbackMode_AllowSpontaneous;
    callback.callback = on_mapped;
    callback.userdata1 = &is_mapped;
    wgpuBufferMapAsync(buffer, WGPUMapMode_Read, 0, (size_t)total, callback);
    while (is_mapped == 0) {
        wgpuDevicePoll(s_device, 1, NULL);
    }
    if (is_mapped == 1) {
        const uint8_t *mapped = (const uint8_t *)wgpuBufferGetConstMappedRange(buffer, 0, (size_t)total);
        uint8_t *out = (uint8_t *)data;

        for (level = 0; mapped != NULL && level < levels; ++level) {
            uint32_t blocks = level_blocks(size, level);
            uint32_t row_bytes = blocks * BLOCK_BYTES;
            uint32_t row;

            for (row = 0; row < blocks; ++row) {
                SDL_memcpy(out, mapped + offsets[level] + (uint64_t)row * ((row_bytes + 255u) & ~255u), row_bytes);
                out += row_bytes;
            }
        }
        is_mapped = mapped != NULL;
        wgpuBufferUnmap(buffer);
    }
    wgpuBufferRelease(buffer);
    return is_mapped == 1;
}

/** @brief Écrit une couche BC3 entière (voir ft_render_webgpu_compress.h). */
void ft_render_webgpu_compress_write_layer(WGPUQueue queue, WGPUTexture texture, int layer, int size, int levels,
                                           const void *data)
{
    const uint8_t *bytes = (const uint8_t *)data;
    int level;

    for (level = 0; level < levels; ++level) {
        WGPUTexelCopyTextureInfo destination = WGPU_TEXEL_COPY_TEXTURE_INFO_INIT;
        WGPUTexelCopyBufferLayout layout = WGPU_TEXEL_COPY_BUFFER_LAYOUT_INIT;
        WGPUExtent3D extent = WGPU_EXTENT_3D_INIT;
        uint32_t blocks = level_blocks(size, level);
        size_t level_bytes = (size_t)blocks * blocks * BLOCK_BYTES;

        destination.texture = texture;
        destination.mipLevel = (uint32_t)level;
        destination.origin.z = (uint32_t)layer;
        layout.bytesPerRow = blocks * BLOCK_BYTES;
        layout.rowsPerImage = blocks;
        extent.width = blocks * BLOCK_SIDE;
        extent.height = blocks * BLOCK_SIDE;
        extent.depthOrArrayLayers = 1;
        wgpuQueueWriteTexture(queue, &destination, bytes, level_bytes, &layout, &extent);
        bytes += level_bytes;
    }
}

/** @brief Compresse un niveau d'une texture (voir ft_render_webgpu_compress.h). */
void ft_render_webgpu_compress_level(WGPUCommandEncoder encoder, WGPUTexture source, WGPUTexture target, int layer,
                                     int level, int size)
{
    WGPUTextureViewDescriptor view_descriptor = WGPU_TEXTURE_VIEW_DESCRIPTOR_INIT;
    WGPUBindGroupEntry entries[2] = { WGPU_BIND_GROUP_ENTRY_INIT, WGPU_BIND_GROUP_ENTRY_INIT };
    WGPUBindGroupDescriptor group_descriptor = WGPU_BIND_GROUP_DESCRIPTOR_INIT;
    WGPUTexelCopyBufferInfo copy_source = WGPU_TEXEL_COPY_BUFFER_INFO_INIT;
    WGPUTexelCopyTextureInfo copy_target = WGPU_TEXEL_COPY_TEXTURE_INFO_INIT;
    WGPUExtent3D extent = WGPU_EXTENT_3D_INIT;
    WGPUComputePassEncoder pass;
    WGPUTextureView view;
    WGPUBindGroup group;
    uint32_t block_count = level_blocks(size, level);
    /* Lignes de 256 octets au moins, comme le veut la copie d'un tampon vers une texture. */
    uint32_t stride = (block_count + 15u) & ~15u;

    if (!ft_render_webgpu_compress_is_available() || level < 0 ||
        !ensure_blocks((uint64_t)stride * block_count * BLOCK_BYTES)) {
        return;
    }
    view_descriptor.dimension = WGPUTextureViewDimension_2D;
    view_descriptor.baseMipLevel = (uint32_t)level;
    view_descriptor.mipLevelCount = 1;
    view_descriptor.baseArrayLayer = 0;
    view_descriptor.arrayLayerCount = 1;
    view = wgpuTextureCreateView(source, &view_descriptor);
    entries[0].binding = 0;
    entries[0].textureView = view;
    entries[1].binding = 1;
    entries[1].buffer = s_blocks;
    entries[1].size = (uint64_t)stride * block_count * BLOCK_BYTES;
    group_descriptor.layout = s_layout;
    group_descriptor.entryCount = 2;
    group_descriptor.entries = entries;
    group = wgpuDeviceCreateBindGroup(s_device, &group_descriptor);
    pass = wgpuCommandEncoderBeginComputePass(encoder, NULL);
    wgpuComputePassEncoderSetPipeline(pass, s_pipeline);
    wgpuComputePassEncoderSetBindGroup(pass, 0, group, 0, NULL);
    wgpuComputePassEncoderDispatchWorkgroups(pass, (block_count + GROUP_SIDE - 1) / GROUP_SIDE,
                                             (block_count + GROUP_SIDE - 1) / GROUP_SIDE, 1);
    wgpuComputePassEncoderEnd(pass);
    wgpuComputePassEncoderRelease(pass);
    copy_source.buffer = s_blocks;
    copy_source.layout.bytesPerRow = stride * BLOCK_BYTES;
    copy_source.layout.rowsPerImage = block_count;
    copy_target.texture = target;
    copy_target.mipLevel = (uint32_t)level;
    copy_target.origin.z = (uint32_t)layer;
    /* Taille en blocs entiers : un niveau de moins de 4 texels occupe tout de même un bloc. */
    extent.width = block_count * BLOCK_SIDE;
    extent.height = block_count * BLOCK_SIDE;
    extent.depthOrArrayLayers = 1;
    wgpuCommandEncoderCopyBufferToTexture(encoder, &copy_source, &copy_target, &extent);
    wgpuBindGroupRelease(group);
    wgpuTextureViewRelease(view);
}
