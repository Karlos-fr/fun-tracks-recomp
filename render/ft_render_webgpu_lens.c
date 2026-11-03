/**
 * @file ft_render_webgpu_lens.c
 * @brief Gouttes et flocons sur l'objectif de la caméra (voir ft_render_webgpu_lens.h).
 *
 * Origine : aucune ; ajout de la recomp (docs/GRAPHICS_PLAN.md, étape 10).
 */
#include "render/ft_render_webgpu_lens.h"

#include "render/ft_render.h"
#include "render/ft_render_options.h"

#include <SDL3/SDL.h>
#include <math.h>
#include <stddef.h>

/** Plus grand nombre de gouttes et de traînées d'une vue. */
#define MAX_DROPS 160
/** Météos ajoutées (valeurs du réglage FT_RENDER_OPTION_WEATHER). */
enum LensWeather {
    LENS_WEATHER_NONE = 0,
    LENS_WEATHER_RAIN = 1,
    LENS_WEATHER_STORM = 2,
    LENS_WEATHER_SNOW = 3
};
/** Rayon au-delà duquel une goutte d'eau glisse, en part de la hauteur de la vue. */
#define SLIDE_RADIUS 0.035f
/** Images que met un flocon à fondre en goutte. */
#define MELT_FRAMES 120
/** Distance parcourue par la caméra en une image, en unités du monde, qui compte pour « vite ». */
#define FAST_CAMERA_STEP 40.0

/** Goutte, traînée humide ou flocon posé sur l'objectif. */
typedef struct LensDrop {
    float x;      /**< Centre, en part de la largeur de la vue (0 à gauche). */
    float y;      /**< Centre, en part de la hauteur de la vue (0 en haut). */
    float radius; /**< Rayon, en part de la hauteur de la vue. */
    float speed;  /**< Glissement vers le bas, en part de la hauteur par image. */
    float snow;   /**< 1 : flocon ; descend à 0 en fondant ; 0 : eau. */
    float seed;   /**< Forme propre (décalage des irrégularités du bord). */
    int is_smear; /**< Non nul pour une traînée humide laissée par une goutte qui glisse. */
    int age;      /**< Âge en images. */
    int life;     /**< Âge où la goutte a fini de sécher (0 : avalée par une autre, à retirer). */
    int melt_at;  /**< Âge où le flocon commence à fondre. */
    int trail;    /**< Images avant la prochaine traînée laissée par une goutte qui glisse. */
} LensDrop;

/** Goutte telle que le shader la lit : une instance par goutte. */
typedef struct LensInstance {
    float center[2]; /**< Centre sur la surface, en pixels. */
    float size[2];   /**< Demi-largeur et demi-hauteur, en pixels (étirée en glissant). */
    float rect[4];   /**< Rectangle de la vue (gauche, haut, droite, bas), en pixels : la goutte n'en sort pas. */
    float look[4];   /**< x : neige (1 flocon, 0 eau) ; y : opacité ; z : forme propre ; w : 1 traînée, 0 goutte. */
} LensInstance;

/*
 * Rendu photographique : une goutte collée à l'objectif est bien trop près pour être nette. C'est une
 * tache d'eau molle et floue, sans contour : la scène derrière elle y est renversée vers son centre
 * (lentille d'eau ; au bord, l'image rejoint celle d'à côté, sans couture), floutée par huit lectures
 * en disque, avec une frange de couleur (rouge et bleu un peu écartés), un bord à peine assombri et la
 * lumière concentrée en bas. Une traînée est la même eau, étalée en couche mince : peu de déviation.
 * Un flocon est une tache blanche floue, un peu transparente, qui devient eau en fondant (look.x de 1
 * à 0). Le bord d'une goutte ondule ; son opacité s'efface en douceur (flou de mise au point).
 */
