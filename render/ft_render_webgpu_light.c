/**
 * @file ft_render_webgpu_light.c
 * @brief Lumière sur l'image de la scène 3D : halo, rayons du soleil et recoins assombris (voir
 * ft_render_webgpu_light.h).
 *
 * Origine : aucune ; ajout de la recomp (docs/ATMOSPHERE_PLAN.md, étapes 3, 6 et 7).
 */
#include "render/ft_render_webgpu_light.h"

#include "render/ft_render_options.h"
#include "render/ft_render_webgpu_scene.h"

#include <SDL3/SDL.h>

/*
 * Liaisons communes à toutes les passes : l'image de la scène (0), les positions (1, cible du tracé
 * 3D : position par rapport à la caméra et rang de la vue plus un, 0 sans surface), les vues (2) et
 * leurs fenêtres en pixels (3), les forces (4 : halo, rayons, recoins), le halo (5), les rayons et
 * les recoins (6 : rayons en rgb, recoins en a) et l'échantillonneur lissé (7).
 * Rayons : marche de 32 pas du pixel vers le soleil projeté à l'écran (comme les reflets en espace
 * écran, ft_render_webgpu_ssr.c, départ tiré au hasard contre les marches), qui compte le ciel
 * rencontré aux abords du soleil, de moins en moins à mesure qu'on s'éloigne : le décor qui cache
 * cette lueur y découpe des faisceaux ; teinte du soleil, voilée par les nuages. Recoins : normale tirée des positions voisines,
 * douze voisins en spirale tournée au hasard dans un rayon de 25 unités du monde ramené en pixels ;
 * chaque voisin nettement au-dessus du plan du point (les positions, en demi-flottants, ont du grain),
 * ni trop près ni trop loin, l'assombrit (d'après l'occlusion ambiante « Alchemy », McGuire et al.,
 * 2011). Halo : luminance au-delà de 0,72 gardée à mi-résolution, floutée
 * en deux passes (9 lectures espacées d'un texel et demi).
 */
/** Shader WGSL des passes, en morceaux réunis à la création (limite de 4 095 caractères par chaîne
 *  du compilateur d'Android). */
