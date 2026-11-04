/**
 * @file ft_render_webgpu_particles.c
 * @brief Particules du rendu 3D : météo et halos des lumières (voir ft_render_webgpu_particles.h).
 *
 * Origine : aucune ; ajout de la recomp (docs/GRAPHICS_PLAN.md, étapes 6 et 8).
 */
#include "render/ft_render_webgpu_particles.h"
#include "render/ft_render.h"
#include "render/ft_render_lights.h"
#include "render/ft_render_splashes.h"
#include "render/ft_render_webgpu_post.h"

#include <SDL3/SDL.h>
#include <math.h>
#include <string.h>

/** Météos (valeurs du réglage FT_RENDER_OPTION_WEATHER). */
enum WeatherKind {
    WEATHER_ORIGINAL = 0, /* Celle du jeu seule. */
    WEATHER_RAIN = 1,
    WEATHER_STORM = 2,
    WEATHER_SNOW = 3
};

/** Plus grand nombre de particules de météo d'une vue (déluge : FORCE DE LA PLUIE au plus fort). */
#define MAX_WEATHER_PARTICLES 4000
/** Plus grand nombre de particules d'une vue : météo, puis éclaboussures (ft_render_splashes.h). */
#define MAX_PARTICLES (MAX_WEATHER_PARTICLES + FT_RENDER_SPLASH_MAX)
/** Sommets d'une particule : deux triangles. */
#define VERTICES_PER_PARTICLE 6
/** Plus grand nombre de halos d'une image. */
#define MAX_HALOS 512
/** Avance de profondeur d'un halo, en unités du monde : il n'est pas caché par l'objet qui l'émet.
 *  Seule la profondeur testée change : déplacer le halo vers la caméra le décalerait à l'écran (la
 *  projection du jeu ajoute depth_bias à la profondeur). */
#define HALO_FORWARD 20.0f
/** Taille de la bande tracée pour le halo d'un feu dessiné, en tailles de sa glace : la glace pleine au
 *  milieu, une lueur courte autour (elle ne déborde pas de la carrosserie). */
#define LAMP_BAND_SCALE 1.5f
/** Taille de la boîte de particules autour de la caméra, en unités du monde (x et z, puis y). */
#define BOX_WIDTH 2400.0
#define BOX_HEIGHT 1400.0
/** Images par seconde supposées pour le mouvement (le banc d'essai reste reproductible). */
#define FRAMES_PER_SECOND 60.0

/** Sommet d'une particule : segment de la goutte ou du flocon, et coin de sa bande à l'écran. */
typedef struct WeatherVertex {
    float start[3];   /* Haut du segment, par rapport à la caméra (unités du monde). */
    float end[3];     /* Bas du segment. */
    float corner[2];  /* x : côté de la bande (-1 ou 1) ; y : 0 au haut, 1 au bas du segment. */
    float width;      /* Largeur de la bande, en pixels de l'image du jeu. */
    float color[4];   /* Couleur prémultipliée par son alpha. */
    uint32_t view;    /* Rang de la vue. */
    float shape;      /* 0 : bande pleine (flocon) ; 1 : disque doux (halo) ; 2 : goutte de pluie (éclairée
                         par la scène, effilée, floue de près) ; 3 et 4 : feu dessiné ; 5 : bruine
                         d'une éclaboussure (disque flou éclairé, width : rayon en unités du monde). */
    float ahead;      /* Avance de profondeur, en unités : celle de l'objet qui émet le halo (une voiture
                         est tracée plus près qu'elle n'est, ses halos aussi, sinon elle les cache). */
} WeatherVertex;

/*
 * Chaque sommet projette les deux bouts de son segment comme le tracé 3D projette ses sommets, puis
 * s'écarte perpendiculairement au segment à l'écran ; la profondeur est celle d'un sommet du décor à
 * la même distance (la particule est cachée par ce qui est devant).
 *
 * Gouttes de pluie : une vraie goutte ne se voit que par la lumière qu'elle renvoie. Elle prend la
 * lumière ambiante du ciel et celle des sources de la vue (phares, lampadaires : la nuit, la pluie
 * brille dans leurs faisceaux), lues dans le tampon des lumières du tracé 3D, une fois par sommet (pas
 * par pixel : c'était le gros du coût de la pluie). De près, elle est floue (hors de la netteté de
 * l'objectif) : plus large, jusqu'à six pixels de l'image du jeu, et d'autant plus transparente ; son
 * trait s'effile aux deux bouts (filé de sa chute).
 */
/** Shader WGSL des particules, en morceaux réunis à la création (join_shader_source) : C99 ne garantit
 *  pas plus de 4095 caractères par chaîne (refusé par le compilateur d'Android). */
