/**
 * @file ft_render_webgpu_post.c
 * @brief Passes sur l'image de la scène 3D : anticrénelage et netteté (voir ft_render_webgpu_post.h).
 *
 * Origine : aucune ; ajout de la recomp (docs/GRAPHICS_PLAN.md, étapes 3 et 9).
 */
#include "render/ft_render_webgpu_post.h"
#include "render/ft_render_webgpu_light.h"
#include "render/ft_render_webgpu_ssr.h"

#include <SDL3/SDL.h>

/*
 * Recopie : le texel tel quel (aussi vers la texture à quatre échantillons, chacun recevant le pixel).
 * FXAA, à la manière de sa version console : luminance du pixel et de ses quatre coins ; un voisinage
 * peu contrasté (seuils habituels du FXAA : 1/12, ou 1/6 de la plus forte luminance) est gardé tel
 * quel, pour ne pas flouter l'intérieur des textures ; sinon, la direction
 * du bord vient de leurs écarts, puis deux paires d'échantillons le long du bord, filtrés ; la paire
 * large est gardée si elle reste dans l'écart de luminance du voisinage, la courte sinon. Le bord est
 * suivi sur 4 pixels au plus (8 dans la version d'origine), car les textures du jeu, très contrastées,
 * en seraient trop floutées.
 * Netteté : minimum et maximum de la croix (pixel et ses quatre voisins), puis un poids négatif sur
 * les voisins, d'autant plus faible que le pixel est déjà proche du noir ou du blanc (amplitude) ; la
 * force règle le poids de pointe (de -1/8 à -1/5).
 */
/** Shader WGSL des passes sur l'image (moins de 4 095 caractères, limite du compilateur d'Android). */
static const char s_shader_source[] =
    "@group(0) @binding(0) var source: texture_2d<f32>;\n"
    "@group(0) @binding(1) var<uniform> settings: vec4f;\n"
    "@group(0) @binding(2) var smooth_sampler: sampler;\n"
    "@vertex fn vertex_cover(@builtin(vertex_index) index: u32) -> @builtin(position) vec4f {\n"
    "    let corner = vec2f(f32((index << 1u) & 2u), f32(index & 2u));\n"
    "    return vec4f(corner * 2.0 - 1.0, 0.0, 1.0);\n"
    "}\n"
    "fn load(texel: vec2i, size: vec2i) -> vec3f {\n"
    "    return textureLoad(source, clamp(texel, vec2i(0), size - vec2i(1)), 0).rgb;\n"
    "}\n"
    "@fragment fn fragment_copy(@builtin(position) position: vec4f) -> @location(0) vec4f {\n"
    "    return vec4f(load(vec2i(position.xy), vec2i(textureDimensions(source))), 1.0);\n"
    "}\n"
    "fn filtered(uv: vec2f) -> vec3f {\n"
    "    return textureSampleLevel(source, smooth_sampler, uv, 0.0).rgb;\n"
    "}\n"
    "fn luma(color: vec3f) -> f32 {\n"
    "    return dot(color, vec3f(0.299, 0.587, 0.114));\n"
    "}\n"
    "@fragment fn fragment_fxaa(@builtin(position) position: vec4f) -> @location(0) vec4f {\n"
    "    let texel = 1.0 / vec2f(textureDimensions(source));\n"
    "    let uv = position.xy * texel;\n"
    "    let nw = luma(filtered(uv + vec2f(-1.0, -1.0) * texel));\n"
    "    let ne = luma(filtered(uv + vec2f(1.0, -1.0) * texel));\n"
    "    let sw = luma(filtered(uv + vec2f(-1.0, 1.0) * texel));\n"
    "    let se = luma(filtered(uv + vec2f(1.0, 1.0) * texel));\n"
    "    let center = filtered(uv);\n"
    "    let m = luma(center);\n"
    "    let low = min(m, min(min(nw, ne), min(sw, se)));\n"
    "    let high = max(m, max(max(nw, ne), max(sw, se)));\n"
    "    if (high - low < max(1.0 / 12.0, high / 6.0)) {\n"
    "        return vec4f(center, 1.0);\n"
    "    }\n"
    "    var direction = vec2f(-((nw + ne) - (sw + se)), (nw + sw) - (ne + se));\n"
    "    let reduce = max((nw + ne + sw + se) * (0.25 / 8.0), 1.0 / 128.0);\n"
    "    let scale = 1.0 / (min(abs(direction.x), abs(direction.y)) + reduce);\n"
    "    direction = clamp(direction * scale, vec2f(-4.0), vec2f(4.0)) * texel;\n"
    "    let narrow = 0.5 * (filtered(uv - direction / 6.0) + filtered(uv + direction / 6.0));\n"
    "    let wide = narrow * 0.5 + 0.25 * (filtered(uv - direction * 0.5) + filtered(uv + direction * 0.5));\n"
    "    let wide_luma = luma(wide);\n"
    "    return vec4f(select(wide, narrow, wide_luma < low || wide_luma > high), 1.0);\n"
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