static const char *const s_shader_source[] = {
    "struct View { r0: vec4f, r1: vec4f, r2: vec4f, projection: vec4f, misc: vec4f, fill: vec4f, tint: vec4f,\n"
    "  sun: vec4f, sun_color: vec4f, shadow0: vec4f, shadow1: vec4f, shadow2: vec4f, shadow_info: vec4f,\n"
    "  lights: vec4f, sky: vec4f, camera: vec4f, shadow_tile: vec4f, sky_zenith: vec4f, sky_horizon: vec4f,\n"
    "  ambient_sky: vec4f, ambient_ground: vec4f, effects: vec4f, grade: vec4f, palette_shift: vec4f, wakes: array<vec4f, 48> };\n"
    "@group(0) @binding(0) var scene: texture_2d<f32>;\n"
    "@group(0) @binding(1) var positions: texture_2d<f32>;\n"
    "@group(0) @binding(2) var<storage, read> views: array<View>;\n"
    "@group(0) @binding(3) var<storage, read> viewports: array<vec4f>;\n"
    "@group(0) @binding(4) var<uniform> settings: vec4f;\n"
    "@group(0) @binding(5) var glow: texture_2d<f32>;\n"
    "@group(0) @binding(6) var shade: texture_2d<f32>;\n"
    "@group(0) @binding(7) var smooth_sampler: sampler;\n"
    "@vertex fn vertex_cover(@builtin(vertex_index) index: u32) -> @builtin(position) vec4f {\n"
    "  let corner = vec2f(f32((index << 1u) & 2u), f32(index & 2u));\n"
    "  return vec4f(corner * 2.0 - 1.0, 0.0, 1.0);\n"
    "}\n"
    "fn hash(c: vec2f) -> f32 {\n"
    "  var h = bitcast<u32>(i32(c.x)) * 0x8da6b343u ^ bitcast<u32>(i32(c.y)) * 0xd8163841u;\n"
    "  h = (h ^ (h >> 15u)) * 0x2c1b3c6du;\n"
    "  return f32((h ^ (h >> 12u)) & 0xffffu) / 65535.0;\n"
    "}\n"
    "fn screen(view: View, vp: vec4f, q: vec3f) -> vec3f {\n"
    "  let w = dot(view.r2.xyz, q) + view.misc.x;\n"
    "  let nx = view.projection.x + view.projection.y * dot(view.r0.xyz, q) / w;\n"
    "  let ny = view.projection.z + view.projection.w * dot(view.r1.xyz, q) / w;\n"
    "  return vec3f(vp.x + (nx * 0.5 + 0.5) * vp.z, vp.y + (0.5 - ny * 0.5) * vp.w, w);\n"
    "}\n"
    "fn inside(vp: vec4f, s: vec2f) -> bool {\n"
    "  return s.x >= vp.x && s.y >= vp.y && s.x < vp.x + vp.z && s.y < vp.y + vp.w;\n"
    "}\n"
    "fn position_at(p: vec2i) -> vec4f {\n"
    "  return textureLoad(positions, clamp(p, vec2i(0), vec2i(textureDimensions(positions)) - vec2i(1)), 0);\n"
    "}\n"
    "fn view_at(p: vec2i) -> i32 {\n"
    "  let here = position_at(p);\n"
    "  if (here.w > 0.5) {\n"
    "    return i32(here.w) - 1;\n"
    "  }\n"
    "  for (var i = 0u; i < arrayLength(&viewports); i++) {\n"
    "    if (inside(viewports[i], vec2f(p))) {\n"
    "      return i32(i);\n"
    "    }\n"
    "  }\n"
    "  return -1;\n"
    "}\n"
    "fn rays_at(p: vec2i) -> vec3f {\n"
    "  let index = view_at(p);\n"
    "  if (index < 0 || u32(index) >= arrayLength(&views)) {\n"
    "    return vec3f(0.0);\n"
    "  }\n"
    "  let view = views[index];\n"
    "  let vp = viewports[index];\n"
    "  if (view.sun.w <= 0.0 || view.sky_zenith.a < 1.0 || view.sun.y <= 0.0) {\n"
    "    return vec3f(0.0);\n"
    "  }\n"
    "  let s = screen(view, vp, view.sun.xyz * 100000.0);\n"
    "  if (s.z <= view.misc.y) {\n"
    "    return vec3f(0.0);\n"
    "  }\n"
    "  let start = vec2f(p);\n"
    "  let delta = (s.xy - start) / 32.0;\n"
    "  let jitter = hash(start);\n"
    "  let reach = 0.35 * vp.w;\n"
    "  var sum = 0.0;\n"
    "  var weight = 1.0;\n"
    "  for (var i = 0; i < 32; i++) {\n"
    "    let q = start + delta * (f32(i) + jitter);\n"
    "    if (!inside(vp, q)) {\n"
    "      break;\n"
    "    }\n"
    "    let glow = max(1.0 - length(q - s.xy) / reach, 0.0);\n"
    "    sum += select(0.0, weight * glow * glow, position_at(vec2i(q)).w < 0.5);\n"
    "    weight *= 0.97;\n"
    "  }\n"
    "  return view.sun_color.rgb * view.sky.rgb * (sum / 32.0) * (1.0 - 0.6 * view.sky_horizon.a) * 1.6;\n"
    "}\n"
    ,
    "fn occlusion_at(p: vec2i) -> f32 {\n"
    "  let here = position_at(p);\n"
    "  if (here.w < 0.5 || u32(here.w) > arrayLength(&viewports)) {\n"
    "    return 0.0;\n"
    "  }\n"
    "  let view = views[u32(here.w) - 1u];\n"
    "  let vp = viewports[u32(here.w) - 1u];\n"
    "  let right = position_at(p + vec2i(1, 0));\n"
    "  let down = position_at(p + vec2i(0, 1));\n"
    "  var dx = right.xyz - here.xyz;\n"
    "  if (right.w != here.w) {\n"
    "    dx = here.xyz - position_at(p - vec2i(1, 0)).xyz;\n"
    "  }\n"
    "  var dy = down.xyz - here.xyz;\n"
    "  if (down.w != here.w) {\n"
    "    dy = here.xyz - position_at(p - vec2i(0, 1)).xyz;\n"
    "  }\n"
    "  var n = normalize(cross(dx, dy));\n"
    "  if (dot(n, here.xyz) > 0.0) {\n"
    "    n = -n;\n"
    "  }\n"
    "  let w = max(dot(view.r2.xyz, here.xyz) + view.misc.x, 1.0);\n"
    "  let radius = clamp(25.0 * view.projection.w * 0.5 * vp.w / w, 3.0, 48.0);\n"
    "  let turn = hash(vec2f(p)) * 6.2832;\n"
    "  var occlusion = 0.0;\n"
    "  for (var i = 0; i < 12; i++) {\n"
    "    let a = f32(i) * 2.39996 + turn;\n"
    "    let r = sqrt((f32(i) + 0.5) / 12.0) * radius;\n"
    "    let other = position_at(p + vec2i(vec2f(cos(a), sin(a)) * r));\n"
    "    if (other.w != here.w) {\n"
    "      continue;\n"
    "    }\n"
    "    let d = other.xyz - here.xyz;\n"
    "    let distance = max(length(d), 0.001);\n"
    "    occlusion += max(dot(n, d) / distance - 0.3, 0.0) * smoothstep(2.0, 4.0, distance) *\n"
    "                 (1.0 - smoothstep(12.0, 40.0, distance));\n"
    "  }\n"
    "  return clamp(occlusion / 12.0 * 2.5, 0.0, 1.0);\n"
    "}\n"
    "@fragment fn fragment_shade(@builtin(position) position: vec4f) -> @location(0) vec4f {\n"
    "  let p = vec2i(position.xy) * 2;\n"
    "  var rays = vec3f(0.0);\n"
    "  var occlusion = 0.0;\n"
    "  if (settings.y > 0.0) {\n"
    "    rays = rays_at(p);\n"
    "  }\n"
    "  if (settings.z > 0.0) {\n"
    "    occlusion = occlusion_at(p);\n"
    "  }\n"
    "  return vec4f(rays, occlusion);\n"
    "}\n"
    "@fragment fn fragment_bright(@builtin(position) position: vec4f) -> @location(0) vec4f {\n"
    "  let uv = position.xy * 2.0 / vec2f(textureDimensions(scene));\n"
    "  let c = textureSampleLevel(scene, smooth_sampler, uv, 0.0).rgb;\n"
    "  return vec4f(c * smoothstep(0.72, 1.0, dot(c, vec3f(0.2126, 0.7152, 0.0722))), 1.0);\n"
    "}\n"
    "fn blur(position: vec2f, axis: vec2f) -> vec4f {\n"
    "  let texel = 1.0 / vec2f(textureDimensions(glow));\n"
    "  let uv = position * texel;\n"
    "  var sum = textureSampleLevel(glow, smooth_sampler, uv, 0.0).rgb * 0.227;\n"
    "  let weights = array<f32, 4>(0.195, 0.122, 0.054, 0.016);\n"
    "  for (var i = 0; i < 4; i++) {\n"
    "    let offset = axis * texel * 1.5 * f32(i + 1);\n"
    "    sum += (textureSampleLevel(glow, smooth_sampler, uv + offset, 0.0).rgb +\n"
    "            textureSampleLevel(glow, smooth_sampler, uv - offset, 0.0).rgb) * weights[i];\n"
    "  }\n"
    "  return vec4f(sum, 1.0);\n"
    "}\n"
    "@fragment fn fragment_blur_x(@builtin(position) position: vec4f) -> @location(0) vec4f {\n"
    "  return blur(position.xy, vec2f(1.0, 0.0));\n"
    "}\n"
    "@fragment fn fragment_blur_y(@builtin(position) position: vec4f) -> @location(0) vec4f {\n"
    "  return blur(position.xy, vec2f(0.0, 1.0));\n"
    "}\n"
    "@fragment fn fragment_combine(@builtin(position) position: vec4f) -> @location(0) vec4f {\n"
    "  let base = textureLoad(scene, vec2i(position.xy), 0);\n"
    "  let uv = position.xy / vec2f(textureDimensions(scene));\n"
    "  let texel = 1.5 / vec2f(textureDimensions(shade));\n"
    "  let around = (textureSampleLevel(shade, smooth_sampler, uv, 0.0) +\n"
    "                textureSampleLevel(shade, smooth_sampler, uv + vec2f(texel.x, 0.0), 0.0) +\n"
    "                textureSampleLevel(shade, smooth_sampler, uv - vec2f(texel.x, 0.0), 0.0) +\n"
    "                textureSampleLevel(shade, smooth_sampler, uv + vec2f(0.0, texel.y), 0.0) +\n"
    "                textureSampleLevel(shade, smooth_sampler, uv - vec2f(0.0, texel.y), 0.0)) / 5.0;\n"
    "  let halo = textureSampleLevel(glow, smooth_sampler, uv, 0.0).rgb;\n"
    "  let color = base.rgb * (1.0 - settings.z * around.a) + halo * settings.x * 1.2 + around.rgb * settings.y;\n"
    "  return vec4f(color, base.a);\n"
    "}\n"
};

