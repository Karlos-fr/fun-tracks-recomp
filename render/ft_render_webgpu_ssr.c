/**
 * @file ft_render_webgpu_ssr.c
 * @brief Reflets en espace écran sur la route mouillée et l'eau (voir ft_render_webgpu_ssr.h).
 *
 * Origine : aucune ; ajout de la recomp (docs/SSR_PLAN.md).
 */
#include "render/ft_render_webgpu_ssr.h"

#include "render/ft_render_scene.h"
#include "render/ft_render_webgpu_scene.h"

#include <SDL3/SDL.h>

/*
 * Rayon : du pixel (position par rapport à la caméra) dans la direction du regard réfléchie sur la
 * verticale (le film d'eau est à plat, sa normale tournée vers la caméra). Marche de 28 pas de longueur
 * croissante (le premier proportionnel à la distance du pixel) ; un point est derrière le décor quand
 * sa profondeur dépasse celle du pixel tracé où il se projette, de moins qu'une épaisseur (sinon il
 * passe derrière un objet sans le toucher). Affinage : 4 dichotomies. Le reflet s'estompe vers les
 * bords de la vue et au bout de la marche ; rien touché, l'image garde le reflet du ciel de la scène.
 * Asphalte rugueux (alpha de 0,6 à 1) : neuf rayons en éventail, la normale inclinée vers l'avant ou
 * l'arrière de 0,1 radian de l'un à l'autre, moyennés : chaque reflet s'étale en traînée vers la
 * caméra, sans grain (angles fixes) ; flaques (alpha de 0,5 à 0,6) et eau (sous 0,5) : un rayon,
 * reflet net. Force : part mouillée, part des rayons qui touchent, Fresnel (plus fort de loin), plus
 * forte sur l'eau. settings.x : vue de contrôle
 * (distance de chaque pixel en niveaux de gris).
 */