/*
 * Couleurs 16 bits (docs/3DFX_PLAN.md) : les cartes Voodoo affichaient leur image en RGB 5-6-5,
 * tramée par une matrice 4 × 4 ; chaque composante est arrondie à son pas (1/31 ou 1/63) après un
 * décalage de la trame.
 */
/** Shader WGSL de la passe 16 bits (moins de 4 095 caractères). */
static const char s_dither_shader_source[] =
    "@group(0) @binding(0) var source: texture_2d<f32>;\n"
    "@vertex fn vertex_cover(@builtin(vertex_index) index: u32) -> @builtin(position) vec4f {\n"
    "    let corner = vec2f(f32((index << 1u) & 2u), f32(index & 2u));\n"
    "    return vec4f(corner * 2.0 - 1.0, 0.0, 1.0);\n"
    "}\n"
    "const BAYER = array<f32, 16>(0.0, 8.0, 2.0, 10.0, 12.0, 4.0, 14.0, 6.0, 3.0, 11.0, 1.0, 9.0, 15.0, 7.0, 13.0, 5.0);\n"
    "@fragment fn fragment_dither(@builtin(position) position: vec4f) -> @location(0) vec4f {\n"
    "    let p = vec2u(position.xy);\n"
    "    let color = textureLoad(source, vec2i(p), 0).rgb;\n"
    "    let offset = (BAYER[(p.y % 4u) * 4u + p.x % 4u] + 0.5) / 16.0 - 0.5;\n"
    "    let steps = vec3f(31.0, 63.0, 31.0);\n"
    "    return vec4f(clamp(floor(color * steps + 0.5 + offset) / steps, vec3f(0.0), vec3f(1.0)), 1.0);\n"
    "}\n";

/** Texture de la chaîne : la texture, sa vue, la liaison qui la lit (à un échantillon) et sa taille. */
typedef struct PostTexture {
    /** Texture, ou NULL avant sa création. */
    WGPUTexture texture;
    /** Vue de la texture. */
    WGPUTextureView view;
    /** Liaison du groupe 0 qui lit la texture (NULL pour la texture à quatre échantillons). */
    WGPUBindGroup group;
    /** Largeur en pixels. */
    int width;
    /** Hauteur en pixels. */
    int height;
} PostTexture;

/*
 * Reflets du décor (docs/MATERIALS_PLAN.md, étape 3) : la scène marque dans son alpha le sol mouillé
 * (de 1 à 0,5) et l'eau (sous 0,5) ; l'écart donne la force du reflet. Sur ces pixels, on additionne ce
 * qui est au-dessus dans l'image, de plus en plus loin (écarts croissants, du centième au tiers de la
 * hauteur), sans le sol mouillé ni l'eau eux-mêmes. Le sol mouillé ne garde que le très clair
 * (lumières, phares, halos) : sous chaque lumière, la longue traînée verticale d'une route mouillée.
 * L'eau renvoie aussi le décor plus sombre (berges, arbres), comme un miroir troublé. Les lectures
 * sont un peu décalées, au hasard (asphalte rugueux, eau agitée).
 */