/** Passes, dans l'ordre des points d'entrée de s_entry_points. */
typedef enum LightPass {
    PASS_SHADE,   /**< Rayons et recoins, à mi-résolution. */
    PASS_BRIGHT,  /**< Clarté au-delà du seuil du halo, à mi-résolution. */
    PASS_BLUR_X,  /**< Flou horizontal du halo. */
    PASS_BLUR_Y,  /**< Flou vertical du halo. */
    PASS_COMBINE, /**< Image finale : scène, recoins, rayons et halo. */
    PASS_COUNT
} LightPass;

/** Point d'entrée de chaque passe. */
static const char *const s_entry_points[PASS_COUNT] = {
    "fragment_shade", "fragment_bright", "fragment_blur_x", "fragment_blur_y", "fragment_combine"
};

/** Une texture à mi-résolution des passes. */
typedef struct HalfTexture {
    WGPUTexture texture;
    WGPUTextureView view;
    int width;
    int height;
} HalfTexture;

static WGPUDevice s_device;
static WGPUQueue s_queue;
static WGPURenderPipeline s_pipelines[PASS_COUNT];
static WGPUBindGroupLayout s_layout;
static WGPUSampler s_sampler;
/** Forces du halo, des rayons et des recoins (de 0 à 1). */
static WGPUBuffer s_settings;
/** Positions de remplacement (un texel sans surface) quand la scène n'a pas écrit les siennes. */
static HalfTexture s_no_positions;
/** Halo (deux textures pour les deux flous) et rayons avec recoins, à mi-résolution. */
static HalfTexture s_glow[2];
static HalfTexture s_shade;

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
 * @brief Réunit les morceaux du shader.
 * @return Le shader entier (à libérer par SDL_free), ou NULL faute de mémoire.
 */