/** Shader WGSL de la passe (moins de 4 095 caractères, limite du compilateur d'Android). */
static const char s_shader_source[] =
    "struct View { r0: vec4f, r1: vec4f, r2: vec4f, projection: vec4f, misc: vec4f, fill: vec4f, tint: vec4f,\n"
    "  sun: vec4f, sun_color: vec4f, shadow0: vec4f, shadow1: vec4f, shadow2: vec4f, shadow_info: vec4f,\n"
    "  lights: vec4f, sky: vec4f, camera: vec4f };\n"
    "@group(0) @binding(0) var scene: texture_2d<f32>;\n"
    "@group(0) @binding(1) var positions: texture_2d<f32>;\n"
    "@group(0) @binding(2) var<storage, read> views: array<View>;\n"
    "@group(0) @binding(3) var<storage, read> viewports: array<vec4f>;\n"
    "@group(0) @binding(4) var<uniform> settings: vec4f;\n"
    "@vertex fn vertex_cover(@builtin(vertex_index) index: u32) -> @builtin(position) vec4f {\n"
    "  let corner = vec2f(f32((index << 1u) & 2u), f32(index & 2u));\n"
    "  return vec4f(corner * 2.0 - 1.0, 0.0, 1.0);\n"
    "}\n"
    "fn screen(view: View, vp: vec4f, q: vec3f) -> vec3f {\n"
    "  let w = dot(view.r2.xyz, q) + view.misc.x;\n"
    "  let nx = view.projection.x + view.projection.y * dot(view.r0.xyz, q) / w;\n"
    "  let ny = view.projection.z + view.projection.w * dot(view.r1.xyz, q) / w;\n"
    "  return vec3f(vp.x + (nx * 0.5 + 0.5) * vp.z, vp.y + (0.5 - ny * 0.5) * vp.w, w);\n"
    "}\n"
    "fn depth_gap(view: View, s: vec3f, size: vec2i) -> f32 {\n"
    "  let seen = textureLoad(positions, clamp(vec2i(s.xy), vec2i(0), size - vec2i(1)), 0);\n"
    "  if (seen.w < 0.5) {\n"
    "    return -1e9;\n"
    "  }\n"
    "  return s.z - (dot(view.r2.xyz, seen.xyz) + view.misc.x);\n"
    "}\n"
    "fn inside(vp: vec4f, s: vec3f) -> bool {\n"
    "  return s.x >= vp.x && s.y >= vp.y && s.x < vp.x + vp.z && s.y < vp.y + vp.w;\n"
    "}\n"
    "fn trace(view: View, vp: vec4f, origin: vec3f, dir: vec3f, size: vec2i) -> vec4f {\n"
    "  var stride = max(length(origin) * 0.015, 3.0);\n"
    "  var t = stride;\n"
    "  var last = 0.0;\n"
    "  var hit = -1.0;\n"
    "  for (var i = 0; i < 24; i++) {\n"
    "    let s = screen(view, vp, origin + dir * t);\n"
    "    if (s.z <= view.misc.y || !inside(vp, s)) {\n"
    "      break;\n"
    "    }\n"
    "    let gap = depth_gap(view, s, size);\n"
    "    if (gap > 0.0 && gap < max(stride * 3.0, 40.0)) {\n"
    "      hit = t;\n"
    "      break;\n"
    "    }\n"
    "    last = t;\n"
    "    stride *= 1.15;\n"
    "    t += stride;\n"
    "  }\n"
    "  if (hit < 0.0) {\n"
    "    return vec4f(0.0);\n"
    "  }\n"
    "  var lo = last;\n"
    "  var hi = hit;\n"
    "  for (var i = 0; i < 4; i++) {\n"
    "    let mid = (lo + hi) * 0.5;\n"
    "    if (depth_gap(view, screen(view, vp, origin + dir * mid), size) > 0.0) {\n"
    "      hi = mid;\n"
    "    } else {\n"
    "      lo = mid;\n"
    "    }\n"
    "  }\n"
    "  let s = screen(view, vp, origin + dir * hi);\n"
    "  let edge = min(min(s.x - vp.x, vp.x + vp.z - s.x), min(s.y - vp.y, vp.y + vp.w - s.y));\n"
    "  let fade = smoothstep(0.0, 0.08 * vp.w, edge) * (1.0 - smoothstep(0.7, 1.0, hi / t));\n"
    "  return vec4f(textureLoad(scene, clamp(vec2i(s.xy), vec2i(0), size - vec2i(1)), 0).rgb * fade, fade);\n"
    "}\n"
    "@fragment fn fragment_ssr(@builtin(position) position: vec4f) -> @location(0) vec4f {\n"
    "  let size = vec2i(textureDimensions(scene));\n"
    "  let p = vec2i(position.xy) * 2;\n"
    "  let base = textureLoad(scene, p, 0);\n"
    "  let here = textureLoad(positions, p, 0);\n"
    "  if (settings.x > 0.5) {\n"
    "    return vec4f(vec3f(1.0 - min(length(here.xyz) / 3000.0, 1.0)) * step(0.5, here.w), 1.0);\n"
    "  }\n"
    "  let is_water = base.a < 0.5;\n"
    "  let wet = select(2.0 * (1.0 - base.a), 1.0 - 2.0 * base.a, is_water);\n"
    "  if (wet <= 0.01 || here.w < 0.5) {\n"
    "    return vec4f(0.0);\n"
    "  }\n"
    "  let vi = u32(here.w) - 1u;\n"
    "  let view = views[vi];\n"
    "  let vp = viewports[vi];\n"
    "  let eye = normalize(here.xyz);\n"
    "  let up = vec3f(0.0, -sign(here.y), 0.0);\n"
    "  let ahead = normalize(vec3f(eye.x, 0.0, eye.z) + vec3f(1e-4, 0.0, 0.0));\n"
    "  let rays = select(9, 1, is_water || base.a < 0.6);\n"
    "  var sum = vec4f(0.0);\n"
    "  for (var r = 0; r < rays; r++) {\n"
    "    let a = (f32(r) - f32(rays - 1) * 0.5) * 0.1;\n"
    "    let n = up * cos(a) + ahead * sin(a);\n"
    "    sum += trace(view, vp, here.xyz, reflect(eye, n), size);\n"
    "  }\n"
    "  if (sum.w <= 0.0) {\n"
    "    return vec4f(0.0);\n"
    "  }\n"
    "  let color = sum.rgb / sum.w;\n"
    "  let fresnel = mix(0.55, 1.0, pow(1.0 - abs(eye.y), 4.0));\n"
    "  let strength = clamp(wet * fresnel * sum.w / f32(rays) * select(0.95, 0.9, is_water), 0.0, 1.0);\n"
    "  return vec4f(color * strength, strength);\n"
    "}\n";