/** Shader WGSL des gouttes (moins de 4 095 caractères, limite du compilateur d'Android). */
static const char s_shader_source[] =
    "@group(0) @binding(0) var scene: texture_2d<f32>;\n"
    "@group(0) @binding(1) var scene_sampler: sampler;\n"
    "@group(0) @binding(2) var<uniform> surface: vec4f;\n"
    "struct Drop { @location(0) center: vec2f, @location(1) size: vec2f, @location(2) rect: vec4f,\n"
    "    @location(3) look: vec4f };\n"
    "struct DropOutput { @builtin(position) position: vec4f, @location(0) local: vec2f,\n"
    "    @location(1) @interpolate(flat) center: vec2f, @location(2) @interpolate(flat) size: vec2f,\n"
    "    @location(3) @interpolate(flat) rect: vec4f, @location(4) @interpolate(flat) look: vec4f };\n"
    "@vertex fn vertex_drop(@builtin(vertex_index) index: u32, drop: Drop) -> DropOutput {\n"
    "    var corners = array<vec2f, 6>(vec2f(-1.0, -1.0), vec2f(1.0, -1.0), vec2f(-1.0, 1.0),\n"
    "                                  vec2f(1.0, -1.0), vec2f(1.0, 1.0), vec2f(-1.0, 1.0));\n"
    "    let local = corners[index] * 1.3;\n"
    "    let pixel = drop.center + local * drop.size;\n"
    "    var output: DropOutput;\n"
    "    output.position = vec4f(pixel.x / surface.x * 2.0 - 1.0, 1.0 - pixel.y / surface.y * 2.0, 0.0, 1.0);\n"
    "    output.local = local;\n"
    "    output.center = drop.center;\n"
    "    output.size = drop.size;\n"
    "    output.rect = drop.rect;\n"
    "    output.look = drop.look;\n"
    "    return output;\n"
    "}\n"
    "fn blurred(uv: vec2f, radius: vec2f, shift: vec2f) -> vec3f {\n"
    "    var sum = vec3f(0.0);\n"
    "    for (var i = 0u; i < 8u; i++) {\n"
    "        let a = f32(i) * 2.4;\n"
    "        let p = uv + vec2f(cos(a), sin(a)) * sqrt((f32(i) + 0.5) / 8.0) * radius;\n"
    "        sum += vec3f(textureSampleLevel(scene, scene_sampler, p - shift, 0.0).r,\n"
    "                     textureSampleLevel(scene, scene_sampler, p, 0.0).g,\n"
    "                     textureSampleLevel(scene, scene_sampler, p + shift, 0.0).b);\n"
    "    }\n"
    "    return sum / 8.0;\n"
    "}\n"
    "@fragment fn fragment_drop(input: DropOutput) -> @location(0) vec4f {\n"
    "    let q = input.position.xy;\n"
    "    if (q.x < input.rect.x || q.y < input.rect.y || q.x > input.rect.z || q.y > input.rect.w) {\n"
    "        discard;\n"
    "    }\n"
    "    let angle = atan2(input.local.y, input.local.x);\n"
    "    let s = input.look.z;\n"
    "    let wave = 0.12 * sin(2.0 * angle + s) + 0.07 * sin(3.0 * angle + 2.0 * s) + 0.04 * sin(5.0 * angle + 3.0 * s);\n"
    "    let r = length(input.local) / (1.0 + wave * (1.0 - input.look.w));\n"
    "    if (r >= 1.0) {\n"
    "        discard;\n"
    "    }\n"
    "    let h = 1.0 - r * r;\n"
    "    let texel = 1.0 / surface.xy;\n"
    "    let flip = (input.center - input.local * input.size * 0.7) * texel;\n"
    "    let uv = mix(q * texel, flip, smoothstep(0.0, 0.8, h) * (1.0 - 0.85 * input.look.w));\n"
    "    let blur = input.size * texel * mix(0.18, 0.1, input.look.w);\n"
    "    var color = blurred(uv, blur, input.local * input.size * texel * 0.03);\n"
    "    color *= 1.0 - 0.15 * smoothstep(0.5, 1.0, r) * (1.0 - input.look.w);\n"
    "    color += vec3f(0.1) * smoothstep(0.2, 0.9, input.local.y) * h * (1.0 - input.look.w);\n"
    "    let flake = mix(color, vec3f(0.93, 0.95, 1.0), 0.8 * smoothstep(0.0, 0.7, h));\n"
    "    color = mix(color, flake, input.look.x);\n"
    "    let alpha = input.look.y * smoothstep(1.0, mix(0.6, 0.2, input.look.x), r);\n"
    "    return vec4f(color * alpha, alpha);\n"
    "}\n";

