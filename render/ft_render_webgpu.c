/**
 * @file ft_render_webgpu.c
 * @brief Moteur d'affichage WebGPU (wgpu-native : Direct3D 12, Vulkan ou Metal).
 *
 * Origine : la présentation de DirectDraw, FlipPrimaryDirectDrawSurfaceToBackBuffer (0x0045C5E0).
 * L'image du jeu, déjà en couleurs vraies, va dans une texture ; un triangle couvrant la zone 4:3
 * de la fenêtre la recopie, pixels francs. Même code sur toutes les plateformes ; le dorsal de la
 * carte graphique est celui choisi dans le menu (ft_render_webgpu_set_backend).
 */
#include "render/ft_render_engine.h"
#include "render/ft_render.h"
#include "render/ft_render_webgpu_scene.h"
#include "render/ft_render_webgpu_lens.h"
#include "render/ft_render_webgpu_light.h"
#include "render/ft_render_webgpu_post.h"
#include "render/ft_render_options.h"
#include "render/ft_render_webgpu_sprites.h"
#include "render/ft_render_webgpu.h"

#include <SDL3/SDL.h>
#include <webgpu/webgpu.h>
#include <webgpu/wgpu.h>


/** Instance WebGPU, ou NULL. */
static WGPUInstance s_instance;
/** Surface de la fenêtre du jeu. */
static WGPUSurface s_surface;
/** Carte graphique choisie. */
static WGPUAdapter s_adapter;
/** Périphérique logique. */
static WGPUDevice s_device;
/** File de commandes du périphérique. */
static WGPUQueue s_queue;
/** Format des images de la surface. */
static WGPUTextureFormat s_surface_format;
/** Mode de présentation (Fifo : synchro écran ; Immediate : sans attente). */
static WGPUPresentMode s_present_mode;
/** Taille de la surface configurée, en pixels (0 : à configurer). */
static int s_surface_width;
/** Hauteur de la surface configurée. */
static int s_surface_height;
/** Fenêtre SDL du jeu. */
static SDL_Window *s_window;
/** Pipeline de recopie de l'image. */
static WGPURenderPipeline s_pipeline;
/** Échantillonneur au plus proche voisin (pixels francs). */
static WGPUSampler s_sampler;
/** Disposition du groupe de liaison (texture et échantillonneur). */
static WGPUBindGroupLayout s_bind_group_layout;
/** Pipeline du calque d'interface : comme s_pipeline, avec mélange par l'alpha. */
static WGPURenderPipeline s_overlay_pipeline;
/** Les mêmes, interface lissée (fragment_smooth, ligne LISSAGE INTERFACE). */
static WGPURenderPipeline s_smooth_pipeline;
static WGPURenderPipeline s_smooth_overlay_pipeline;
/** Texture de l'image du jeu. */
static WGPUTexture s_image_texture;
/** Groupe de liaison de la texture courante. */
static WGPUBindGroup s_bind_group;
/** Texture du calque d'interface (alpha nul là où la scène 3D doit se voir). */
static WGPUTexture s_overlay_texture;
/** Groupe de liaison du calque d'interface. */
static WGPUBindGroup s_overlay_bind_group;
/** Calque d'effet (assombrissement), posé en dernier ; sa taille dans s_effect_width et s_effect_height. */
static WGPUTexture s_effect_texture;
static WGPUBindGroup s_effect_bind_group;
static int s_effect_width;
static int s_effect_height;
/** Largeur de l'image en pixels. */
static int s_image_width;
/** Hauteur de l'image en pixels. */
static int s_image_height;
/** Largeur de la texture du calque d'interface (plus grande que l'image en écran large). */
static int s_overlay_width;
/** Dorsal demandé pour le prochain create_engine (FtRenderEngineKind). */
static int s_backend_kind = FT_RENDER_ENGINE_DIRECT3D;

/*
 * Shader WGSL : un triangle qui couvre la zone d'affichage, la texture lue sans filtrage.
 * Interface lissée (docs/MENU_PLAN.md, étape 4 ; ligne LISSAGE INTERFACE) : à la même échelle, les
 * marches en escalier des diagonales sont arrondies comme par un agrandissement de pixel art (règle
 * EPX : un coin d'un texel prend la couleur de ses deux voisins de ce côté quand ils sont égaux, et
 * différents des deux autres), et les bords adoucis par quatre échantillons par pixel de l'écran. Les
 * couleurs sont moyennées pondérées par leur alpha (pas de liseré sombre autour du calque).
 */
static const char s_shader_source[] =
    "@group(0) @binding(0) var image_texture: texture_2d<f32>;\n"
    "@group(0) @binding(1) var image_sampler: sampler;\n"
    "struct VertexOutput { @builtin(position) position: vec4f, @location(0) uv: vec2f };\n"
    "@vertex fn vertex_main(@builtin(vertex_index) index: u32) -> VertexOutput {\n"
    "    let corner = vec2f(f32((index << 1u) & 2u), f32(index & 2u));\n"
    "    var output: VertexOutput;\n"
    "    output.position = vec4f(corner * 2.0 - 1.0, 0.0, 1.0);\n"
    "    output.uv = vec2f(corner.x, 1.0 - corner.y);\n"
    "    return output;\n"
    "}\n"
    "@fragment fn fragment_main(input: VertexOutput) -> @location(0) vec4f {\n"
    "    return textureSample(image_texture, image_sampler, input.uv);\n"
    "}\n"
    "fn texel(c: vec2i, size: vec2i) -> vec4f {\n"
    "    return textureLoad(image_texture, clamp(c, vec2i(0), size - vec2i(1)), 0);\n"
    "}\n"
    "fn rounded(p: vec2f, size: vec2i) -> vec4f {\n"
    "    let c = vec2i(floor(p));\n"
    "    let f = p - floor(p);\n"
    "    let center = texel(c, size);\n"
    "    let d = vec2i(select(-1, 1, f.x >= 0.5), select(-1, 1, f.y >= 0.5));\n"
    "    let h = texel(c + vec2i(d.x, 0), size);\n"
    "    let v = texel(c + vec2i(0, d.y), size);\n"
    "    let q = abs(f - vec2f(0.5)) * 2.0;\n"
    "    if (q.x + q.y > 1.0 && all(h == v) && any(h != center) && any(h != texel(c - vec2i(d.x, 0), size)) &&\n"
    "        any(v != texel(c - vec2i(0, d.y), size))) {\n"
    "        return h;\n"
    "    }\n"
    "    return center;\n"
    "}\n"
    "@fragment fn fragment_smooth(input: VertexOutput) -> @location(0) vec4f {\n"
    "    let size = vec2i(textureDimensions(image_texture));\n"
    "    let p = input.uv * vec2f(size);\n"
    "    let step = fwidth(p) * 0.25;\n"
    "    var sum = vec4f(0.0);\n"
    "    for (var i = 0; i < 4; i++) {\n"
    "        let o = vec2f(select(-1.0, 1.0, (i & 1) != 0), select(-1.0, 1.0, (i & 2) != 0));\n"
    "        let s = rounded(p + o * step, size);\n"
    "        sum += vec4f(s.rgb * s.a, s.a);\n"
    "    }\n"
    "    if (sum.a <= 0.0) {\n"
    "        return vec4f(0.0);\n"
    "    }\n"
    "    return vec4f(sum.rgb / sum.a, sum.a * 0.25);\n"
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
 * @brief Rappel de la demande de carte graphique : garde la carte obtenue.
 * @param status Résultat de la demande.
 * @param adapter Carte obtenue.
 * @param message Message d'erreur éventuel.
 * @param userdata1 Reçoit la carte (WGPUAdapter *).
 * @param userdata2 Ignoré.
 */
static void on_adapter(WGPURequestAdapterStatus status, WGPUAdapter adapter, WGPUStringView message,
                       void *userdata1, void *userdata2)
{
    (void)userdata2;
    if (status == WGPURequestAdapterStatus_Success) {
        *(WGPUAdapter *)userdata1 = adapter;
    } else {
        SDL_Log("WebGPU : pas de carte graphique (%.*s)", (int)message.length, message.data);
    }
}

/**
 * @brief Rappel de la demande de périphérique : garde le périphérique obtenu.
 * @param status Résultat de la demande.
 * @param device Périphérique obtenu.
 * @param message Message d'erreur éventuel.
 * @param userdata1 Reçoit le périphérique (WGPUDevice *).
 * @param userdata2 Ignoré.
 */
static void on_device(WGPURequestDeviceStatus status, WGPUDevice device, WGPUStringView message,
                      void *userdata1, void *userdata2)
{
    (void)userdata2;
    if (status == WGPURequestDeviceStatus_Success) {
        *(WGPUDevice *)userdata1 = device;
    } else {
        SDL_Log("WebGPU : pas de périphérique (%.*s)", (int)message.length, message.data);
    }
}

/**
 * @brief Rappel des erreurs non capturées du périphérique : les écrit dans le journal.
 * @param device Périphérique (ignoré).
 * @param type Genre d'erreur.
 * @param message Message.
 * @param userdata1 Ignoré.
 * @param userdata2 Ignoré.
 */
static void on_device_error(WGPUDevice const *device, WGPUErrorType type, WGPUStringView message,
                            void *userdata1, void *userdata2)
{
    (void)device;
    (void)userdata1;
    (void)userdata2;
    SDL_Log("WebGPU : erreur %d (%.*s)", (int)type, (int)message.length, message.data);
}