/** Shader WGSL de la passe des reflets (moins de 4 095 caractères). */
static const char s_reflect_shader_source[] =
    "@group(0) @binding(0) var source: texture_2d<f32>;\n"
    "@group(0) @binding(1) var<uniform> settings: vec4f;\n"
    "@vertex fn vertex_cover(@builtin(vertex_index) index: u32) -> @builtin(position) vec4f {\n"
    "    let corner = vec2f(f32((index << 1u) & 2u), f32(index & 2u));\n"
    "    return vec4f(corner * 2.0 - 1.0, 0.0, 1.0);\n"
    "}\n"
    "@fragment fn fragment_reflect(@builtin(position) position: vec4f) -> @location(0) vec4f {\n"
    "    let size = vec2i(textureDimensions(source));\n"
    "    let p = vec2i(position.xy);\n"
    "    let base = textureLoad(source, p, 0);\n"
    "    let is_water = base.a < 0.5;\n"
    "    let wet = select(2.0 * (1.0 - base.a), 1.0 - 2.0 * base.a, is_water);\n"
    "    if (wet <= 0.01) {\n"
    "        return vec4f(base.rgb, 1.0);\n"
    "    }\n"
    "    let threshold = select(0.6, 0.12, is_water);\n"
    "    var sum = vec3f(0.0);\n"
    "    var total = 0.0;\n"
    "    let shift = fract(sin(f32(p.x * 3 + p.y * 17)) * 43758.5);\n"
    "    for (var i = 4; i <= 28; i++) {\n"
    "        let jitter = i32((fract(sin(f32(p.x * 7 + p.y * 13 + i * 31)) * 43758.5) - 0.5) * 4.0);\n"
    "        let q = vec2i(p.x + jitter, p.y - i32(pow(f32(i) + shift, 2.0) * settings.y * 0.45));\n"
    "        let seen = textureLoad(source, clamp(q, vec2i(0), size - vec2i(1)), 0);\n"
    "        let weight = 1.0 / f32(i);\n"
    "        sum += max(seen.rgb - vec3f(threshold), vec3f(0.0)) * smoothstep(0.75, 1.0, seen.a) * weight;\n"
    "        total += weight;\n"
    "    }\n"
    "    return vec4f(base.rgb + sum / total * select(3.0, 0.9, is_water) * wet, 1.0);\n"
    "}\n";

static WGPUDevice s_device;
static WGPUQueue s_queue;
static WGPUTextureFormat s_format;
/** Recopie, FXAA et netteté vers la surface ou la texture entre deux passes. */
static WGPURenderPipeline s_copy_pipeline;
static WGPURenderPipeline s_fxaa_pipeline;
static WGPURenderPipeline s_sharpen_pipeline;
/** Reflets du décor sur le sol mouillé (étape 3 du plan des matières). */
static WGPURenderPipeline s_reflect_pipeline;
/** Recopie de l'image vers la texture à quatre échantillons. */
static WGPURenderPipeline s_multisampled_copy_pipeline;
static WGPUBindGroupLayout s_layout;
/** Échantillonneur filtrant (bilinéaire, bords prolongés) du FXAA. */
static WGPUSampler s_sampler;
/** Force de la netteté (x) et écart de base des lectures des reflets, en pixels (y), envoyés à chaque
 *  application. */
static WGPUBuffer s_settings;
/** Image du jeu et scène, à la taille de la surface. */
static PostTexture s_scene;
/** Image lissée par FXAA avant la netteté, quand les deux sont demandés. */
static PostTexture s_between;
/** Image avec les reflets du sol mouillé, avant FXAA et netteté. */
static PostTexture s_reflected;
/** Image avec halo, rayons et recoins assombris (docs/ATMOSPHERE_PLAN.md). */
static PostTexture s_lit;
/** Avant la passe 16 bits : l'image lissée ou renforcée. */
static PostTexture s_before_dither;
/** Passe 16 bits (couleurs des cartes Voodoo). */
static WGPURenderPipeline s_dither_pipeline;
/** Scène à quatre échantillons par pixel (MSAA). */
static PostTexture s_multisampled;
/** Aperçus des voitures des menus, ramenés de leurs quatre échantillons (transparents autour). */
static PostTexture s_overlay;
/** Pose de s_overlay sur l'image, alpha prémultiplié. */
static WGPURenderPipeline s_overlay_pipeline;