static WGPUDevice s_device;
static WGPUQueue s_queue;
static WGPURenderPipeline s_pipeline;
static WGPUBindGroupLayout s_layout;
static WGPUSampler s_sampler;
/** Taille de la surface (x, y), envoyée à chaque tracé. */
static WGPUBuffer s_surface_buffer;
static WGPUBuffer s_instance_buffer;
/** Liaison du groupe 0 et l'image de scène qu'elle lit (refaite quand cette image change). */
static WGPUBindGroup s_group;
static WGPUTextureView s_group_scene;
/** Gouttes de chaque vue. */
static LensDrop s_drops[FT_WEBGPU_LENS_MAX_VIEWS][MAX_DROPS];
static int s_drop_counts[FT_WEBGPU_LENS_MAX_VIEWS];
/** Gouttes à venir (fraction accumulée d'une image à l'autre). */
static float s_pending[FT_WEBGPU_LENS_MAX_VIEWS];
/** Position de la caméra à l'image précédente, et si elle est connue. */
static double s_previous_cameras[FT_WEBGPU_LENS_MAX_VIEWS][3];
static int s_has_previous_camera[FT_WEBGPU_LENS_MAX_VIEWS];
/** Tirage au hasard propre au module. */
static uint32_t s_random = 0x2545f491u;
/** Gouttes de l'image envoyées à la carte graphique, toutes vues confondues. */
static LensInstance s_instances[FT_WEBGPU_LENS_MAX_VIEWS * MAX_DROPS];
static uint32_t s_instance_count;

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
 * @brief Tirage au hasard du module.
 * @return Nombre de [0, 1).
 */
static float random_unit(void)
{
    static int s_is_seeded;

    if (!s_is_seeded) {
        s_is_seeded = 1;
        s_random ^= ft_render_random_seed();
    }
    s_random = s_random * 1664525u + 1013904223u;
    return (float)(s_random >> 8) / 16777216.0f;
}

