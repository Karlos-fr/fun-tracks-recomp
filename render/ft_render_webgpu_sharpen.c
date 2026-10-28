/**
 * @file ft_render_webgpu_sharpen.c
 * @brief Netteté de la scène 3D, à la manière de CAS (voir ft_render_webgpu_sharpen.h).
 *
 * Origine : aucune ; ajout de la recomp (docs/GRAPHICS_PLAN.md, étape 3).
 */
#include "render/ft_render_webgpu_sharpen.h"

#include <SDL3/SDL.h>

/*
 * Pour chaque pixel : minimum et maximum de la croix (pixel et ses quatre voisins), puis un poids
 * négatif sur les voisins, d'autant plus faible que le pixel est déjà proche du noir ou du blanc
 * (amplitude) ; la force règle le poids de pointe (de -1/8 à -1/5).
 */
/** Shader WGSL de la passe de netteté. */
static const char s_shader_source[] =
    "@group(0) @binding(0) var source: texture_2d<f32>;\n"
    "@group(0) @binding(1) var<uniform> settings: vec4f;\n"
    "@vertex fn vertex_cover(@builtin(vertex_index) index: u32) -> @builtin(position) vec4f {\n"
    "    let corner = vec2f(f32((index << 1u) & 2u), f32(index & 2u));\n"
    "    return vec4f(corner * 2.0 - 1.0, 0.0, 1.0);\n"
    "}\n"
    "fn load(texel: vec2i, size: vec2i) -> vec3f {\n"
    "    return textureLoad(source, clamp(texel, vec2i(0), size - vec2i(1)), 0).rgb;\n"
    "}\n"
    "@fragment fn fragment_sharpen(@builtin(position) position: vec4f) -> @location(0) vec4f {\n"
    "    let size = vec2i(textureDimensions(source));\n"
    "    let p = vec2i(position.xy);\n"
    "    let center = load(p, size);\n"
    "    let up = load(p + vec2i(0, -1), size);\n"
    "    let left = load(p + vec2i(-1, 0), size);\n"
    "    let right = load(p + vec2i(1, 0), size);\n"
    "    let down = load(p + vec2i(0, 1), size);\n"
    "    let low = min(center, min(min(up, down), min(left, right)));\n"
    "    let high = max(center, max(max(up, down), max(left, right)));\n"
    "    let amplitude = sqrt(clamp(min(low, vec3f(1.0) - high) / max(high, vec3f(1.0 / 255.0)), vec3f(0.0), vec3f(1.0)));\n"
    "    let weight = amplitude * (-1.0 / mix(8.0, 5.0, settings.x));\n"
    "    let color = (center + (up + left + right + down) * weight) / (vec3f(1.0) + 4.0 * weight);\n"
    "    return vec4f(clamp(color, vec3f(0.0), vec3f(1.0)), 1.0);\n"
    "}\n";

static WGPUDevice s_device;
static WGPUQueue s_queue;
static WGPUTextureFormat s_format;
static WGPURenderPipeline s_pipeline;
static WGPUBindGroupLayout s_layout;
/** Force de la passe (x), envoyée à chaque application. */
static WGPUBuffer s_settings;
/** Texture intermédiaire, sa vue, sa taille et la liaison qui la lit. */
static WGPUTexture s_target;
static WGPUTextureView s_target_view;
static int s_target_width;
static int s_target_height;
static WGPUBindGroup s_group;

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

/** @brief Libère la texture intermédiaire et sa liaison. */
static void release_target(void)
{
    if (s_group != NULL) {
        wgpuBindGroupRelease(s_group);
        s_group = NULL;
    }
    if (s_target_view != NULL) {
        wgpuTextureViewRelease(s_target_view);
        s_target_view = NULL;
    }
    if (s_target != NULL) {
        wgpuTextureRelease(s_target);
        s_target = NULL;
    }
    s_target_width = 0;
    s_target_height = 0;
}