/** Shader WGSL de la pose des aperçus : la texture telle quelle (couleur déjà multipliée par l'alpha). */
static const char s_overlay_shader_source[] =
    "@group(0) @binding(0) var source: texture_2d<f32>;\n"
    "@vertex fn vertex_cover(@builtin(vertex_index) index: u32) -> @builtin(position) vec4f {\n"
    "    let corner = vec2f(f32((index << 1u) & 2u), f32(index & 2u));\n"
    "    return vec4f(corner * 2.0 - 1.0, 0.0, 1.0);\n"
    "}\n"
    "@fragment fn fragment_overlay(@builtin(position) position: vec4f) -> @location(0) vec4f {\n"
    "    return textureLoad(source, vec2i(position.xy), 0);\n"
    "}\n";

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
 * @brief Libère une texture de la chaîne et sa liaison.
 * @param texture Texture à libérer (remise à zéro).
 */
static void release_texture(PostTexture *texture)
{
    if (texture->group != NULL) {
        wgpuBindGroupRelease(texture->group);
    }
    if (texture->view != NULL) {
        wgpuTextureViewRelease(texture->view);
    }
    if (texture->texture != NULL) {
        wgpuTextureRelease(texture->texture);
    }
    SDL_zerop(texture);
}

/**
 * @brief Crée une texture de la chaîne à la taille voulue, ou garde celle qui l'a déjà.
 * @param texture Texture à préparer.
 * @param width Largeur en pixels.
 * @param height Hauteur en pixels.
 * @param sample_count Échantillons par pixel : 1 (texture lue par les passes) ou
 *        FT_RENDER_WEBGPU_POST_SAMPLES (scène en MSAA, jamais lue directement).
 * @return Vue de la texture, ou NULL si elle ne peut être créée.
 */
static WGPUTextureView ensure_texture(PostTexture *texture, int width, int height, uint32_t sample_count)
{
    WGPUTextureDescriptor descriptor = WGPU_TEXTURE_DESCRIPTOR_INIT;
    WGPUBindGroupEntry entries[3] = { WGPU_BIND_GROUP_ENTRY_INIT, WGPU_BIND_GROUP_ENTRY_INIT,
                                      WGPU_BIND_GROUP_ENTRY_INIT };
    WGPUBindGroupDescriptor group_descriptor = WGPU_BIND_GROUP_DESCRIPTOR_INIT;

    if (s_layout == NULL || width <= 0 || height <= 0) {
        return NULL;
    }
    if (texture->view != NULL && width == texture->width && height == texture->height) {
        return texture->view;
    }
    release_texture(texture);
    descriptor.usage = WGPUTextureUsage_RenderAttachment;
    if (sample_count == 1) {
        descriptor.usage |= WGPUTextureUsage_TextureBinding;
    }
    descriptor.dimension = WGPUTextureDimension_2D;
    descriptor.size.width = (uint32_t)width;
    descriptor.size.height = (uint32_t)height;
    descriptor.size.depthOrArrayLayers = 1;
    descriptor.format = s_format;
    descriptor.sampleCount = sample_count;
    texture->texture = wgpuDeviceCreateTexture(s_device, &descriptor);
    if (texture->texture == NULL) {
        return NULL;
    }
    texture->view = wgpuTextureCreateView(texture->texture, NULL);
    if (sample_count == 1) {
        entries[0].binding = 0;
        entries[0].textureView = texture->view;
        entries[1].binding = 1;
        entries[1].buffer = s_settings;
        entries[1].size = 4 * sizeof(float);
        entries[2].binding = 2;
        entries[2].sampler = s_sampler;
        group_descriptor.layout = s_layout;
        group_descriptor.entryCount = 3;
        group_descriptor.entries = entries;
        texture->group = wgpuDeviceCreateBindGroup(s_device, &group_descriptor);
        if (texture->group == NULL) {
            release_texture(texture);
            return NULL;
        }
    }
    texture->width = width;
    texture->height = height;
    return texture->view;
}

/**
 * @brief Pipeline d'une passe plein écran, avec un mélange.
 * @param module Module des shaders.
 * @param layout Disposition des liaisons.
 * @param entry_point Point d'entrée du traitement des pixels.
 * @param sample_count Échantillons par pixel de la cible.
 * @param blend Mélange avec l'image, ou NULL pour la remplacer.
 * @return Le pipeline, ou NULL.
 */
