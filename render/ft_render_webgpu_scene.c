/**
 * @file ft_render_webgpu_scene.c
 * @brief Tracé 3D de la scène du jeu par WebGPU : maillages, pages de texture, caméra du jeu.
 *
 * Origine : FUN_WIN.EXE 0x00449FA0 (BuildWorldRendererPolygonCommands : caméra et projection),
 * 0x0044AA30 (TransformWorldRendererPolygonVariantA : rotation des objets), 0x0044C320
 * (DispatchWorldRendererCommandLists : parcours des faces d'un maillage) et 0x00452930 (type 17 :
 * lecture des pages de texture). Le maillage d'un fichier MSH commence par son nombre de sommets
 * et son nombre de faces, puis les sommets (x, y, z entiers), puis les faces ; une face commence
 * par son code (octet bas du premier mot) et sa taille dépend du code. Une page de texture fait
 * 256 × 256 couleurs de palette ; la palette est appliquée par la carte graphique.
 * Sous-étape 7.3 du plan : faces opaques texturées seulement (codes 17 et 21).
 */
#include "render/ft_render_webgpu_scene.h"

#include "render/ft_render_scene.h"

#include <SDL3/SDL.h>
#include <math.h>

/** Nombre maximal de maillages convertis. */
#define MAX_MESHES 4096
/** Nombre maximal de jeux de textures. */
#define MAX_TEXTURE_SETS 32
/** Nombre maximal de pages d'un jeu de textures. */
#define MAX_PAGES 256
/** Taille d'une page de texture en octets (256 × 256). */
#define PAGE_BYTES 65536u
/** Nombre de codes de face. */
#define FACE_CODE_COUNT 24
/** Plan proche de la carte graphique, en unités du jeu. */
#define NEAR_PLANE 1.0f
/** Nombre total d'objets de toutes les vues d'une image. */
#define MAX_FRAME_OBJECTS (FT_RENDER_SCENE_MAX_VIEWS * FT_RENDER_SCENE_MAX_OBJECTS)

/** Sommet d'un maillage converti : position dans l'objet, texel, page. */
typedef struct SceneVertex {
    float position[3];
    float texel[2];
    uint32_t page;
} SceneVertex;

/** Jeu de pages de texture, tableau de textures de la carte graphique. */
typedef struct TextureSet {
    uintptr_t base;          /* Adresse de la première page (alignée sur 64 Ko). */
    int page_count;          /* Pages chargées. */
    int needed_page_count;   /* Pages demandées par les maillages convertis. */
    WGPUTexture texture;
    WGPUBindGroup bind_group;
} TextureSet;

/** Maillage converti. */
typedef struct MeshEntry {
    const int32_t *mesh;
    int texture_set;
    WGPUBuffer vertices;
    uint32_t vertex_count;
} MeshEntry;

/** Vue pour le shader : lignes de la rotation, projection, profondeur. */
typedef struct GpuView {
    float rows[3][4];
    float projection[4]; /* ax, bx, ay, by : clip.x = ax*w + bx*X, clip.y = ay*w + by*Y. */
    float misc[4];       /* depth_bias, plan proche. */
} GpuView;

/** Objet pour le shader : position relative à la caméra (w : vue), colonnes de sa rotation. */
typedef struct GpuObject {
    float offset[4];
    float columns[3][4];
} GpuObject;

/**
 * Taille en mots de chaque code de face (table 0x0049C938 décalée de 2) ; 0 arrête la liste.
 * Bizarrerie d'origine : la table donne 0 au code 13 et 6 au code 14, mais la routine du code 13
 * consomme 6 mots (le code 14 n'a pas de routine) : les deux sont pris ici comme lus.
 */
static const int s_face_code_dwords[FACE_CODE_COUNT] = {
    0, 3, 3, 0, 0, 0, 0, 9, 9, 0, 0, 4, 4, 6, 0, 5, 5, 11, 11, 11, 5, 11, 11, 11
};

static WGPUDevice s_device;
static WGPUQueue s_queue;
static WGPURenderPipeline s_pipeline;
static WGPUBindGroupLayout s_frame_layout;
static WGPUBindGroupLayout s_pages_layout;
static WGPUBuffer s_view_buffer;
static WGPUBuffer s_object_buffer;
static WGPUBuffer s_palette_buffer;
static WGPUBindGroup s_frame_group;
static WGPUTexture s_depth_texture;
static WGPUTextureView s_depth_view;
static int s_depth_width;
static int s_depth_height;
static MeshEntry s_meshes[MAX_MESHES];
static int s_mesh_count;
static TextureSet s_texture_sets[MAX_TEXTURE_SETS];
static int s_texture_set_count;
static GpuObject s_frame_objects[MAX_FRAME_OBJECTS];
/** Faces rencontrées par code, pour le journal (FT_RENDER_SCENE_LOG). */
static unsigned long s_face_code_counts[FACE_CODE_COUNT];