static const char *const s_shader_source[] = {
    "struct View { r0: vec4f, r1: vec4f, r2: vec4f, projection: vec4f, misc: vec4f, fill: vec4f, tint: vec4f,\n"
    "    sun: vec4f, sun_color: vec4f, shadow0: vec4f, shadow1: vec4f, shadow2: vec4f, shadow_info: vec4f,\n"
    "    lights: vec4f, sky: vec4f, camera: vec4f, shadow_tile: vec4f, sky_zenith: vec4f, sky_horizon: vec4f,\n"
    "    ambient_sky: vec4f, ambient_ground: vec4f, effects: vec4f, grade: vec4f, palette_shift: vec4f, wakes: array<vec4f, 48> };\n"
    "@group(0) @binding(0) var<storage, read> views: array<View>;\n"
    "struct Light { position: vec4f, color: vec4f, direction: vec4f };\n"
    "@group(0) @binding(7) var<storage, read> lights: array<Light>;\n"
    "struct WeatherInput { @location(0) start: vec3f, @location(1) end: vec3f, @location(2) corner: vec2f,\n"
    "    @location(3) width: f32, @location(4) color: vec4f, @location(5) view: u32, @location(6) shape: f32,\n"
    "    @location(7) ahead: f32 };\n"
    "struct WeatherOutput { @builtin(position) position: vec4f, @location(0) color: vec4f,\n"
    "    @location(1) local: vec2f, @location(2) @interpolate(flat) shape: f32 };\n"
    "fn project(view: View, point: vec3f) -> vec3f {\n"
    "    let w = max(dot(view.r2.xyz, point) + view.misc.x, view.misc.x);\n"
    "    let x = view.projection.x + view.projection.y * dot(view.r0.xyz, point) / w;\n"
    "    let y = view.projection.z + view.projection.w * dot(view.r1.xyz, point) / w;\n"
    "    return vec3f(x, y, w);\n"
    "}\n"
    "fn drop_light(view: View, world: vec3f) -> vec3f {\n"
    "    var sum = (vec3f(view.sun_color.a) + view.sun_color.rgb * 0.4) * view.sky.rgb;\n"
    "    for (var i = 0u; i < u32(view.lights.y); i++) {\n"
    "        let light = lights[u32(view.lights.x) + i];\n"
    "        let offset = light.position.xyz - world;\n"
    "        let d = length(offset);\n"
    "        if (d >= light.position.w) {\n"
    "            continue;\n"
    "        }\n"
    "        var f = 1.0 - d / light.position.w;\n"
    "        f = f * f;\n"
    "        if (light.color.w > 0.5) {\n"
    "            f *= smoothstep(light.direction.w, light.direction.w + 0.08, dot(-offset / max(d, 0.001), light.direction.xyz));\n"
    "        }\n"
    "        sum += light.color.rgb * f * 1.5;\n"
    "    }\n"
    "    return sum;\n"
    "}\n"
    ,
    "@vertex fn vertex_weather(input: WeatherInput) -> WeatherOutput {\n"
    "    let view = views[input.view];\n"
    "    var output: WeatherOutput;\n"
    "    let near = view.misc.x + 2.0 * view.misc.y;\n"
    "    if (dot(view.r2.xyz, input.start) + view.misc.x < near || dot(view.r2.xyz, input.end) + view.misc.x < near) {\n"
    "        output.position = vec4f(2.0, 2.0, 0.0, 1.0);\n"
    "        output.color = vec4f(0.0);\n"
    "        output.local = vec2f(0.0);\n"
    "        output.shape = 0.0;\n"
    "        return output;\n"
    "    }\n"
    "    let a = project(view, input.start);\n"
    "    if (input.shape > 2.5 && input.shape < 4.5) {\n"
    "        output.position = vec4f(a.xy, view.misc.y / max(a.z - input.ahead, view.misc.y), 1.0);\n"
    "        output.color = input.color;\n"
    "        output.local = input.corner;\n"
    "        output.shape = input.shape;\n"
    "        return output;\n"
    "    }\n"
    "    let b = project(view, input.end);\n"
    "    let pixel = vec2f(view.misc.z, view.misc.w);\n"
    "    var along = (b.xy - a.xy) / pixel;\n"
    "    if (dot(along, along) < 1e-6) {\n"
    "        along = vec2f(0.0, 1.0);\n"
    "    }\n"
    "    let point = mix(a, b, input.corner.y);\n"
    "    var width = input.width;\n"
    "    var color = input.color;\n"
    "    if (input.shape > 1.5 && input.shape < 2.5) {\n"
    "        width = min(max(input.width, 500.0 / point.z), 6.0);\n"
    "        color *= input.width / width;\n"
    "        if (view.sun.w > 0.0) {\n"
    "            let light = drop_light(view, mix(input.start, input.end, input.corner.y));\n"
    "            color = vec4f(color.rgb * light, color.a * min(dot(light, vec3f(0.33)), 1.0));\n"
    "        } else {\n"
    "            color = vec4f(color.rgb * 0.85, color.a * 0.85);\n"
    "        }\n"
    "    }\n"
    "    if (input.shape > 4.5) {\n"
    "        width = 2.0 * view.projection.y * input.width / (point.z * view.misc.z);\n"
    "        color = vec4f(color.rgb * min(drop_light(view, input.start), vec3f(1.1)), color.a);\n"
    "    }\n"
    "    let side = normalize(vec2f(-along.y, along.x)) * pixel * width * 0.5 * input.corner.x;\n"
    "    let end_extra = normalize(along) * pixel * width * 0.5 * (input.corner.y * 2.0 - 1.0);\n"
    "    output.position = vec4f(point.xy + side + end_extra, view.misc.y / max(point.z - input.ahead, view.misc.y), 1.0);\n"
    "    output.color = color;\n"
    "    output.local = vec2f(input.corner.x, input.corner.y * 2.0 - 1.0);\n"
    "    output.shape = input.shape;\n"
    "    return output;\n"
    "}\n"
    ,
    /* Feu dessiné (forme 3 rond, 4 rectangle ; quadrilatère dans le plan du feu, ses coins projetés
     * tels quels) : la glace pleine sur les deux tiers du milieu (sa taille et sa forme : disque ou
     * rectangle aux bords droits), puis une lueur courte qui s'efface jusqu'au bord. Halo, comme sur une photo de nuit : un cœur
     * très vif et petit, puis une lueur large qui s'efface jusqu'au bord du disque. */
    "@fragment fn fragment_weather(input: WeatherOutput) -> @location(0) vec4f {\n"
    "    if (input.shape > 4.5) {\n"
    "        let r = length(input.local);\n"
    "        return input.color * exp(-2.5 * r * r) * max(1.0 - r * r, 0.0);\n"
    "    }\n"
    "    if (input.shape > 2.5) {\n"
    "        let q = abs(input.local);\n"
    "        let r = select(length(input.local), max(q.x, q.y), input.shape > 3.5);\n"
    "        let glass = 1.0 - smoothstep(0.62, 0.7, r);\n"
    "        return input.color * (glass + 0.5 * exp(-4.0 * r) * max(1.0 - r * r, 0.0));\n"
    "    }\n"
    "    if (input.shape > 1.5) {\n"
    "        let profile = exp(-3.0 * input.local.x * input.local.x) * (1.0 - smoothstep(0.4, 1.0, abs(input.local.y)));\n"
    "        return input.color * profile;\n"
    "    }\n"
    "    if (input.shape > 0.5) {\n"
    "        let r = length(input.local);\n"
    "        return input.color * (exp(-30.0 * r * r) * 1.5 + exp(-3.5 * r)) * max(1.0 - r * r, 0.0);\n"
    "    }\n"
    "    return input.color;\n"
    "}\n"
};