/**
 * @brief Journal de wgpu-native : les avertissements et erreurs vont au journal de SDL.
 * @param level Niveau du message.
 * @param message Message.
 * @param userdata Ignoré.
 */
static void on_log(WGPULogLevel level, WGPUStringView message, void *userdata)
{
    (void)userdata;
    SDL_Log("wgpu (%d) : %.*s", (int)level, (int)message.length, message.data);
}

/**
 * @brief Surface WebGPU de la fenêtre SDL (Windows : HWND et HINSTANCE ; Android : fenêtre native ; Linux :
 *        Wayland ou X11).
 * @param window Fenêtre.
 * @return La surface, ou NULL.
 */
static WGPUSurface create_window_surface(SDL_Window *window)
{
    WGPUSurfaceDescriptor descriptor = WGPU_SURFACE_DESCRIPTOR_INIT;
#ifdef _WIN32
    WGPUSurfaceSourceWindowsHWND source = WGPU_SURFACE_SOURCE_WINDOWS_HWND_INIT;
    SDL_PropertiesID properties = SDL_GetWindowProperties(window);

    source.hwnd = SDL_GetPointerProperty(properties, SDL_PROP_WINDOW_WIN32_HWND_POINTER, NULL);
    source.hinstance = SDL_GetPointerProperty(properties, SDL_PROP_WINDOW_WIN32_INSTANCE_POINTER, NULL);
    descriptor.nextInChain = &source.chain;
    return wgpuInstanceCreateSurface(s_instance, &descriptor);
#elif defined(SDL_PLATFORM_ANDROID)
    WGPUSurfaceSourceAndroidNativeWindow source = WGPU_SURFACE_SOURCE_ANDROID_NATIVE_WINDOW_INIT;

    source.window = SDL_GetPointerProperty(SDL_GetWindowProperties(window),
                                           SDL_PROP_WINDOW_ANDROID_WINDOW_POINTER, NULL);
    if (source.window == NULL) {
        return NULL;
    }
    descriptor.nextInChain = &source.chain;
    return wgpuInstanceCreateSurface(s_instance, &descriptor);
#elif defined(SDL_PLATFORM_LINUX)
    /* Linux (docs/LINUX_HANDHELD_PLAN.md) : fenêtre Wayland ou X11 selon le pilote de SDL. Sans
     * serveur d'affichage (KMSDRM des consoles portables), wgpu n'a pas de surface : NULL, et le jeu
     * se replie sur le moteur logiciel. */
    SDL_PropertiesID properties = SDL_GetWindowProperties(window);
    const char *driver = SDL_GetCurrentVideoDriver();

    if (driver != NULL && SDL_strcmp(driver, "wayland") == 0) {
        WGPUSurfaceSourceWaylandSurface source = WGPU_SURFACE_SOURCE_WAYLAND_SURFACE_INIT;

        source.display = SDL_GetPointerProperty(properties, SDL_PROP_WINDOW_WAYLAND_DISPLAY_POINTER, NULL);
        source.surface = SDL_GetPointerProperty(properties, SDL_PROP_WINDOW_WAYLAND_SURFACE_POINTER, NULL);
        if (source.display == NULL || source.surface == NULL) {
            return NULL;
        }
        descriptor.nextInChain = &source.chain;
        return wgpuInstanceCreateSurface(s_instance, &descriptor);
    }
    if (driver != NULL && SDL_strcmp(driver, "x11") == 0) {
        WGPUSurfaceSourceXlibWindow source = WGPU_SURFACE_SOURCE_XLIB_WINDOW_INIT;

        source.display = SDL_GetPointerProperty(properties, SDL_PROP_WINDOW_X11_DISPLAY_POINTER, NULL);
        source.window = (uint64_t)SDL_GetNumberProperty(properties, SDL_PROP_WINDOW_X11_WINDOW_NUMBER, 0);
        if (source.display == NULL || source.window == 0) {
            return NULL;
        }
        descriptor.nextInChain = &source.chain;
        return wgpuInstanceCreateSurface(s_instance, &descriptor);
    }
    SDL_Log("ft_render_webgpu : pas de surface 3D avec le pilote vidéo %s", driver != NULL ? driver : "?");
    return NULL;
#else
    (void)window;
    (void)descriptor;
    return NULL; /* Autres plateformes : étape 10 du plan. */
#endif
}

/**
 * @brief Choisit un format sans conversion sRGB (couleurs de la palette inchangées).
 * @return 1, ou 0 sans format possible.
 */
static int choose_surface_format(void)
{
    WGPUSurfaceCapabilities capabilities = WGPU_SURFACE_CAPABILITIES_INIT;
    size_t index;
    int has_immediate = 0;

    if (wgpuSurfaceGetCapabilities(s_surface, s_adapter, &capabilities) != WGPUStatus_Success ||
        capabilities.formatCount == 0) {
        return 0;
    }
    s_surface_format = capabilities.formats[0];
    for (index = 0; index < capabilities.formatCount; ++index) {
        if (capabilities.formats[index] == WGPUTextureFormat_BGRA8Unorm ||
            capabilities.formats[index] == WGPUTextureFormat_RGBA8Unorm) {
            s_surface_format = capabilities.formats[index];
            break;
        }
    }
    for (index = 0; index < capabilities.presentModeCount; ++index) {
        if (capabilities.presentModes[index] == WGPUPresentMode_Immediate) {
            has_immediate = 1;
        }
    }
    if (s_present_mode == WGPUPresentMode_Immediate && !has_immediate) {
        s_present_mode = WGPUPresentMode_Fifo;
    }
    wgpuSurfaceCapabilitiesFreeMembers(capabilities);
    return 1;
}

#ifdef SDL_PLATFORM_ANDROID
/** Fenêtre native d'où vient la surface : Android la détruit quand le jeu passe en arrière-plan,
 *  et en donne une autre au retour. */
static void *s_surface_native_window;

/**
 * @brief Refait la surface si Android a changé de fenêtre native (retour au premier plan) : la
 *        surface de l'ancienne est perdue, et la reconfigurer arrête le programme.
 * @return 1 si une surface valable est prête, 0 si le jeu n'a pas de fenêtre (arrière-plan).
 */
static int follow_native_window(void)
{
    void *native_window = SDL_GetPointerProperty(SDL_GetWindowProperties(s_window),
                                                 SDL_PROP_WINDOW_ANDROID_WINDOW_POINTER, NULL);

    if (native_window == NULL) {
        return 0;
    }
    if (s_surface_native_window == NULL) {
        s_surface_native_window = native_window;
    }
    if (native_window == s_surface_native_window && s_surface != NULL) {
        return 1;
    }
    if (s_surface != NULL) {
        wgpuSurfaceRelease(s_surface);
    }
    s_surface = create_window_surface(s_window);
    s_surface_native_window = native_window;
    s_surface_width = 0;
    s_surface_height = 0;
    return s_surface != NULL;
}
#endif

/**
 * @brief Configure la surface à la taille de la fenêtre en pixels, si elle a changé.
 * @return 1, ou 0 pour une fenêtre vide.
 */
static int configure_surface(void)
{
    WGPUSurfaceConfiguration configuration = WGPU_SURFACE_CONFIGURATION_INIT;
    int width = 0;
    int height = 0;

#ifdef SDL_PLATFORM_ANDROID
    if (!follow_native_window()) {
        return 0;
    }
#endif
    SDL_GetWindowSizeInPixels(s_window, &width, &height);
    if (width <= 0 || height <= 0) {
        return 0;
    }
    if (width == s_surface_width && height == s_surface_height) {
        return 1;
    }
    configuration.device = s_device;
    configuration.format = s_surface_format;
    configuration.usage = WGPUTextureUsage_RenderAttachment;
    /* Captures de l'écran (FT_RENDER_SCREENSHOT) : l'image de la surface est relue. */
    if (SDL_getenv("FT_RENDER_SCREENSHOT") != NULL) {
        configuration.usage |= WGPUTextureUsage_CopySrc;
    }
    configuration.width = (uint32_t)width;
    configuration.height = (uint32_t)height;
    configuration.alphaMode = WGPUCompositeAlphaMode_Auto;
    configuration.presentMode = s_present_mode;
    wgpuSurfaceConfigure(s_surface, &configuration);
    s_surface_width = width;
    s_surface_height = height;
    return 1;
}

/**
 * @brief Pipeline de recopie : shader WGSL, échantillonneur, disposition des liaisons.
 * @return 1, ou 0 en cas d'échec.
 */