/** Shader WGSL : projection du jeu, texel lu dans la page, palette appliquée. */
static const char s_shader_source[] =
    "struct View { r0: vec4f, r1: vec4f, r2: vec4f, projection: vec4f, misc: vec4f };\n"
    "struct Object { offset: vec4f, c0: vec4f, c1: vec4f, c2: vec4f };\n"
    "@group(0) @binding(0) var<storage, read> views: array<View>;\n"
    "@group(0) @binding(1) var<storage, read> objects: array<Object>;\n"
    "@group(0) @binding(2) var<storage, read> palette: array<u32, 256>;\n"
    "@group(1) @binding(0) var pages: texture_2d_array<u32>;\n"
    "struct VertexInput { @location(0) position: vec3f, @location(1) texel: vec2f, @location(2) page: u32 };\n"
    "struct VertexOutput { @builtin(position) position: vec4f, @location(0) texel: vec2f,\n"
    "    @location(1) @interpolate(flat) page: u32 };\n"
    "@vertex fn vertex_main(input: VertexInput, @builtin(instance_index) object_index: u32) -> VertexOutput {\n"
    "    let object = objects[object_index];\n"
    "    let view = views[u32(object.offset.w)];\n"
    "    let world = object.offset.xyz + object.c0.xyz * input.position.x\n"
    "        + object.c1.xyz * input.position.y + object.c2.xyz * input.position.z;\n"
    "    let x = dot(view.r0.xyz, world);\n"
    "    let y = dot(view.r1.xyz, world);\n"
    "    let w = dot(view.r2.xyz, world) + view.misc.x;\n"
    "    var output: VertexOutput;\n"
    "    output.position = vec4f(view.projection.x * w + view.projection.y * x,\n"
    "                            view.projection.z * w + view.projection.w * y, view.misc.y, w);\n"
    "    output.texel = input.texel;\n"
    "    output.page = input.page;\n"
    "    return output;\n"
    "}\n"
    "@fragment fn fragment_main(input: VertexOutput) -> @location(0) vec4f {\n"
    "    let texel = vec2i(floor(input.texel)) & vec2i(255);\n"
    "    let index = textureLoad(pages, texel, i32(input.page), 0).r;\n"
    "    let color = palette[index];\n"
    "    return vec4f(f32((color >> 16u) & 255u), f32((color >> 8u) & 255u), f32(color & 255u), 255.0) / 255.0;\n"
    "}\n";

/** @brief Chaîne WebGPU d'une chaîne C. */
static WGPUStringView string_view(const char *text)
{
    WGPUStringView view;

    view.data = text;
    view.length = WGPU_STRLEN;
    return view;
}

/** @brief Tampon de stockage de la carte graphique. */
static WGPUBuffer create_buffer(uint64_t size, WGPUBufferUsage usage)
{
    WGPUBufferDescriptor descriptor = WGPU_BUFFER_DESCRIPTOR_INIT;

    descriptor.size = size;
    descriptor.usage = usage | WGPUBufferUsage_CopyDst;
    return wgpuDeviceCreateBuffer(s_device, &descriptor);
}