static WGPUDevice s_device;
static WGPUQueue s_queue;
/** Pipeline des particules, pour une cible à un échantillon par pixel [0] ou à quatre [1] (MSAA). */
static WGPURenderPipeline s_pipelines[4];
static WGPUBuffer s_vertices;
/** Particules de l'image, vue après vue, puis les halos, vue après vue. */
static WeatherVertex s_frame_vertices[FT_WEBGPU_PARTICLES_MAX_VIEWS * MAX_PARTICLES * VERTICES_PER_PARTICLE +
                                      MAX_HALOS * VERTICES_PER_PARTICLE];
/** Sommets de l'image (particules et halos) déjà rangés dans s_frame_vertices. */
static uint32_t s_vertex_total;
/** Premier sommet et nombre de sommets des halos de chaque vue. */
static uint32_t s_halo_first[FT_WEBGPU_PARTICLES_MAX_VIEWS];
static uint32_t s_halo_count[FT_WEBGPU_PARTICLES_MAX_VIEWS];
/** Premier sommet et nombre de sommets de chaque vue. */
static uint32_t s_view_first[FT_WEBGPU_PARTICLES_MAX_VIEWS];
static uint32_t s_view_count[FT_WEBGPU_PARTICLES_MAX_VIEWS];
/** Teinte de la scène de chaque vue (voir ft_render_webgpu_particles_tint). */
static float s_view_tints[FT_WEBGPU_PARTICLES_MAX_VIEWS][4];
/** Pas du jeu depuis la création : horloge des éclairs. */
static uint32_t s_frame;
/** Horloge du mouvement, en pas du jeu (images fluides : la part de pas de chaque image). */
static double s_motion_frames;
/** Tirage au hasard des éclairs (le module a le sien : le jeu garde ses tirages). */
static uint32_t s_random = 0x2545F491u;
/** Image du prochain éclair, et image où le dernier a commencé. */
static uint32_t s_next_flash = 300;
static uint32_t s_flash_start;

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
 * @brief Shader WGSL entier : les morceaux de s_shader_source bout à bout.
 * @return Chaîne à libérer par SDL_free, ou NULL si la mémoire manque.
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
    source[0] = '\0';
    for (index = 0; index < SDL_arraysize(s_shader_source); ++index) {
        SDL_strlcat(source, s_shader_source[index], size);
    }
    return source;
}