static WGPURenderPipeline create_blended_pipeline(WGPUShaderModule module, WGPUPipelineLayout layout,
                                                  const char *entry_point, uint32_t sample_count,
                                                  const WGPUBlendState *blend)
{
    WGPUColorTargetState target = WGPU_COLOR_TARGET_STATE_INIT;
    WGPUFragmentState fragment = WGPU_FRAGMENT_STATE_INIT;
    WGPURenderPipelineDescriptor descriptor = WGPU_RENDER_PIPELINE_DESCRIPTOR_INIT;

    target.format = s_format;
    target.blend = blend;
    fragment.module = module;
    fragment.entryPoint = string_view(entry_point);
    fragment.targetCount = 1;
    fragment.targets = &target;
    descriptor.layout = layout;
    descriptor.vertex.module = module;
    descriptor.vertex.entryPoint = string_view("vertex_cover");
    descriptor.primitive.topology = WGPUPrimitiveTopology_TriangleList;
    descriptor.multisample.count = sample_count;
    descriptor.fragment = &fragment;
    return wgpuDeviceCreateRenderPipeline(s_device, &descriptor);
}

/**
 * @brief Pipeline d'une passe plein écran qui remplace l'image.
 * @param module Module des shaders.
 * @param layout Disposition des liaisons.
 * @param entry_point Point d'entrée du traitement des pixels.
 * @param sample_count Échantillons par pixel de la cible.
 * @return Le pipeline, ou NULL.
 */
static WGPURenderPipeline create_pipeline(WGPUShaderModule module, WGPUPipelineLayout layout,
                                          const char *entry_point, uint32_t sample_count)
{
    return create_blended_pipeline(module, layout, entry_point, sample_count, NULL);
}