/** @brief Pipeline du tracé 3D et dispositions de ses liaisons. */
static int create_pipeline(WGPUTextureFormat color_format)
{
    WGPUShaderSourceWGSL wgsl = WGPU_SHADER_SOURCE_WGSL_INIT;
    WGPUShaderModuleDescriptor module_descriptor = WGPU_SHADER_MODULE_DESCRIPTOR_INIT;
    WGPUShaderModule module;
    WGPUBindGroupLayoutEntry frame_entries[3] = { WGPU_BIND_GROUP_LAYOUT_ENTRY_INIT,
        WGPU_BIND_GROUP_LAYOUT_ENTRY_INIT, WGPU_BIND_GROUP_LAYOUT_ENTRY_INIT };
    WGPUBindGroupLayoutEntry page_entry = WGPU_BIND_GROUP_LAYOUT_ENTRY_INIT;
    WGPUBindGroupLayoutDescriptor layout_descriptor = WGPU_BIND_GROUP_LAYOUT_DESCRIPTOR_INIT;
    WGPUBindGroupLayout layouts[2];
    WGPUPipelineLayoutDescriptor pipeline_layout_descriptor = WGPU_PIPELINE_LAYOUT_DESCRIPTOR_INIT;
    WGPUPipelineLayout pipeline_layout;
    WGPUVertexAttribute attributes[3] = { WGPU_VERTEX_ATTRIBUTE_INIT, WGPU_VERTEX_ATTRIBUTE_INIT,
                                          WGPU_VERTEX_ATTRIBUTE_INIT };
    WGPUVertexBufferLayout vertex_layout = WGPU_VERTEX_BUFFER_LAYOUT_INIT;
    WGPUColorTargetState target = WGPU_COLOR_TARGET_STATE_INIT;
    WGPUFragmentState fragment = WGPU_FRAGMENT_STATE_INIT;
    WGPUDepthStencilState depth = WGPU_DEPTH_STENCIL_STATE_INIT;
    WGPURenderPipelineDescriptor pipeline_descriptor = WGPU_RENDER_PIPELINE_DESCRIPTOR_INIT;
    int index;

    wgsl.code = string_view(s_shader_source);
    module_descriptor.nextInChain = &wgsl.chain;
    module = wgpuDeviceCreateShaderModule(s_device, &module_descriptor);
    if (module == NULL) {
        return 0;
    }

    for (index = 0; index < 3; ++index) {
        frame_entries[index].binding = (uint32_t)index;
        frame_entries[index].visibility = index == 2 ? WGPUShaderStage_Fragment : WGPUShaderStage_Vertex;
        frame_entries[index].buffer.type = WGPUBufferBindingType_ReadOnlyStorage;
    }
    layout_descriptor.entryCount = 3;
    layout_descriptor.entries = frame_entries;
    s_frame_layout = wgpuDeviceCreateBindGroupLayout(s_device, &layout_descriptor);
    page_entry.binding = 0;
    page_entry.visibility = WGPUShaderStage_Fragment;
    page_entry.texture.sampleType = WGPUTextureSampleType_Uint;
    page_entry.texture.viewDimension = WGPUTextureViewDimension_2DArray;
    layout_descriptor.entryCount = 1;
    layout_descriptor.entries = &page_entry;
    s_pages_layout = wgpuDeviceCreateBindGroupLayout(s_device, &layout_descriptor);
    layouts[0] = s_frame_layout;
    layouts[1] = s_pages_layout;
    pipeline_layout_descriptor.bindGroupLayoutCount = 2;
    pipeline_layout_descriptor.bindGroupLayouts = layouts;
    pipeline_layout = wgpuDeviceCreatePipelineLayout(s_device, &pipeline_layout_descriptor);

    attributes[0].format = WGPUVertexFormat_Float32x3;
    attributes[0].offset = 0;
    attributes[0].shaderLocation = 0;
    attributes[1].format = WGPUVertexFormat_Float32x2;
    attributes[1].offset = 12;
    attributes[1].shaderLocation = 1;
    attributes[2].format = WGPUVertexFormat_Uint32;
    attributes[2].offset = 20;
    attributes[2].shaderLocation = 2;
    vertex_layout.stepMode = WGPUVertexStepMode_Vertex;
    vertex_layout.arrayStride = sizeof(SceneVertex);
    vertex_layout.attributeCount = 3;
    vertex_layout.attributes = attributes;

    target.format = color_format;
    fragment.module = module;
    fragment.entryPoint = string_view("fragment_main");
    fragment.targetCount = 1;
    fragment.targets = &target;
    /* Profondeur inversée : 1 au plan proche, 0 au loin ; le plus grand l'emporte. */
    depth.format = WGPUTextureFormat_Depth32Float;
    depth.depthWriteEnabled = WGPUOptionalBool_True;
    depth.depthCompare = WGPUCompareFunction_Greater;
    pipeline_descriptor.layout = pipeline_layout;
    pipeline_descriptor.vertex.module = module;
    pipeline_descriptor.vertex.entryPoint = string_view("vertex_main");
    pipeline_descriptor.vertex.bufferCount = 1;
    pipeline_descriptor.vertex.buffers = &vertex_layout;
    pipeline_descriptor.primitive.topology = WGPUPrimitiveTopology_TriangleList;
    pipeline_descriptor.primitive.cullMode = WGPUCullMode_None;
    pipeline_descriptor.depthStencil = &depth;
    pipeline_descriptor.fragment = &fragment;
    s_pipeline = wgpuDeviceCreateRenderPipeline(s_device, &pipeline_descriptor);
    wgpuPipelineLayoutRelease(pipeline_layout);
    wgpuShaderModuleRelease(module);
    return s_pipeline != NULL;
}