/** @brief Prépare le tracé des particules (voir ft_render_webgpu_particles.h). */
int ft_render_webgpu_particles_create(WGPUDevice device, WGPUQueue queue, WGPUBindGroupLayout frame_layout,
                                    WGPUTextureFormat color_format)
{
    WGPUShaderSourceWGSL wgsl = WGPU_SHADER_SOURCE_WGSL_INIT;
    WGPUShaderModuleDescriptor module_descriptor = WGPU_SHADER_MODULE_DESCRIPTOR_INIT;
    WGPUPipelineLayoutDescriptor layout_descriptor = WGPU_PIPELINE_LAYOUT_DESCRIPTOR_INIT;
    WGPUVertexAttribute attributes[8] = { WGPU_VERTEX_ATTRIBUTE_INIT, WGPU_VERTEX_ATTRIBUTE_INIT,
                                          WGPU_VERTEX_ATTRIBUTE_INIT, WGPU_VERTEX_ATTRIBUTE_INIT,
                                          WGPU_VERTEX_ATTRIBUTE_INIT, WGPU_VERTEX_ATTRIBUTE_INIT,
                                          WGPU_VERTEX_ATTRIBUTE_INIT, WGPU_VERTEX_ATTRIBUTE_INIT };
    WGPUVertexBufferLayout vertex_layout = WGPU_VERTEX_BUFFER_LAYOUT_INIT;
    WGPUColorTargetState target = WGPU_COLOR_TARGET_STATE_INIT;
    WGPUColorTargetState targets[2];
    WGPUBlendState blend = WGPU_BLEND_STATE_INIT;
    WGPUFragmentState fragment = WGPU_FRAGMENT_STATE_INIT;
    WGPUDepthStencilState depth = WGPU_DEPTH_STENCIL_STATE_INIT;
    WGPURenderPipelineDescriptor pipeline_descriptor = WGPU_RENDER_PIPELINE_DESCRIPTOR_INIT;
    WGPUBufferDescriptor buffer_descriptor = WGPU_BUFFER_DESCRIPTOR_INIT;
    WGPUShaderModule module;
    WGPUPipelineLayout pipeline_layout;
    char *source;

    ft_render_webgpu_particles_destroy();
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
    layout_descriptor.bindGroupLayoutCount = 1;
    layout_descriptor.bindGroupLayouts = &frame_layout;
    pipeline_layout = wgpuDeviceCreatePipelineLayout(s_device, &layout_descriptor);
    attributes[0].format = WGPUVertexFormat_Float32x3;
    attributes[0].offset = offsetof(WeatherVertex, start);
    attributes[0].shaderLocation = 0;
    attributes[1].format = WGPUVertexFormat_Float32x3;
    attributes[1].offset = offsetof(WeatherVertex, end);
    attributes[1].shaderLocation = 1;
    attributes[2].format = WGPUVertexFormat_Float32x2;
    attributes[2].offset = offsetof(WeatherVertex, corner);
    attributes[2].shaderLocation = 2;
    attributes[3].format = WGPUVertexFormat_Float32;
    attributes[3].offset = offsetof(WeatherVertex, width);
    attributes[3].shaderLocation = 3;
    attributes[4].format = WGPUVertexFormat_Float32x4;
    attributes[4].offset = offsetof(WeatherVertex, color);
    attributes[4].shaderLocation = 4;
    attributes[5].format = WGPUVertexFormat_Uint32;
    attributes[5].offset = offsetof(WeatherVertex, view);
    attributes[5].shaderLocation = 5;
    attributes[6].format = WGPUVertexFormat_Float32;
    attributes[6].offset = offsetof(WeatherVertex, shape);
    attributes[6].shaderLocation = 6;
    attributes[7].format = WGPUVertexFormat_Float32;
    attributes[7].offset = offsetof(WeatherVertex, ahead);
    attributes[7].shaderLocation = 7;
    vertex_layout.arrayStride = sizeof(WeatherVertex);
    vertex_layout.attributeCount = SDL_arraysize(attributes);
    vertex_layout.attributes = attributes;
    /* Couleur prémultipliée posée sur la scène ; profondeur lue, pas écrite (inversée comme la scène). */
    blend.color.operation = WGPUBlendOperation_Add;
    blend.color.srcFactor = WGPUBlendFactor_One;
    blend.color.dstFactor = WGPUBlendFactor_OneMinusSrcAlpha;
    blend.alpha.operation = WGPUBlendOperation_Add;
    blend.alpha.srcFactor = WGPUBlendFactor_Zero;
    blend.alpha.dstFactor = WGPUBlendFactor_One;
    target.format = color_format;
    target.blend = &blend;
    fragment.module = module;
    fragment.entryPoint = string_view("fragment_weather");
    fragment.targetCount = 1;
    fragment.targets = &target;
    depth.format = WGPUTextureFormat_Depth32Float;
    depth.depthWriteEnabled = WGPUOptionalBool_False;
    depth.depthCompare = WGPUCompareFunction_GreaterEqual;
    pipeline_descriptor.layout = pipeline_layout;
    pipeline_descriptor.vertex.module = module;
    pipeline_descriptor.vertex.entryPoint = string_view("vertex_weather");
    pipeline_descriptor.vertex.bufferCount = 1;
    pipeline_descriptor.vertex.buffers = &vertex_layout;
    pipeline_descriptor.primitive.topology = WGPUPrimitiveTopology_TriangleList;
    pipeline_descriptor.depthStencil = &depth;
    pipeline_descriptor.fragment = &fragment;
    s_pipelines[0] = wgpuDeviceCreateRenderPipeline(s_device, &pipeline_descriptor);
    pipeline_descriptor.multisample.count = FT_RENDER_WEBGPU_POST_SAMPLES;
    s_pipelines[1] = wgpuDeviceCreateRenderPipeline(s_device, &pipeline_descriptor);
    /* Mêmes pipelines avec la cible des positions du tracé 3D en deuxième cible, gardée telle quelle
     * (docs/SSR_PLAN.md : la pluie ne se reflète pas). */
    targets[0] = target;
    targets[1] = target;
    targets[1].format = WGPUTextureFormat_RGBA16Float;
    targets[1].blend = NULL;
    targets[1].writeMask = WGPUColorWriteMask_None;
    fragment.targetCount = 2;
    fragment.targets = targets;
    pipeline_descriptor.multisample.count = 1;
    s_pipelines[2] = wgpuDeviceCreateRenderPipeline(s_device, &pipeline_descriptor);
    pipeline_descriptor.multisample.count = FT_RENDER_WEBGPU_POST_SAMPLES;
    s_pipelines[3] = wgpuDeviceCreateRenderPipeline(s_device, &pipeline_descriptor);
    wgpuPipelineLayoutRelease(pipeline_layout);
    wgpuShaderModuleRelease(module);
    buffer_descriptor.size = sizeof(s_frame_vertices);
    buffer_descriptor.usage = WGPUBufferUsage_Vertex | WGPUBufferUsage_CopyDst;
    s_vertices = wgpuDeviceCreateBuffer(s_device, &buffer_descriptor);
    return s_pipelines[0] != NULL && s_pipelines[1] != NULL && s_pipelines[2] != NULL && s_pipelines[3] != NULL &&
           s_vertices != NULL;
}