static int create_pipeline(void)
{
    WGPUShaderSourceWGSL wgsl = WGPU_SHADER_SOURCE_WGSL_INIT;
    WGPUShaderModuleDescriptor module_descriptor = WGPU_SHADER_MODULE_DESCRIPTOR_INIT;
    WGPUShaderModule module;
    WGPUBindGroupLayoutEntry entries[2] = { WGPU_BIND_GROUP_LAYOUT_ENTRY_INIT,
                                            WGPU_BIND_GROUP_LAYOUT_ENTRY_INIT };
    WGPUBindGroupLayoutDescriptor layout_descriptor = WGPU_BIND_GROUP_LAYOUT_DESCRIPTOR_INIT;
    WGPUPipelineLayoutDescriptor pipeline_layout_descriptor = WGPU_PIPELINE_LAYOUT_DESCRIPTOR_INIT;
    WGPUPipelineLayout pipeline_layout;
    WGPUColorTargetState target = WGPU_COLOR_TARGET_STATE_INIT;
    WGPUFragmentState fragment = WGPU_FRAGMENT_STATE_INIT;
    WGPURenderPipelineDescriptor pipeline_descriptor = WGPU_RENDER_PIPELINE_DESCRIPTOR_INIT;
    WGPUSamplerDescriptor sampler_descriptor = WGPU_SAMPLER_DESCRIPTOR_INIT;
    WGPUBlendState blend = WGPU_BLEND_STATE_INIT;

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
    layout_descriptor.entryCount = 2;
    layout_descriptor.entries = entries;
    s_bind_group_layout = wgpuDeviceCreateBindGroupLayout(s_device, &layout_descriptor);

    pipeline_layout_descriptor.bindGroupLayoutCount = 1;
    pipeline_layout_descriptor.bindGroupLayouts = &s_bind_group_layout;
    pipeline_layout = wgpuDeviceCreatePipelineLayout(s_device, &pipeline_layout_descriptor);

    target.format = s_surface_format;
    fragment.module = module;
    fragment.entryPoint = string_view("fragment_main");
    fragment.targetCount = 1;
    fragment.targets = &target;
    pipeline_descriptor.layout = pipeline_layout;
    pipeline_descriptor.vertex.module = module;
    pipeline_descriptor.vertex.entryPoint = string_view("vertex_main");
    pipeline_descriptor.primitive.topology = WGPUPrimitiveTopology_TriangleList;
    pipeline_descriptor.fragment = &fragment;
    s_pipeline = wgpuDeviceCreateRenderPipeline(s_device, &pipeline_descriptor);
    fragment.entryPoint = string_view("fragment_smooth");
    s_smooth_pipeline = wgpuDeviceCreateRenderPipeline(s_device, &pipeline_descriptor);
    fragment.entryPoint = string_view("fragment_main");
    /* Calque d'interface : couleur mélangée selon son alpha (0 : la scène 3D reste visible). */
    blend.color.operation = WGPUBlendOperation_Add;
    blend.color.srcFactor = WGPUBlendFactor_SrcAlpha;
    blend.color.dstFactor = WGPUBlendFactor_OneMinusSrcAlpha;
    blend.alpha.operation = WGPUBlendOperation_Add;
    blend.alpha.srcFactor = WGPUBlendFactor_One;
    blend.alpha.dstFactor = WGPUBlendFactor_OneMinusSrcAlpha;
    target.blend = &blend;
    s_overlay_pipeline = wgpuDeviceCreateRenderPipeline(s_device, &pipeline_descriptor);
    fragment.entryPoint = string_view("fragment_smooth");
    s_smooth_overlay_pipeline = wgpuDeviceCreateRenderPipeline(s_device, &pipeline_descriptor);
    wgpuPipelineLayoutRelease(pipeline_layout);
    wgpuShaderModuleRelease(module);

    /* Pixels francs : le mode 320 × 200 est agrandi sans flou, comme sur l'écran de 1997. */
    sampler_descriptor.magFilter = WGPUFilterMode_Nearest;
    sampler_descriptor.minFilter = WGPUFilterMode_Nearest;
    s_sampler = wgpuDeviceCreateSampler(s_device, &sampler_descriptor);
    return s_pipeline != NULL && s_overlay_pipeline != NULL && s_smooth_pipeline != NULL &&
           s_smooth_overlay_pipeline != NULL && s_sampler != NULL &&
           s_bind_group_layout != NULL;
}

/**
 * @brief Libère une texture et son groupe de liaison.
 * @param texture Texture, remise à NULL.
 * @param bind_group Groupe de liaison, remis à NULL.
 */
static void release_layer(WGPUTexture *texture, WGPUBindGroup *bind_group)
{
    if (*bind_group != NULL) {
        wgpuBindGroupRelease(*bind_group);
        *bind_group = NULL;
    }
    if (*texture != NULL) {
        wgpuTextureRelease(*texture);
        *texture = NULL;
    }
}

/** @brief Libère les textures de l'image et du calque d'interface. */
static void release_image_texture(void)
{
    release_layer(&s_image_texture, &s_bind_group);
    release_layer(&s_overlay_texture, &s_overlay_bind_group);
    release_layer(&s_effect_texture, &s_effect_bind_group);
    s_effect_width = 0;
}

/** @brief Libère tous les objets WebGPU, dans l'ordre inverse de leur création. */
static void release_engine(void)
{
    ft_render_webgpu_lens_destroy();
    ft_render_webgpu_post_destroy();
    ft_render_webgpu_sprites_destroy();
    ft_render_webgpu_scene_destroy();
    release_image_texture();
    if (s_sampler != NULL) {
        wgpuSamplerRelease(s_sampler);
        s_sampler = NULL;
    }
    if (s_pipeline != NULL) {
        wgpuRenderPipelineRelease(s_pipeline);
        s_pipeline = NULL;
    }
    if (s_smooth_pipeline != NULL) {
        wgpuRenderPipelineRelease(s_smooth_pipeline);
        s_smooth_pipeline = NULL;
    }
    if (s_smooth_overlay_pipeline != NULL) {
        wgpuRenderPipelineRelease(s_smooth_overlay_pipeline);
        s_smooth_overlay_pipeline = NULL;
    }
    if (s_overlay_pipeline != NULL) {
        wgpuRenderPipelineRelease(s_overlay_pipeline);
        s_overlay_pipeline = NULL;
    }
    if (s_bind_group_layout != NULL) {
        wgpuBindGroupLayoutRelease(s_bind_group_layout);
        s_bind_group_layout = NULL;
    }
    if (s_surface != NULL) {
        if (s_surface_width != 0) {
            wgpuSurfaceUnconfigure(s_surface);
        }
        wgpuSurfaceRelease(s_surface);
        s_surface = NULL;
    }
    if (s_queue != NULL) {
        wgpuQueueRelease(s_queue);
        s_queue = NULL;
    }
    if (s_device != NULL) {
        wgpuDeviceRelease(s_device);
        s_device = NULL;
    }
    if (s_adapter != NULL) {
        wgpuAdapterRelease(s_adapter);
        s_adapter = NULL;
    }
    if (s_instance != NULL) {
        wgpuInstanceRelease(s_instance);
        s_instance = NULL;
    }
    s_surface_width = 0;
    s_surface_height = 0;
    s_window = NULL;
}

/** Préparation du moteur (docs/FAST_START_PLAN.md) : avancement de 0 à 100, à chaque partie de
 *  build_engine, selon les temps mesurés (carte et shaders de la scène pèsent le plus). */
static SDL_AtomicInt s_prepare_progress;

/**
 * @brief Construit le moteur : instance (Direct3D 12 ou Vulkan), surface de la fenêtre (configurée
 *        seulement à la première image), carte, périphérique, pipelines et shaders. N'appelle que
 *        WebGPU et des lectures de SDL : peut tourner sur un autre fil que celui de la fenêtre.
 * @param window Fenêtre du jeu.
 * @param is_vsync_enabled Non nul : présentation calée sur le balayage.
 * @return 1 en cas de succès, 0 sinon (tout est alors libéré).
 */