/** @brief Prépare la passe de netteté (voir ft_render_webgpu_sharpen.h). */
int ft_render_webgpu_sharpen_create(WGPUDevice device, WGPUQueue queue, WGPUTextureFormat format)
{
    WGPUShaderSourceWGSL wgsl = WGPU_SHADER_SOURCE_WGSL_INIT;
    WGPUShaderModuleDescriptor module_descriptor = WGPU_SHADER_MODULE_DESCRIPTOR_INIT;
    WGPUBindGroupLayoutEntry entries[2] = { WGPU_BIND_GROUP_LAYOUT_ENTRY_INIT, WGPU_BIND_GROUP_LAYOUT_ENTRY_INIT };
    WGPUBindGroupLayoutDescriptor layout_descriptor = WGPU_BIND_GROUP_LAYOUT_DESCRIPTOR_INIT;
    WGPUPipelineLayoutDescriptor pipeline_layout_descriptor = WGPU_PIPELINE_LAYOUT_DESCRIPTOR_INIT;
    WGPUColorTargetState target = WGPU_COLOR_TARGET_STATE_INIT;
    WGPUFragmentState fragment = WGPU_FRAGMENT_STATE_INIT;
    WGPURenderPipelineDescriptor pipeline_descriptor = WGPU_RENDER_PIPELINE_DESCRIPTOR_INIT;
    WGPUBufferDescriptor buffer_descriptor = WGPU_BUFFER_DESCRIPTOR_INIT;
    WGPUShaderModule module;
    WGPUPipelineLayout pipeline_layout;

    ft_render_webgpu_sharpen_destroy();
    s_device = device;
    s_queue = queue;
    s_format = format;
    wgsl.code = string_view(s_shader_source);
    module_descriptor.nextInChain = &wgsl.chain;
    module = wgpuDeviceCreateShaderModule(s_device, &module_descriptor);
    if (module == NULL) {
        return 0;
    }
    entries[0].binding = 0;
    entries[0].visibility = WGPUShaderStage_Fragment;
    entries[0].texture.sampleType = WGPUTextureSampleType_UnfilterableFloat;
    entries[0].texture.viewDimension = WGPUTextureViewDimension_2D;
    entries[1].binding = 1;
    entries[1].visibility = WGPUShaderStage_Fragment;
    entries[1].buffer.type = WGPUBufferBindingType_Uniform;
    layout_descriptor.entryCount = 2;
    layout_descriptor.entries = entries;
    s_layout = wgpuDeviceCreateBindGroupLayout(s_device, &layout_descriptor);
    pipeline_layout_descriptor.bindGroupLayoutCount = 1;
    pipeline_layout_descriptor.bindGroupLayouts = &s_layout;
    pipeline_layout = wgpuDeviceCreatePipelineLayout(s_device, &pipeline_layout_descriptor);
    target.format = format;
    fragment.module = module;
    fragment.entryPoint = string_view("fragment_sharpen");
    fragment.targetCount = 1;
    fragment.targets = &target;
    pipeline_descriptor.layout = pipeline_layout;
    pipeline_descriptor.vertex.module = module;
    pipeline_descriptor.vertex.entryPoint = string_view("vertex_cover");
    pipeline_descriptor.primitive.topology = WGPUPrimitiveTopology_TriangleList;
    pipeline_descriptor.fragment = &fragment;
    s_pipeline = wgpuDeviceCreateRenderPipeline(s_device, &pipeline_descriptor);
    wgpuPipelineLayoutRelease(pipeline_layout);
    wgpuShaderModuleRelease(module);
    buffer_descriptor.size = 4 * sizeof(float);
    buffer_descriptor.usage = WGPUBufferUsage_Uniform | WGPUBufferUsage_CopyDst;
    s_settings = wgpuDeviceCreateBuffer(s_device, &buffer_descriptor);
    return s_pipeline != NULL && s_settings != NULL;
}