/** @brief Libère le tracé des particules (voir ft_render_webgpu_particles.h). */
void ft_render_webgpu_particles_destroy(void)
{
    int index;

    for (index = 0; index < 4; ++index) {
        if (s_pipelines[index] != NULL) {
            wgpuRenderPipelineRelease(s_pipelines[index]);
            s_pipelines[index] = NULL;
        }
    }
    if (s_vertices != NULL) {
        wgpuBufferRelease(s_vertices);
        s_vertices = NULL;
    }
}

/**
 * @brief Nombre pseudo-aléatoire de [0, 1) tiré d'un entier (même entier, même nombre).
 * @param seed Entier de départ.
 * @return Nombre de [0, 1).
 */
static double hash_unit(uint32_t seed)
{
    seed ^= seed >> 16;
    seed *= 0x7feb352du;
    seed ^= seed >> 15;
    seed *= 0x846ca68bu;
    seed ^= seed >> 16;
    return (double)(seed >> 8) / 16777216.0;
}

/**
 * @brief Reste positif d'une division : place une coordonnée dans [0, size).
 * @param value Coordonnée.
 * @param size Taille de l'intervalle.
 * @return Valeur de [0, size).
 */
static double wrap(double value, double size)
{
    return value - floor(value / size) * size;
}

/**
 * @brief Ajoute les six sommets d'une particule.
 * @param out Reçoit les sommets.
 * @param start Haut du segment, par rapport à la caméra.
 * @param end Bas du segment.
 * @param width Largeur en pixels de l'image du jeu.
 * @param color Couleur prémultipliée.
 * @param view Rang de la vue.
 * @param shape Forme (voir WeatherVertex).
 */