/*
 * Mélange : l'image, avec le reflet par-dessus (image × (1 - force) + reflet), le reflet étant calculé à
 * mi-résolution. Sur l'asphalte (alpha de l'image de 0,6 à 1), il est flouté en hauteur (onze lectures
 * sur 1 % de la hauteur de l'image de part et d'autre) : les copies des rayons en éventail se fondent en traînées lisses ; flaques et
 * eau : reflet net. La vue de contrôle passe telle quelle.
 */
/** Shader WGSL du mélange (moins de 4 095 caractères). */
static const char s_blend_source[] =
    "@group(0) @binding(0) var scene: texture_2d<f32>;\n"
    "@group(0) @binding(1) var reflection: texture_2d<f32>;\n"
    "@group(0) @binding(2) var<uniform> settings: vec4f;\n"
    "@vertex fn vertex_cover(@builtin(vertex_index) index: u32) -> @builtin(position) vec4f {\n"
    "  let corner = vec2f(f32((index << 1u) & 2u), f32(index & 2u));\n"
    "  return vec4f(corner * 2.0 - 1.0, 0.0, 1.0);\n"
    "}\n"
    "@fragment fn fragment_blend(@builtin(position) position: vec4f) -> @location(0) vec4f {\n"
    "  let size = vec2i(textureDimensions(scene));\n"
    "  let p = vec2i(position.xy);\n"
    "  let base = textureLoad(scene, p, 0);\n"
    "  if (settings.x > 0.5) {\n"
    "    return vec4f(textureLoad(reflection, p / 2, 0).rgb, 1.0);\n"
    "  }\n"
    "  let half = vec2i(textureDimensions(reflection));\n"
    "  let h = min(p / 2, half - vec2i(1));\n"
    "  var r = textureLoad(reflection, h, 0);\n"
    "  if (base.a >= 0.6) {\n"
    "    let spread = f32(half.y) * 0.002;\n"
    "    var sum = vec4f(0.0);\n"
    "    for (var k = -5; k <= 5; k++) {\n"
    "      let q = clamp(h + vec2i(0, i32(f32(k) * spread)), vec2i(0), half - vec2i(1));\n"
    "      sum += textureLoad(reflection, q, 0) * (1.0 - abs(f32(k)) / 6.0);\n"
    "    }\n"
    "    r = sum / 6.0;\n"
    "  }\n"
    "  return vec4f(base.rgb * (1.0 - r.a) + r.rgb, 1.0);\n"
    "}\n";

static WGPUDevice s_device;
static WGPUQueue s_queue;
static WGPURenderPipeline s_pipeline;
static WGPUBindGroupLayout s_layout;
/** Mélange du reflet à l'image, et sa disposition. */
static WGPURenderPipeline s_blend_pipeline;
static WGPUBindGroupLayout s_blend_layout;
/** Reflet de chaque pixel (couleur × force, force), au format rgba16float, et sa taille. */
static WGPUTexture s_reflection;
static WGPUTextureView s_reflection_view;
static int s_reflection_width;
static int s_reflection_height;
/** Réglages de la passe (x : vue de contrôle). */
static WGPUBuffer s_settings;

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