static char *join_shader_source(void)
{
    size_t size = 1;
    size_t index;
    char *source;

    for (index = 0; index < SDL_arraysize(s_shader_source); ++index) {
        size += SDL_strlen(s_shader_source[index]);
    }
    source = (char *)SDL_malloc(size);
    if (source == NULL) {
        return NULL;
    }
    source[0] = 0;
    for (index = 0; index < SDL_arraysize(s_shader_source); ++index) {
        SDL_strlcat(source, s_shader_source[index], size);
    }
    return source;
}

/**
 * @brief Libère une texture des passes.
 * @param texture Texture remise à zéro.
 */
static void release_texture(HalfTexture *texture)
{
    if (texture->view != NULL) {
        wgpuTextureViewRelease(texture->view);
    }
    if (texture->texture != NULL) {
        wgpuTextureRelease(texture->texture);
    }
    SDL_zerop(texture);
}

/**
 * @brief Crée une texture des passes (rgba16float) à la taille voulue, ou garde celle qui l'a déjà.
 * @param texture Texture à préparer.
 * @param width Largeur en pixels.
 * @param height Hauteur en pixels.
 * @return Sa vue, ou NULL si elle ne peut être créée.
 */
static WGPUTextureView ensure_texture(HalfTexture *texture, int width, int height)
{
    WGPUTextureDescriptor descriptor = WGPU_TEXTURE_DESCRIPTOR_INIT;

    if (texture->view != NULL && texture->width == width && texture->height == height) {
        return texture->view;
    }
    release_texture(texture);
    descriptor.usage = WGPUTextureUsage_RenderAttachment | WGPUTextureUsage_TextureBinding;
    descriptor.dimension = WGPUTextureDimension_2D;
    descriptor.size.width = (uint32_t)width;
    descriptor.size.height = (uint32_t)height;
    descriptor.size.depthOrArrayLayers = 1;
    descriptor.format = WGPUTextureFormat_RGBA16Float;
    descriptor.sampleCount = 1;
    texture->texture = wgpuDeviceCreateTexture(s_device, &descriptor);
    texture->view = texture->texture != NULL ? wgpuTextureCreateView(texture->texture, NULL) : NULL;
    texture->width = texture->view != NULL ? width : 0;
    texture->height = texture->view != NULL ? height : 0;
    return texture->view;
}