/** @brief Prépare les passes sur l'image de la scène (voir ft_render_webgpu_post.h). */
int ft_render_webgpu_post_create(WGPUDevice device, WGPUQueue queue, WGPUTextureFormat format)
{
    WGPUShaderSourceWGSL wgsl = WGPU_SHADER_SOURCE_WGSL_INIT;
    WGPUShaderModuleDescriptor module_descriptor = WGPU_SHADER_MODULE_DESCRIPTOR_INIT;
    WGPUBindGroupLayoutEntry entries[3] = { WGPU_BIND_GROUP_LAYOUT_ENTRY_INIT, WGPU_BIND_GROUP_LAYOUT_ENTRY_INIT,
                                            WGPU_BIND_GROUP_LAYOUT_ENTRY_INIT };
    WGPUBindGroupLayoutDescriptor layout_descriptor = WGPU_BIND_GROUP_LAYOUT_DESCRIPTOR_INIT;
    WGPUPipelineLayoutDescriptor pipeline_layout_descriptor = WGPU_PIPELINE_LAYOUT_DESCRIPTOR_INIT;
    WGPUSamplerDescriptor sampler_descriptor = WGPU_SAMPLER_DESCRIPTOR_INIT;
    WGPUBufferDescriptor buffer_descriptor = WGPU_BUFFER_DESCRIPTOR_INIT;
    WGPUShaderModule module;
    WGPUPipelineLayout pipeline_layout;

    ft_render_webgpu_post_destroy();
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
    entries[0].texture.sampleType = WGPUTextureSampleType_Float;
    entries[0].texture.viewDimension = WGPUTextureViewDimension_2D;
    entries[1].binding = 1;
    entries[1].visibility = WGPUShaderStage_Fragment;
    entries[1].buffer.type = WGPUBufferBindingType_Uniform;
    entries[2].binding = 2;
    entries[2].visibility = WGPUShaderStage_Fragment;
    entries[2].sampler.type = WGPUSamplerBindingType_Filtering;
    layout_descriptor.entryCount = 3;
    layout_descriptor.entries = entries;
    s_layout = wgpuDeviceCreateBindGroupLayout(s_device, &layout_descriptor);
    pipeline_layout_descriptor.bindGroupLayoutCount = 1;
    pipeline_layout_descriptor.bindGroupLayouts = &s_layout;
    pipeline_layout = wgpuDeviceCreatePipelineLayout(s_device, &pipeline_layout_descriptor);
    s_copy_pipeline = create_pipeline(module, pipeline_layout, "fragment_copy", 1);
    s_fxaa_pipeline = create_pipeline(module, pipeline_layout, "fragment_fxaa", 1);
    s_sharpen_pipeline = create_pipeline(module, pipeline_layout, "fragment_sharpen", 1);
    s_multisampled_copy_pipeline = create_pipeline(module, pipeline_layout, "fragment_copy",
                                                   FT_RENDER_WEBGPU_POST_SAMPLES);
    wgpuShaderModuleRelease(module);
    wgsl.code = string_view(s_reflect_shader_source);
    module = wgpuDeviceCreateShaderModule(s_device, &module_descriptor);
    if (module != NULL) {
        s_reflect_pipeline = create_pipeline(module, pipeline_layout, "fragment_reflect", 1);
        wgpuShaderModuleRelease(module);
    }
    wgsl.code = string_view(s_dither_shader_source);
    module = wgpuDeviceCreateShaderModule(s_device, &module_descriptor);
    if (module != NULL) {
        s_dither_pipeline = create_pipeline(module, pipeline_layout, "fragment_dither", 1);
        wgpuShaderModuleRelease(module);
    }
    wgsl.code = string_view(s_overlay_shader_source);
    module = wgpuDeviceCreateShaderModule(s_device, &module_descriptor);
    if (module != NULL) {
        WGPUBlendState blend = WGPU_BLEND_STATE_INIT;

        /* Alpha prémultiplié : la couleur ramenée des quatre échantillons est déjà multipliée par la
         * part couverte du pixel. */
        blend.color.operation = WGPUBlendOperation_Add;
        blend.color.srcFactor = WGPUBlendFactor_One;
        blend.color.dstFactor = WGPUBlendFactor_OneMinusSrcAlpha;
        blend.alpha = blend.color;
        s_overlay_pipeline = create_blended_pipeline(module, pipeline_layout, "fragment_overlay", 1, &blend);
        wgpuShaderModuleRelease(module);
    }
    wgpuPipelineLayoutRelease(pipeline_layout);
    sampler_descriptor.magFilter = WGPUFilterMode_Linear;
    sampler_descriptor.minFilter = WGPUFilterMode_Linear;
    s_sampler = wgpuDeviceCreateSampler(s_device, &sampler_descriptor);
    buffer_descriptor.size = 4 * sizeof(float);
    buffer_descriptor.usage = WGPUBufferUsage_Uniform | WGPUBufferUsage_CopyDst;
    s_settings = wgpuDeviceCreateBuffer(s_device, &buffer_descriptor);
    /* Reflets en espace écran (docs/SSR_PLAN.md) : sans eux, REFLETS sur COMPLETS garde les traînées. */
    ft_render_webgpu_ssr_create(s_device, s_queue, s_format);
    /* Halo, rayons et recoins (docs/ATMOSPHERE_PLAN.md) : sans eux, l'image passe telle quelle. */
    ft_render_webgpu_light_create(s_device, s_queue, s_format);
    return s_copy_pipeline != NULL && s_fxaa_pipeline != NULL && s_sharpen_pipeline != NULL &&
           s_reflect_pipeline != NULL &&
           s_multisampled_copy_pipeline != NULL && s_sampler != NULL && s_settings != NULL;
}

/**
 * @brief Libère un pipeline des passes.
 * @param pipeline Pipeline à libérer (remis à NULL).
 */
static void release_pipeline(WGPURenderPipeline *pipeline)
{
    if (*pipeline != NULL) {
        wgpuRenderPipelineRelease(*pipeline);
        *pipeline = NULL;
    }
}