static void add_particle(WeatherVertex *out, const float start[3], const float end[3], float width,
                         const float color[4], uint32_t view, float shape)
{
    static const float corners[VERTICES_PER_PARTICLE][2] = {
        { -1.0f, 0.0f }, { 1.0f, 0.0f }, { -1.0f, 1.0f }, { 1.0f, 0.0f }, { 1.0f, 1.0f }, { -1.0f, 1.0f }
    };
    int index;

    for (index = 0; index < VERTICES_PER_PARTICLE; ++index) {
        SDL_memcpy(out[index].start, start, sizeof(out[index].start));
        SDL_memcpy(out[index].end, end, sizeof(out[index].end));
        out[index].corner[0] = corners[index][0];
        out[index].corner[1] = corners[index][1];
        out[index].width = width;
        SDL_memcpy(out[index].color, color, sizeof(out[index].color));
        out[index].view = view;
        out[index].shape = shape;
        out[index].ahead = 0.0f;
    }
}

/**
 * @brief Intensité de l'éclair de l'orage à l'image en cours (0 hors éclair) ; programme le suivant.
 * @return Intensité, de 0 à 1 (un éclair dure huit images, en deux sursauts).
 */
static float storm_flash(void)
{
    uint32_t age;

    if (s_frame >= s_next_flash) {
        if (s_flash_start == 0) {
            s_random ^= ft_render_random_seed();
        }
        s_flash_start = s_frame;
        s_random = s_random * 1664525u + 1013904223u;
        /* Le suivant entre 5 et 15 secondes plus tard. */
        s_next_flash = s_frame + 300u + (s_random >> 8) % 600u;
    }
    age = s_frame - s_flash_start;
    if (s_flash_start == 0 || age >= 8) {
        return 0.0f;
    }
    return age < 2 ? 1.0f : age < 4 ? 0.3f : age < 6 ? 0.8f : 0.2f;
}

/**
 * @brief Éclaboussures en vol d'une vue (docs/SKY_PLAN.md, étape 5) : les gouttes en traits le long de
 *        leur vitesse, éclairés comme la pluie ; la bruine en disques flous.
 * @param out Reçoit les sommets.
 * @param camera Position de la caméra de la vue.
 * @param view Rang de la vue.
 * @return Nombre de sommets ajoutés.
 */
static uint32_t add_splashes(WeatherVertex *out, const double camera[3], uint32_t view)
{
    int count;
    const FtRenderSplash *splashes = ft_render_splashes_get(&count);
    uint32_t written = 0;
    int index;

    for (index = 0; index < count; ++index) {
        const FtRenderSplash *splash = &splashes[index];
        float start[3];
        float end[3];
        int axis;

        for (axis = 0; axis < 3; ++axis) {
            start[axis] = (float)(splash->position[axis] - camera[axis]);
            end[axis] = start[axis] - (float)splash->velocity[axis] * (splash->kind == FT_RENDER_SPLASH_DROP ? 0.3f : 0.0f);
        }
        if (splash->kind == FT_RENDER_SPLASH_DROP) {
            float a = splash->opacity;
            /* Translucide et gris bleuté : une goutte ne brille que dans une lumière vive. */
            float water[4] = { 0.4f * a, 0.43f * a, 0.47f * a, 0.55f * a };

            add_particle(&out[written], end, start, splash->size, water, view, 2.0f);
        } else {
            float a = splash->opacity;
            float mist[4] = { 0.72f * a, 0.76f * a, 0.8f * a, a };

            add_particle(&out[written], start, start, splash->size, mist, view, 5.0f);
        }
        written += VERTICES_PER_PARTICLE;
    }
    return written;
}