int ft_render_webgpu_scene_create(WGPUDevice device, WGPUQueue queue, WGPUTextureFormat color_format)
{
    WGPUBindGroupEntry entries[3] = { WGPU_BIND_GROUP_ENTRY_INIT, WGPU_BIND_GROUP_ENTRY_INIT,
                                      WGPU_BIND_GROUP_ENTRY_INIT };
    WGPUBindGroupDescriptor descriptor = WGPU_BIND_GROUP_DESCRIPTOR_INIT;

    s_device = device;
    s_queue = queue;
    if (!create_pipeline(color_format)) {
        return 0;
    }
    s_view_buffer = create_buffer(sizeof(GpuView) * FT_RENDER_SCENE_MAX_VIEWS, WGPUBufferUsage_Storage);
    s_object_buffer = create_buffer(sizeof(s_frame_objects), WGPUBufferUsage_Storage);
    s_palette_buffer = create_buffer(256 * sizeof(uint32_t), WGPUBufferUsage_Storage);
    entries[0].binding = 0;
    entries[0].buffer = s_view_buffer;
    entries[0].size = sizeof(GpuView) * FT_RENDER_SCENE_MAX_VIEWS;
    entries[1].binding = 1;
    entries[1].buffer = s_object_buffer;
    entries[1].size = sizeof(s_frame_objects);
    entries[2].binding = 2;
    entries[2].buffer = s_palette_buffer;
    entries[2].size = 256 * sizeof(uint32_t);
    descriptor.layout = s_frame_layout;
    descriptor.entryCount = 3;
    descriptor.entries = entries;
    s_frame_group = wgpuDeviceCreateBindGroup(s_device, &descriptor);
    return s_frame_group != NULL;
}

/** @brief Libère la texture et la liaison d'un jeu de pages. */
static void release_texture_set(TextureSet *set)
{
    if (set->bind_group != NULL) {
        wgpuBindGroupRelease(set->bind_group);
        set->bind_group = NULL;
    }
    if (set->texture != NULL) {
        wgpuTextureRelease(set->texture);
        set->texture = NULL;
    }
    set->page_count = 0;
}

void ft_render_webgpu_scene_destroy(void)
{
    int index;

    for (index = 0; index < s_mesh_count; ++index) {
        if (s_meshes[index].vertices != NULL) {
            wgpuBufferRelease(s_meshes[index].vertices);
        }
    }
    s_mesh_count = 0;
    for (index = 0; index < s_texture_set_count; ++index) {
        release_texture_set(&s_texture_sets[index]);
    }
    s_texture_set_count = 0;
    if (s_depth_view != NULL) {
        wgpuTextureViewRelease(s_depth_view);
        s_depth_view = NULL;
    }
    if (s_depth_texture != NULL) {
        wgpuTextureRelease(s_depth_texture);
        s_depth_texture = NULL;
    }
    s_depth_width = 0;
    s_depth_height = 0;
    if (s_frame_group != NULL) {
        wgpuBindGroupRelease(s_frame_group);
        s_frame_group = NULL;
    }
    if (s_view_buffer != NULL) {
        wgpuBufferRelease(s_view_buffer);
        s_view_buffer = NULL;
    }
    if (s_object_buffer != NULL) {
        wgpuBufferRelease(s_object_buffer);
        s_object_buffer = NULL;
    }
    if (s_palette_buffer != NULL) {
        wgpuBufferRelease(s_palette_buffer);
        s_palette_buffer = NULL;
    }
    if (s_pipeline != NULL) {
        wgpuRenderPipelineRelease(s_pipeline);
        s_pipeline = NULL;
    }
    if (s_frame_layout != NULL) {
        wgpuBindGroupLayoutRelease(s_frame_layout);
        s_frame_layout = NULL;
    }
    if (s_pages_layout != NULL) {
        wgpuBindGroupLayoutRelease(s_pages_layout);
        s_pages_layout = NULL;
    }
}