/** @brief Prépare les passes de lumière sur l'image (voir ft_render_webgpu_light.h). */
int ft_render_webgpu_light_create(WGPUDevice device, WGPUQueue queue, WGPUTextureFormat format)
{
    WGPUShaderSourceWGSL wgsl = WGPU_SHADER_SOURCE_WGSL_INIT;
    WGPUShaderModuleDescriptor module_descriptor = WGPU_SHADER_MODULE_DESCRIPTOR_INIT;
    WGPUBindGroupLayoutEntry entries[8];
    WGPUBindGroupLayoutDescriptor layout_descriptor = WGPU_BIND_GROUP_LAYOUT_DESCRIPTOR_INIT;
    WGPUPipelineLayoutDescriptor pipeline_layout_descriptor = WGPU_PIPELINE_LAYOUT_DESCRIPTOR_INIT;
    WGPUBufferDescriptor buffer_descriptor = WGPU_BUFFER_DESCRIPTOR_INIT;
    WGPUSamplerDescriptor sampler_descriptor = WGPU_SAMPLER_DESCRIPTOR_INIT;
    WGPUShaderModule module;
    WGPUPipelineLayout pipeline_layout;
    char *source;
    int index;

    ft_render_webgpu_light_destroy();
    s_device = device;
    s_queue = queue;
    source = join_shader_source();
    if (source == NULL) {
        return 0;
    }
    wgsl.code = string_view(source);
    module_descriptor.nextInChain = &wgsl.chain;
    module = wgpuDeviceCreateShaderModule(s_device, &module_descriptor);
    SDL_free(source);
    if (module == NULL) {
        return 0;
    }
    for (index = 0; index < 8; ++index) {
        WGPUBindGroupLayoutEntry entry = WGPU_BIND_GROUP_LAYOUT_ENTRY_INIT;

        entry.binding = (uint32_t)index;
        entry.visibility = WGPUShaderStage_Fragment;
        entries[index] = entry;
    }
    entries[0].texture.sampleType = WGPUTextureSampleType_Float;
    entries[0].texture.viewDimension = WGPUTextureViewDimension_2D;
    entries[1].texture.sampleType = WGPUTextureSampleType_UnfilterableFloat;
    entries[1].texture.viewDimension = WGPUTextureViewDimension_2D;
    entries[2].buffer.type = WGPUBufferBindingType_ReadOnlyStorage;
    entries[3].buffer.type = WGPUBufferBindingType_ReadOnlyStorage;
    entries[4].buffer.type = WGPUBufferBindingType_Uniform;
    entries[5].texture.sampleType = WGPUTextureSampleType_Float;
    entries[5].texture.viewDimension = WGPUTextureViewDimension_2D;
    entries[6].texture.sampleType = WGPUTextureSampleType_Float;
    entries[6].texture.viewDimension = WGPUTextureViewDimension_2D;
    entries[7].sampler.type = WGPUSamplerBindingType_Filtering;
    layout_descriptor.entryCount = 8;
    layout_descriptor.entries = entries;
    s_layout = wgpuDeviceCreateBindGroupLayout(s_device, &layout_descriptor);
    pipeline_layout_descriptor.bindGroupLayoutCount = 1;
    pipeline_layout_descriptor.bindGroupLayouts = &s_layout;
    pipeline_layout = wgpuDeviceCreatePipelineLayout(s_device, &pipeline_layout_descriptor);
    for (index = 0; index < PASS_COUNT; ++index) {
        WGPUColorTargetState target = WGPU_COLOR_TARGET_STATE_INIT;
        WGPUFragmentState fragment = WGPU_FRAGMENT_STATE_INIT;
        WGPURenderPipelineDescriptor descriptor = WGPU_RENDER_PIPELINE_DESCRIPTOR_INIT;

        target.format = index == PASS_COMBINE ? format : WGPUTextureFormat_RGBA16Float;
        fragment.module = module;
        fragment.entryPoint = string_view(s_entry_points[index]);
        fragment.targetCount = 1;
        fragment.targets = &target;
        descriptor.layout = pipeline_layout;
        descriptor.vertex.module = module;
        descriptor.vertex.entryPoint = string_view("vertex_cover");
        descriptor.primitive.topology = WGPUPrimitiveTopology_TriangleList;
        descriptor.fragment = &fragment;
        s_pipelines[index] = wgpuDeviceCreateRenderPipeline(s_device, &descriptor);
    }
    wgpuPipelineLayoutRelease(pipeline_layout);
    wgpuShaderModuleRelease(module);
    sampler_descriptor.magFilter = WGPUFilterMode_Linear;
    sampler_descriptor.minFilter = WGPUFilterMode_Linear;
    s_sampler = wgpuDeviceCreateSampler(s_device, &sampler_descriptor);
    buffer_descriptor.size = 4 * sizeof(float);
    buffer_descriptor.usage = WGPUBufferUsage_Uniform | WGPUBufferUsage_CopyDst;
    s_settings = wgpuDeviceCreateBuffer(s_device, &buffer_descriptor);
    ensure_texture(&s_no_positions, 1, 1);
    for (index = 0; index < PASS_COUNT; ++index) {
        if (s_pipelines[index] == NULL) {
            return 0;
        }
    }
    return s_layout != NULL && s_sampler != NULL && s_settings != NULL && s_no_positions.view != NULL;
}