/** @brief Libère la passe de netteté (voir ft_render_webgpu_sharpen.h). */
void ft_render_webgpu_sharpen_destroy(void)
{
    release_target();
    if (s_pipeline != NULL) {
        wgpuRenderPipelineRelease(s_pipeline);
        s_pipeline = NULL;
    }
    if (s_layout != NULL) {
        wgpuBindGroupLayoutRelease(s_layout);
        s_layout = NULL;
    }
    if (s_settings != NULL) {
        wgpuBufferRelease(s_settings);
        s_settings = NULL;
    }
}

/** @brief Texture intermédiaire à la taille de la surface (voir ft_render_webgpu_sharpen.h). */
WGPUTextureView ft_render_webgpu_sharpen_target(int width, int height)
{
    WGPUTextureDescriptor descriptor = WGPU_TEXTURE_DESCRIPTOR_INIT;
    WGPUBindGroupEntry entries[2] = { WGPU_BIND_GROUP_ENTRY_INIT, WGPU_BIND_GROUP_ENTRY_INIT };
    WGPUBindGroupDescriptor group_descriptor = WGPU_BIND_GROUP_DESCRIPTOR_INIT;

    if (s_pipeline == NULL || width <= 0 || height <= 0) {
        return NULL;
    }
    if (width == s_target_width && height == s_target_height && s_group != NULL) {
        return s_target_view;
    }
    release_target();
    descriptor.usage = WGPUTextureUsage_RenderAttachment | WGPUTextureUsage_TextureBinding;
    descriptor.dimension = WGPUTextureDimension_2D;
    descriptor.size.width = (uint32_t)width;
    descriptor.size.height = (uint32_t)height;
    descriptor.size.depthOrArrayLayers = 1;
    descriptor.format = s_format;
    s_target = wgpuDeviceCreateTexture(s_device, &descriptor);
    if (s_target == NULL) {
        return NULL;
    }
    s_target_view = wgpuTextureCreateView(s_target, NULL);
    entries[0].binding = 0;
    entries[0].textureView = s_target_view;
    entries[1].binding = 1;
    entries[1].buffer = s_settings;
    entries[1].size = 4 * sizeof(float);
    group_descriptor.layout = s_layout;
    group_descriptor.entryCount = 2;
    group_descriptor.entries = entries;
    s_group = wgpuDeviceCreateBindGroup(s_device, &group_descriptor);
    if (s_group == NULL) {
        release_target();
        return NULL;
    }
    s_target_width = width;
    s_target_height = height;
    return s_target_view;
}

/** @brief Recopie la texture intermédiaire en renforçant la netteté (voir ft_render_webgpu_sharpen.h). */
void ft_render_webgpu_sharpen_apply(WGPUCommandEncoder encoder, WGPUTextureView surface_view, float strength)
{
    WGPURenderPassColorAttachment attachment = WGPU_RENDER_PASS_COLOR_ATTACHMENT_INIT;
    WGPURenderPassDescriptor pass_descriptor = WGPU_RENDER_PASS_DESCRIPTOR_INIT;
    WGPURenderPassEncoder pass;
    float settings[4] = { 0.0f, 0.0f, 0.0f, 0.0f };

    if (s_group == NULL) {
        return;
    }
    settings[0] = SDL_clamp(strength, 0.0f, 1.0f);
    wgpuQueueWriteBuffer(s_queue, s_settings, 0, settings, sizeof(settings));
    attachment.view = surface_view;
    attachment.loadOp = WGPULoadOp_Clear;
    attachment.storeOp = WGPUStoreOp_Store;
    attachment.clearValue.a = 1.0;
    pass_descriptor.colorAttachmentCount = 1;
    pass_descriptor.colorAttachments = &attachment;
    pass = wgpuCommandEncoderBeginRenderPass(encoder, &pass_descriptor);
    wgpuRenderPassEncoderSetPipeline(pass, s_pipeline);
    wgpuRenderPassEncoderSetBindGroup(pass, 0, s_group, 0, NULL);
    wgpuRenderPassEncoderDraw(pass, 3, 1, 0, 0);
    wgpuRenderPassEncoderEnd(pass);
    wgpuRenderPassEncoderRelease(pass);
}