static int build_engine(SDL_Window *window, int is_vsync_enabled)
{
    /* Statique : wgpu-native exige l'alignement sur 8 octets, que la pile 32 bits ne garantit pas. */
    static WGPUInstanceExtras extras;
    WGPUInstanceDescriptor instance_descriptor = WGPU_INSTANCE_DESCRIPTOR_INIT;
    WGPURequestAdapterOptions adapter_options = WGPU_REQUEST_ADAPTER_OPTIONS_INIT;
    WGPURequestAdapterCallbackInfo adapter_callback = WGPU_REQUEST_ADAPTER_CALLBACK_INFO_INIT;
    WGPUDeviceDescriptor device_descriptor = WGPU_DEVICE_DESCRIPTOR_INIT;
    WGPURequestDeviceCallbackInfo device_callback = WGPU_REQUEST_DEVICE_CALLBACK_INFO_INIT;

    Uint64 times[10];
    int step = 0;

    times[step++] = SDL_GetTicksNS();
    s_window = window;
    s_present_mode = is_vsync_enabled ? WGPUPresentMode_Fifo : WGPUPresentMode_Immediate;
    SDL_zero(extras);
    /* Dorsal choisi dans le menu, parmi ceux de la plateforme (ft_render_engine_at) : Direct3D 12
     * et Vulkan sous Windows 64 bits, Vulkan seul en 32 bits (wgpu-native 29 n'y crée pas de
     * pipeline Direct3D 12 : E_INVALIDARG, avec FXC comme avec DXC) et sous Android. */
    extras.chain.sType = (WGPUSType)WGPUSType_InstanceExtras;
    switch (s_backend_kind) {
    case FT_RENDER_ENGINE_DIRECT3D: extras.backends = WGPUInstanceBackend_DX12; break;
    case FT_RENDER_ENGINE_METAL: extras.backends = WGPUInstanceBackend_Metal; break;
    default: extras.backends = WGPUInstanceBackend_Vulkan; break;
    }
    /* Shaders de Direct3D 12 compilés par DXC quand dxcompiler.dll est à côté de l'exe : FXC, le
     * compilateur par défaut, mettait une dizaine de secondes sur ceux de la scène au lancement. */
    {
        static char dxc_path[1024];
        const char *base = SDL_GetBasePath();

        dxc_path[0] = '\0';
        if (base != NULL) {
            SDL_snprintf(dxc_path, sizeof(dxc_path), "%sdxcompiler.dll", base);
        }
        if (dxc_path[0] != '\0' && SDL_GetPathInfo(dxc_path, NULL)) {
            extras.dx12ShaderCompiler = WGPUDx12Compiler_Dxc;
            extras.dxcPath.data = dxc_path;
            extras.dxcPath.length = SDL_strlen(dxc_path);
        } else {
            extras.dx12ShaderCompiler = WGPUDx12Compiler_Fxc;
        }
    }
    instance_descriptor.nextInChain = &extras.chain;
    wgpuSetLogCallback(on_log, NULL);
    wgpuSetLogLevel(SDL_getenv("FT_WGPU_LOG") != NULL ? WGPULogLevel_Debug : WGPULogLevel_Warn);
    s_instance = wgpuCreateInstance(&instance_descriptor);
    if (s_instance == NULL) {
        return 0;
    }
    times[step++] = SDL_GetTicksNS();
    SDL_SetAtomicInt(&s_prepare_progress, 15);
#if defined(SDL_PLATFORM_LINUX) && !defined(SDL_PLATFORM_ANDROID)
    /* Linux (consoles portables sans Vulkan, docs/LINUX_HANDHELD_PLAN.md) : sans aucune carte du
     * dorsal, wgpu-native arrête le programme en créant la surface au lieu de rendre une erreur ;
     * on regarde d'abord s'il y a une carte, et le jeu se replie sinon sur le moteur logiciel. */
    {
        WGPUInstanceEnumerateAdapterOptions enumerate_options = { NULL, extras.backends };

        if (wgpuInstanceEnumerateAdapters(s_instance, &enumerate_options, NULL) == 0) {
            SDL_Log("WebGPU : aucune carte Vulkan");
            release_engine();
            return 0;
        }
    }
#endif
    s_surface = create_window_surface(window);
    if (s_surface == NULL) {
        release_engine();
        return 0;
    }

    /* wgpu-native répond aux demandes pendant l'appel (rappels « AllowSpontaneous »). */
    adapter_options.compatibleSurface = s_surface;
    adapter_options.powerPreference = WGPUPowerPreference_HighPerformance;
    /* FT_WEBGPU_SOFTWARE : carte graphique logicielle (WARP sous Windows), pour essayer un tracé qui
     * risque de bloquer la vraie carte et l'écran avec elle. */
    adapter_options.forceFallbackAdapter = SDL_getenv("FT_WEBGPU_SOFTWARE") != NULL;
    adapter_callback.mode = WGPUCallbackMode_AllowSpontaneous;
    adapter_callback.callback = on_adapter;
    adapter_callback.userdata1 = &s_adapter;
    times[step++] = SDL_GetTicksNS();
    wgpuInstanceRequestAdapter(s_instance, &adapter_options, adapter_callback);
    wgpuInstanceProcessEvents(s_instance);
    if (s_adapter == NULL) {
        release_engine();
        return 0;
    }
    {
        WGPUAdapterInfo info = WGPU_ADAPTER_INFO_INIT;

        if (wgpuAdapterGetInfo(s_adapter, &info) == WGPUStatus_Success) {
            SDL_Log("WebGPU : carte %.*s", (int)info.device.length, info.device.data);
            wgpuAdapterInfoFreeMembers(info);
        }
    }

    /* Textures compressées BC, si la carte les lit : pages des packs de textures (ft_render_webgpu_compress.h). */
    if (wgpuAdapterHasFeature(s_adapter, WGPUFeatureName_TextureCompressionBC)) {
        static const WGPUFeatureName k_features[] = { WGPUFeatureName_TextureCompressionBC };

        device_descriptor.requiredFeatureCount = 1;
        device_descriptor.requiredFeatures = k_features;
    }
    device_descriptor.uncapturedErrorCallbackInfo.callback = on_device_error;
    device_callback.mode = WGPUCallbackMode_AllowSpontaneous;
    device_callback.callback = on_device;
    device_callback.userdata1 = &s_device;
    times[step++] = SDL_GetTicksNS();
    SDL_SetAtomicInt(&s_prepare_progress, 35);
    wgpuAdapterRequestDevice(s_adapter, &device_descriptor, device_callback);
    wgpuInstanceProcessEvents(s_instance);
    if (s_device == NULL) {
        release_engine();
        return 0;
    }
    s_queue = wgpuDeviceGetQueue(s_device);
    times[step++] = SDL_GetTicksNS();
    SDL_SetAtomicInt(&s_prepare_progress, 40);
    if (!choose_surface_format() || !create_pipeline()) {
        release_engine();
        return 0;
    }
    times[step++] = SDL_GetTicksNS();
    SDL_SetAtomicInt(&s_prepare_progress, 43);
    if (!ft_render_webgpu_scene_create(s_device, s_queue, s_surface_format)) {
        release_engine();
        return 0;
    }
    times[step++] = SDL_GetTicksNS();
    SDL_SetAtomicInt(&s_prepare_progress, 85);
    if (!ft_render_webgpu_sprites_create(s_device, s_queue, s_surface_format)) {
        release_engine();
        return 0;
    }
    times[step++] = SDL_GetTicksNS();
    SDL_SetAtomicInt(&s_prepare_progress, 87);
    if (!ft_render_webgpu_post_create(s_device, s_queue, s_surface_format) ||
        !ft_render_webgpu_lens_create(s_device, s_queue, s_surface_format)) {
        release_engine();
        return 0;
    }
    times[step++] = SDL_GetTicksNS();
    SDL_SetAtomicInt(&s_prepare_progress, 100);
    SDL_Log("Moteur 3D prêt (ms) : instance %.0f, surface %.0f, carte %.0f, périphérique %.0f, image %.0f, "
            "scène %.0f, sprites %.0f, effets %.0f, total %.0f",
            (times[1] - times[0]) / 1e6, (times[2] - times[1]) / 1e6, (times[3] - times[2]) / 1e6,
            (times[4] - times[3]) / 1e6, (times[5] - times[4]) / 1e6, (times[6] - times[5]) / 1e6,
            (times[7] - times[6]) / 1e6, (times[8] - times[7]) / 1e6, (times[8] - times[0]) / 1e6);
    return 1;
}

/** Préparation sur un autre fil (ft_render_webgpu_begin_prepare) : fil, fenêtre, présentation, et
 *  étape (FtRenderWebgpuPrepare). */
static SDL_Thread *s_prepare_thread;
static SDL_Window *s_prepare_window;
static int s_prepare_vsync;
static SDL_AtomicInt s_prepare_state;

/**
 * @brief Fil de préparation : construit le moteur.
 * @param data Inutilisé.
 * @return 0.
 */
static int SDLCALL prepare_thread(void *data)
{
    (void)data;
    SDL_SetAtomicInt(&s_prepare_state, build_engine(s_prepare_window, s_prepare_vsync) ? FT_RENDER_WEBGPU_PREPARE_READY
                                                                                          : FT_RENDER_WEBGPU_PREPARE_FAILED);
    return 0;
}

/** @brief Attend la fin du fil de préparation, s'il tourne encore. */
static void wait_prepare_thread(void)
{
    if (s_prepare_thread != NULL) {
        SDL_WaitThread(s_prepare_thread, NULL);
        s_prepare_thread = NULL;
    }
}

/** @brief Commence la préparation du moteur sur un autre fil (voir ft_render_webgpu.h). */
int ft_render_webgpu_begin_prepare(SDL_Window *window, int is_vsync_enabled)
{
    if (s_prepare_thread != NULL || s_device != NULL) {
        return 0;
    }
    s_prepare_window = window;
    s_prepare_vsync = is_vsync_enabled;
    SDL_SetAtomicInt(&s_prepare_progress, 0);
    SDL_SetAtomicInt(&s_prepare_state, FT_RENDER_WEBGPU_PREPARE_RUNNING);
    s_prepare_thread = SDL_CreateThread(prepare_thread, "ft_render_prepare", NULL);
    if (s_prepare_thread == NULL) {
        SDL_SetAtomicInt(&s_prepare_state, FT_RENDER_WEBGPU_PREPARE_NONE);
        return 0;
    }
    return 1;
}

/** @brief Étape de la préparation (voir ft_render_webgpu.h). */
FtRenderWebgpuPrepare ft_render_webgpu_prepare_state(int *percent)
{
    if (percent != NULL) {
        *percent = SDL_GetAtomicInt(&s_prepare_progress);
    }
    return (FtRenderWebgpuPrepare)SDL_GetAtomicInt(&s_prepare_state);
}

/**
 * @brief Crée le moteur ; s'il a été préparé pour cette fenêtre, la préparation est reprise (attendue
 *        si elle tourne encore) au lieu de tout refaire.
 * @param window Fenêtre du jeu.
 * @param is_vsync_enabled Non nul : présentation calée sur le balayage.
 * @return 1 en cas de succès, 0 sinon.
 */
