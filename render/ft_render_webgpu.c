/**
 * @file ft_render_webgpu.c
 * @brief Moteur d'affichage WebGPU (wgpu-native : Direct3D 12 sous Windows).
 *
 * Origine : la présentation de DirectDraw, FlipPrimaryDirectDrawSurfaceToBackBuffer (0x0045C5E0).
 * L'image du jeu, déjà en couleurs vraies, va dans une texture ; un triangle couvrant la zone 4:3
 * de la fenêtre la recopie, pixels francs. Même code sur toutes les plateformes : wgpu-native
 * choisit Direct3D 12, Vulkan ou Metal (Direct3D 12 imposé sous Windows).
 */
#include "render/ft_render_engine.h"
#include "render/ft_render.h"
#include "render/ft_render_webgpu_scene.h"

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
/** Texture de l'image du jeu. */
static WGPUTexture s_image_texture;
/** Groupe de liaison de la texture courante. */
static WGPUBindGroup s_bind_group;
/** Texture du calque d'interface (alpha nul là où la scène 3D doit se voir). */
static WGPUTexture s_overlay_texture;
/** Groupe de liaison du calque d'interface. */
static WGPUBindGroup s_overlay_bind_group;
/** Largeur de l'image en pixels. */
static int s_image_width;
/** Hauteur de l'image en pixels. */
static int s_image_height;

/** Shader WGSL : un triangle qui couvre la zone d'affichage, la texture lue sans filtrage. */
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
    "}\n";

/** @brief Chaîne WebGPU d'une chaîne C. */
static WGPUStringView string_view(const char *text)
{
    WGPUStringView view;

    view.data = text;
    view.length = WGPU_STRLEN;
    return view;
}

/** @brief Rappel de la demande de carte graphique : garde la carte obtenue. */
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

/** @brief Rappel de la demande de périphérique : garde le périphérique obtenu. */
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

/** @brief Rappel des erreurs non capturées du périphérique : les écrit dans le journal. */
static void on_device_error(WGPUDevice const *device, WGPUErrorType type, WGPUStringView message,
                            void *userdata1, void *userdata2)
{
    (void)device;
    (void)userdata1;
    (void)userdata2;
    SDL_Log("WebGPU : erreur %d (%.*s)", (int)type, (int)message.length, message.data);
}

/** @brief Journal de wgpu-native : les avertissements et erreurs vont au journal de SDL. */
static void on_log(WGPULogLevel level, WGPUStringView message, void *userdata)
{
    (void)userdata;
    SDL_Log("wgpu (%d) : %.*s", (int)level, (int)message.length, message.data);
}

/** @brief Surface WebGPU de la fenêtre SDL (Windows : HWND et HINSTANCE). */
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
#else
    (void)window;
    (void)descriptor;
    return NULL; /* Autres plateformes : étape 10 du plan. */
#endif
}

/** @brief Choisit un format sans conversion sRGB (couleurs de la palette inchangées). */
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

/** @brief Configure la surface à la taille de la fenêtre en pixels, si elle a changé. */
static int configure_surface(void)
{
    WGPUSurfaceConfiguration configuration = WGPU_SURFACE_CONFIGURATION_INIT;
    int width = 0;
    int height = 0;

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
    configuration.width = (uint32_t)width;
    configuration.height = (uint32_t)height;
    configuration.alphaMode = WGPUCompositeAlphaMode_Auto;
    configuration.presentMode = s_present_mode;
    wgpuSurfaceConfigure(s_surface, &configuration);
    s_surface_width = width;
    s_surface_height = height;
    return 1;
}

/** @brief Pipeline de recopie : shader WGSL, échantillonneur, disposition des liaisons. */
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
    /* Calque d'interface : couleur mélangée selon son alpha (0 : la scène 3D reste visible). */
    blend.color.operation = WGPUBlendOperation_Add;
    blend.color.srcFactor = WGPUBlendFactor_SrcAlpha;
    blend.color.dstFactor = WGPUBlendFactor_OneMinusSrcAlpha;
    blend.alpha.operation = WGPUBlendOperation_Add;
    blend.alpha.srcFactor = WGPUBlendFactor_One;
    blend.alpha.dstFactor = WGPUBlendFactor_OneMinusSrcAlpha;
    target.blend = &blend;
    s_overlay_pipeline = wgpuDeviceCreateRenderPipeline(s_device, &pipeline_descriptor);
    wgpuPipelineLayoutRelease(pipeline_layout);
    wgpuShaderModuleRelease(module);

    /* Pixels francs : le mode 320 × 200 est agrandi sans flou, comme sur l'écran de 1997. */
    sampler_descriptor.magFilter = WGPUFilterMode_Nearest;
    sampler_descriptor.minFilter = WGPUFilterMode_Nearest;
    s_sampler = wgpuDeviceCreateSampler(s_device, &sampler_descriptor);
    return s_pipeline != NULL && s_overlay_pipeline != NULL && s_sampler != NULL &&
           s_bind_group_layout != NULL;
}