/** @brief Libère les passes sur l'image de la scène (voir ft_render_webgpu_post.h). */
void ft_render_webgpu_post_destroy(void)
{
    ft_render_webgpu_ssr_destroy();
    ft_render_webgpu_light_destroy();
    release_texture(&s_lit);
    release_texture(&s_scene);
    release_texture(&s_before_dither);
    release_pipeline(&s_dither_pipeline);
    release_texture(&s_between);
    release_texture(&s_reflected);
    release_texture(&s_multisampled);
    release_texture(&s_overlay);
    release_pipeline(&s_overlay_pipeline);
    release_pipeline(&s_copy_pipeline);
    release_pipeline(&s_fxaa_pipeline);
    release_pipeline(&s_sharpen_pipeline);
    release_pipeline(&s_reflect_pipeline);
    release_pipeline(&s_multisampled_copy_pipeline);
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

/** @brief Texture intermédiaire à la taille de la surface (voir ft_render_webgpu_post.h). */
WGPUTextureView ft_render_webgpu_post_target(int width, int height)
{
    if (s_copy_pipeline == NULL) {
        return NULL;
    }
    return ensure_texture(&s_scene, width, height, 1);
}

/**
 * @brief Trace une passe plein écran qui lit une texture de la chaîne.
 * @param encoder Encodeur de commandes de l'image.
 * @param pipeline Pipeline de la passe.
 * @param source Texture lue.
 * @param target_view Image écrite, entièrement réécrite.
 */
static void draw_pass(WGPUCommandEncoder encoder, WGPURenderPipeline pipeline, const PostTexture *source,
                      WGPUTextureView target_view)
{
    WGPURenderPassColorAttachment attachment = WGPU_RENDER_PASS_COLOR_ATTACHMENT_INIT;
    WGPURenderPassDescriptor pass_descriptor = WGPU_RENDER_PASS_DESCRIPTOR_INIT;
    WGPURenderPassEncoder pass;

    attachment.view = target_view;
    attachment.loadOp = WGPULoadOp_Clear;
    attachment.storeOp = WGPUStoreOp_Store;
    attachment.clearValue.a = 1.0;
    pass_descriptor.colorAttachmentCount = 1;
    pass_descriptor.colorAttachments = &attachment;
    pass = wgpuCommandEncoderBeginRenderPass(encoder, &pass_descriptor);
    wgpuRenderPassEncoderSetPipeline(pass, pipeline);
    wgpuRenderPassEncoderSetBindGroup(pass, 0, source->group, 0, NULL);
    wgpuRenderPassEncoderDraw(pass, 3, 1, 0, 0);
    wgpuRenderPassEncoderEnd(pass);
    wgpuRenderPassEncoderRelease(pass);
}

/** @brief Texture à quatre échantillons remplie de l'image (voir ft_render_webgpu_post.h). */
WGPUTextureView ft_render_webgpu_post_multisampled(WGPUCommandEncoder encoder)
{
    WGPUTextureView view;

    if (s_scene.group == NULL) {
        return NULL;
    }
    view = ensure_texture(&s_multisampled, s_scene.width, s_scene.height, FT_RENDER_WEBGPU_POST_SAMPLES);
    if (view != NULL) {
        draw_pass(encoder, s_multisampled_copy_pipeline, &s_scene, view);
    }
    return view;
}

/** @brief Texture à quatre échantillons vidée pour les aperçus (voir ft_render_webgpu_post.h). */
WGPUTextureView ft_render_webgpu_post_overlay_begin(WGPUCommandEncoder encoder, WGPUTextureView *resolve_view)
{
    WGPURenderPassColorAttachment attachment = WGPU_RENDER_PASS_COLOR_ATTACHMENT_INIT;
    WGPURenderPassDescriptor pass_descriptor = WGPU_RENDER_PASS_DESCRIPTOR_INIT;
    WGPURenderPassEncoder pass;
    WGPUTextureView view;

    if (s_scene.group == NULL || s_overlay_pipeline == NULL ||
        ensure_texture(&s_overlay, s_scene.width, s_scene.height, 1) == NULL) {
        return NULL;
    }
    view = ensure_texture(&s_multisampled, s_scene.width, s_scene.height, FT_RENDER_WEBGPU_POST_SAMPLES);
    if (view == NULL) {
        return NULL;
    }
    /* Vidée, transparente, et ramenée vide : sans aperçu tracé, la pose n'ajoute rien. */
    attachment.view = view;
    attachment.resolveTarget = s_overlay.view;
    attachment.loadOp = WGPULoadOp_Clear;
    attachment.storeOp = WGPUStoreOp_Store;
    pass_descriptor.colorAttachmentCount = 1;
    pass_descriptor.colorAttachments = &attachment;
    pass = wgpuCommandEncoderBeginRenderPass(encoder, &pass_descriptor);
    wgpuRenderPassEncoderEnd(pass);
    wgpuRenderPassEncoderRelease(pass);
    *resolve_view = s_overlay.view;
    return view;
}

/** @brief Pose les aperçus sur l'image (voir ft_render_webgpu_post.h). */
void ft_render_webgpu_post_overlay_end(WGPUCommandEncoder encoder, WGPUTextureView surface_view)
{
    WGPURenderPassColorAttachment attachment = WGPU_RENDER_PASS_COLOR_ATTACHMENT_INIT;
    WGPURenderPassDescriptor pass_descriptor = WGPU_RENDER_PASS_DESCRIPTOR_INIT;
    WGPURenderPassEncoder pass;

    if (s_overlay.group == NULL || s_overlay_pipeline == NULL) {
        return;
    }
    attachment.view = surface_view;
    attachment.loadOp = WGPULoadOp_Load;
    attachment.storeOp = WGPUStoreOp_Store;
    pass_descriptor.colorAttachmentCount = 1;
    pass_descriptor.colorAttachments = &attachment;
    pass = wgpuCommandEncoderBeginRenderPass(encoder, &pass_descriptor);
    wgpuRenderPassEncoderSetPipeline(pass, s_overlay_pipeline);
    wgpuRenderPassEncoderSetBindGroup(pass, 0, s_overlay.group, 0, NULL);
    wgpuRenderPassEncoderDraw(pass, 3, 1, 0, 0);
    wgpuRenderPassEncoderEnd(pass);
    wgpuRenderPassEncoderRelease(pass);
}

/** @brief Recopie la texture intermédiaire, lissée puis renforcée (voir ft_render_webgpu_post.h). */
void ft_render_webgpu_post_apply(WGPUCommandEncoder encoder, WGPUTextureView surface_view, int is_fxaa,
                                 float sharpness, int is_reflecting, int is_16bit)
{
    float settings[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
    const PostTexture *source = &s_scene;
    WGPUTextureView final_view = surface_view;

    if (s_scene.group == NULL) {
        return;
    }
    /* Couleurs 16 bits : les passes écrivent dans une texture, que la passe 16 bits recopie. */
    if (is_16bit && s_dither_pipeline != NULL &&
        ensure_texture(&s_before_dither, s_scene.width, s_scene.height, 1) != NULL) {
        surface_view = s_before_dither.view;
    }
    settings[0] = SDL_min(sharpness, 1.0f);
    settings[1] = (float)s_scene.height * 0.001f;
    wgpuQueueWriteBuffer(s_queue, s_settings, 0, settings, sizeof(settings));
    /* Reflets du décor sur le sol mouillé et l'eau, d'abord : ils lisent le marquage de la scène (alpha). */
    if (is_reflecting && s_reflect_pipeline != NULL && ensure_texture(&s_reflected, s_scene.width, s_scene.height, 1) != NULL) {
        /* COMPLETS : reflets en espace écran (docs/SSR_PLAN.md) ; OUI, ou sans cible des positions :
         * traînées des lumières. */
        if (is_reflecting < 2 || !ft_render_webgpu_ssr_draw(encoder, s_scene.view, s_reflected.view, s_scene.width, s_scene.height)) {
            draw_pass(encoder, s_reflect_pipeline, source, s_reflected.view);
        }
        source = &s_reflected;
    }
    /* Halo, rayons du soleil et recoins assombris, avant l'anticrénelage. */
    if (ft_render_webgpu_light_is_enabled() && ensure_texture(&s_lit, s_scene.width, s_scene.height, 1) != NULL &&
        ft_render_webgpu_light_draw(encoder, source->view, s_lit.view, s_scene.width, s_scene.height)) {
        source = &s_lit;
    }
    if (sharpness <= 0.0f) {
        draw_pass(encoder, is_fxaa ? s_fxaa_pipeline : s_copy_pipeline, source, surface_view);
    } else {
        /* FXAA puis netteté : le lissage passe par une seconde texture. */
        if (is_fxaa && ensure_texture(&s_between, s_scene.width, s_scene.height, 1) != NULL) {
            draw_pass(encoder, s_fxaa_pipeline, source, s_between.view);
            source = &s_between;
        }
        draw_pass(encoder, s_sharpen_pipeline, source, surface_view);
    }
    if (surface_view != final_view) {
        draw_pass(encoder, s_dither_pipeline, &s_before_dither, final_view);
    }
}