static int create_engine(SDL_Window *window, int is_vsync_enabled)
{
    FtRenderWebgpuPrepare state = (FtRenderWebgpuPrepare)SDL_GetAtomicInt(&s_prepare_state);

    if (state == FT_RENDER_WEBGPU_PREPARE_RUNNING || state == FT_RENDER_WEBGPU_PREPARE_READY ||
        state == FT_RENDER_WEBGPU_PREPARE_FAILED) {
        wait_prepare_thread();
        state = (FtRenderWebgpuPrepare)SDL_GetAtomicInt(&s_prepare_state);
        SDL_SetAtomicInt(&s_prepare_state, FT_RENDER_WEBGPU_PREPARE_NONE);
        if (state == FT_RENDER_WEBGPU_PREPARE_READY && s_window == window) {
            s_present_mode = is_vsync_enabled ? WGPUPresentMode_Fifo : WGPUPresentMode_Immediate;
            return 1;
        }
        release_engine();
    }
    return build_engine(window, is_vsync_enabled);
}

/** @brief Libère le moteur, après la préparation qui tournerait encore. */
static void destroy_engine(void)
{
    wait_prepare_thread();
    SDL_SetAtomicInt(&s_prepare_state, FT_RENDER_WEBGPU_PREPARE_NONE);
    release_engine();
}

/** Source des captures d'écran (harnais) : dit si l'image en cours est à capturer ; NULL : aucune. */
static int (*s_is_capture_frame)(void);
/** Horloge notée avec chaque capture (frames.txt), ou NULL. */
static long (*s_capture_clock)(void);

/**
 * @brief Choisit le dorsal de la carte graphique du prochain create_engine.
 * @param engine_kind FT_RENDER_ENGINE_DIRECT3D, FT_RENDER_ENGINE_VULKAN ou FT_RENDER_ENGINE_METAL.
 */
void ft_render_webgpu_set_backend(int engine_kind)
{
    s_backend_kind = engine_kind;
}

/** @brief Source des captures d'écran (voir ft_render_webgpu.h). */
void ft_render_webgpu_set_capture_source(int (*is_capture_frame)(void), long (*clock_ms)(void))
{
    s_is_capture_frame = is_capture_frame;
    s_capture_clock = clock_ms;
}

/**
 * @brief Crée une texture BGRA de la taille de l'image (mots 0xAARRGGBB en mémoire) et sa liaison.
 * @param width Largeur.
 * @param height Hauteur.
 * @param texture Reçoit la texture.
 * @param bind_group Reçoit la liaison.
 * @return 1, ou 0 en cas d'échec.
 */
static int create_layer(int width, int height, WGPUTexture *texture, WGPUBindGroup *bind_group)
{
    WGPUTextureDescriptor descriptor = WGPU_TEXTURE_DESCRIPTOR_INIT;
    WGPUTextureView view;
    WGPUBindGroupEntry entries[2] = { WGPU_BIND_GROUP_ENTRY_INIT, WGPU_BIND_GROUP_ENTRY_INIT };
    WGPUBindGroupDescriptor group_descriptor = WGPU_BIND_GROUP_DESCRIPTOR_INIT;

    descriptor.usage = WGPUTextureUsage_TextureBinding | WGPUTextureUsage_CopyDst;
    descriptor.dimension = WGPUTextureDimension_2D;
    descriptor.size.width = (uint32_t)width;
    descriptor.size.height = (uint32_t)height;
    descriptor.size.depthOrArrayLayers = 1;
    descriptor.format = WGPUTextureFormat_BGRA8Unorm;
    *texture = wgpuDeviceCreateTexture(s_device, &descriptor);
    if (*texture == NULL) {
        return 0;
    }
    view = wgpuTextureCreateView(*texture, NULL);
    entries[0].binding = 0;
    entries[0].textureView = view;
    entries[1].binding = 1;
    entries[1].sampler = s_sampler;
    group_descriptor.layout = s_bind_group_layout;
    group_descriptor.entryCount = 2;
    group_descriptor.entries = entries;
    *bind_group = wgpuDeviceCreateBindGroup(s_device, &group_descriptor);
    wgpuTextureViewRelease(view);
    return *bind_group != NULL;
}

/**
 * @brief Recrée les textures de l'image et du calque d'interface à la taille de l'image du jeu.
 * @param width Largeur de l'image.
 * @param height Hauteur de l'image.
 * @return 1, ou 0 si une texture ne se crée pas.
 */
static int set_image_size(int width, int height)
{
    release_image_texture();
    if (!create_layer(width, height, &s_image_texture, &s_bind_group) ||
        !create_layer(width, height, &s_overlay_texture, &s_overlay_bind_group)) {
        return 0;
    }
    s_image_width = width;
    s_image_height = height;
    s_overlay_width = width;
    return 1;
}

/**
 * @brief Envoie une image à une texture de même taille.
 * @param texture Texture BGRA (create_layer).
 * @param pixels Image, width × height mots 0xAARRGGBB, ligne après ligne.
 * @param width Largeur en pixels.
 * @param height Hauteur en pixels.
 */
static void write_texture(WGPUTexture texture, const uint32_t *pixels, int width, int height)
{
    WGPUTexelCopyTextureInfo destination = WGPU_TEXEL_COPY_TEXTURE_INFO_INIT;
    WGPUTexelCopyBufferLayout layout = WGPU_TEXEL_COPY_BUFFER_LAYOUT_INIT;
    WGPUExtent3D size = WGPU_EXTENT_3D_INIT;

    destination.texture = texture;
    layout.bytesPerRow = (uint32_t)width * 4u;
    layout.rowsPerImage = (uint32_t)height;
    size.width = (uint32_t)width;
    size.height = (uint32_t)height;
    size.depthOrArrayLayers = 1;
    wgpuQueueWriteTexture(s_queue, &destination, pixels, (size_t)width * (size_t)height * 4u, &layout, &size);
}

/**
 * @brief Envoie une image de la hauteur de l'image du jeu à une texture (image, calque d'interface).
 * @param texture Texture BGRA (create_layer).
 * @param pixels Image, width × hauteur de l'image du jeu mots 0xAARRGGBB.
 * @param width Largeur en pixels.
 */
static void write_layer(WGPUTexture texture, const uint32_t *pixels, int width)
{
    write_texture(texture, pixels, width, s_image_height);
}

/**
 * @brief Pipeline de l'image du jeu ou du calque d'interface : lissé avec la ligne LISSAGE INTERFACE
 *        (docs/MENU_PLAN.md, étape 4), aux pixels francs sinon.
 * @param is_overlay Non nul pour le calque d'interface (mélange par l'alpha).
 * @return Le pipeline.
 */
static WGPURenderPipeline image_pipeline(int is_overlay)
{
    int is_smooth = ft_render_option_effective(FT_RENDER_OPTION_SMOOTH_INTERFACE) != 0;

    if (is_overlay) {
        return is_smooth ? s_smooth_overlay_pipeline : s_overlay_pipeline;
    }
    return is_smooth ? s_smooth_pipeline : s_pipeline;
}

/**
 * @brief Recopie une texture de la taille du jeu dans la zone 4:3 (passe gardant la surface).
 * @param encoder Encodeur de commandes.
 * @param view Image de la surface.
 * @param pipeline Pipeline de recopie.
 * @param bind_group Liaison de la texture.
 * @param area Zone d'affichage.
 */
static void draw_layer(WGPUCommandEncoder encoder, WGPUTextureView view, WGPURenderPipeline pipeline,
                       WGPUBindGroup bind_group, const FtRenderDisplayArea *area)
{
    WGPURenderPassColorAttachment attachment = WGPU_RENDER_PASS_COLOR_ATTACHMENT_INIT;
    WGPURenderPassDescriptor pass_descriptor = WGPU_RENDER_PASS_DESCRIPTOR_INIT;
    WGPURenderPassEncoder pass;

    attachment.view = view;
    attachment.loadOp = WGPULoadOp_Load;
    attachment.storeOp = WGPUStoreOp_Store;
    pass_descriptor.colorAttachmentCount = 1;
    pass_descriptor.colorAttachments = &attachment;
    pass = wgpuCommandEncoderBeginRenderPass(encoder, &pass_descriptor);
    wgpuRenderPassEncoderSetViewport(pass, area->x, area->y, area->width, area->height, 0.0f, 1.0f);
    wgpuRenderPassEncoderSetPipeline(pass, pipeline);
    wgpuRenderPassEncoderSetBindGroup(pass, 0, bind_group, 0, NULL);
    wgpuRenderPassEncoderDraw(pass, 3, 1, 0, 0);
    wgpuRenderPassEncoderEnd(pass);
    wgpuRenderPassEncoderRelease(pass);
}

/**
 * @brief Rappel de la lecture d'un tampon : note la fin.
 * @param status Résultat de la lecture.
 * @param message Message d'erreur éventuel.
 * @param userdata1 Reçoit la fin (int *).
 * @param userdata2 Ignoré.
 */
static void on_buffer_mapped(WGPUMapAsyncStatus status, WGPUStringView message, void *userdata1, void *userdata2)
{
    (void)message;
    (void)userdata2;
    *(int *)userdata1 = status == WGPUMapAsyncStatus_Success ? 1 : -1;
}

/**
 * @brief Écrit une image BMP 24 bits (lignes de bas en haut) depuis des mots 0xAARRGGBB.
 * @param path Chemin du fichier.
 * @param pixels Pixels.
 * @param width Largeur.
 * @param height Hauteur.
 */