/** @brief Jeu de pages commençant à la page de base (créé à la première rencontre). */
static int find_texture_set(const uint8_t *texture_set)
{
    uintptr_t base = (uintptr_t)texture_set & ~(uintptr_t)(PAGE_BYTES - 1u);
    int index;

    for (index = 0; index < s_texture_set_count; ++index) {
        if (s_texture_sets[index].base == base) {
            return index;
        }
    }
    if (s_texture_set_count == MAX_TEXTURE_SETS) {
        return -1;
    }
    SDL_zero(s_texture_sets[s_texture_set_count]);
    s_texture_sets[s_texture_set_count].base = base;
    return s_texture_set_count++;
}

/** @brief Convertit un maillage du jeu en sommets de triangles (faces opaques texturées). */
static int convert_mesh(const int32_t *mesh, const uint8_t *texture_set)
{
    MeshEntry *entry;
    const int32_t *vertices = mesh + 2;
    const int32_t *face = mesh + 2 + mesh[0] * 3;
    int32_t face_count = mesh[1];
    SceneVertex *converted;
    uint32_t vertex_count = 0;
    int set_index = -1;
    uintptr_t base = 0;
    int32_t face_index;
    WGPUBufferDescriptor descriptor = WGPU_BUFFER_DESCRIPTOR_INIT;

    if (s_mesh_count == MAX_MESHES || mesh[0] < 0 || face_count < 0) {
        return -1;
    }
    if (texture_set != NULL) {
        set_index = find_texture_set(texture_set);
        base = s_texture_sets[set_index < 0 ? 0 : set_index].base;
    }
    converted = (SceneVertex *)SDL_malloc((size_t)(face_count > 0 ? face_count : 1) * 3 * sizeof(SceneVertex));
    if (converted == NULL) {
        return -1;
    }
    for (face_index = 0; face_index < face_count; ++face_index) {
        int code = (signed char)(face[0] & 0xff);
        int corner;
        uint32_t page;

        if (code < 0 || code >= FACE_CODE_COUNT || s_face_code_dwords[code] == 0) {
            break; /* Le jeu arrête la liste. */
        }
        ++s_face_code_counts[code];
        if ((code == 17 || code == 21) && set_index >= 0) {
            /* Page : adresse du jeu + décalage de la face, seuls les 16 bits hauts comptent. */
            page = (uint32_t)((((uintptr_t)texture_set + (uint32_t)face[10]) & ~(uintptr_t)(PAGE_BYTES - 1u))
                              - base) / PAGE_BYTES;
            if (page < MAX_PAGES) {
                if ((int)page + 1 > s_texture_sets[set_index].needed_page_count) {
                    s_texture_sets[set_index].needed_page_count = (int)page + 1;
                }
                for (corner = 0; corner < 3; ++corner) {
                    const int32_t *vertex = vertices + face[1 + corner] * 3;
                    SceneVertex *out = &converted[vertex_count++];

                    out->position[0] = (float)vertex[0];
                    out->position[1] = (float)vertex[1];
                    out->position[2] = (float)vertex[2];
                    /* Coordonnées de texture en 256e de texel. */
                    out->texel[0] = (float)face[4 + corner * 2] / 256.0f;
                    out->texel[1] = (float)face[5 + corner * 2] / 256.0f;
                    out->page = page;
                }
            }
        }
        face += s_face_code_dwords[code];
    }
    entry = &s_meshes[s_mesh_count];
    entry->mesh = mesh;
    entry->texture_set = set_index;
    entry->vertex_count = vertex_count;
    entry->vertices = NULL;
    if (vertex_count > 0) {
        descriptor.size = (uint64_t)vertex_count * sizeof(SceneVertex);
        descriptor.usage = WGPUBufferUsage_Vertex | WGPUBufferUsage_CopyDst;
        entry->vertices = wgpuDeviceCreateBuffer(s_device, &descriptor);
        wgpuQueueWriteBuffer(s_queue, entry->vertices, 0, converted, (size_t)descriptor.size);
    }
    SDL_free(converted);
    return s_mesh_count++;
}

/** @brief Maillage converti d'un objet (converti à la première rencontre). */
static int find_mesh(const FtRenderObject *object)
{
    int index;

    for (index = 0; index < s_mesh_count; ++index) {
        if (s_meshes[index].mesh == object->mesh) {
            return index;
        }
    }
    return convert_mesh(object->mesh, object->texture_set);
}

/**
 * @brief Charge les pages d'un jeu de textures ; recrée la texture si des pages s'ajoutent.
 * Les pages sont renvoyées à chaque image : les textures animées du jeu (eau) suivent.
 */