/** @brief Prépare le tracé des gouttes (voir ft_render_webgpu_lens.h). */
int ft_render_webgpu_lens_create(WGPUDevice device, WGPUQueue queue, WGPUTextureFormat format)
{
    WGPUShaderSourceWGSL wgsl = WGPU_SHADER_SOURCE_WGSL_INIT;
    WGPUShaderModuleDescriptor module_descriptor = WGPU_SHADER_MODULE_DESCRIPTOR_INIT;
    WGPUBindGroupLayoutEntry entries[3] = { WGPU_BIND_GROUP_LAYOUT_ENTRY_INIT, WGPU_BIND_GROUP_LAYOUT_ENTRY_INIT,
                                            WGPU_BIND_GROUP_LAYOUT_ENTRY_INIT };
    WGPUBindGroupLayoutDescriptor layout_descriptor = WGPU_BIND_GROUP_LAYOUT_DESCRIPTOR_INIT;
    WGPUPipelineLayoutDescriptor pipeline_layout_descriptor = WGPU_PIPELINE_LAYOUT_DESCRIPTOR_INIT;
    WGPUVertexAttribute attributes[4] = { WGPU_VERTEX_ATTRIBUTE_INIT, WGPU_VERTEX_ATTRIBUTE_INIT,
                                          WGPU_VERTEX_ATTRIBUTE_INIT, WGPU_VERTEX_ATTRIBUTE_INIT };
    WGPUVertexBufferLayout vertex_layout = WGPU_VERTEX_BUFFER_LAYOUT_INIT;
    WGPUBlendState blend = WGPU_BLEND_STATE_INIT;
    WGPUColorTargetState target = WGPU_COLOR_TARGET_STATE_INIT;
    WGPUFragmentState fragment = WGPU_FRAGMENT_STATE_INIT;
    WGPURenderPipelineDescriptor pipeline_descriptor = WGPU_RENDER_PIPELINE_DESCRIPTOR_INIT;
    WGPUSamplerDescriptor sampler_descriptor = WGPU_SAMPLER_DESCRIPTOR_INIT;
    WGPUBufferDescriptor buffer_descriptor = WGPU_BUFFER_DESCRIPTOR_INIT;
    WGPUShaderModule module;
    WGPUPipelineLayout pipeline_layout;

    ft_render_webgpu_lens_destroy();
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
    entries[1].sampler.type = WGPUSamplerBindingType_Filtering;
    entries[2].binding = 2;
    entries[2].visibility = WGPUShaderStage_Vertex | WGPUShaderStage_Fragment;
    entries[2].buffer.type = WGPUBufferBindingType_Uniform;
    layout_descriptor.entryCount = SDL_arraysize(entries);
    layout_descriptor.entries = entries;
    s_layout = wgpuDeviceCreateBindGroupLayout(s_device, &layout_descriptor);
    pipeline_layout_descriptor.bindGroupLayoutCount = 1;
    pipeline_layout_descriptor.bindGroupLayouts = &s_layout;
    pipeline_layout = wgpuDeviceCreatePipelineLayout(s_device, &pipeline_layout_descriptor);

    attributes[0].format = WGPUVertexFormat_Float32x2;
    attributes[0].offset = offsetof(LensInstance, center);
    attributes[0].shaderLocation = 0;
    attributes[1].format = WGPUVertexFormat_Float32x2;
    attributes[1].offset = offsetof(LensInstance, size);
    attributes[1].shaderLocation = 1;
    attributes[2].format = WGPUVertexFormat_Float32x4;
    attributes[2].offset = offsetof(LensInstance, rect);
    attributes[2].shaderLocation = 2;
    attributes[3].format = WGPUVertexFormat_Float32x4;
    attributes[3].offset = offsetof(LensInstance, look);
    attributes[3].shaderLocation = 3;
    vertex_layout.stepMode = WGPUVertexStepMode_Instance;
    vertex_layout.arrayStride = sizeof(LensInstance);
    vertex_layout.attributeCount = SDL_arraysize(attributes);
    vertex_layout.attributes = attributes;
    /* Couleur prémultipliée par son opacité, posée sur la scène. */
    blend.color.operation = WGPUBlendOperation_Add;
    blend.color.srcFactor = WGPUBlendFactor_One;
    blend.color.dstFactor = WGPUBlendFactor_OneMinusSrcAlpha;
    blend.alpha.operation = WGPUBlendOperation_Add;
    blend.alpha.srcFactor = WGPUBlendFactor_Zero;
    blend.alpha.dstFactor = WGPUBlendFactor_One;
    target.format = format;
    target.blend = &blend;
    fragment.module = module;
    fragment.entryPoint = string_view("fragment_drop");
    fragment.targetCount = 1;
    fragment.targets = &target;
    pipeline_descriptor.layout = pipeline_layout;
    pipeline_descriptor.vertex.module = module;
    pipeline_descriptor.vertex.entryPoint = string_view("vertex_drop");
    pipeline_descriptor.vertex.bufferCount = 1;
    pipeline_descriptor.vertex.buffers = &vertex_layout;
    pipeline_descriptor.primitive.topology = WGPUPrimitiveTopology_TriangleList;
    pipeline_descriptor.fragment = &fragment;
    s_pipeline = wgpuDeviceCreateRenderPipeline(s_device, &pipeline_descriptor);
    wgpuPipelineLayoutRelease(pipeline_layout);
    wgpuShaderModuleRelease(module);

    sampler_descriptor.magFilter = WGPUFilterMode_Linear;
    sampler_descriptor.minFilter = WGPUFilterMode_Linear;
    s_sampler = wgpuDeviceCreateSampler(s_device, &sampler_descriptor);
    buffer_descriptor.size = 4 * sizeof(float);
    buffer_descriptor.usage = WGPUBufferUsage_Uniform | WGPUBufferUsage_CopyDst;
    s_surface_buffer = wgpuDeviceCreateBuffer(s_device, &buffer_descriptor);
    buffer_descriptor.size = sizeof(s_instances);
    buffer_descriptor.usage = WGPUBufferUsage_Vertex | WGPUBufferUsage_CopyDst;
    s_instance_buffer = wgpuDeviceCreateBuffer(s_device, &buffer_descriptor);
    return s_pipeline != NULL && s_sampler != NULL && s_surface_buffer != NULL && s_instance_buffer != NULL;
}

/** @brief Libère le tracé des gouttes (voir ft_render_webgpu_lens.h). */
void ft_render_webgpu_lens_destroy(void)
{
    if (s_group != NULL) {
        wgpuBindGroupRelease(s_group);
        s_group = NULL;
    }
    s_group_scene = NULL;
    if (s_pipeline != NULL) {
        wgpuRenderPipelineRelease(s_pipeline);
        s_pipeline = NULL;
    }
    if (s_layout != NULL) {
        wgpuBindGroupLayoutRelease(s_layout);
        s_layout = NULL;
    }
    if (s_sampler != NULL) {
        wgpuSamplerRelease(s_sampler);
        s_sampler = NULL;
    }
    if (s_surface_buffer != NULL) {
        wgpuBufferRelease(s_surface_buffer);
        s_surface_buffer = NULL;
    }
    if (s_instance_buffer != NULL) {
        wgpuBufferRelease(s_instance_buffer);
        s_instance_buffer = NULL;
    }
}