/** @brief Libère les passes de lumière sur l'image (voir ft_render_webgpu_light.h). */
void ft_render_webgpu_light_destroy(void)
{
    int index;

    release_texture(&s_glow[0]);
    release_texture(&s_glow[1]);
    release_texture(&s_shade);
    release_texture(&s_no_positions);
    for (index = 0; index < PASS_COUNT; ++index) {
        if (s_pipelines[index] != NULL) {
            wgpuRenderPipelineRelease(s_pipelines[index]);
            s_pipelines[index] = NULL;
        }
    }
    if (s_layout != NULL) {
        wgpuBindGroupLayoutRelease(s_layout);
        s_layout = NULL;
    }
    if (s_sampler != NULL) {
        wgpuSamplerRelease(s_sampler);
        s_sampler = NULL;
    }
    if (s_settings != NULL) {
        wgpuBufferRelease(s_settings);
        s_settings = NULL;
    }
}

/**
 * @brief Force d'un réglage en curseur, de 0 à 1.
 * @param option Un FtRenderOption en curseur.
 * @return Sa position en service rapportée à la dernière.
 */
static float slider_strength(int option)
{
    return (float)ft_render_option_effective(option) / (float)(ft_render_option_value_count(option) - 1);
}

/** @brief Dit si une passe de lumière est demandée (voir ft_render_webgpu_light.h). */
int ft_render_webgpu_light_is_enabled(void)
{
    return s_layout != NULL && (ft_render_option_effective(FT_RENDER_OPTION_BLOOM) != 0 ||
                                ft_render_webgpu_light_needs_positions());
}

/** @brief Dit si les passes demandées lisent les positions (voir ft_render_webgpu_light.h). */
int ft_render_webgpu_light_needs_positions(void)
{
    return ft_render_option_effective(FT_RENDER_OPTION_GOD_RAYS) != 0 ||
           ft_render_option_effective(FT_RENDER_OPTION_AMBIENT_OCCLUSION) != 0;
}

/**
 * @brief Trace une passe plein écran.
 * @param encoder Encodeur de commandes de l'image.
 * @param pass Passe (LightPass).
 * @param scene_view Image de la scène.
 * @param positions Positions de la scène, ou leur remplacement.
 * @param glow Halo lu.
 * @param shade Rayons et recoins lus.
 * @param target_view Image écrite, entièrement réécrite.
 */