/** @brief Prépare la passe des reflets en espace écran (voir ft_render_webgpu_ssr.h). */
int ft_render_webgpu_ssr_create(WGPUDevice device, WGPUQueue queue, WGPUTextureFormat format)
{
    WGPUShaderSourceWGSL wgsl = WGPU_SHADER_SOURCE_WGSL_INIT;
    WGPUShaderModuleDescriptor module_descriptor = WGPU_SHADER_MODULE_DESCRIPTOR_INIT;
    WGPUBindGroupLayoutEntry entries[5] = { WGPU_BIND_GROUP_LAYOUT_ENTRY_INIT, WGPU_BIND_GROUP_LAYOUT_ENTRY_INIT,
                                            WGPU_BIND_GROUP_LAYOUT_ENTRY_INIT, WGPU_BIND_GROUP_LAYOUT_ENTRY_INIT,
                                            WGPU_BIND_GROUP_LAYOUT_ENTRY_INIT };
    WGPUBindGroupLayoutDescriptor layout_descriptor = WGPU_BIND_GROUP_LAYOUT_DESCRIPTOR_INIT;
    WGPUPipelineLayoutDescriptor pipeline_layout_descriptor = WGPU_PIPELINE_LAYOUT_DESCRIPTOR_INIT;
    WGPUBufferDescriptor buffer_descriptor = WGPU_BUFFER_DESCRIPTOR_INIT;
    WGPUColorTargetState target = WGPU_COLOR_TARGET_STATE_INIT;
    WGPUFragmentState fragment = WGPU_FRAGMENT_STATE_INIT;
    WGPURenderPipelineDescriptor descriptor = WGPU_RENDER_PIPELINE_DESCRIPTOR_INIT;
    WGPUShaderModule module;
    WGPUPipelineLayout pipeline_layout;
    float settings[4] = { 0.0f, 0.0f, 0.0f, 0.0f };

    ft_render_webgpu_ssr_destroy();
    s_device = device;
    s_queue = queue;
    wgsl.code = string_view(s_shader_source);
    module_descriptor.nextInChain = &wgsl.chain;
    module = wgpuDeviceCreateShaderModule(s_device, &module_descriptor);
    if (module == NULL) {
        return 0;
    }
    entries[0].binding = 0;
    entries[0].visibility = WGPUShaderStage_Fragment;
    entries[0].texture.sampleType = WGPUTextureSampleType_Float;
    entries[0].texture.viewDimension = WGPUTextureViewDimension_2D;
    entries[1].binding = 1;
    entries[1].visibility = WGPUShaderStage_Fragment;
    entries[1].texture.sampleType = WGPUTextureSampleType_UnfilterableFloat;
    entries[1].texture.viewDimension = WGPUTextureViewDimension_2D;
    entries[2].binding = 2;
    entries[2].visibility = WGPUShaderStage_Fragment;
    entries[2].buffer.type = WGPUBufferBindingType_ReadOnlyStorage;
    entries[3].binding = 3;
    entries[3].visibility = WGPUShaderStage_Fragment;
    entries[3].buffer.type = WGPUBufferBindingType_ReadOnlyStorage;
    entries[4].binding = 4;
    entries[4].visibility = WGPUShaderStage_Fragment;
    entries[4].buffer.type = WGPUBufferBindingType_Uniform;
    layout_descriptor.entryCount = 5;
    layout_descriptor.entries = entries;
    s_layout = wgpuDeviceCreateBindGroupLayout(s_device, &layout_descriptor);
    pipeline_layout_descriptor.bindGroupLayoutCount = 1;
    pipeline_layout_descriptor.bindGroupLayouts = &s_layout;
    pipeline_layout = wgpuDeviceCreatePipelineLayout(s_device, &pipeline_layout_descriptor);
    target.format = WGPUTextureFormat_RGBA16Float;
    fragment.module = module;
    fragment.entryPoint = string_view("fragment_ssr");
    fragment.targetCount = 1;
    fragment.targets = &target;
    descriptor.layout = pipeline_layout;
    descriptor.vertex.module = module;
    descriptor.vertex.entryPoint = string_view("vertex_cover");
    descriptor.primitive.topology = WGPUPrimitiveTopology_TriangleList;
    descriptor.fragment = &fragment;
    s_pipeline = wgpuDeviceCreateRenderPipeline(s_device, &descriptor);
    wgpuPipelineLayoutRelease(pipeline_layout);
    wgpuShaderModuleRelease(module);
    /* Mélange : l'image, le reflet, les réglages. */
    wgsl.code = string_view(s_blend_source);
    module = wgpuDeviceCreateShaderModule(s_device, &module_descriptor);
    if (module == NULL) {
        return 0;
    }
    entries[1].texture.sampleType = WGPUTextureSampleType_UnfilterableFloat;
    entries[2] = entries[4];
    entries[2].binding = 2;
    layout_descriptor.entryCount = 3;
    s_blend_layout = wgpuDeviceCreateBindGroupLayout(s_device, &layout_descriptor);
    pipeline_layout_descriptor.bindGroupLayouts = &s_blend_layout;
    pipeline_layout = wgpuDeviceCreatePipelineLayout(s_device, &pipeline_layout_descriptor);
    target.format = format;
    fragment.module = module;
    fragment.entryPoint = string_view("fragment_blend");
    descriptor.layout = pipeline_layout;
    descriptor.vertex.module = module;
    s_blend_pipeline = wgpuDeviceCreateRenderPipeline(s_device, &descriptor);
    wgpuPipelineLayoutRelease(pipeline_layout);
    wgpuShaderModuleRelease(module);
    buffer_descriptor.size = sizeof(settings);
    buffer_descriptor.usage = WGPUBufferUsage_Uniform | WGPUBufferUsage_CopyDst;
    s_settings = wgpuDeviceCreateBuffer(s_device, &buffer_descriptor);
    if (s_settings != NULL) {
        /* Vue de contrôle des positions (docs/SSR_PLAN.md, étape 1). */
        settings[0] = SDL_getenv("FT_RENDER_SSR_VIEW") != NULL ? 1.0f : 0.0f;
        wgpuQueueWriteBuffer(s_queue, s_settings, 0, settings, sizeof(settings));
    }
    return s_pipeline != NULL && s_layout != NULL && s_blend_pipeline != NULL && s_blend_layout != NULL &&
           s_settings != NULL;
}