static void upload_texture_set(TextureSet *set)
{
    WGPUTextureDescriptor descriptor = WGPU_TEXTURE_DESCRIPTOR_INIT;
    WGPUTextureViewDescriptor view_descriptor = WGPU_TEXTURE_VIEW_DESCRIPTOR_INIT;
    WGPUBindGroupEntry entry = WGPU_BIND_GROUP_ENTRY_INIT;
    WGPUBindGroupDescriptor group_descriptor = WGPU_BIND_GROUP_DESCRIPTOR_INIT;
    WGPUTexelCopyTextureInfo destination = WGPU_TEXEL_COPY_TEXTURE_INFO_INIT;
    WGPUTexelCopyBufferLayout layout = WGPU_TEXEL_COPY_BUFFER_LAYOUT_INIT;
    WGPUExtent3D size = WGPU_EXTENT_3D_INIT;
    WGPUTextureView view;

    if (set->needed_page_count == 0) {
        return;
    }
    if (set->page_count < set->needed_page_count) {
        release_texture_set(set);
        descriptor.usage = WGPUTextureUsage_TextureBinding | WGPUTextureUsage_CopyDst;
        descriptor.dimension = WGPUTextureDimension_2D;
        descriptor.size.width = 256;
        descriptor.size.height = 256;
        descriptor.size.depthOrArrayLayers = (uint32_t)set->needed_page_count;
        descriptor.format = WGPUTextureFormat_R8Uint;
        set->texture = wgpuDeviceCreateTexture(s_device, &descriptor);
        view_descriptor.dimension = WGPUTextureViewDimension_2DArray;
        view_descriptor.arrayLayerCount = (uint32_t)set->needed_page_count;
        view = wgpuTextureCreateView(set->texture, &view_descriptor);
        entry.binding = 0;
        entry.textureView = view;
        group_descriptor.layout = s_pages_layout;
        group_descriptor.entryCount = 1;
        group_descriptor.entries = &entry;
        set->bind_group = wgpuDeviceCreateBindGroup(s_device, &group_descriptor);
        wgpuTextureViewRelease(view);
        set->page_count = set->needed_page_count;
    }
    destination.texture = set->texture;
    layout.bytesPerRow = 256;
    layout.rowsPerImage = 256;
    size.width = 256;
    size.height = 256;
    size.depthOrArrayLayers = (uint32_t)set->page_count;
    wgpuQueueWriteTexture(s_queue, &destination, (const void *)set->base,
                          (size_t)set->page_count * PAGE_BYTES, &layout, &size);
}

/** @brief Texture de profondeur à la taille de la surface. */
static void ensure_depth_texture(int width, int height)
{
    WGPUTextureDescriptor descriptor = WGPU_TEXTURE_DESCRIPTOR_INIT;

    if (s_depth_texture != NULL && width == s_depth_width && height == s_depth_height) {
        return;
    }
    if (s_depth_view != NULL) {
        wgpuTextureViewRelease(s_depth_view);
    }
    if (s_depth_texture != NULL) {
        wgpuTextureRelease(s_depth_texture);
    }
    descriptor.usage = WGPUTextureUsage_RenderAttachment;
    descriptor.dimension = WGPUTextureDimension_2D;
    descriptor.size.width = (uint32_t)width;
    descriptor.size.height = (uint32_t)height;
    descriptor.size.depthOrArrayLayers = 1;
    descriptor.format = WGPUTextureFormat_Depth32Float;
    s_depth_texture = wgpuDeviceCreateTexture(s_device, &descriptor);
    s_depth_view = wgpuTextureCreateView(s_depth_texture, NULL);
    s_depth_width = width;
    s_depth_height = height;
}

/**
 * @brief Caméra du jeu pour le shader : lignes de sa rotation (0x00449FA0, sans les facteurs
 * d'échelle) et projection vers l'image du jeu (x = center_x - scale_x × projection_scale × X / w,
 * y = center_y - scale_y × Y / w, w = Z + depth_bias), en coordonnées normalisées.
 */