static void draw_pass(WGPUCommandEncoder encoder, int pass, WGPUTextureView scene_view, WGPUTextureView positions,
                      WGPUTextureView glow, WGPUTextureView shade, WGPUTextureView target_view)
{
    WGPUBindGroupEntry entries[8];
    WGPUBindGroupDescriptor group_descriptor = WGPU_BIND_GROUP_DESCRIPTOR_INIT;
    WGPURenderPassColorAttachment attachment = WGPU_RENDER_PASS_COLOR_ATTACHMENT_INIT;
    WGPURenderPassDescriptor pass_descriptor = WGPU_RENDER_PASS_DESCRIPTOR_INIT;
    WGPURenderPassEncoder encoder_pass;
    WGPUBindGroup group;
    int index;

    for (index = 0; index < 8; ++index) {
        WGPUBindGroupEntry entry = WGPU_BIND_GROUP_ENTRY_INIT;

        entry.binding = (uint32_t)index;
        entries[index] = entry;
    }
    entries[0].textureView = scene_view;
    entries[1].textureView = positions;
    entries[2].buffer = ft_render_webgpu_scene_views();
    entries[2].size = WGPU_WHOLE_SIZE;
    entries[3].buffer = ft_render_webgpu_scene_viewports();
    entries[3].size = WGPU_WHOLE_SIZE;
    entries[4].buffer = s_settings;
    entries[4].size = 4 * sizeof(float);
    entries[5].textureView = glow;
    entries[6].textureView = shade;
    entries[7].sampler = s_sampler;
    group_descriptor.layout = s_layout;
    group_descriptor.entryCount = 8;
    group_descriptor.entries = entries;
    group = wgpuDeviceCreateBindGroup(s_device, &group_descriptor);
    if (group == NULL) {
        return;
    }
    attachment.view = target_view;
    attachment.loadOp = WGPULoadOp_Clear;
    attachment.storeOp = WGPUStoreOp_Store;
    pass_descriptor.colorAttachmentCount = 1;
    pass_descriptor.colorAttachments = &attachment;
    encoder_pass = wgpuCommandEncoderBeginRenderPass(encoder, &pass_descriptor);
    wgpuRenderPassEncoderSetPipeline(encoder_pass, s_pipelines[pass]);
    wgpuRenderPassEncoderSetBindGroup(encoder_pass, 0, group, 0, NULL);
    wgpuRenderPassEncoderDraw(encoder_pass, 3, 1, 0, 0);
    wgpuRenderPassEncoderEnd(encoder_pass);
    wgpuRenderPassEncoderRelease(encoder_pass);
    wgpuBindGroupRelease(group);
}

/** @brief Trace l'image avec son halo, ses rayons et ses recoins (voir ft_render_webgpu_light.h). */
int ft_render_webgpu_light_draw(WGPUCommandEncoder encoder, WGPUTextureView scene_view, WGPUTextureView target_view,
                                int width, int height)
{
    float settings[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
    WGPUTextureView positions = ft_render_webgpu_scene_positions();
    int half_width = (width + 1) / 2;
    int half_height = (height + 1) / 2;

    if (s_layout == NULL || ensure_texture(&s_glow[0], half_width, half_height) == NULL ||
        ensure_texture(&s_glow[1], half_width, half_height) == NULL ||
        ensure_texture(&s_shade, half_width, half_height) == NULL) {
        return 0;
    }
    settings[0] = slider_strength(FT_RENDER_OPTION_BLOOM);
    if (positions != NULL) {
        settings[1] = slider_strength(FT_RENDER_OPTION_GOD_RAYS);
        settings[2] = slider_strength(FT_RENDER_OPTION_AMBIENT_OCCLUSION);
    } else {
        positions = s_no_positions.view;
    }
    if (settings[0] <= 0.0f && settings[1] <= 0.0f && settings[2] <= 0.0f) {
        return 0;
    }
    wgpuQueueWriteBuffer(s_queue, s_settings, 0, settings, sizeof(settings));
    if (settings[1] > 0.0f || settings[2] > 0.0f) {
        draw_pass(encoder, PASS_SHADE, scene_view, positions, s_glow[0].view, s_glow[0].view, s_shade.view);
    }
    if (settings[0] > 0.0f) {
        draw_pass(encoder, PASS_BRIGHT, scene_view, positions, s_glow[1].view, s_shade.view, s_glow[0].view);
        draw_pass(encoder, PASS_BLUR_X, scene_view, positions, s_glow[0].view, s_shade.view, s_glow[1].view);
        draw_pass(encoder, PASS_BLUR_Y, scene_view, positions, s_glow[1].view, s_shade.view, s_glow[0].view);
    }
    draw_pass(encoder, PASS_COMBINE, scene_view, positions, s_glow[0].view, s_shade.view, target_view);
    return 1;
}