/** @brief Commence les particules d'une image : la météo (voir ft_render_webgpu_particles.h). */
void ft_render_webgpu_particles_prepare(int weather, const double (*camera_positions)[3], const int *is_race_views,
                                        int view_count)
{
    double time = s_motion_frames / FRAMES_PER_SECOND;
    float flash = weather == WEATHER_STORM ? storm_flash() : 0.0f;
    uint32_t vertex_total = 0;
    double wind[2];
    double amount = ft_render_lights_rain_amount();
    int view;

    s_frame += (uint32_t)ft_render_is_step_frame();
    s_motion_frames += ft_render_frame_steps();
    ft_render_lights_wind(wind);
    for (view = 0; view < FT_WEBGPU_PARTICLES_MAX_VIEWS; ++view) {
        float *tint = s_view_tints[view];
        int count = 0;
        int particle;

        s_view_first[view] = vertex_total;
        s_view_count[view] = 0;
        tint[0] = tint[1] = tint[2] = 1.0f;
        tint[3] = 0.0f;
        if (view >= view_count || !is_race_views[view] || weather == WEATHER_ORIGINAL) {
            continue;
        }
        switch (weather) {
        case WEATHER_RAIN:
            tint[0] = 0.78f;
            tint[1] = 0.80f;
            tint[2] = 0.86f;
            count = 1500;
            break;
        case WEATHER_STORM:
            tint[0] = 0.58f + 1.6f * flash;
            tint[1] = 0.60f + 1.6f * flash;
            tint[2] = 0.70f + 1.5f * flash;
            count = 2000;
            break;
        default:
            tint[0] = tint[1] = tint[2] = 0.92f;
            tint[3] = 0.10f;
            count = 900;
            break;
        }
        /* FORCE DE LA PLUIE (docs/ATMOSPHERE_PLAN.md, étape 5) : plus ou moins de gouttes. */
        if (weather != WEATHER_SNOW) {
            count = (int)(count * amount);
            count = count < MAX_WEATHER_PARTICLES ? count : MAX_WEATHER_PARTICLES;
        }
        for (particle = 0; particle < count; ++particle) {
            uint32_t seed = (uint32_t)particle * 3u + ft_render_random_seed();
            double y = hash_unit(seed + 1u) * BOX_HEIGHT - time * (weather == WEATHER_SNOW ? 150.0 : 1100.0);
            /* Chaque traversée de la boîte (la particule sort par le bas et revient par le haut) tire
             * une nouvelle place : ni la pluie ni la neige ne refont la même chute. */
            double fall = SDL_floor((y - camera_positions[view][1]) / BOX_HEIGHT);
            uint32_t pass_seed = seed ^ ((uint32_t)(int64_t)fall * 0x9e3779b9u);
            double x = hash_unit(pass_seed) * BOX_WIDTH;
            double z = hash_unit(pass_seed + 2u) * BOX_WIDTH;
            float start[3];
            float end[3];

            if (weather == WEATHER_SNOW) {
                /* Flocons : chute lente, balancement de côté, emportés par le vent. */
                x += sin(time * 1.3 + (double)particle) * 40.0 + time * wind[0];
                z += time * wind[1];
            } else {
                /* Gouttes : chute rapide, un peu penchées, plus encore par le vent. */
                x -= time * 120.0 - time * wind[0];
                z += time * wind[1];
            }
            /* Boîte qui suit la caméra : les particules restent posées dans le monde. */
            start[0] = (float)(wrap(x - camera_positions[view][0], BOX_WIDTH) - BOX_WIDTH / 2.0);
            start[1] = (float)(wrap(y - camera_positions[view][1], BOX_HEIGHT) - BOX_HEIGHT * 0.6);
            start[2] = (float)(wrap(z - camera_positions[view][2], BOX_WIDTH) - BOX_WIDTH / 2.0);
            SDL_memcpy(end, start, sizeof(end));
            if (weather == WEATHER_SNOW) {
                static const float k_snow[4] = { 0.85f, 0.85f, 0.88f, 0.85f };

                end[1] -= 6.0f;
                add_particle(&s_frame_vertices[vertex_total], start, end, 2.0f, k_snow, (uint32_t)view, 0.0f);
            } else {
                float strength = 0.5f + 0.5f * (float)hash_unit(pass_seed + 100003u);
                float stretch = 0.6f + 0.7f * (float)hash_unit(pass_seed + 200003u);
                float rain[4] = { 0.30f * strength, 0.32f * strength, 0.36f * strength, 0.42f * strength };

                /* Trait le long de la vitesse : 1100 vers le bas, le vent de côté. */
                end[0] += (7.0f - (float)wind[0] * 0.064f) * stretch;
                end[1] -= 70.0f * stretch;
                end[2] -= (float)wind[1] * 0.064f * stretch;
                add_particle(&s_frame_vertices[vertex_total], start, end, 0.7f, rain, (uint32_t)view, 2.0f);
            }
            vertex_total += VERTICES_PER_PARTICLE;
        }
        vertex_total += add_splashes(&s_frame_vertices[vertex_total], camera_positions[view], (uint32_t)view);
        s_view_count[view] = vertex_total - s_view_first[view];
    }
    s_vertex_total = vertex_total;
    for (view = 0; view < FT_WEBGPU_PARTICLES_MAX_VIEWS; ++view) {
        s_halo_first[view] = 0;
        s_halo_count[view] = 0;
    }
}

/** @brief Ajoute un halo à une vue (voir ft_render_webgpu_particles.h). */
void ft_render_webgpu_particles_add_halo(int view_index, const float position[3], float size, const float color[3],
                                         float ahead)
{
    float premultiplied[4];
    WeatherVertex *out = &s_frame_vertices[s_vertex_total];
    int axis;
    int index;

    if (view_index < 0 || view_index >= FT_WEBGPU_PARTICLES_MAX_VIEWS ||
        s_vertex_total + VERTICES_PER_PARTICLE > SDL_arraysize(s_frame_vertices)) {
        return;
    }
    if (s_halo_count[view_index] == 0) {
        s_halo_first[view_index] = s_vertex_total;
    }
    for (axis = 0; axis < 3; ++axis) {
        premultiplied[axis] = color[axis];
    }
    /* Alpha nul : la couleur s'ajoute à la scène. */
    premultiplied[3] = 0.0f;
    add_particle(out, position, position, size, premultiplied, (uint32_t)view_index, 0.0f);
    for (index = 0; index < VERTICES_PER_PARTICLE; ++index) {
        out[index].shape = 1.0f;
        out[index].ahead = ahead + HALO_FORWARD;
    }
    s_vertex_total += VERTICES_PER_PARTICLE;
    s_halo_count[view_index] += VERTICES_PER_PARTICLE;
}