static void write_bmp(const char *path, const uint32_t *pixels, int width, int height)
{
    SDL_IOStream *file = SDL_IOFromFile(path, "wb");
    uint8_t header[54];
    uint32_t row_bytes = (uint32_t)((width * 3 + 3) & ~3);
    uint32_t file_size = 54u + row_bytes * (uint32_t)height;
    uint8_t *row;
    int y;
    int x;

    if (file == NULL) {
        return;
    }
    SDL_zeroa(header);
    header[0] = 'B';
    header[1] = 'M';
    SDL_memcpy(header + 2, &file_size, 4);
    header[10] = 54;
    header[14] = 40;
    SDL_memcpy(header + 18, &width, 4);
    SDL_memcpy(header + 22, &height, 4);
    header[26] = 1;
    header[28] = 24;
    SDL_WriteIO(file, header, sizeof(header));
    row = (uint8_t *)SDL_calloc(row_bytes, 1);
    for (y = height - 1; row != NULL && y >= 0; --y) {
        for (x = 0; x < width; ++x) {
            uint32_t color = pixels[y * width + x];

            row[x * 3 + 0] = (uint8_t)color;
            row[x * 3 + 1] = (uint8_t)(color >> 8);
            row[x * 3 + 2] = (uint8_t)(color >> 16);
        }
        SDL_WriteIO(file, row, row_bytes);
    }
    SDL_free(row);
    SDL_CloseIO(file);
}

/**
 * @brief Mesure de l'écart avec le moteur logiciel (FT_RENDER_COMPARE=dossier) : l'image est aussi tracée
 *        hors écran à la taille de l'image du jeu (image, scène 3D, calque d'interface), relue et comparée
 *        pixel à pixel à l'image du moteur logiciel. Une ligne par image mesurée dans dossier/compare.txt :
 *        numéro, écart moyen par composante (0 à 255), part des pixels dont une composante s'écarte de plus
 *        de 48 ; une paire d'images BMP toutes les 5 mesures.
 * @param pixels Image du moteur logiciel (index de couleur).
 * @param palette Palette, 256 mots 0xAARRGGBB.
 * @param frame Numéro de l'image.
 */
static void compare_with_software(const uint32_t *pixels, const uint32_t *palette, unsigned long frame)
{
    const char *directory = SDL_getenv("FT_RENDER_COMPARE");
    WGPUTextureDescriptor descriptor = WGPU_TEXTURE_DESCRIPTOR_INIT;
    WGPUBufferDescriptor buffer_descriptor = WGPU_BUFFER_DESCRIPTOR_INIT;
    WGPUTexelCopyTextureInfo source = WGPU_TEXEL_COPY_TEXTURE_INFO_INIT;
    WGPUTexelCopyBufferInfo destination = WGPU_TEXEL_COPY_BUFFER_INFO_INIT;
    WGPUExtent3D size = WGPU_EXTENT_3D_INIT;
    WGPUBufferMapCallbackInfo map_callback = WGPU_BUFFER_MAP_CALLBACK_INFO_INIT;
    WGPURenderPassColorAttachment attachment = WGPU_RENDER_PASS_COLOR_ATTACHMENT_INIT;
    WGPURenderPassDescriptor pass_descriptor = WGPU_RENDER_PASS_DESCRIPTOR_INIT;
    FtRenderDisplayArea area;
    WGPUTexture texture;
    WGPUTextureView view;
    WGPUBuffer buffer;
    WGPUCommandEncoder encoder;
    WGPURenderPassEncoder pass;
    WGPUCommandBuffer commands;
    size_t byte_count = (size_t)s_image_width * (size_t)s_image_height * 4u;
    int is_mapped = 0;
    static unsigned long s_compare_count;

    if (directory == NULL) {
        return;
    }
    descriptor.usage = WGPUTextureUsage_RenderAttachment | WGPUTextureUsage_CopySrc;
    descriptor.dimension = WGPUTextureDimension_2D;
    descriptor.size.width = (uint32_t)s_image_width;
    descriptor.size.height = (uint32_t)s_image_height;
    descriptor.size.depthOrArrayLayers = 1;
    descriptor.format = s_surface_format;
    texture = wgpuDeviceCreateTexture(s_device, &descriptor);
    view = wgpuTextureCreateView(texture, NULL);
    buffer_descriptor.size = byte_count;
    buffer_descriptor.usage = WGPUBufferUsage_CopyDst | WGPUBufferUsage_MapRead;
    buffer = wgpuDeviceCreateBuffer(s_device, &buffer_descriptor);

    area.x = 0.0f;
    area.y = 0.0f;
    area.width = (float)s_image_width;
    area.height = (float)s_image_height;
    area.image_width = s_image_width;
    area.image_height = s_image_height;
    area.wide_x = area.x;
    area.wide_width = area.width;
    encoder = wgpuDeviceCreateCommandEncoder(s_device, NULL);
    attachment.view = view;
    attachment.loadOp = WGPULoadOp_Clear;
    attachment.storeOp = WGPUStoreOp_Store;
    attachment.clearValue.a = 1.0;
    pass_descriptor.colorAttachmentCount = 1;
    pass_descriptor.colorAttachments = &attachment;
    pass = wgpuCommandEncoderBeginRenderPass(encoder, &pass_descriptor);
    wgpuRenderPassEncoderEnd(pass);
    wgpuRenderPassEncoderRelease(pass);
    draw_layer(encoder, view, image_pipeline(0), s_bind_group, &area);
    ft_render_webgpu_scene_prepare(s_image_width, s_image_height, &area, &area, palette);
    ft_render_webgpu_scene_draw(encoder, view, NULL, 1, 0);
    draw_layer(encoder, view, image_pipeline(1), s_overlay_bind_group, &area);
    ft_render_webgpu_sprites_draw(encoder, view, s_image_width, s_image_height, &area, palette, s_image_width);
    ft_render_webgpu_scene_draw(encoder, view, NULL, 0, 0);
    source.texture = texture;
    destination.buffer = buffer;
    destination.layout.bytesPerRow = (uint32_t)s_image_width * 4u;
    destination.layout.rowsPerImage = (uint32_t)s_image_height;
    size.width = (uint32_t)s_image_width;
    size.height = (uint32_t)s_image_height;
    size.depthOrArrayLayers = 1;
    wgpuCommandEncoderCopyTextureToBuffer(encoder, &source, &destination, &size);
    commands = wgpuCommandEncoderFinish(encoder, NULL);
    wgpuQueueSubmit(s_queue, 1, &commands);
    wgpuCommandBufferRelease(commands);
    wgpuCommandEncoderRelease(encoder);

    map_callback.mode = WGPUCallbackMode_AllowSpontaneous;
    map_callback.callback = on_buffer_mapped;
    map_callback.userdata1 = &is_mapped;
    wgpuBufferMapAsync(buffer, WGPUMapMode_Read, 0, byte_count, map_callback);
    while (is_mapped == 0) {
        wgpuDevicePoll(s_device, 1, NULL);
    }
    if (is_mapped == 1) {
        const uint8_t *gpu = (const uint8_t *)wgpuBufferGetConstMappedRange(buffer, 0, byte_count);
        uint32_t *gpu_pixels = (uint32_t *)SDL_malloc(byte_count);
        int is_rgba = s_surface_format == WGPUTextureFormat_RGBA8Unorm;
        double total = 0.0;
        unsigned long far_pixels = 0;
        size_t count = (size_t)s_image_width * (size_t)s_image_height;
        size_t index;
        char path[512];
        SDL_IOStream *log;

        for (index = 0; gpu != NULL && gpu_pixels != NULL && index < count; ++index) {
            const uint8_t *pixel = gpu + index * 4;
            uint32_t red = is_rgba ? pixel[0] : pixel[2];
            uint32_t green = pixel[1];
            uint32_t blue = is_rgba ? pixel[2] : pixel[0];
            uint32_t reference = pixels[index];
            int dr = (int)red - (int)((reference >> 16) & 255u);
            int dg = (int)green - (int)((reference >> 8) & 255u);
            int db = (int)blue - (int)(reference & 255u);

            dr = dr < 0 ? -dr : dr;
            dg = dg < 0 ? -dg : dg;
            db = db < 0 ? -db : db;
            total += (double)(dr + dg + db) / 3.0;
            if (dr > 48 || dg > 48 || db > 48) {
                ++far_pixels;
            }
            gpu_pixels[index] = 0xff000000u | (red << 16) | (green << 8) | blue;
        }
        SDL_snprintf(path, sizeof(path), "%s/compare.txt", directory);
        log = SDL_IOFromFile(path, s_compare_count == 0 ? "w" : "a");
        if (log != NULL) {
            SDL_IOprintf(log, "image %lu écart_moyen %.2f pixels_écartés %.2f%%\n", frame,
                         total / (double)count, 100.0 * (double)far_pixels / (double)count);
            SDL_CloseIO(log);
        }
        if (gpu_pixels != NULL && s_compare_count % 5 == 0) {
            SDL_snprintf(path, sizeof(path), "%s/image_%05lu_gpu.bmp", directory, frame);
            write_bmp(path, gpu_pixels, s_image_width, s_image_height);
            SDL_snprintf(path, sizeof(path), "%s/image_%05lu_logiciel.bmp", directory, frame);
            write_bmp(path, pixels, s_image_width, s_image_height);
        }
        ++s_compare_count;
        SDL_free(gpu_pixels);
        wgpuBufferUnmap(buffer);
    }
    wgpuBufferRelease(buffer);
    wgpuTextureViewRelease(view);
    wgpuTextureRelease(texture);
}