/** @brief Libère une texture et son groupe de liaison. */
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
}

/** @brief Libère tous les objets WebGPU, dans l'ordre inverse de leur création. */
static void destroy_engine(void)
{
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

/** @brief Instance (Direct3D 12 sous Windows), surface, carte, périphérique et pipeline. */
static int create_engine(SDL_Window *window, int is_vsync_enabled)
{
    /* Statique : wgpu-native exige l'alignement sur 8 octets, que la pile 32 bits ne garantit pas. */
    static WGPUInstanceExtras extras;
    WGPUInstanceDescriptor instance_descriptor = WGPU_INSTANCE_DESCRIPTOR_INIT;
    WGPURequestAdapterOptions adapter_options = WGPU_REQUEST_ADAPTER_OPTIONS_INIT;
    WGPURequestAdapterCallbackInfo adapter_callback = WGPU_REQUEST_ADAPTER_CALLBACK_INFO_INIT;
    WGPUDeviceDescriptor device_descriptor = WGPU_DEVICE_DESCRIPTOR_INIT;
    WGPURequestDeviceCallbackInfo device_callback = WGPU_REQUEST_DEVICE_CALLBACK_INFO_INIT;

    s_window = window;
    s_present_mode = is_vsync_enabled ? WGPUPresentMode_Fifo : WGPUPresentMode_Immediate;
    SDL_zero(extras);
#ifdef _WIN32
    /* Direct3D 12 sous Windows 64 bits. En 32 bits (le jeu jusqu'à l'étape 8 du plan), wgpu-native
     * 29 n'arrive pas à créer un pipeline Direct3D 12 (E_INVALIDARG, avec FXC comme avec DXC, alors
     * que les shaders sont traduits) : Vulkan à la place, même code par ailleurs. */
    extras.chain.sType = (WGPUSType)WGPUSType_InstanceExtras;
    extras.backends = sizeof(void *) == 8 ? WGPUInstanceBackend_DX12 : WGPUInstanceBackend_Vulkan;
    instance_descriptor.nextInChain = &extras.chain;
#endif
    wgpuSetLogCallback(on_log, NULL);
    wgpuSetLogLevel(SDL_getenv("FT_WGPU_LOG") != NULL ? WGPULogLevel_Debug : WGPULogLevel_Warn);
    s_instance = wgpuCreateInstance(&instance_descriptor);
    if (s_instance == NULL) {
        return 0;
    }
    s_surface = create_window_surface(window);
    if (s_surface == NULL) {
        destroy_engine();
        return 0;
    }

    /* wgpu-native répond aux demandes pendant l'appel (rappels « AllowSpontaneous »). */
    adapter_options.compatibleSurface = s_surface;
    adapter_options.powerPreference = WGPUPowerPreference_HighPerformance;
    adapter_callback.mode = WGPUCallbackMode_AllowSpontaneous;
    adapter_callback.callback = on_adapter;
    adapter_callback.userdata1 = &s_adapter;
    wgpuInstanceRequestAdapter(s_instance, &adapter_options, adapter_callback);
    wgpuInstanceProcessEvents(s_instance);
    if (s_adapter == NULL) {
        destroy_engine();
        return 0;
    }

    device_descriptor.uncapturedErrorCallbackInfo.callback = on_device_error;
    device_callback.mode = WGPUCallbackMode_AllowSpontaneous;
    device_callback.callback = on_device;
    device_callback.userdata1 = &s_device;
    wgpuAdapterRequestDevice(s_adapter, &device_descriptor, device_callback);
    wgpuInstanceProcessEvents(s_instance);
    if (s_device == NULL) {
        destroy_engine();
        return 0;
    }
    s_queue = wgpuDeviceGetQueue(s_device);
    if (!choose_surface_format() || !create_pipeline() ||
        !ft_render_webgpu_scene_create(s_device, s_queue, s_surface_format)) {
        destroy_engine();
        return 0;
    }
    return 1;
}

/** @brief Crée une texture BGRA de la taille de l'image (mots 0xAARRGGBB en mémoire) et sa liaison. */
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

/** @brief Crée les textures de l'image et du calque d'interface. */
static int set_image_size(int width, int height)
{
    release_image_texture();
    if (!create_layer(width, height, &s_image_texture, &s_bind_group) ||
        !create_layer(width, height, &s_overlay_texture, &s_overlay_bind_group)) {
        return 0;
    }
    s_image_width = width;
    s_image_height = height;
    return 1;
}

/** @brief Envoie une image de la taille du jeu à une texture. */
static void write_layer(WGPUTexture texture, const uint32_t *pixels)
{
    WGPUTexelCopyTextureInfo destination = WGPU_TEXEL_COPY_TEXTURE_INFO_INIT;
    WGPUTexelCopyBufferLayout layout = WGPU_TEXEL_COPY_BUFFER_LAYOUT_INIT;
    WGPUExtent3D size = WGPU_EXTENT_3D_INIT;

    destination.texture = texture;
    layout.bytesPerRow = (uint32_t)s_image_width * 4u;
    layout.rowsPerImage = (uint32_t)s_image_height;
    size.width = (uint32_t)s_image_width;
    size.height = (uint32_t)s_image_height;
    size.depthOrArrayLayers = 1;
    wgpuQueueWriteTexture(s_queue, &destination, pixels,
                          (size_t)s_image_width * (size_t)s_image_height * 4u, &layout, &size);
}

/** @brief Recopie une texture de la taille du jeu dans la zone 4:3 (passe gardant la surface). */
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
 * @brief Affiche l'image du jeu dans la zone 4:3 ; avec FT_RENDER_3D, la scène 3D par-dessus
 * dans les vues de course, puis le calque d'interface.
 */
static void present(const uint32_t *pixels, const uint32_t *palette, const uint32_t *overlay)
{
    FtRenderDisplayArea area;
    WGPUSurfaceTexture surface_texture = WGPU_SURFACE_TEXTURE_INIT;
    WGPURenderPassColorAttachment attachment = WGPU_RENDER_PASS_COLOR_ATTACHMENT_INIT;
    WGPURenderPassDescriptor pass_descriptor = WGPU_RENDER_PASS_DESCRIPTOR_INIT;
    WGPUTextureView view;
    WGPUCommandEncoder encoder;
    WGPURenderPassEncoder pass;
    WGPUCommandBuffer commands;
    int is_scene_drawn = SDL_getenv("FT_RENDER_3D") != NULL && overlay != NULL;

    if (s_device == NULL || s_image_texture == NULL || !configure_surface()) {
        return;
    }
    write_layer(s_image_texture, pixels);
    if (is_scene_drawn) {
        write_layer(s_overlay_texture, overlay);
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

    encoder = wgpuDeviceCreateCommandEncoder(s_device, NULL);
    /* Fond noir (bandes), puis l'image du jeu. */
    attachment.view = view;
    attachment.loadOp = WGPULoadOp_Clear;
    attachment.storeOp = WGPUStoreOp_Store;
    attachment.clearValue.a = 1.0;
    pass_descriptor.colorAttachmentCount = 1;
    pass_descriptor.colorAttachments = &attachment;
    pass = wgpuCommandEncoderBeginRenderPass(encoder, &pass_descriptor);
    wgpuRenderPassEncoderEnd(pass);
    wgpuRenderPassEncoderRelease(pass);
    draw_layer(encoder, view, s_pipeline, s_bind_group, &area);
    if (is_scene_drawn) {
        ft_render_webgpu_scene_draw(encoder, view, s_surface_width, s_surface_height, &area, palette);
        draw_layer(encoder, view, s_overlay_pipeline, s_overlay_bind_group, &area);
    }
    commands = wgpuCommandEncoderFinish(encoder, NULL);
    wgpuQueueSubmit(s_queue, 1, &commands);
    wgpuCommandBufferRelease(commands);
    wgpuCommandEncoderRelease(encoder);
    wgpuSurfacePresent(s_surface);
    wgpuTextureViewRelease(view);
    wgpuTextureRelease(surface_texture.texture);
}

const FtRenderEngine g_render_engine_webgpu = {
    "webgpu", create_engine, destroy_engine, set_image_size, present
};
