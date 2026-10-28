/**
 * @file ft_render_webgpu_weather.c
 * @brief Météo ajoutée par le rendu 3D : particules et teinte (voir ft_render_webgpu_weather.h).
 *
 * Origine : aucune ; ajout de la recomp (docs/GRAPHICS_PLAN.md, étape 6).
 */
#include "render/ft_render_webgpu_weather.h"

#include <SDL3/SDL.h>
#include <math.h>
#include <string.h>

/** Météos (valeurs du réglage FT_RENDER_OPTION_WEATHER). */
enum {
    WEATHER_ORIGINAL = 0, /* Celle du jeu seule. */
    WEATHER_RAIN = 1,
    WEATHER_STORM = 2,
    WEATHER_SNOW = 3
};

/** Plus grand nombre de particules d'une vue. */
#define MAX_PARTICLES 2000
/** Sommets d'une particule : deux triangles. */
#define VERTICES_PER_PARTICLE 6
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
} WeatherVertex;

/*
 * Chaque sommet projette les deux bouts de son segment comme le tracé 3D projette ses sommets, puis
 * s'écarte perpendiculairement au segment à l'écran ; la profondeur est celle d'un sommet du décor à
 * la même distance (la particule est cachée par ce qui est devant).
 */
/** Shader WGSL des particules. */
static const char s_shader_source[] =
    "struct View { r0: vec4f, r1: vec4f, r2: vec4f, projection: vec4f, misc: vec4f, fill: vec4f, tint: vec4f,\n"
    "    sun: vec4f, sun_color: vec4f, shadow0: vec4f, shadow1: vec4f, shadow2: vec4f, shadow_info: vec4f };\n"
    "@group(0) @binding(0) var<storage, read> views: array<View>;\n"
    "struct WeatherInput { @location(0) start: vec3f, @location(1) end: vec3f, @location(2) corner: vec2f,\n"
    "    @location(3) width: f32, @location(4) color: vec4f, @location(5) view: u32 };\n"
    "struct WeatherOutput { @builtin(position) position: vec4f, @location(0) color: vec4f };\n"
    "fn project(view: View, point: vec3f) -> vec3f {\n"
    "    let w = max(dot(view.r2.xyz, point) + view.misc.x, view.misc.x);\n"
    "    let x = view.projection.x + view.projection.y * dot(view.r0.xyz, point) / w;\n"
    "    let y = view.projection.z + view.projection.w * dot(view.r1.xyz, point) / w;\n"
    "    return vec3f(x, y, w);\n"
    "}\n"
    "@vertex fn vertex_weather(input: WeatherInput) -> WeatherOutput {\n"
    "    let view = views[input.view];\n"
    "    var output: WeatherOutput;\n"
    "    let near = view.misc.x + 2.0 * view.misc.y;\n"
    "    if (dot(view.r2.xyz, input.start) + view.misc.x < near || dot(view.r2.xyz, input.end) + view.misc.x < near) {\n"
    "        output.position = vec4f(2.0, 2.0, 0.0, 1.0);\n"
    "        output.color = vec4f(0.0);\n"
    "        return output;\n"
    "    }\n"
    "    let a = project(view, input.start);\n"
    "    let b = project(view, input.end);\n"
    "    let pixel = vec2f(view.misc.z, view.misc.w);\n"
    "    var along = (b.xy - a.xy) / pixel;\n"
    "    if (dot(along, along) < 1e-6) {\n"
    "        along = vec2f(0.0, 1.0);\n"
    "    }\n"
    "    let side = normalize(vec2f(-along.y, along.x)) * pixel * input.width * 0.5 * input.corner.x;\n"
    "    let end_extra = normalize(along) * pixel * input.width * 0.5 * (input.corner.y * 2.0 - 1.0);\n"
    "    let point = mix(a, b, input.corner.y);\n"
    "    output.position = vec4f(point.xy + side + end_extra, view.misc.y / max(point.z, view.misc.y), 1.0);\n"
    "    output.color = input.color;\n"
    "    return output;\n"
    "}\n"
    "@fragment fn fragment_weather(input: WeatherOutput) -> @location(0) vec4f {\n"
    "    return input.color;\n"
    "}\n";