/**
 * @brief Outil de mesure (FT_RENDER_SCREENSHOT=dossier, FT_RENDER_SCREENSHOT_EVERY=n, 50 par défaut) : une
 *        image affichée sur n, telle qu'à l'écran (taille de la fenêtre), écrite en BMP
 *        (dossier/screen_<numéro>.bmp). Avec le harnais, l'heure de son horloge est notée pour chaque image
 *        dans dossier/frames.txt ; sans FT_RENDER_SCREENSHOT_EVERY, seules les images demandées par le
 *        scénario sont prises.
 * @param texture Texture de la surface.
 * @param frame Numéro de l'image.
 */
static void capture_surface(WGPUTexture texture, unsigned long frame)
{
    const char *directory = SDL_getenv("FT_RENDER_SCREENSHOT");
    const char *every_text = SDL_getenv("FT_RENDER_SCREENSHOT_EVERY");
    unsigned long every = every_text != NULL ? SDL_strtoul(every_text, NULL, 10) : 50ul;
    WGPUBufferDescriptor buffer_descriptor = WGPU_BUFFER_DESCRIPTOR_INIT;
    WGPUTexelCopyTextureInfo source = WGPU_TEXEL_COPY_TEXTURE_INFO_INIT;
    WGPUTexelCopyBufferInfo destination = WGPU_TEXEL_COPY_BUFFER_INFO_INIT;
    WGPUExtent3D size = WGPU_EXTENT_3D_INIT;
    WGPUBufferMapCallbackInfo map_callback = WGPU_BUFFER_MAP_CALLBACK_INFO_INIT;
    WGPUCommandEncoder encoder;
    WGPUCommandBuffer commands;
    WGPUBuffer buffer;
    uint32_t row_bytes = ((uint32_t)s_surface_width * 4u + 255u) & ~255u;
    size_t byte_count = (size_t)row_bytes * (size_t)s_surface_height;
    int is_mapped = 0;

    /* Avec une source d'images (harnais), sans FT_RENDER_SCREENSHOT_EVERY : les images qu'elle demande. */
    if (every_text == NULL && s_is_capture_frame != NULL) {
        if (directory == NULL || !s_is_capture_frame()) {
            return;
        }
    } else if (directory == NULL || every == 0 || frame % every != 0) {
        return;
    }
    buffer_descriptor.size = byte_count;
    buffer_descriptor.usage = WGPUBufferUsage_CopyDst | WGPUBufferUsage_MapRead;
    buffer = wgpuDeviceCreateBuffer(s_device, &buffer_descriptor);
    encoder = wgpuDeviceCreateCommandEncoder(s_device, NULL);
    source.texture = texture;
    destination.buffer = buffer;
    destination.layout.bytesPerRow = row_bytes;
    destination.layout.rowsPerImage = (uint32_t)s_surface_height;
    size.width = (uint32_t)s_surface_width;
    size.height = (uint32_t)s_surface_height;
    size.depthOrArrayLayers = 1;
    wgpuCommandEncoderCopyTextureToBuffer(encoder, &source, &destination, &size);
    commands = wgpuCommandEncoderFinish(encoder, NULL);
    wgpuQueueSubmit(s_queue, 1, &commands);
    wgpuCommandBufferRelease(commands);
    wgpuCommandEncoderRelease(encoder);
    map_callback.mode = WGPUCallbackMode_AllowSpontaneous;
    map_callback.callback = on_buffer_mapped;
    map_callback.userdata1 = &is_mapped;
    wgpuBufferMapAsync(buffer, WGPUMapMode_Read, 0, byte_count, map_callback);
    while (is_mapped == 0) {
        wgpuDevicePoll(s_device, 1, NULL);
    }
    if (is_mapped == 1) {
        const uint8_t *gpu = (const uint8_t *)wgpuBufferGetConstMappedRange(buffer, 0, byte_count);
        uint32_t *pixels = (uint32_t *)SDL_malloc((size_t)s_surface_width * (size_t)s_surface_height * 4u);
        int is_rgba = s_surface_format == WGPUTextureFormat_RGBA8Unorm;
        int x;
        int y;
        char path[512];

        for (y = 0; gpu != NULL && pixels != NULL && y < s_surface_height; ++y) {
            for (x = 0; x < s_surface_width; ++x) {
                const uint8_t *pixel = gpu + (size_t)y * row_bytes + (size_t)x * 4u;
                uint32_t red = is_rgba ? pixel[0] : pixel[2];
                uint32_t blue = is_rgba ? pixel[2] : pixel[0];

                pixels[(size_t)y * (size_t)s_surface_width + (size_t)x] =
                    0xff000000u | (red << 16) | ((uint32_t)pixel[1] << 8) | blue;
            }
        }
        if (pixels != NULL) {
            SDL_snprintf(path, sizeof(path), "%s/screen_%06lu.bmp", directory, frame);
            write_bmp(path, pixels, s_surface_width, s_surface_height);
            if (s_capture_clock != NULL) {
                SDL_IOStream *log;

                SDL_snprintf(path, sizeof(path), "%s/frames.txt", directory);
                log = SDL_IOFromFile(path, "ab");
                if (log != NULL) {
                    SDL_IOprintf(log, "%06lu %ld\n", frame, s_capture_clock());
                    SDL_CloseIO(log);
                }
            }
        }
        SDL_free(pixels);
        wgpuBufferUnmap(buffer);
    }
    wgpuBufferRelease(buffer);
}

/**
 * @brief Zone d'affichage réduite ou agrandie selon la taille de l'image du jeu à l'écran
 *        (ft_render_set_image_scale : menus à la taille qu'ils auraient dans la résolution du jeu, ou
 *        plus grands), autour de son point fixe (ft_render_set_image_anchor) ; agrandie, elle déborde
 *        de l'écran.
 * @param area Zone d'affichage pleine.
 * @return La zone réduite ou agrandie.
 */
static FtRenderDisplayArea scaled_area(const FtRenderDisplayArea *area)
{
    FtRenderDisplayArea scaled = *area;
    double scale_x;
    double scale_y;

    ft_render_get_image_scale(&scale_x, &scale_y);
    scaled.width = (float)(area->width * scale_x);
    scaled.height = (float)(area->height * scale_y);
    scaled.x = area->x + (area->width - scaled.width) / 2.0f;
    scaled.y = area->y + (area->height - scaled.height) * (float)ft_render_get_image_anchor();
    scaled.wide_width = (float)(area->wide_width * scale_x);
    scaled.wide_x = area->wide_x + (area->wide_width - scaled.wide_width) / 2.0f;
    return scaled;
}

/**
 * @brief Affiche l'image du jeu dans la zone 4:3 ; avec un calque d'interface (scène 3D
 * demandée), la scène 3D par-dessus dans les vues de course, puis le calque et les sprites de
 * l'interface, puis les autres vues 3D (voitures de l'aperçu des menus), posées sur l'interface ;
 * enfin le calque d'effet, sur tout.
 * @param pixels Image du jeu en couleurs vraies (0xAARRGGBB), largeur × hauteur de l'image.
 * @param palette Les 256 couleurs courantes (0xAARRGGBB).
 * @param overlay Calque d'interface à poser sur la scène 3D, ou NULL.
 * @param overlay_width Largeur du calque d'interface (plus grande que l'image en écran large).
 * @param effect Calque d'effet posé en dernier sur toute la zone d'affichage, ou NULL.
 * @param effect_width Largeur du calque d'effet.
 * @param effect_height Hauteur du calque d'effet.
 */