/** @brief Dit si les gouttes sont demandées (voir ft_render_webgpu_lens.h). */
int ft_render_webgpu_lens_is_enabled(void)
{
    return s_pipeline != NULL && ft_render_option_effective(FT_RENDER_OPTION_LENS) != 0;
}

/**
 * @brief Ajoute une goutte, une traînée ou un flocon à une vue, s'il reste de la place.
 * @param view Rang de la vue.
 * @param x Centre, en part de la largeur de la vue.
 * @param y Centre, en part de la hauteur de la vue.
 * @param radius Rayon, en part de la hauteur de la vue.
 * @param is_snow Non nul pour un flocon.
 * @return La goutte ajoutée, ou NULL si la vue en a déjà le plus grand nombre.
 */
static LensDrop *add_drop(int view, float x, float y, float radius, int is_snow)
{
    LensDrop *drop;

    if (s_drop_counts[view] >= MAX_DROPS) {
        return NULL;
    }
    drop = &s_drops[view][s_drop_counts[view]++];
    SDL_zerop(drop);
    drop->x = x;
    drop->y = y;
    drop->radius = radius;
    drop->seed = random_unit() * 6.2831853f;
    if (is_snow) {
        drop->snow = 1.0f;
        drop->melt_at = 60 + (int)(random_unit() * 140.0f);
        drop->life = drop->melt_at + MELT_FRAMES + 150 + (int)(random_unit() * 150.0f);
    } else {
        drop->life = 200 + (int)(random_unit() * 300.0f);
    }
    return drop;
}

/**
 * @brief Avance les gouttes d'une vue d'une image : impacts nouveaux, fonte, glissement, traînées,
 *        fusions et séchage.
 * @param view Rang de la vue.
 * @param weather Météo ajoutée (une LensWeather).
 * @param camera_step Distance parcourue par la caméra depuis l'image précédente, en unités du monde.
 * @param aspect Largeur de la vue divisée par sa hauteur.
 */