static void build_view(const FtRenderSceneView *view, int image_width, int image_height, GpuView *out)
{
    const FtRenderCamera *camera = &view->camera;
    double pitch = camera->angles_tenth_degree[0] * (-0.0017453292519943333);
    double yaw = camera->angles_tenth_degree[1] * (-0.0017453292519943333);
    double roll = camera->angles_tenth_degree[2] * (-0.0017453292519943333);
    double cp = cos(pitch), sp = sin(pitch);
    double cy = cos(yaw), sy = sin(yaw);
    double cr = cos(roll), sr = sin(roll);

    SDL_zerop(out);
    out->rows[0][0] = (float)(cr * cy - sp * sy * sr);
    out->rows[0][1] = (float)(-cp * sr);
    out->rows[0][2] = (float)(cr * sy + sp * cy * sr);
    out->rows[1][0] = (float)(cy * sr + sp * sy * cr);
    out->rows[1][1] = (float)(cp * cr);
    out->rows[1][2] = (float)(sr * sy - sp * cy * cr);
    out->rows[2][0] = (float)(-sy * cp);
    out->rows[2][1] = (float)sp;
    out->rows[2][2] = (float)(cy * cp);
    out->projection[0] = (float)(2.0 * camera->center_x / image_width - 1.0);
    out->projection[1] = (float)(-2.0 * camera->scale_x * camera->projection_scale / image_width);
    out->projection[2] = (float)(1.0 - 2.0 * camera->center_y / image_height);
    out->projection[3] = (float)(2.0 * camera->scale_y / image_height);
    out->misc[0] = (float)camera->depth_bias;
    out->misc[1] = NEAR_PLANE;
}

/**
 * @brief Objet pour le shader : position relative à la caméra et rotation de l'objet
 * (0x0044AA30 ; sans rotation, y du maillage inversé). Les angles sont en dixièmes de degré.
 */
static void build_object(const FtRenderObject *object, const FtRenderCamera *camera, int view_index,
                         GpuObject *out)
{
    double degree_tenth = 0.0017453292519943333;
    double cp = cos(object->angles[0] * degree_tenth), sp = -sin(object->angles[0] * degree_tenth);
    double cy = cos(object->angles[1] * degree_tenth), sy = -sin(object->angles[1] * degree_tenth);
    double cr = cos(object->angles[2] * degree_tenth), sr = sin(object->angles[2] * degree_tenth);

    out->offset[0] = (float)(object->position[0] - camera->position[0]);
    out->offset[1] = (float)(object->position[1] - camera->position[1]);
    out->offset[2] = (float)(object->position[2] - camera->position[2]);
    out->offset[3] = (float)view_index;
    /* Colonne de x, de y et de z du maillage, dans le repère du monde. */
    out->columns[0][0] = (float)(cy * cr + sr * sp * sy);
    out->columns[0][1] = (float)(-(sr * cp));
    out->columns[0][2] = (float)(sp * cy * sr - sy * cr);
    out->columns[0][3] = 0.0f;
    out->columns[1][0] = (float)(sp * sy * cr - sr * cy);
    out->columns[1][1] = (float)(-(cp * cr));
    out->columns[1][2] = (float)(sy * sr + sp * cy * cr);
    out->columns[1][3] = 0.0f;
    out->columns[2][0] = (float)(cp * sy);
    out->columns[2][1] = (float)sp;
    out->columns[2][2] = (float)(cp * cy);
    out->columns[2][3] = 0.0f;
}