static void present(const uint32_t *pixels, const uint32_t *palette, const uint32_t *overlay, int overlay_width,
                    const uint32_t *effect, int effect_width, int effect_height)
{
    WGPUTextureView scene_view;
    WGPUTextureView multisampled_view;
    int sharpness;
    int antialiasing;
    int is_reflecting;
    int is_16bit;
    int is_lit;
    int has_positions;
    FtRenderDisplayArea interface_area;
    FtRenderDisplayArea image_area;
    FtRenderDisplayArea area;
    WGPUSurfaceTexture surface_texture = WGPU_SURFACE_TEXTURE_INIT;
    WGPURenderPassColorAttachment attachment = WGPU_RENDER_PASS_COLOR_ATTACHMENT_INIT;
    WGPURenderPassDescriptor pass_descriptor = WGPU_RENDER_PASS_DESCRIPTOR_INIT;
    WGPUTextureView view;
    WGPUCommandEncoder encoder;
    WGPURenderPassEncoder pass;
    WGPUCommandBuffer commands;
    int is_scene_drawn = overlay != NULL;
    static unsigned long s_frame_number;

    if (s_device == NULL || s_image_texture == NULL || !configure_surface()) {
        return;
    }
    write_layer(s_image_texture, pixels, s_image_width);
    if (is_scene_drawn) {
        /* Calque élargi en écran large : texture refaite à sa largeur. */
        if (overlay_width != s_overlay_width) {
            release_layer(&s_overlay_texture, &s_overlay_bind_group);
            if (!create_layer(overlay_width, s_image_height, &s_overlay_texture, &s_overlay_bind_group)) {
                s_overlay_width = 0;
                return;
            }
            s_overlay_width = overlay_width;
        }
        write_layer(s_overlay_texture, overlay, overlay_width);
    }
    if (effect != NULL) {
        if (effect_width != s_effect_width || effect_height != s_effect_height) {
            release_layer(&s_effect_texture, &s_effect_bind_group);
            s_effect_width = create_layer(effect_width, effect_height, &s_effect_texture, &s_effect_bind_group) ?
                effect_width : 0;
            s_effect_height = s_effect_width != 0 ? effect_height : 0;
        }
        if (s_effect_width == 0) {
            effect = NULL;
        } else {
            write_texture(s_effect_texture, effect, effect_width, effect_height);
        }
    }
    /* Mesure de l'écart avec le moteur logiciel, une image sur 50 (FT_RENDER_COMPARE). */
    ++s_frame_number;
    if (is_scene_drawn && overlay_width == s_image_width && s_frame_number % 50 == 0) {
        compare_with_software(pixels, palette, s_frame_number);
    }

    wgpuSurfaceGetCurrentTexture(s_surface, &surface_texture);
    if (surface_texture.status != WGPUSurfaceGetCurrentTextureStatus_SuccessOptimal &&
        surface_texture.status != WGPUSurfaceGetCurrentTextureStatus_SuccessSuboptimal) {
        /* Surface périmée (fenêtre changée) : elle sera reconfigurée à l'image suivante. */
        if (surface_texture.texture != NULL) {
            wgpuTextureRelease(surface_texture.texture);
        }
        s_surface_width = 0;
        return;
    }
    view = wgpuTextureCreateView(surface_texture.texture, NULL);

    /* Zone 4:3 sur toute la hauteur (ou toute la largeur), centrée : bandes noires autour. */
    area.width = (float)s_surface_width;
    area.height = (float)s_surface_height;
    if (area.width * (float)FT_RENDER_DISPLAY_HEIGHT > area.height * (float)FT_RENDER_DISPLAY_WIDTH) {
        area.width = area.height * (float)FT_RENDER_DISPLAY_WIDTH / (float)FT_RENDER_DISPLAY_HEIGHT;
    } else {
        area.height = area.width * (float)FT_RENDER_DISPLAY_HEIGHT / (float)FT_RENDER_DISPLAY_WIDTH;
    }
    area.x = ((float)s_surface_width - area.width) / 2.0f;
    area.y = ((float)s_surface_height - area.height) / 2.0f;
    area.image_width = s_image_width;
    area.image_height = s_image_height;
    /* Écran large (réglage « format ») : les vues de course prennent toute la largeur. */
    area.wide_x = area.x;
    area.wide_width = area.width;
    if (ft_render_get_wide_format() && (float)s_surface_width > area.width) {
        area.wide_x = 0.0f;
        area.wide_width = (float)s_surface_width;
    }

    encoder = wgpuDeviceCreateCommandEncoder(s_device, NULL);
    /* Netteté et anticrénelage (docs/GRAPHICS_PLAN.md, étapes 3 et 9) : l'image du jeu et la scène
     * sont tracées dans une texture intermédiaire, recopiée lissée ou plus nette sur la surface avant
     * l'interface. */
    scene_view = view;
    sharpness = is_scene_drawn ? ft_render_option_effective(FT_RENDER_OPTION_SHARPNESS) : 0;
    antialiasing = is_scene_drawn ? ft_render_option_effective(FT_RENDER_OPTION_ANTIALIASING) : 0;
    /* Reflets du décor sur l'eau et le sol mouillé (docs/MATERIALS_PLAN.md, étape 3). */
    is_reflecting = is_scene_drawn ? ft_render_option_effective(FT_RENDER_OPTION_REFLECTIONS) : 0;
    /* Couleurs 16 bits de la scène (docs/3DFX_PLAN.md). */
    is_16bit = is_scene_drawn ? ft_render_option_effective(FT_RENDER_OPTION_3DFX_COLORS) : 0;
    /* Halo, rayons et recoins (docs/ATMOSPHERE_PLAN.md) : passes sur l'image, les deux derniers avec les
     * positions de la scène. */
    is_lit = is_scene_drawn && ft_render_webgpu_light_is_enabled();
    has_positions = is_reflecting >= 2 || (is_lit && ft_render_webgpu_light_needs_positions());
    if (sharpness > 0 || antialiasing != FT_RENDER_ANTIALIASING_NONE || is_reflecting || is_16bit || is_lit ||
        (is_scene_drawn && ft_render_webgpu_lens_is_enabled())) {
        WGPUTextureView target = ft_render_webgpu_post_target(s_surface_width, s_surface_height);

        if (target != NULL) {
            scene_view = target;
        }
    }
    /* Fond noir (bandes), puis l'image du jeu. */
    attachment.view = scene_view;
    attachment.loadOp = WGPULoadOp_Clear;
    attachment.storeOp = WGPUStoreOp_Store;
    attachment.clearValue.a = 1.0;
    pass_descriptor.colorAttachmentCount = 1;
    pass_descriptor.colorAttachments = &attachment;
    pass = wgpuCommandEncoderBeginRenderPass(encoder, &pass_descriptor);
    wgpuRenderPassEncoderEnd(pass);
    wgpuRenderPassEncoderRelease(pass);
    /* Image du jeu : toute la zone 4:3, ou la place que les menus auraient dans la résolution du jeu
     * (ft_render_set_image_scale) ; les vues de course gardent toute la zone. */
    image_area = scaled_area(&area);
    draw_layer(encoder, scene_view, image_pipeline(0), s_bind_group, &image_area);
    if (is_scene_drawn) {
        uint64_t prepare_start = ft_render_count_start();

        ft_render_webgpu_scene_prepare(s_surface_width, s_surface_height, &area, &image_area, palette);
        ft_render_count_since(FT_RENDER_COUNTER_PREPARE_MS, prepare_start);
        /* MSAA : la scène est tracée sur une copie de l'image à quatre échantillons par pixel, puis
         * ramenée dans la texture intermédiaire. */
        multisampled_view = NULL;
        if (scene_view != view && antialiasing == FT_RENDER_ANTIALIASING_MSAA) {
            multisampled_view = ft_render_webgpu_post_multisampled(encoder);
        }
        if (multisampled_view != NULL) {
            ft_render_webgpu_scene_draw(encoder, multisampled_view, scene_view, 1, has_positions);
        } else {
            ft_render_webgpu_scene_draw(encoder, scene_view, NULL, 1, has_positions && scene_view != view);
        }
        if (scene_view != view) {
            /* Netteté : faible 0,5, moyenne 1. */
            ft_render_webgpu_post_apply(encoder, view, antialiasing == FT_RENDER_ANTIALIASING_FXAA,
                                        0.5f * (float)sharpness, is_reflecting, is_16bit);
            /* Météo sur la caméra (étape 10) : gouttes et flocons sur l'objectif, sous l'interface. */
            ft_render_webgpu_lens_draw(encoder, view, scene_view, s_surface_width, s_surface_height);
        }
        /* Interface : l'image élargie (écran large) couvre toute la place des vues élargies. */
        interface_area = image_area;
        if (overlay_width > s_image_width && image_area.wide_width > image_area.width) {
            interface_area.x = image_area.wide_x;
            interface_area.width = image_area.wide_width;
        }
        draw_layer(encoder, view, image_pipeline(1), s_overlay_bind_group, &interface_area);
        ft_render_webgpu_sprites_draw(encoder, view, s_surface_width, s_surface_height, &image_area, palette,
                                      interface_area.width > image_area.width ? overlay_width : s_image_width);
        /* Aperçus des voitures des menus, posés sur l'interface : avec l'anticrénelage, tracés à quatre
         * échantillons dans une texture transparente, puis posés bords adoucis. */
        {
            WGPUTextureView resolved = NULL;
            WGPUTextureView preview = antialiasing != FT_RENDER_ANTIALIASING_NONE && scene_view != view
                                          ? ft_render_webgpu_post_overlay_begin(encoder, &resolved)
                                          : NULL;

            if (preview != NULL) {
                ft_render_webgpu_scene_draw(encoder, preview, resolved, 0, 0);
                ft_render_webgpu_post_overlay_end(encoder, view);
            } else {
                ft_render_webgpu_scene_draw(encoder, view, NULL, 0, 0);
            }
        }
    }
    /* Effet : toute la zone 4:3, ou toute la largeur pour un calque plus large que 4:3. */
    if (effect != NULL) {
        interface_area = area;
        if ((float)effect_width * (float)FT_RENDER_DISPLAY_HEIGHT >
                (float)effect_height * (float)FT_RENDER_DISPLAY_WIDTH * 1.01f &&
            area.wide_width > area.width) {
            interface_area.x = area.wide_x;
            interface_area.width = area.wide_width;
        }
        draw_layer(encoder, view, s_overlay_pipeline, s_effect_bind_group, &interface_area);
    }
    commands = wgpuCommandEncoderFinish(encoder, NULL);
    wgpuQueueSubmit(s_queue, 1, &commands);
    wgpuCommandBufferRelease(commands);
    wgpuCommandEncoderRelease(encoder);
    capture_surface(surface_texture.texture, s_frame_number);
    wgpuSurfacePresent(s_surface);
    wgpuTextureViewRelease(view);
    wgpuTextureRelease(surface_texture.texture);
}

/**
 * @brief Oublie les copies tirées d'une zone libérée : scène 3D et sprites d'interface.
 * @param resource Numéro de la zone (ft_render_resources.h).
 */
static void forget_resource(int resource)
{
    ft_render_webgpu_scene_forget_resource(resource);
    ft_render_webgpu_sprites_forget_resource(resource);
}

const FtRenderEngine g_render_engine_webgpu = {
    "webgpu", create_engine, destroy_engine, set_image_size, present, forget_resource
};