static void update_view(int view, int weather, double camera_step, float aspect)
{
    float fast = (float)SDL_min(camera_step / FAST_CAMERA_STEP, 2.0);
    int is_snow = weather == LENS_WEATHER_SNOW;
    float rate;
    int index;

    /* Impacts : plus nombreux quand la caméra avance (elle va au-devant des gouttes). */
    rate = is_snow ? 0.02f + 0.06f * fast : 0.03f + 0.08f * fast;
    if (weather == LENS_WEATHER_STORM) {
        rate *= 1.8f;
    }
    s_pending[view] += rate;
    while (s_pending[view] >= 1.0f) {
        float size = random_unit();

        s_pending[view] -= 1.0f;
        add_drop(view, random_unit(), random_unit() * 0.9f,
                 is_snow ? 0.018f + 0.03f * size : 0.018f + 0.045f * size * size, is_snow);
    }
    for (index = 0; index < s_drop_counts[view]; ++index) {
        LensDrop *drop = &s_drops[view][index];
        int other;

        ++drop->age;
        /* Un flocon fond en tache d'eau, un peu plus petite. */
        if (drop->snow > 0.0f && drop->age > drop->melt_at) {
            drop->snow = SDL_max(drop->snow - 1.0f / MELT_FRAMES, 0.0f);
            drop->radius *= 0.999f;
        }
        /* Une goutte assez lourde glisse, de plus en plus vite, en zigzaguant un peu. La vitesse de la
         * caméra s'y ajoute : l'air emporte des gouttes plus petites, les fait filer plus vite et les
         * écarte vers les bords. */
        if (!drop->is_smear && drop->snow == 0.0f && drop->radius > SLIDE_RADIUS * (1.0f - 0.3f * fast)) {
            drop->speed = SDL_min(drop->speed + 0.00005f + 0.00006f * fast, 0.006f + 0.006f * fast);
        } else {
            drop->speed *= 0.8f;
        }
        drop->y += drop->speed;
        drop->x += drop->speed * 0.3f * sinf((float)drop->age * 0.07f + drop->seed) / aspect;
        drop->x += (drop->x - 0.5f) * drop->speed * 1.5f * fast;
        /* En glissant, elle laisse une traînée humide derrière elle et perd un peu d'eau. */
        if (drop->speed > 0.001f && --drop->trail <= 0) {
            LensDrop *smear = add_drop(view, drop->x, drop->y - drop->radius * 0.6f, drop->radius * 0.55f, 0);

            if (smear != NULL) {
                smear->is_smear = 1;
                smear->life = 50 + (int)(random_unit() * 60.0f);
            }
            drop->radius *= 0.995f;
            drop->trail = 2 + (int)(random_unit() * 3.0f);
        }
        /* Elle avale les gouttes qu'elle touche (même volume : les aires s'ajoutent). Une goutte déjà
         * avalée (vie nulle) n'avale plus rien : sinon, deux gouttes s'avalaient tour à tour dans la même
         * image, chacune ressuscitant l'autre, et grossissaient sans fin jusqu'à couvrir l'objectif. */
        if (drop->speed > 0.0005f && drop->life != 0) {
            for (other = 0; other < s_drop_counts[view]; ++other) {
                LensDrop *touched = &s_drops[view][other];
                float dx = (touched->x - drop->x) * aspect;
                float dy = touched->y - drop->y;
                float reach = (touched->radius + drop->radius) * 0.7f;

                if (other == index || touched->is_smear || touched->snow > 0.0f || touched->life == 0 ||
                    dx * dx + dy * dy > reach * reach) {
                    continue;
                }
                drop->radius = sqrtf(drop->radius * drop->radius + touched->radius * touched->radius);
                drop->life = SDL_max(drop->life, drop->age + 150);
                /* L'avalée est retirée à son tour (vie finie, invisible d'ici là). */
                touched->life = 0;
            }
        }
        /* Séchée, ou sortie de la vue : retirée. */
        if (drop->age >= drop->life || drop->y - drop->radius > 1.0f || drop->x < -0.2f || drop->x > 1.2f) {
            s_drops[view][index] = s_drops[view][--s_drop_counts[view]];
            --index;
        }
    }
}

/** @brief Avance les gouttes d'une image (voir ft_render_webgpu_lens.h). */
void ft_render_webgpu_lens_prepare(int weather, const float (*viewports)[4], const double (*camera_positions)[3],
                                   const int *is_race_views, int view_count)
{
    int is_enabled = ft_render_webgpu_lens_is_enabled() && weather != LENS_WEATHER_NONE;
    int view;

    s_instance_count = 0;
    for (view = 0; view < FT_WEBGPU_LENS_MAX_VIEWS; ++view) {
        const float *rect;
        double camera_step = 0.0;
        int axis;
        int index;

        if (!is_enabled || view >= view_count || !is_race_views[view] || viewports[view][3] < 2.0f) {
            s_drop_counts[view] = 0;
            s_pending[view] = 0.0f;
            s_has_previous_camera[view] = 0;
            continue;
        }
        rect = viewports[view];
        /* Images fluides : les gouttes avancent avec les pas du jeu, pas avec les images entre deux. */
        if (ft_render_is_step_frame()) {
            if (s_has_previous_camera[view]) {
                double square = 0.0;

                for (axis = 0; axis < 3; ++axis) {
                    double step = camera_positions[view][axis] - s_previous_cameras[view][axis];

                    square += step * step;
                }
                camera_step = sqrt(square);
            }
            SDL_memcpy(s_previous_cameras[view], camera_positions[view], sizeof(s_previous_cameras[view]));
            s_has_previous_camera[view] = 1;
            update_view(view, weather, camera_step, rect[2] / rect[3]);
        }
        for (index = 0; index < s_drop_counts[view]; ++index) {
            const LensDrop *drop = &s_drops[view][index];
            LensInstance *instance;
            /* Impact : la goutte s'étale sur ses six premières images ; en séchant (dernier tiers de
             * sa vie), elle s'amincit et s'efface. */
            float spread = SDL_min(0.5f + 0.083f * (float)drop->age, 1.0f);
            float dry = drop->life > 0 ?
                SDL_clamp((float)(drop->life - drop->age) / ((float)drop->life * 0.33f), 0.0f, 1.0f) : 0.0f;
            float radius = drop->radius * rect[3] * spread * (0.7f + 0.3f * dry);
            float stretch = 1.0f + SDL_min(drop->speed * 120.0f, 0.6f);

            if (dry <= 0.0f) {
                continue;
            }
            instance = &s_instances[s_instance_count++];
            instance->center[0] = rect[0] + drop->x * rect[2];
            instance->center[1] = rect[1] + drop->y * rect[3];
            instance->size[0] = radius / sqrtf(stretch) * (drop->is_smear ? 0.7f : 1.0f);
            instance->size[1] = radius * stretch * (drop->is_smear ? 1.4f : 1.0f);
            instance->rect[0] = rect[0];
            instance->rect[1] = rect[1];
            instance->rect[2] = rect[0] + rect[2];
            instance->rect[3] = rect[1] + rect[3];
            instance->look[0] = drop->snow;
            instance->look[1] = (drop->is_smear ? 0.6f : 0.95f) * dry;
            instance->look[2] = drop->seed;
            instance->look[3] = drop->is_smear ? 1.0f : 0.0f;
        }
    }
    if (s_instance_count > 0) {
        wgpuQueueWriteBuffer(s_queue, s_instance_buffer, 0, s_instances, sizeof(LensInstance) * s_instance_count);
    }
}