/** @brief Libère la passe des reflets en espace écran (voir ft_render_webgpu_ssr.h). */
void ft_render_webgpu_ssr_destroy(void)
{
    if (s_reflection_view != NULL) {
        wgpuTextureViewRelease(s_reflection_view);
        s_reflection_view = NULL;
    }
    if (s_reflection != NULL) {
        wgpuTextureRelease(s_reflection);
        s_reflection = NULL;
    }
    s_reflection_width = 0;
    s_reflection_height = 0;
    if (s_blend_pipeline != NULL) {
        wgpuRenderPipelineRelease(s_blend_pipeline);
        s_blend_pipeline = NULL;
    }
    if (s_blend_layout != NULL) {
        wgpuBindGroupLayoutRelease(s_blend_layout);
        s_blend_layout = NULL;
    }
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

/**
 * @brief Trace une passe plein écran de la passe des reflets.
 * @param encoder Encodeur de commandes de l'image.
 * @param pipeline Pipeline de la passe.
 * @param group Liaisons de la passe.
 * @param target_view Image écrite, entièrement réécrite.
 */
static void draw_pass(WGPUCommandEncoder encoder, WGPURenderPipeline pipeline, WGPUBindGroup group,
                      WGPUTextureView target_view)
{
    WGPURenderPassColorAttachment attachment = WGPU_RENDER_PASS_COLOR_ATTACHMENT_INIT;
    WGPURenderPassDescriptor pass_descriptor = WGPU_RENDER_PASS_DESCRIPTOR_INIT;
    WGPURenderPassEncoder pass;

    attachment.view = target_view;
    attachment.loadOp = WGPULoadOp_Clear;
    attachment.storeOp = WGPUStoreOp_Store;
    pass_descriptor.colorAttachmentCount = 1;
    pass_descriptor.colorAttachments = &attachment;
    pass = wgpuCommandEncoderBeginRenderPass(encoder, &pass_descriptor);
    wgpuRenderPassEncoderSetPipeline(pass, pipeline);
    wgpuRenderPassEncoderSetBindGroup(pass, 0, group, 0, NULL);
    wgpuRenderPassEncoderDraw(pass, 3, 1, 0, 0);
    wgpuRenderPassEncoderEnd(pass);
    wgpuRenderPassEncoderRelease(pass);
}

/**
 * @brief Image du reflet à la taille voulue, créée au besoin.
 * @param width Largeur en pixels.
 * @param height Hauteur en pixels.
 * @return Sa vue, ou NULL si elle ne peut être créée.
 */
static WGPUTextureView ensure_reflection(int width, int height)
{
    WGPUTextureDescriptor descriptor = WGPU_TEXTURE_DESCRIPTOR_INIT;

    if (s_reflection_view != NULL && width == s_reflection_width && height == s_reflection_height) {
        return s_reflection_view;
    }
    if (s_reflection_view != NULL) {
        wgpuTextureViewRelease(s_reflection_view);
    }
    if (s_reflection != NULL) {
        wgpuTextureRelease(s_reflection);
    }
    descriptor.usage = WGPUTextureUsage_RenderAttachment | WGPUTextureUsage_TextureBinding;
    descriptor.dimension = WGPUTextureDimension_2D;
    descriptor.size.width = (uint32_t)width;
    descriptor.size.height = (uint32_t)height;
    descriptor.size.depthOrArrayLayers = 1;
    descriptor.format = WGPUTextureFormat_RGBA16Float;
    descriptor.sampleCount = 1;
    s_reflection = wgpuDeviceCreateTexture(s_device, &descriptor);
    s_reflection_view = s_reflection != NULL ? wgpuTextureCreateView(s_reflection, NULL) : NULL;
    s_reflection_width = s_reflection_view != NULL ? width : 0;
    s_reflection_height = s_reflection_view != NULL ? height : 0;
    return s_reflection_view;
}

/** @brief Trace l'image avec ses reflets en espace écran (voir ft_render_webgpu_ssr.h). */
int ft_render_webgpu_ssr_draw(WGPUCommandEncoder encoder, WGPUTextureView scene_view, WGPUTextureView target_view,
                              int width, int height)
{
    WGPUBindGroupEntry entries[5] = { WGPU_BIND_GROUP_ENTRY_INIT, WGPU_BIND_GROUP_ENTRY_INIT,
                                      WGPU_BIND_GROUP_ENTRY_INIT, WGPU_BIND_GROUP_ENTRY_INIT,
                                      WGPU_BIND_GROUP_ENTRY_INIT };
    WGPUBindGroupDescriptor group_descriptor = WGPU_BIND_GROUP_DESCRIPTOR_INIT;
    WGPUTextureView positions = ft_render_webgpu_scene_positions();
    /* Reflet calculé à mi-résolution (un pixel sur quatre), agrandi au mélange. */
    WGPUTextureView reflection = ensure_reflection((width + 1) / 2, (height + 1) / 2);
    WGPUBindGroup group;

    if (s_pipeline == NULL || s_blend_pipeline == NULL || positions == NULL || reflection == NULL) {
        return 0;
    }
    entries[0].binding = 0;
    entries[0].textureView = scene_view;
    entries[1].binding = 1;
    entries[1].textureView = positions;
    entries[2].binding = 2;
    entries[2].buffer = ft_render_webgpu_scene_views();
    entries[2].size = WGPU_WHOLE_SIZE;
    entries[3].binding = 3;
    entries[3].buffer = ft_render_webgpu_scene_viewports();
    entries[3].size = WGPU_WHOLE_SIZE;
    entries[4].binding = 4;
    entries[4].buffer = s_settings;
    entries[4].size = 4 * sizeof(float);
    group_descriptor.layout = s_layout;
    group_descriptor.entryCount = 5;
    group_descriptor.entries = entries;
    group = wgpuDeviceCreateBindGroup(s_device, &group_descriptor);
    if (group == NULL) {
        return 0;
    }
    draw_pass(encoder, s_pipeline, group, reflection);
    wgpuBindGroupRelease(group);
    /* Mélange du reflet à l'image. */
    entries[1].textureView = reflection;
    entries[2] = entries[4];
    entries[2].binding = 2;
    group_descriptor.layout = s_blend_layout;
    group_descriptor.entryCount = 3;
    group = wgpuDeviceCreateBindGroup(s_device, &group_descriptor);
    if (group == NULL) {
        return 0;
    }
    draw_pass(encoder, s_blend_pipeline, group, target_view);
    wgpuBindGroupRelease(group);
    return 1;
}