void ft_render_webgpu_scene_draw(WGPUCommandEncoder encoder, WGPUTextureView color_view,
                                 int surface_width, int surface_height,
                                 const FtRenderDisplayArea *area, const uint32_t *palette)
{
    const FtRenderSceneView *views;
    int view_count;
    int view_index;
    int object_total = 0;
    int index;
    GpuView gpu_views[FT_RENDER_SCENE_MAX_VIEWS];
    static int s_mesh_of_object[MAX_FRAME_OBJECTS];
    WGPURenderPassColorAttachment color = WGPU_RENDER_PASS_COLOR_ATTACHMENT_INIT;
    WGPURenderPassDepthStencilAttachment depth = WGPU_RENDER_PASS_DEPTH_STENCIL_ATTACHMENT_INIT;
    WGPURenderPassDescriptor pass_descriptor = WGPU_RENDER_PASS_DESCRIPTOR_INIT;
    WGPURenderPassEncoder pass;

    views = ft_render_scene_get_views(&view_count);
    if (s_pipeline == NULL || view_count == 0) {
        return;
    }
    /* Objets de toutes les vues, maillages convertis et pages chargées. */
    for (view_index = 0; view_index < view_count; ++view_index) {
        const FtRenderSceneView *view = &views[view_index];

        build_view(view, area->image_width, area->image_height, &gpu_views[view_index]);
        for (index = 0; index < view->object_count && object_total < MAX_FRAME_OBJECTS; ++index) {
            build_object(&view->objects[index], &view->camera, view_index, &s_frame_objects[object_total]);
            s_mesh_of_object[object_total] = find_mesh(&view->objects[index]);
            ++object_total;
        }
    }
    for (index = 0; index < s_texture_set_count; ++index) {
        upload_texture_set(&s_texture_sets[index]);
    }
    wgpuQueueWriteBuffer(s_queue, s_view_buffer, 0, gpu_views, sizeof(GpuView) * (size_t)view_count);
    if (object_total > 0) {
        wgpuQueueWriteBuffer(s_queue, s_object_buffer, 0, s_frame_objects,
                             sizeof(GpuObject) * (size_t)object_total);
    }
    wgpuQueueWriteBuffer(s_queue, s_palette_buffer, 0, palette, 256 * sizeof(uint32_t));
    ensure_depth_texture(surface_width, surface_height);

    color.view = color_view;
    color.loadOp = WGPULoadOp_Load;
    color.storeOp = WGPUStoreOp_Store;
    depth.view = s_depth_view;
    depth.depthLoadOp = WGPULoadOp_Clear;
    depth.depthStoreOp = WGPUStoreOp_Discard;
    depth.depthClearValue = 0.0f;
    pass_descriptor.colorAttachmentCount = 1;
    pass_descriptor.colorAttachments = &color;
    pass_descriptor.depthStencilAttachment = &depth;
    pass = wgpuCommandEncoderBeginRenderPass(encoder, &pass_descriptor);
    /* Projection sur toute l'image du jeu ; chaque vue est rognée à son rectangle. */
    wgpuRenderPassEncoderSetViewport(pass, area->x, area->y, area->width, area->height, 0.0f, 1.0f);
    wgpuRenderPassEncoderSetPipeline(pass, s_pipeline);
    wgpuRenderPassEncoderSetBindGroup(pass, 0, s_frame_group, 0, NULL);
    object_total = 0;
    for (view_index = 0; view_index < view_count; ++view_index) {
        const FtRenderSceneView *view = &views[view_index];
        float scale_x = area->width / (float)area->image_width;
        float scale_y = area->height / (float)area->image_height;
        float left = area->x + (float)view->viewport.left * scale_x;
        float top = area->y + (float)view->viewport.top * scale_y;
        float right = area->x + (float)(view->viewport.right + 1) * scale_x;
        float bottom = area->y + (float)(view->viewport.bottom + 1) * scale_y;

        if (left < 0.0f) left = 0.0f;
        if (top < 0.0f) top = 0.0f;
        if (right > (float)surface_width) right = (float)surface_width;
        if (bottom > (float)surface_height) bottom = (float)surface_height;
        /* Seules les vues de course (décor gardé pour le calque d'interface) passent en 3D. */
        if (!view->is_world_drawn || right <= left || bottom <= top) {
            object_total += view->object_count;
            continue;
        }
        wgpuRenderPassEncoderSetScissorRect(pass, (uint32_t)left, (uint32_t)top,
                                            (uint32_t)(right - left), (uint32_t)(bottom - top));
        for (index = 0; index < view->object_count && object_total < MAX_FRAME_OBJECTS; ++index) {
            int mesh_index = s_mesh_of_object[object_total];

            if (mesh_index >= 0 && s_meshes[mesh_index].vertex_count > 0 &&
                s_meshes[mesh_index].texture_set >= 0 &&
                s_texture_sets[s_meshes[mesh_index].texture_set].bind_group != NULL) {
                const MeshEntry *mesh = &s_meshes[mesh_index];

                wgpuRenderPassEncoderSetBindGroup(pass, 1, s_texture_sets[mesh->texture_set].bind_group, 0, NULL);
                wgpuRenderPassEncoderSetVertexBuffer(pass, 0, mesh->vertices, 0,
                                                     (uint64_t)mesh->vertex_count * sizeof(SceneVertex));
                wgpuRenderPassEncoderDraw(pass, mesh->vertex_count, 1, 0, (uint32_t)object_total);
            }
            ++object_total;
        }
    }
    wgpuRenderPassEncoderEnd(pass);
    wgpuRenderPassEncoderRelease(pass);

    if (SDL_getenv("FT_RENDER_SCENE_LOG") != NULL) {
        static int s_logged;

        if (!s_logged && object_total > 50) {
            s_logged = 1;
            SDL_Log("tracé 3D : %d maillages, %d jeux de textures", s_mesh_count, s_texture_set_count);
            for (index = 0; index < FACE_CODE_COUNT; ++index) {
                if (s_face_code_counts[index] != 0) {
                    SDL_Log("  faces de code %d : %lu", index, s_face_code_counts[index]);
                }
            }
        }
    }
}