/** @brief Pose les gouttes de l'image sur la surface (voir ft_render_webgpu_lens.h). */
void ft_render_webgpu_lens_draw(WGPUCommandEncoder encoder, WGPUTextureView surface_view, WGPUTextureView scene_view,
                                int surface_width, int surface_height)
{
    WGPURenderPassColorAttachment attachment = WGPU_RENDER_PASS_COLOR_ATTACHMENT_INIT;
    WGPURenderPassDescriptor pass_descriptor = WGPU_RENDER_PASS_DESCRIPTOR_INIT;
    WGPURenderPassEncoder pass;
    float surface[4] = { 0.0f, 0.0f, 0.0f, 0.0f };

    if (s_pipeline == NULL || s_instance_count == 0 || scene_view == NULL) {
        return;
    }
    if (scene_view != s_group_scene) {
        WGPUBindGroupEntry entries[3] = { WGPU_BIND_GROUP_ENTRY_INIT, WGPU_BIND_GROUP_ENTRY_INIT,
                                          WGPU_BIND_GROUP_ENTRY_INIT };
        WGPUBindGroupDescriptor group_descriptor = WGPU_BIND_GROUP_DESCRIPTOR_INIT;

        if (s_group != NULL) {
            wgpuBindGroupRelease(s_group);
        }
        entries[0].binding = 0;
        entries[0].textureView = scene_view;
        entries[1].binding = 1;
        entries[1].sampler = s_sampler;
        entries[2].binding = 2;
        entries[2].buffer = s_surface_buffer;
        entries[2].size = sizeof(surface);
        group_descriptor.layout = s_layout;
        group_descriptor.entryCount = SDL_arraysize(entries);
        group_descriptor.entries = entries;
        s_group = wgpuDeviceCreateBindGroup(s_device, &group_descriptor);
        s_group_scene = s_group != NULL ? scene_view : NULL;
        if (s_group == NULL) {
            return;
        }
    }
    surface[0] = (float)surface_width;
    surface[1] = (float)surface_height;
    wgpuQueueWriteBuffer(s_queue, s_surface_buffer, 0, surface, sizeof(surface));
    attachment.view = surface_view;
    attachment.loadOp = WGPULoadOp_Load;
    attachment.storeOp = WGPUStoreOp_Store;
    pass_descriptor.colorAttachmentCount = 1;
    pass_descriptor.colorAttachments = &attachment;
    pass = wgpuCommandEncoderBeginRenderPass(encoder, &pass_descriptor);
    wgpuRenderPassEncoderSetPipeline(pass, s_pipeline);
    wgpuRenderPassEncoderSetBindGroup(pass, 0, s_group, 0, NULL);
    wgpuRenderPassEncoderSetVertexBuffer(pass, 0, s_instance_buffer, 0, WGPU_WHOLE_SIZE);
    wgpuRenderPassEncoderDraw(pass, 6, s_instance_count, 0, 0);
    wgpuRenderPassEncoderEnd(pass);
    wgpuRenderPassEncoderRelease(pass);
}