static WGPUDevice s_device;
static WGPUQueue s_queue;
static WGPURenderPipeline s_pipeline;
static WGPUBuffer s_vertices;
/** Particules de l'image, vue après vue. */
static WeatherVertex s_frame_vertices[FT_WEBGPU_WEATHER_MAX_VIEWS * MAX_PARTICLES * VERTICES_PER_PARTICLE];
/** Premier sommet et nombre de sommets de chaque vue. */
static uint32_t s_view_first[FT_WEBGPU_WEATHER_MAX_VIEWS];
static uint32_t s_view_count[FT_WEBGPU_WEATHER_MAX_VIEWS];
/** Teinte de la scène de chaque vue (voir ft_render_webgpu_weather_tint). */
static float s_view_tints[FT_WEBGPU_WEATHER_MAX_VIEWS][4];
/** Images préparées depuis la création : horloge du mouvement. */
static uint32_t s_frame;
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

/** @brief Prépare le tracé des particules (voir ft_render_webgpu_weather.h). */
int ft_render_webgpu_weather_create(WGPUDevice device, WGPUQueue queue, WGPUBindGroupLayout frame_layout,
                                    WGPUTextureFormat color_format)
{
    WGPUShaderSourceWGSL wgsl = WGPU_SHADER_SOURCE_WGSL_INIT;
    WGPUShaderModuleDescriptor module_descriptor = WGPU_SHADER_MODULE_DESCRIPTOR_INIT;
    WGPUPipelineLayoutDescriptor layout_descriptor = WGPU_PIPELINE_LAYOUT_DESCRIPTOR_INIT;
    WGPUVertexAttribute attributes[6] = { WGPU_VERTEX_ATTRIBUTE_INIT, WGPU_VERTEX_ATTRIBUTE_INIT,
                                          WGPU_VERTEX_ATTRIBUTE_INIT, WGPU_VERTEX_ATTRIBUTE_INIT,
                                          WGPU_VERTEX_ATTRIBUTE_INIT, WGPU_VERTEX_ATTRIBUTE_INIT };
    WGPUVertexBufferLayout vertex_layout = WGPU_VERTEX_BUFFER_LAYOUT_INIT;
    WGPUColorTargetState target = WGPU_COLOR_TARGET_STATE_INIT;
    WGPUBlendState blend = WGPU_BLEND_STATE_INIT;
    WGPUFragmentState fragment = WGPU_FRAGMENT_STATE_INIT;
    WGPUDepthStencilState depth = WGPU_DEPTH_STENCIL_STATE_INIT;
    WGPURenderPipelineDescriptor pipeline_descriptor = WGPU_RENDER_PIPELINE_DESCRIPTOR_INIT;
    WGPUBufferDescriptor buffer_descriptor = WGPU_BUFFER_DESCRIPTOR_INIT;
    WGPUShaderModule module;
    WGPUPipelineLayout pipeline_layout;

    ft_render_webgpu_weather_destroy();
    s_device = device;
    s_queue = queue;
    wgsl.code = string_view(s_shader_source);
    module_descriptor.nextInChain = &wgsl.chain;
    module = wgpuDeviceCreateShaderModule(s_device, &module_descriptor);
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
    s_pipeline = wgpuDeviceCreateRenderPipeline(s_device, &pipeline_descriptor);
    wgpuPipelineLayoutRelease(pipeline_layout);
    wgpuShaderModuleRelease(module);
    buffer_descriptor.size = sizeof(s_frame_vertices);
    buffer_descriptor.usage = WGPUBufferUsage_Vertex | WGPUBufferUsage_CopyDst;
    s_vertices = wgpuDeviceCreateBuffer(s_device, &buffer_descriptor);
    return s_pipeline != NULL && s_vertices != NULL;
}