/** @brief Ajoute à une vue le halo d'un feu dessiné (voir ft_render_webgpu_particles.h). */
void ft_render_webgpu_particles_add_lamp_halo(int view_index, const float corners[4][3], const float color[3],
                                              float ahead, int is_rectangle)
{
    /* Deux triangles du quadrilatère : rangs de ses coins. */
    static const int k_order[VERTICES_PER_PARTICLE] = { 0, 1, 2, 0, 2, 3 };
    static const float k_local[4][2] = { { -1.0f, -1.0f }, { 1.0f, -1.0f }, { 1.0f, 1.0f }, { -1.0f, 1.0f } };
    float premultiplied[4] = { color[0], color[1], color[2], 0.0f };
    float center[3];
    WeatherVertex *out = &s_frame_vertices[s_vertex_total];
    int axis;
    int index;

    if (view_index < 0 || view_index >= FT_WEBGPU_PARTICLES_MAX_VIEWS ||
        s_vertex_total + VERTICES_PER_PARTICLE > SDL_arraysize(s_frame_vertices)) {
        return;
    }
    if (s_halo_count[view_index] == 0) {
        s_halo_first[view_index] = s_vertex_total;
    }
    for (axis = 0; axis < 3; ++axis) {
        center[axis] = (corners[0][axis] + corners[1][axis] + corners[2][axis] + corners[3][axis]) * 0.25f;
    }
    /* Le quadrilatère tracé fait une fois et demie la glace : la glace pleine au milieu, la lueur
     * autour. */
    for (index = 0; index < VERTICES_PER_PARTICLE; ++index) {
        const float *corner = corners[k_order[index]];

        for (axis = 0; axis < 3; ++axis) {
            out[index].start[axis] = center[axis] + (corner[axis] - center[axis]) * LAMP_BAND_SCALE;
            out[index].end[axis] = out[index].start[axis];
        }
        SDL_memcpy(out[index].color, premultiplied, sizeof(out[index].color));
        out[index].width = 0.0f;
        out[index].view = (uint32_t)view_index;
        out[index].shape = is_rectangle ? 4.0f : 3.0f;
        out[index].corner[0] = k_local[k_order[index]][0];
        out[index].corner[1] = k_local[k_order[index]][1];
        out[index].ahead = ahead + HALO_FORWARD;
    }
    s_vertex_total += VERTICES_PER_PARTICLE;
    s_halo_count[view_index] += VERTICES_PER_PARTICLE;
}

/** @brief Envoie les particules et les halos de l'image (voir ft_render_webgpu_particles.h). */
void ft_render_webgpu_particles_upload(void)
{
    if (s_vertex_total > 0 && s_vertices != NULL) {
        wgpuQueueWriteBuffer(s_queue, s_vertices, 0, s_frame_vertices, sizeof(WeatherVertex) * s_vertex_total);
    }
}

/** @brief Teinte de la scène d'une vue (voir ft_render_webgpu_particles.h). */
void ft_render_webgpu_particles_tint(int view_index, float tint[4])
{
    if (view_index < 0 || view_index >= FT_WEBGPU_PARTICLES_MAX_VIEWS) {
        tint[0] = tint[1] = tint[2] = 1.0f;
        tint[3] = 0.0f;
        return;
    }
    SDL_memcpy(tint, s_view_tints[view_index], sizeof(s_view_tints[view_index]));
}

/** @brief Trace les particules d'une vue (voir ft_render_webgpu_particles.h). */
void ft_render_webgpu_particles_draw(WGPURenderPassEncoder pass, WGPUBindGroup frame_group, int view_index,
                                     int variant)
{
    WGPURenderPipeline pipeline = variant >= 0 && variant < 4 ? s_pipelines[variant] : NULL;

    if (pipeline == NULL || view_index < 0 || view_index >= FT_WEBGPU_PARTICLES_MAX_VIEWS ||
        s_view_count[view_index] + s_halo_count[view_index] == 0) {
        return;
    }
    wgpuRenderPassEncoderSetPipeline(pass, pipeline);
    wgpuRenderPassEncoderSetBindGroup(pass, 0, frame_group, 0, NULL);
    wgpuRenderPassEncoderSetVertexBuffer(pass, 0, s_vertices, 0, WGPU_WHOLE_SIZE);
    if (s_view_count[view_index] > 0) {
        wgpuRenderPassEncoderDraw(pass, s_view_count[view_index], 1, s_view_first[view_index], 0);
    }
    if (s_halo_count[view_index] > 0) {
        wgpuRenderPassEncoderDraw(pass, s_halo_count[view_index], 1, s_halo_first[view_index], 0);
    }
}