/** @brief Libère le tracé des particules (voir ft_render_webgpu_weather.h). */
void ft_render_webgpu_weather_destroy(void)
{
    if (s_pipeline != NULL) {
        wgpuRenderPipelineRelease(s_pipeline);
        s_pipeline = NULL;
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
 */
static void add_particle(WeatherVertex *out, const float start[3], const float end[3], float width,
                         const float color[4], uint32_t view)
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

/** @brief Prépare les particules d'une image (voir ft_render_webgpu_weather.h). */
void ft_render_webgpu_weather_prepare(int weather, const double (*camera_positions)[3], const int *is_race_views,
                                      int view_count)
{
    double time = (double)s_frame / FRAMES_PER_SECOND;
    float flash = weather == WEATHER_STORM ? storm_flash() : 0.0f;
    uint32_t vertex_total = 0;
    int view;

    ++s_frame;
    for (view = 0; view < FT_WEBGPU_WEATHER_MAX_VIEWS; ++view) {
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
            count = MAX_PARTICLES;
            break;
        default:
            tint[0] = tint[1] = tint[2] = 0.92f;
            tint[3] = 0.10f;
            count = 900;
            break;
        }
        for (particle = 0; particle < count; ++particle) {
            uint32_t seed = (uint32_t)particle * 3u;
            double x = hash_unit(seed) * BOX_WIDTH;
            double y = hash_unit(seed + 1u) * BOX_HEIGHT;
            double z = hash_unit(seed + 2u) * BOX_WIDTH;
            float start[3];
            float end[3];

            if (weather == WEATHER_SNOW) {
                /* Flocons : chute lente, balancement de côté. */
                y -= time * 150.0;
                x += sin(time * 1.3 + (double)particle) * 40.0;
            } else {
                /* Gouttes : chute rapide, un peu penchées. */
                y -= time * 1100.0;
                x -= time * 120.0;
            }
            /* Boîte qui suit la caméra : les particules restent posées dans le monde. */
            start[0] = (float)(wrap(x - camera_positions[view][0], BOX_WIDTH) - BOX_WIDTH / 2.0);
            start[1] = (float)(wrap(y - camera_positions[view][1], BOX_HEIGHT) - BOX_HEIGHT * 0.6);
            start[2] = (float)(wrap(z - camera_positions[view][2], BOX_WIDTH) - BOX_WIDTH / 2.0);
            SDL_memcpy(end, start, sizeof(end));
            if (weather == WEATHER_SNOW) {
                static const float k_snow[4] = { 0.85f, 0.85f, 0.88f, 0.85f };

                end[1] -= 6.0f;
                add_particle(&s_frame_vertices[vertex_total], start, end, 2.0f, k_snow, (uint32_t)view);
            } else {
                static const float k_rain[4] = { 0.20f, 0.21f, 0.24f, 0.28f };

                end[0] += 7.0f;
                end[1] -= 70.0f;
                add_particle(&s_frame_vertices[vertex_total], start, end, 0.7f, k_rain, (uint32_t)view);
            }
            vertex_total += VERTICES_PER_PARTICLE;
        }
        s_view_count[view] = vertex_total - s_view_first[view];
    }
    if (vertex_total > 0 && s_vertices != NULL) {
        wgpuQueueWriteBuffer(s_queue, s_vertices, 0, s_frame_vertices, sizeof(WeatherVertex) * vertex_total);
    }
}

/** @brief Teinte de la scène d'une vue (voir ft_render_webgpu_weather.h). */
void ft_render_webgpu_weather_tint(int view_index, float tint[4])
{
    if (view_index < 0 || view_index >= FT_WEBGPU_WEATHER_MAX_VIEWS) {
        tint[0] = tint[1] = tint[2] = 1.0f;
        tint[3] = 0.0f;
        return;
    }
    SDL_memcpy(tint, s_view_tints[view_index], sizeof(s_view_tints[view_index]));
}

/** @brief Trace les particules d'une vue (voir ft_render_webgpu_weather.h). */
void ft_render_webgpu_weather_draw(WGPURenderPassEncoder pass, WGPUBindGroup frame_group, int view_index)
{
    if (s_pipeline == NULL || view_index < 0 || view_index >= FT_WEBGPU_WEATHER_MAX_VIEWS ||
        s_view_count[view_index] == 0) {
        return;
    }
    wgpuRenderPassEncoderSetPipeline(pass, s_pipeline);
    wgpuRenderPassEncoderSetBindGroup(pass, 0, frame_group, 0, NULL);
    wgpuRenderPassEncoderSetVertexBuffer(pass, 0, s_vertices, 0, WGPU_WHOLE_SIZE);
    wgpuRenderPassEncoderDraw(pass, s_view_count[view_index], 1, s_view_first[view_index], 0);
}
