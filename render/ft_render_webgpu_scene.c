/**
 * @file ft_render_webgpu_scene.c
 * @brief Tracé 3D de la scène du jeu par WebGPU : maillages, pages de texture, caméra du jeu.
 *
 * Origine : FUN_WIN.EXE 0x00449FA0 (BuildWorldRendererPolygonCommands : caméra et projection),
 * 0x0044AA30 (TransformWorldRendererPolygonVariantA : rotation des objets), 0x0044C320
 * (DispatchWorldRendererCommandLists : parcours des faces d'un maillage), 0x00452930 (type 17 :
 * lecture des pages de texture), 0x00450090 (type 18 : table de mélange) et 0x00454730
 * (type 19 : teinte). Le maillage d'un fichier MSH commence par son nombre de sommets et son
 * nombre de faces, puis les sommets (x, y, z entiers), puis les faces ; une face commence par son
 * code (octet bas du premier mot) et sa taille dépend du code. Une page de texture fait 256 × 256
 * couleurs de palette ; la palette est appliquée par la carte graphique.
 *
 * Trois sortes de faces :
 * - opaques (codes 17 et 21) : le texel, par la palette ;
 * - translucides (codes 18 et 22 : table de mélange des faces translucides ; 19 et 23 : table de
 *   surimpression) : le jeu écrit table[texel × 256 + couleur à l'écran] ;
 * - ombres (code 20) : le jeu écrit table de surimpression[ligne × 256 + couleur à l'écran] ;
 * - sprites (code 7 : fumée, particules) : un carré face à la caméra, centré sur un sommet,
 *   texturé et mélangé par la table de surimpression (0x0044D1E0, type 7 du rastériseur) ;
 * - sprites de taille fixe à l'écran (code 8, 0x0044D360) : mélangés par la table de couleurs ;
 * - triangles d'une couleur (code 15) : table d'ombrage du circuit[couleur × 256] ;
 * - points (code 2, poussière) : un pixel du jeu teinté par la table de surimpression.
 * Les objets à effets réécrivent leur maillage à chaque image : une empreinte du contenu fait
 * reconvertir un maillage qui a changé.
 * La carte graphique ne lit pas l'écran sous un pixel ; pour chaque ligne d'une table, une
 * couleur c et une transparence a sont ajustées (moindres carrés sur les 256 couleurs de la
 * palette) pour que c + (1 - a) × écran approche la table, puis le mélange est fait ainsi.
 */
#include "render/ft_render_webgpu_scene.h"
#include "platform/ft_math.h"

#include "render/ft_render.h"
#include "render/ft_render_options.h"
#include "render/ft_render_texture_pack.h"
#include "render/ft_render_webgpu_colors.h"
#include "render/ft_render_webgpu_lens.h"
#include "render/ft_render_splashes.h"
#include "render/ft_render_webgpu_particles.h"
#include "render/ft_render_webgpu_post.h"
#include "render/ft_render_lights.h"
#include "render/ft_render_resources.h"
#include "render/ft_render_scene.h"
#include "render/ft_render_camera_shake.h"
#include "render/ft_render_suspension.h"
#include "render/ft_render_smooth_normals.h"

#include <SDL3/SDL.h>
#include <math.h>
#include <string.h>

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
/** Lignes de mélange ajustées : faces translucides, surimpression, puis table de couleurs. */
#define MATERIAL_ROWS 768

/** Sorte de mélange d'un sommet (bits 16 et suivants de SceneVertex::page). */
enum SceneBlendKind {
    SCENE_BLEND_TRANSLUCENT = 0, /* Table des faces translucides, ligne du texel. */
    SCENE_BLEND_OVERLAY = 1,     /* Table de surimpression, ligne du texel. */
    SCENE_BLEND_SHADOW = 2,      /* Table de surimpression, ligne donnée (page = ligne). */
    SCENE_BLEND_FLAT = 3,        /* Couleur de palette donnée (page = couleur), opaque. */
    SCENE_BLEND_POINT = 4,       /* Comme SCENE_BLEND_SHADOW ; coin en pixels, taille fixe. */
    SCENE_BLEND_COLOR = 5,       /* Table de couleurs, ligne du texel ; coin en pixels, taille fixe. */
    SCENE_BLEND_ADD = 6,         /* 3dfx (docs/3DFX_PLAN.md) : écran + couleur du texel. */
    SCENE_BLEND_DARKEN = 7,      /* 3dfx : écran × (1 - intensité du texel). */
    SCENE_BLEND_CUTOUT = 8,      /* 3dfx, face 19 : texture opaque, couleur 0 découpée (faces opaques). */
    SCENE_BLEND_RAIN = 10,       /* 3dfx, face 13 : goutte, trait d'un pixel du bleu au blanc, additif. */
    SCENE_BLEND_SHADE = 11,      /* 3dfx, face 20 : ombre, triangle de la couleur de sa ligne, alpha 127. */
    SCENE_BLEND_LINE = 12        /* Face 13 : goutte, trait d'un pixel ; table de surimpression, ligne allant
                                    de l'octet bas de page (premier sommet) à l'octet 1 (second). */
};

/** Sommet d'un maillage converti : position dans l'objet, texel, page et sorte de mélange. */
typedef struct SceneVertex {
    float position[3];
    float texel[2];
    uint32_t page;    /* Page de texture (16 bits bas) ; sorte de mélange (bits 16 et suivants). */
    float corner[2];  /* Sprites : décalage du coin à l'écran, en pixels × profondeur (taille fixe :
                         en pixels) ; 0 sinon. */
    float others[2][3]; /* Faces : positions des deux autres sommets du triangle (le jeu rejette
                           un triangle d'après la somme de ses trois profondeurs) ; sinon nulles. */
    float bounds[4];    /* Rectangle de texture de la face ou du sprite, en texels (u et v mini, u et
                           v maxi) : le filtrage lissé ne lit pas au-delà ; nul sans texture. */
    float puddle_depth; /* Démo : profondeur verticale entre eau et fond, en unités du jeu. */
    float normal[3];    /* Faces : normale lissée du coin (ft_render_smooth_normals.h), dans le repère du
                           maillage ; nulle sinon. */
} SceneVertex;

/** Matières des faces (docs/MATERIALS_PLAN.md, étape 0), dans les bits 24 à 31 de leur champ page.
 *  L'eau n'en est pas une : ce sont les pages animées (TextureSet.animated). */
enum SceneMaterial {
    MATERIAL_DECOR = 0,  /* Décor sans collision (genre 79 : palmiers, poteaux, eau), objets mobiles. */
    MATERIAL_ROAD = 1,   /* Route (genre 0). */
    MATERIAL_GROUND = 2, /* Autres faces du circuit qui se touchent : bas-côtés, falaises, murs. */
    MATERIAL_CAR = 3,    /* Carrosserie (étiquettes 100 et plus). */
    MATERIAL_TYRE = 4,   /* Roues (étiquette 210). */
    MATERIAL_WATER = 5,  /* Eau : faces dont le jeu fait glisser la texture (ft_render_scene_set_water_faces). */
    MATERIAL_PUDDLE = 7, /* Démo : surface horizontale séparée du fond creusé. */
    MATERIAL_GLOW = 6    /* Sprites lumineux (étoiles du turbo, ft_render_scene_set_glowing_mesh). */
};

/** Jeu de pages de texture, tableau de textures de la carte graphique. */
typedef struct TextureSet {
    uintptr_t base;          /* Adresse de la première page (alignée sur 64 Ko). */
    int page_count;          /* Pages chargées. */
    int needed_page_count;   /* Pages demandées par les maillages convertis. */
    WGPUTexture texture;
    WGPUBindGroup bind_group;
    int resource;            /* Zone déclarée qui porte ses pages (ft_render_resources). */
    size_t available_bytes;  /* Octets lisibles depuis base, jusqu'à la fin de la zone. */
    uint32_t histogram[256]; /* Texels de chaque couleur dans ses histogram_pages premières pages. */
    int histogram_pages;
    FtWebgpuColorPages colors; /* Pages en couleurs vraies et niveaux réduits (mipmaps). */
    uint32_t page_hashes[MAX_PAGES]; /* Empreinte de chaque page à son dernier envoi. */
    uint32_t animated[MAX_PAGES / 32]; /* Pages qui ont changé d'une image à l'autre (eau), bit par page. */
    WGPUBuffer animated_buffer;        /* animated pour le shader (groupe 1, liaison 3). */
    WGPUBuffer pack_layer_buffer;      /* Couche du pack de chaque page (colors.pack.layers, liaison 4). */
    unsigned bound_pack_serial;        /* colors.pack.texture_serial de la texture du pack liée. */
} TextureSet;

/** Maillage converti : les faces opaques, puis les faces mélangées, dans un seul tampon. */
typedef struct MeshEntry {
    const int32_t *mesh;     /* NULL : place libre. */
    int resource;            /* Zone déclarée qui le porte (ft_render_resources). */
    uint32_t check_hash;     /* Contrôle des zones statiques (FT_RENDER_RESOURCE_CHECK) : 0 inconnu, 1 changé. */
    int texture_set;
    uint32_t puddle_seed; /* Démo : variation par placement, même quand plusieurs objets partagent le MSH. */
    WGPUBuffer vertices;
    uint32_t opaque_count;   /* Sommets des faces opaques (en tête). */
    uint32_t blended_count;  /* Sommets des faces translucides et des ombres (à la suite). */
    uint32_t content_hash;   /* Empreinte du maillage à sa conversion. */
    int faces_3dfx;          /* Faces converties comme le 3dfx (docs/3DFX_PLAN.md) : bit 0 décor (18, 19),
                                bit 1 pluie (13), bit 2 ombres (20). */
    int page_count;          /* Pages de son jeu de textures lues par ses faces. */
    int has_water;           /* Porte des faces d'eau : le jeu fait glisser leur texture, à relire. */
    unsigned int water_generation; /* Déclaration des faces d'eau connue à sa conversion. */
} MeshEntry;

/** Coins des faces texturées d'un tronçon du circuit, calculés sur tout le circuit. */
typedef struct TrackShape {
    const int32_t *mesh;      /* Maillage du tronçon (posé une seule fois sur le circuit). */
    int face_count;           /* Faces texturées (collect_smooth_faces). */
    FtSmoothCorners *corners; /* Leurs coins : normales dans le repère du maillage, sommets libres. */
} TrackShape;

/** Tronçons du circuit et numéro de la déclaration d'après laquelle ils ont été calculés. */
static TrackShape *s_track_shapes;
static int s_track_shape_count;
static unsigned int s_track_shape_generation;
static double s_track_shape_cosine;
static int s_has_track_shapes;

/**
 * @brief Oublie les coins calculés des tronçons du circuit.
 */
static void free_track_shapes(void)
{
    int index;

    for (index = 0; index < s_track_shape_count; ++index) {
        SDL_free(s_track_shapes[index].corners);
    }
    SDL_free(s_track_shapes);
    s_track_shapes = NULL;
    s_track_shape_count = 0;
}

/** Rides tracées par vue (taille écrite en dur dans les shaders : 48). */
#define VIEW_WAKES 48

/** Vue pour le shader : lignes de la rotation, projection, profondeur, fond. */
typedef struct GpuView {
    float rows[3][4];
    float projection[4]; /* ax, bx, ay, by : clip.x = ax*w + bx*X, clip.y = ay*w + by*Y, dans le
                            rectangle de la vue. */
    float misc[4];       /* depth_bias, plan proche, unités de découpe par pixel de l'image du jeu
                            (largeur, hauteur). */
    float fill[4];       /* Couleur de palette du fond de la vue (x), ou -1 ; filtrage lissé (y : 1)
                            ou net (0), mipmaps (z : 1), docs/GRAPHICS_PLAN.md ; w inutilisé. */
    float tint[4];       /* Teinte de la météo ajoutée : multiplicateur des couleurs (rgb), voile blanc (a). */
    float sun[4];        /* Éclairage dynamique (étape 7) : vers le soleil (xyz), force (w ; 0 : éclairage
                            peint seul). */
    float sun_color[4];  /* Couleur de la lumière directe (rgb), part ambiante (a). */
    float shadow_axes[3][4]; /* Carte d'ombre : coordonnées x, y (de -1 à 1) et profondeur (de 0 à 1)
                            d'un point par rapport à la caméra : axe (xyz) et décalage (w). */
    float shadow_info[4];    /* Ombres actives (x), couche de la carte (y), biais de profondeur (z) ;
                                docs/MATERIALS_PLAN.md (w) : bit 1 reflets, bit 2 relief, bit 4
                                impacts de pluie, bit 8 flaques au contour fixe (docs/SKY_PLAN.md,
                                étape 3), bit 16 vue de contrôle de la profondeur des cuvettes. */
    float lights[4];         /* Sources de lumière de la vue (étape 8) : première (x) et nombre (y) dans
                                s_lights. */
    float sky[4];            /* Multiplicateur du fond et des faces translucides (rgb ; nuit : sombre) ;
                                humidité du sol (a : 0 sec, 1 mouillé par la pluie ajoutée). */
    float camera[4];         /* Position de la caméra dans le monde (xyz) : flaques fixes au sol ;
                                horloge des ronds de pluie, en secondes (w, de 0 à 100). */
    float shadow_tile[4];    /* Tuile de la vue dans sa couche de la carte d'ombre : coin (xy) et côté (z)
                                en fraction de la couche ; demi-texel de la tuile (w), en fraction de
                                la tuile, pour ne pas lire la tuile voisine. */
    float sky_zenith[4];     /* Ciel (docs/SKY_PLAN.md) : couleur au zénith (rgb) ; a : 0 sans ciel, sinon
                                1 plus la part d'étoiles. */
    float sky_horizon[4];    /* Couleur à l'horizon (rgb) ; a : couverture nuageuse, de 0 à 1. */
    float ambient_sky[4];    /* Lumière ambiante venue du ciel, sur les faces tournées vers le haut (rgb ;
                                docs/ATMOSPHERE_PLAN.md, étape 1) ; w : nombre de rides des roues (wakes). */
    float ambient_ground[4]; /* Lumière ambiante renvoyée par le sol, sur les faces tournées vers le bas (rgb) ;
                                w : terminateur de la lune (sa phase, sky_color). */
    float effects[4];        /* Réglages en curseur (docs/ATMOSPHERE_PLAN.md) : force du relief (x, de 0 à 1),
                                douceur des ombres (y, de 0 à 1), texel de la carte d'ombre (z) et sa
                                profondeur (w), en unités du monde. */
    float grade[4];          /* Rendu film (docs/ATMOSPHERE_PLAN.md, étape 3) : en service (x : 1) ; dérive
                                des nuages avec le vent (yz, unités du plan des nuages par seconde). */
    float palette_shift[4];  /* Écart de la palette affichée sur celle des textures (flash d'un éclair,
                                fondu), reporté sur les images du pack : couleur = couleur × w + rgb. */
    float wakes[VIEW_WAKES][4]; /* Rides des roues dans les flaques (ft_render_splashes.h), les plus
                                proches de la caméra : point de passage par rapport à elle (x, z), âge
                                en secondes, force (0 : aucune). */
} GpuView;

/** Source de lumière pour le shader (étape 8) : phare (cône), feu arrière ou lampadaire. */
typedef struct GpuLight {
    float position[4];  /* Par rapport à la caméra de la vue (xyz), portée en unités du monde (w). */
    float color[4];     /* Couleur et force (rgb) ; w : 1 pour un cône (phare), 0 sinon. */
    float direction[4]; /* Axe du cône (xyz) et cosinus de son demi-angle extérieur (w). */
} GpuLight;

/** Plus grand nombre de sources de lumière d'une vue. */
#define MAX_VIEW_LIGHTS 128

/** Images par seconde supposées pour l'horloge des ronds de pluie (comme les particules). */
#define RIPPLE_FRAMES_PER_SECOND 60u
/** Période de l'horloge des ronds de pluie, en secondes : un nombre entier de leurs cycles (1,25 par
 *  seconde), pour qu'ils ne sautent pas quand elle repart de zéro ; dix heures, pour que leurs tirages
 *  ne reviennent pas pendant une partie (le flottant du shader garde la précision voulue). */
#define RIPPLE_CLOCK_PERIOD 36000u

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

/** Modes de démonstration, lus une fois : aucun coût géométrique sans activation. */
enum FtPuddleDemoMode {
    FT_PUDDLE_DEMO_OFF, FT_PUDDLE_DEMO_VOLUME, FT_PUDDLE_DEMO_EMPTY, FT_PUDDLE_DEMO_DEPTH
};
static enum FtPuddleDemoMode s_puddle_demo;
/** Fraction remplie de chaque cuvette, bornée sous son déversoir. */
static float s_puddle_fill = 0.90f;

static WGPUDevice s_device;
static WGPUQueue s_queue;
/** Pipelines du tracé des vues, chacun en quatre variantes (PipelineVariant) : cible à un échantillon
 *  par pixel ou à quatre (anticrénelage MSAA, ft_render_webgpu_post.h), avec ou sans la cible des
 *  positions (reflets en espace écran, docs/SSR_PLAN.md). Faces opaques, faces mélangées. */
/** Recette d'un jeu de pipelines : sa description gardée (et ce qu'elle désigne), pour compiler chaque
 *  variante à son premier usage (pipeline_variant). Compiler les quatre variantes de chaque jeu au
 *  lancement prenait plusieurs secondes sous Direct3D 12 ; une image n'en sert qu'une. */
typedef struct PipelineRecipe {
    WGPURenderPipelineDescriptor descriptor; /**< Description à un échantillon, sans cible des positions. */
    WGPUFragmentState fragment;              /**< Fragment de la description. */
    WGPUColorTargetState target;             /**< Cible de couleur du fragment. */
    WGPUBlendState blend;                    /**< Mélange de la cible, si has_blend. */
    int has_blend;                           /**< Non nul si la cible mélange. */
    WGPUDepthStencilState depth;             /**< Profondeur de la description. */
    const char *positions_entry;             /**< Fragment qui écrit aussi la position, ou NULL. */
    WGPURenderPipeline *pipelines;           /**< Variantes (index : MSAA + 2 × positions), NULL : pas encore faite. */
} PipelineRecipe;

/** Recettes des faces opaques, des faces mélangées et du fond des vues. */
static PipelineRecipe s_recipes[3];
/** Format des sommets de la scène, gardé pour les recettes. */
static WGPUVertexAttribute s_vertex_attributes[9];
static WGPUVertexBufferLayout s_vertex_layout;
static WGPURenderPipeline s_opaque_pipelines[4];
static WGPURenderPipeline s_blended_pipelines[4];
/** Remplissage du fond d'une vue de course élargie (sa couleur unie, prolongée sur les côtés). */
static WGPURenderPipeline s_fill_pipelines[4];
/** Cible des positions (docs/SSR_PLAN.md, étape 1) : position de chaque pixel par rapport à la caméra
 *  (xyz) et rang de sa vue plus un (w ; 0 : pas de scène), à un échantillon [0] et à quatre [1]. */
static WGPUTexture s_position_textures[2];
static WGPUTextureView s_position_views[2];
static int s_position_widths[2];
static int s_position_heights[2];
/** Fenêtre de tracé de chaque vue sur la surface (gauche, haut, largeur, hauteur), pour les reflets. */
static WGPUBuffer s_viewport_buffer;
static WGPUBindGroupLayout s_frame_layout;
static WGPUBindGroupLayout s_pages_layout;
/** Échantillonneur des pages en couleurs vraies (mipmaps, anisotrope), dans le groupe 0. */
static WGPUSampler s_color_sampler;
/** Anisotrope de s_color_sampler (1 : aucun), pour le refaire quand le réglage change. */
static int s_color_sampler_anisotropy;
/** Numéro du choix du pack de textures (ft_render_texture_pack_serial) des jeux de textures, pour les
 *  refaire quand il change. */
static unsigned s_texture_pack_serial;
/** Cartes d'ombre du soleil (étape 7) : couches partagées en tuiles entre les vues de course ombrées
 *  (shadow_tile), leurs vues, la comparaison de profondeur et le tracé de la profondeur vue du soleil. */
static WGPUTexture s_shadow_texture;
static WGPUTextureView s_shadow_array_view;
/** Couches de la carte d'ombre par cascade (budget par vue : shadow_tile). */
#define SHADOW_LAYERS 2
/** Cascades d'ombre : une carte fine près de la caméra, une large au loin (couches SHADOW_LAYERS et
 *  suivantes ; le shader y ajoute SHADOW_LAYERS). */
#define SHADOW_CASCADES 2
static WGPUTextureView s_shadow_layer_views[SHADOW_LAYERS * SHADOW_CASCADES];
static WGPUSampler s_shadow_sampler;
/** Tracé de la profondeur vue du soleil, pour les faces opaques (0 : fragment_shadow_opaque) puis les
 *  faces mélangées découpées (1 : fragment_shadow_blended), et chaque cascade (vertex_shadow, vertex_shadow_far). */
static WGPURenderPipeline s_shadow_pipelines[2][SHADOW_CASCADES];
/** Sources de lumière de l'image, vue après vue (étape 8), et leur tampon (groupe 0, liaison 7). */
static GpuLight s_lights[FT_RENDER_SCENE_MAX_VIEWS * MAX_VIEW_LIGHTS];
static WGPUBuffer s_light_buffer;
/** Groupe 0 du tracé des cartes d'ombre : vues et objets seulement (la carte écrite n'y est pas lue). */
static WGPUBindGroupLayout s_shadow_frame_layout;
static WGPUBindGroup s_shadow_frame_group;
static WGPUBuffer s_view_buffer;
static WGPUBuffer s_object_buffer;
/** Palettes des vues (256 couleurs chacune) : la course de démo des menus a celle de son circuit. */
static WGPUBuffer s_palette_buffer;
static WGPUBuffer s_material_buffer;
static WGPUBindGroup s_frame_group;
/** Profondeur des vues, à un échantillon par pixel [0] ou à quatre [1], et sa taille. */
static WGPUTexture s_depth_textures[2];
static WGPUTextureView s_depth_views[2];
static int s_depth_widths[2];
static int s_depth_heights[2];
static MeshEntry s_meshes[MAX_MESHES];
static int s_mesh_count;
static TextureSet s_texture_sets[MAX_TEXTURE_SETS];
static int s_texture_set_count;
static GpuObject s_frame_objects[MAX_FRAME_OBJECTS];
/** Lignes de mélange ajustées de chaque vue (couleur c, transparence a), pour s_material_buffer. */
static float s_materials[FT_RENDER_SCENE_MAX_VIEWS][MATERIAL_ROWS][4];
/** Palette et tables des lignes ajustées de chaque vue, pour ne refaire l'ajustement qu'à leur
 *  changement. */
static uint32_t s_material_palette[FT_RENDER_SCENE_MAX_VIEWS][256];
static const uint8_t *s_material_tables[FT_RENDER_SCENE_MAX_VIEWS][3];
/** Empreintes du contenu de ces tables : une nouvelle course peut en placer d'autres aux mêmes
 *  adresses. */
static uint32_t s_material_hashes[FT_RENDER_SCENE_MAX_VIEWS][3];
static int s_has_materials[FT_RENDER_SCENE_MAX_VIEWS];
/** Empreinte des textures qui ont pondéré les lignes ajustées de chaque vue. */
static uint32_t s_material_weight_keys[FT_RENDER_SCENE_MAX_VIEWS];
/** Palettes des vues de l'image, pour s_palette_buffer. */
static uint32_t s_view_palettes[FT_RENDER_SCENE_MAX_VIEWS][256];
/** Images préparées depuis le lancement : horloge des ronds de pluie (le banc d'essai reste reproductible). */
static uint32_t s_clock;
/** Horloge des ondes et du scintillement, en pas du jeu (images fluides : la part de pas de chaque
 *  image, ft_render_frame_steps) ; s_clock compte les images tracées. */
static double s_step_clock;
/** Faces rencontrées par code, pour le journal (FT_RENDER_SCENE_LOG). */
static unsigned long s_face_code_counts[FACE_CODE_COUNT];

/*
 * Shader WGSL : projection du jeu, texel lu dans la page, palette ou mélange ajusté. En plusieurs
 * chaînes (sommets, puis pixels) réunies à la création (join_shader_source) : C99 ne garantit pas
 * plus de 4095 caractères par chaîne (refusé par le compilateur d'Android).
 */
/** Shader WGSL, première partie : déclarations et traitement des sommets. */
static const char *const s_shader_vertex_source[] = {
    "const FRONT_FACING: bool = true;\n"
    "struct View { r0: vec4f, r1: vec4f, r2: vec4f, projection: vec4f, misc: vec4f, fill: vec4f, tint: vec4f,\n"
    "    sun: vec4f, sun_color: vec4f, shadow0: vec4f, shadow1: vec4f, shadow2: vec4f, shadow_info: vec4f,\n"
    "    lights: vec4f, sky: vec4f, camera: vec4f, shadow_tile: vec4f, sky_zenith: vec4f, sky_horizon: vec4f,\n"
    "    ambient_sky: vec4f, ambient_ground: vec4f, effects: vec4f, grade: vec4f, palette_shift: vec4f, wakes: array<vec4f, 48> };\n"
    "struct Object { offset: vec4f, c0: vec4f, c1: vec4f, c2: vec4f };\n"
    "@group(0) @binding(0) var<storage, read> views: array<View>;\n"
    "@group(0) @binding(1) var<storage, read> objects: array<Object>;\n"
    "@group(0) @binding(2) var<storage, read> palette: array<u32>;\n"
    "@group(0) @binding(3) var<storage, read> materials: array<vec4f>;\n"
    "@group(0) @binding(4) var color_sampler: sampler;\n"
    "@group(0) @binding(5) var shadow_map: texture_depth_2d_array;\n"
    "@group(0) @binding(6) var shadow_sampler: sampler_comparison;\n"
    "struct Light { position: vec4f, color: vec4f, direction: vec4f };\n"
    "@group(0) @binding(7) var<storage, read> lights: array<Light>;\n"
    "@group(1) @binding(0) var pages: texture_2d_array<u32>;\n"
    "@group(1) @binding(1) var colors: texture_2d_array<f32>;\n"
    "@group(1) @binding(2) var pack_colors: texture_2d_array<f32>;\n"
    "@group(1) @binding(3) var<uniform> animated_pages: array<vec4u, 2>;\n"
    "@group(1) @binding(4) var<uniform> pack_layers: array<vec4u, 64>;\n"
    "struct VertexInput { @location(0) position: vec3f, @location(1) texel: vec2f, @location(2) page: u32,\n"
    "    @location(3) corner: vec2f, @location(4) other0: vec3f, @location(5) other1: vec3f,\n"
    "    @location(6) bounds: vec4f, @location(7) puddle_depth: f32, @location(8) normal: vec3f };\n"
    "struct VertexOutput { @builtin(position) position: vec4f, @location(0) texel: vec2f,\n"
    "    @location(1) @interpolate(flat) page: u32, @location(2) @interpolate(flat) cull: u32,\n"
    "    @location(3) @interpolate(flat) view: u32, @location(4) @interpolate(flat) bounds: vec4f,\n"
    "    @location(5) @interpolate(flat) tint: vec4f, @location(6) world: vec3f, @location(7) puddle_depth: f32,\n"
    "    @location(8) smooth_normal: vec3f };\n"
    ,
    /* Profondeur d'un sommet avant la borne du jeu (Z + depth_bias). */
    "fn vertex_depth(view: View, object: Object, position: vec3f) -> f32 {\n"
    "    let world = object.offset.xyz + object.c0.xyz * position.x\n"
    "        + object.c1.xyz * position.y + object.c2.xyz * position.z;\n"
    "    return dot(view.r2.xyz, world) + view.misc.x;\n"
    "}\n"
    "@vertex fn vertex_main(input: VertexInput, @builtin(instance_index) object_index: u32) -> VertexOutput {\n"
    "    let object = objects[object_index];\n"
    "    let view = views[u32(object.offset.w)];\n"
    "    let world = object.offset.xyz + object.c0.xyz * input.position.x\n"
    "        + object.c1.xyz * input.position.y + object.c2.xyz * input.position.z;\n"
    "    let x = dot(view.r0.xyz, world);\n"
    "    let y = dot(view.r1.xyz, world);\n"
    /* Comme le jeu (0x00449FA0), un sommet derrière la caméra est ramené sur son plan (profondeur
     * bornée à depth_bias) au lieu d'être découpé. */
    "    let depth = vertex_depth(view, object, input.position);\n"
    "    let w = max(depth, view.misc.x);\n"
    "    let kind = (input.page >> 16u) & 0xffu;\n"
    "    var corner = input.corner;\n"
    "    if (kind == 4u || kind == 5u) {\n"
    "        corner = corner * w;\n"
    "    }\n"
    /* Goutte du 3dfx : écart d'un demi-pixel perpendiculaire au trait vers l'autre bout (other0). */
    "    if (kind == 10u || kind == 12u) {\n"
    "        let o = object.offset.xyz + object.c0.xyz * input.other0.x + object.c1.xyz * input.other0.y\n"
    "            + object.c2.xyz * input.other0.z;\n"
    "        let ow = max(vertex_depth(view, object, input.other0), view.misc.x);\n"
    "        let here = vec2f(view.projection.y * x / w / view.misc.z, view.projection.w * y / w / view.misc.w);\n"
    "        let there = vec2f(view.projection.y * dot(view.r0.xyz, o) / ow / view.misc.z,\n"
    "                          view.projection.w * dot(view.r1.xyz, o) / ow / view.misc.w);\n"
    "        let along = select(vec2f(0.0, 1.0), normalize(there - here), distance(there, here) > 0.0001);\n"
    "        corner = vec2f(-along.y, -along.x) * input.corner.x * w;\n"
    "    }\n"
    /* Le jeu trie les faces des objets mobiles (voitures, trains : étiquette 100 et plus) comme
     * plus proches qu'elles ne sont (avance c0.w, en unités) : elles passent devant le sol qu'elles
     * touchent. Seule la profondeur testée en tient compte, pas la place à l'écran. */
    "    let ahead = object.c0.w;\n"
    "    var output: VertexOutput;\n"
    "    output.position = vec4f(view.projection.x * w + view.projection.y * x\n"
    "                                + corner.x * view.misc.z,\n"
    "                            view.projection.z * w + view.projection.w * y\n"
    "                                - corner.y * view.misc.w,\n"
    "                            view.misc.y * w / max(w - ahead, view.misc.y), w);\n"
    "    output.puddle_depth = input.puddle_depth;\n"
    "    output.texel = input.texel;\n"
    "    output.bounds = input.bounds;\n"
    "    output.tint = view.tint;\n"
    "    output.world = world;\n"
    /* Normale lissée du coin, tournée comme l'objet (nulle : la face n'en a pas). */
    "    output.smooth_normal = object.c0.xyz * input.normal.x + object.c1.xyz * input.normal.y +\n"
    "                           object.c2.xyz * input.normal.z;\n"
    "    output.page = input.page;\n"
    "    output.view = u32(object.offset.w);\n"
    /* Faces des maillages (coin nul : ni sprite ni point) : éliminées vues de dos, comme le jeu
     * (aire signée à l'écran) ; bit 1 : vue en miroir (rétroviseur, échelle de projection négative),
     * où le jeu inverse le signe ; bit 2 : filtrage lissé de la vue, bit 3 : mipmaps
     * (docs/GRAPHICS_PLAN.md). */
    "    output.cull = select(0u, 1u, input.corner.x == 0.0 && input.corner.y == 0.0)\n"
    "        | select(0u, 2u, view.projection.y > 0.0) | select(0u, 4u, view.fill.y > 0.5)\n"
    "        | select(0u, 8u, view.fill.z > 0.5);\n"
    /* Sprites et points (coin non nul) : le jeu ne les trace que si leur profondeur, en quarts
     * d'unité, dépasse 200 (0x0044D220, 0x0044D360, 0x0044DCE0) ; sinon une lueur frôlée par la
     * caméra couvrirait l'écran. */
    "    if ((output.cull & 1u) == 0u && 4.0 * w <= 200.0) {\n"
    "        output.position = vec4f(2.0, 2.0, 0.0, 1.0);\n"
    "    }\n"
    /* Le jeu ne trace une face que si la somme des profondeurs (bornées) de ses trois sommets,
     * en quarts d'unité, dépasse 600 : la face trop proche de la caméra est rejetée entière (ses
     * trois sommets, qui font le même calcul, sont posés au même point hors de l'image). Le jeu
     * n'a pas de tampon de profondeur : il trie les faces par cette somme. Une face dont un sommet
     * est ramené sur le plan de la caméra n'a pas de profondeur par pixel qui ait un sens ; elle
     * prend donc, constante, la profondeur moyenne de sa clé de tri. */
    "    if ((output.cull & 1u) != 0u) {\n"
    "        let depth0 = vertex_depth(view, object, input.other0);\n"
    "        let depth1 = vertex_depth(view, object, input.other1);\n"
    "        let sum = w + max(depth0, view.misc.x) + max(depth1, view.misc.x);\n"
    "        if (4.0 * sum <= 600.0) {\n"
    "            output.position = vec4f(2.0, 2.0, 0.0, 1.0);\n"
    "        } else if (min(depth, min(depth0, depth1)) < view.misc.x) {\n"
    "            output.position.z = view.misc.y * 3.0 / max(sum - 3.0 * ahead, 3.0 * view.misc.y) * w;\n"
    "        }\n"
    "    }\n"
    "    return output;\n"
    "}\n"
    ,
    /* Carte d'ombre (étape 7) : le sommet vu du soleil, en projection orthogonale autour de la caméra ;
     * cascade large (SHADOW_FAR_SCALE) : même centre, quatre fois plus de terrain. */
    "const SHADOW_FAR_SCALE: f32 = 0.25;\n"
    "fn shadow_position(input: VertexInput, object_index: u32) -> vec3f {\n"
    "    let object = objects[object_index];\n"
    "    let view = views[u32(object.offset.w)];\n"
    "    let world = object.offset.xyz + object.c0.xyz * input.position.x\n"
    "        + object.c1.xyz * input.position.y + object.c2.xyz * input.position.z;\n"
    "    return vec3f(dot(view.shadow0.xyz, world) + view.shadow0.w, dot(view.shadow1.xyz, world) + view.shadow1.w,\n"
    "                 dot(view.shadow2.xyz, world) + view.shadow2.w);\n"
    "}\n"
    /* Le texel et la page suivent : les faces découpées (couleur 0) ne font de l'ombre que là où elles
     * ont de la matière. */
    "struct ShadowOutput { @builtin(position) position: vec4f, @location(0) texel: vec2f,\n"
    "    @location(1) @interpolate(flat) page: u32 };\n"
    "@vertex fn vertex_shadow(input: VertexInput, @builtin(instance_index) object_index: u32) -> ShadowOutput {\n"
    "    var output: ShadowOutput;\n"
    "    output.position = vec4f(shadow_position(input, object_index), 1.0);\n"
    "    output.texel = input.texel;\n"
    "    output.page = input.page;\n"
    "    return output;\n"
    "}\n"
    "@vertex fn vertex_shadow_far(input: VertexInput, @builtin(instance_index) object_index: u32) -> ShadowOutput {\n"
    "    var output: ShadowOutput;\n"
    "    let p = shadow_position(input, object_index);\n"
    "    output.position = vec4f(p.xy * SHADOW_FAR_SCALE, p.z, 1.0);\n"
    "    output.texel = input.texel;\n"
    "    output.page = input.page;\n"
    "    return output;\n"
    "}\n"
    "fn shadow_texel(input: ShadowOutput) -> u32 {\n"
    "    let texel = vec2i(floor(input.texel)) & vec2i(255);\n"
    "    return textureLoad(pages, texel, i32(input.page & 0xffffu), 0).r;\n"
    "}\n"
    /* Faces opaques : toutes, sauf les trous des faces découpées du décor 3dfx (sorte 8). */
    "@fragment fn fragment_shadow_opaque(input: ShadowOutput) {\n"
    "    if (((input.page >> 16u) & 0xffu) == 8u && shadow_texel(input) == 0u) {\n"
    "        discard;\n"
    "    }\n"
    "}\n"
    /* Faces mélangées texturées (sortes 0 et 1, codes 18, 19, 22 et 23 : sapins, bandeau de départ,
     * grilles ; le jeu s'en sert surtout comme découpes, couleur 0 transparente), là où elles ont de la
     * matière ; ni les ombres peintes du jeu, ni les gouttes. Les sprites (fumée, lueurs), sans leur
     * décalage à l'écran, n'ont pas d'aire ici. */
    "@fragment fn fragment_shadow_blended(input: ShadowOutput) {\n"
    "    if (((input.page >> 16u) & 0xffu) > 1u || shadow_texel(input) == 0u) {\n"
    "        discard;\n"
    "    }\n"
    "}\n"
};

/** Shader WGSL, seconde partie : traitement des pixels. */
static const char *const s_shader_fragment_source[] = {
    "fn is_back_face(input: VertexOutput, front_facing: bool) -> bool {\n"
    "    if ((input.cull & 1u) == 0u) {\n"
    "        return false;\n"
    "    }\n"
    "    return (front_facing == FRONT_FACING) == ((input.cull & 2u) != 0u);\n"
    "}\n"
    "fn texel_index(input: VertexOutput) -> u32 {\n"
    "    let texel = vec2i(floor(input.texel)) & vec2i(255);\n"
    "    return textureLoad(pages, texel, i32(input.page & 0xffffu), 0).r;\n"
    "}\n"
    /* Filtrage lissé (docs/GRAPHICS_PLAN.md, étape 1) : quatre texels voisins, chacun passé par la
     * palette ou par sa ligne de mélange, puis mélangés ; jamais les numéros de couleur entre eux. Un
     * texel est pris dans le rectangle de texture de la face (les autres images de la page ne
     * débordent pas), puis bouclé sur la page comme le fait le jeu. */
    "fn is_smooth(input: VertexOutput) -> bool {\n"
    "    return (input.cull & 4u) != 0u;\n"
    "}\n"
    "fn texel_at(input: VertexOutput, texel: vec2i) -> u32 {\n"
    "    let low = vec2i(floor(input.bounds.xy));\n"
    "    let high = max(low, vec2i(ceil(input.bounds.zw)) - vec2i(1));\n"
    "    let wrapped = clamp(texel, low, high) & vec2i(255);\n"
    "    return textureLoad(pages, wrapped, i32(input.page & 0xffffu), 0).r;\n"
    "}\n"
    "fn palette_color(view: u32, index: u32) -> vec4f {\n"
    "    let color = palette[view * 256u + index];\n"
    "    return vec4f(f32((color >> 16u) & 255u), f32((color >> 8u) & 255u), f32(color & 255u), 255.0) / 255.0;\n"
    "}\n"
    /* Ligne de la table de mélange d'un texel (row_base : 0, 256 ou 512) ; couleur et alpha ajustés. */
    "fn material_color(input: VertexOutput, row_base: u32, index: u32) -> vec4f {\n"
    "    return materials[input.view * 768u + row_base + index];\n"
    "}\n"
    /* Coins du mélange bilinéaire : premier texel et part du suivant, centres des texels à + 0,5. */
    "fn smooth_origin(input: VertexOutput) -> vec2f {\n"
    "    return input.texel - vec2f(0.5);\n"
    "}\n"
    "fn smooth_palette(input: VertexOutput) -> vec4f {\n"
    "    let p = smooth_origin(input);\n"
    "    let base = vec2i(floor(p));\n"
    "    let f = p - floor(p);\n"
    "    let c00 = palette_color(input.view, texel_at(input, base));\n"
    "    let c10 = palette_color(input.view, texel_at(input, base + vec2i(1, 0)));\n"
    "    let c01 = palette_color(input.view, texel_at(input, base + vec2i(0, 1)));\n"
    "    let c11 = palette_color(input.view, texel_at(input, base + vec2i(1, 1)));\n"
    "    return mix(mix(c00, c10, f.x), mix(c01, c11, f.x), f.y);\n"
    "}\n"
    "fn smooth_material(input: VertexOutput, row_base: u32) -> vec4f {\n"
    "    let p = smooth_origin(input);\n"
    "    let base = vec2i(floor(p));\n"
    "    let f = p - floor(p);\n"
    "    let c00 = material_color(input, row_base, texel_at(input, base));\n"
    "    let c10 = material_color(input, row_base, texel_at(input, base + vec2i(1, 0)));\n"
    "    let c01 = material_color(input, row_base, texel_at(input, base + vec2i(0, 1)));\n"
    "    let c11 = material_color(input, row_base, texel_at(input, base + vec2i(1, 1)));\n"
    "    return mix(mix(c00, c10, f.x), mix(c01, c11, f.x), f.y);\n"
    "}\n"
    /* Mipmaps (étape 2) : la page en couleurs vraies, filtrée par la carte graphique (niveaux réduits,
     * anisotrope), le texel borné au rectangle de la face ; couleur rendue en sRGB pour la surface. */
    "fn to_srgb(value: vec3f) -> vec3f {\n"
    "    return select(1.055 * pow(value, vec3f(1.0 / 2.4)) - 0.055, value * 12.92, value <= vec3f(0.0031308));\n"
    "}\n"
    /* Pack de textures (docs/TEXTURE_PACKS_PLAN.md) : couche de l'image qui remplace la page, plus un ;
     * 0 pour la page d'origine (la transparence des faces reste celle de la page d'origine). Là où la
     * couche est transparente (texture absente du pack, ou réécrite par le jeu : eau animée), la page
     * d'origine se voit. */
    "fn pack_layer(input: VertexOutput) -> u32 {\n"
    "    let page = input.page & 0xffu;\n"
    "    return pack_layers[page >> 2u][page & 3u] & 0xffffu;\n"
    "}\n"
    "fn sample_colors(input: VertexOutput, ddx: vec2f, ddy: vec2f) -> vec4f {\n"
    "    let low = floor(input.bounds.xy) + vec2f(0.5);\n"
    "    let high = max(low, ceil(input.bounds.zw) - vec2f(0.5));\n"
    "    let texel = clamp(input.texel, low, high);\n"
    "    var color = textureSampleGrad(colors, color_sampler, texel / 256.0, i32(input.page & 0xffffu),\n"
    "                                  ddx / 256.0, ddy / 256.0);\n"
    "    if (pack_layer(input) != 0u) {\n"
    "        let pack = sample_pack(input, ddx, ddy);\n"
    "        color = vec4f(mix(color.rgb, pack.rgb, pack.a), 1.0);\n"
    "    }\n"
    "    return vec4f(to_srgb(color.rgb), 1.0);\n"
    "}\n"
    /* Image du pack seule (couleurs linéaires, alpha 0 là où le pack n'a pas d'image) : la même page à sa
     * taille, mêmes coordonnées relatives, avec l'écart de la palette affichée (flash d'un éclair, fondu)
     * que l'image du pack ne suit pas. */
    "fn sample_pack(input: VertexOutput, ddx: vec2f, ddy: vec2f) -> vec4f {\n"
    "    let low = floor(input.bounds.xy) + vec2f(0.5);\n"
    "    let high = max(low, ceil(input.bounds.zw) - vec2f(0.5));\n"
    "    let texel = clamp(input.texel, low, high);\n"
    "    let pack = textureSampleGrad(pack_colors, color_sampler, texel / 256.0, i32(pack_layer(input) - 1u),\n"
    "                                 ddx / 256.0, ddy / 256.0);\n"
    "    let shift = views[input.view].palette_shift;\n"
    "    var hd = pack.rgb;\n"
    "    if (shift.w != 1.0 || any(shift.rgb != vec3f(0.0))) {\n"
    "        hd = to_linear(clamp(to_srgb(hd) * shift.w + shift.rgb, vec3f(0.0), vec3f(1.0)));\n"
    "    }\n"
    "    return vec4f(hd, pack.a);\n"
    "}\n"
    "fn to_linear(value: vec3f) -> vec3f {\n"
    "    return select(pow((value + 0.055) / 1.055, vec3f(2.4)), value / 12.92, value <= vec3f(0.04045));\n"
    "}\n"
    ,
    /* Météo ajoutée (étape 6) : couleur multipliée par la teinte de la vue, plus un voile blanc. */
    "fn weather_tint(input: VertexOutput, color: vec4f) -> vec4f {\n"
    "    return vec4f(color.rgb * input.tint.rgb + vec3f(input.tint.a * color.a), color.a);\n"
    "}\n"
    /* Éclairage dynamique (étape 7) : normale de la face (dérivées de sa position), lumière du soleil
     * et ombre de la carte ; l'éclairage peint du jeu est gardé, et nuancé de la force du soleil. */
    /* Rendu film (docs/ATMOSPHERE_PLAN.md, étape 3) : courbe ACES (approximation de Narkowicz, 2015)
     * sur la lumière avant qu'elle ne soit bornée à 1 : les zones très claires (soleil sur l'eau, phares)
     * se tassent au lieu de brûler, les ombres s'ouvrent ; couleurs un peu plus saturées. */
    /* Vernis des carrosseries (avec REFLETS) : la voiture renvoie son environnement, le ciel au-dessus de
     * l'horizon (le vrai ciel, avec ses nuages et la lune, quand il est affiché) et le sol en dessous,
     * d'où la ligne d'horizon des carrosseries, plus le disque du soleil ou de la lune, net, et un éclat
     * large autour (les faces plates des voitures du jeu le prennent même un peu de travers).
     * Peinture métallisée : reflets teintés par la peinture, un dixième de face, presque un miroir de
     * biais (Fresnel), paillettes qui scintillent dans l'éclat du soleil. Vitres (texels sombres et
     * bleutés : le jeu ne les marque pas à part ; une peinture noire reste de la peinture) : fond plus
     * sombre, reflet plus fort (un quart de face) et net, sans teinte ni paillettes. */
    "fn car_coat(view: View, lit: vec3f, albedo: vec3f, normal: vec3f, eye: vec3f, shadow: f32, world: vec3f) -> vec3f {\n"
    "    let r = reflect(-eye, normal);\n"
    "    var sky = (vec3f(view.sun_color.a) * 1.4 + view.sun_color.rgb * 0.5) * view.sky.rgb;\n"
    "    if (view.sky_zenith.a >= 1.0) {\n"
    "        sky = sky_color(view, r);\n"
    "    } else {\n"
    "        sky = mix(sky * 1.15, sky * 0.7, clamp(r.y, 0.0, 1.0));\n"
    "    }\n"
    "    let ground = (view.ambient_ground.rgb + view.ambient_sky.rgb * 0.3) * 0.35;\n"
    "    let env = mix(ground, sky, smoothstep(-0.04, 0.04, r.y));\n"
    "    let facing = 1.0 - clamp(dot(normal, eye), 0.0, 1.0);\n"
    "    let glint = max(dot(r, view.sun.xyz), 0.0);\n"
    "    let sun_light = view.sun_color.rgb * shadow * view.sun.w;\n"
    "    let luminance = dot(albedo, vec3f(0.2126, 0.7152, 0.0722));\n"
    "    let glass = step(albedo.r * 1.15, albedo.b) * step(albedo.g * 1.02, albedo.b) * (1.0 - smoothstep(0.25, 0.45, luminance));\n"
    "    let tint = mix(vec3f(1.0), albedo / max(max(albedo.r, max(albedo.g, albedo.b)), 0.05), 0.55);\n"
    "    let spot = world + view.camera.xyz;\n"
    "    let flake = step(0.9, noise_hash(vec2f(floor(spot.x * 3.0) + floor(spot.y * 3.0) * 57.0, floor(spot.z * 3.0))));\n"
    "    let paint = mix(lit, env * tint, 0.1 + 0.8 * pow(facing, 4.0)) +\n"
    "                sun_light * tint * (pow(glint, 900.0) * 6.0 + pow(glint, 40.0) * 0.6 + pow(glint, 8.0) * 0.08) +\n"
    "                sun_light * flake * pow(glint, 6.0) * 0.5;\n"
    "    let window = mix(lit * 0.6, env, 0.25 + 0.7 * pow(facing, 3.0)) +\n"
    "                 sun_light * (pow(glint, 1500.0) * 8.0 + pow(glint, 80.0) * 0.4);\n"
    "    return mix(paint, window, glass);\n"
    "}\n"
    "fn film(view: View, c: vec3f) -> vec3f {\n"
    "    if (view.grade.x < 0.5) {\n"
    "        return c;\n"
    "    }\n"
    "    let x = c * 1.1;\n"
    "    let t = clamp((x * (2.51 * x + 0.03)) / (x * (2.43 * x + 0.59) + 0.14), vec3f(0.0), vec3f(1.0));\n"
    "    return clamp(mix(vec3f(dot(t, vec3f(0.2126, 0.7152, 0.0722))), t, 1.2), vec3f(0.0), vec3f(1.0));\n"
    "}\n"
    /* Ombre d'une cascade (p : position dans la cascade, de -1 à 1 ; layer : sa couche ; texel : côté
     * d'un texel en unités du monde ; bias : biais de profondeur). */
    "fn cascade_shadow(view: View, p: vec3f, layer: i32, texel: f32, bias: f32) -> f32 {\n"
    "    let local = vec2f(p.x * 0.5 + 0.5, 0.5 - p.y * 0.5);\n"
    "    let size = f32(textureDimensions(shadow_map).x);\n"
    "    let inner = clamp(local, vec2f(view.shadow_tile.w), vec2f(1.0 - view.shadow_tile.w));\n"
    "    let uv = view.shadow_tile.xy + inner * view.shadow_tile.z;\n"
    "    let depth = p.z - bias;\n"
    "    let soft = view.effects.y;\n"
    /* Ombre nette : neuf comparaisons lissées, un texel d'écart (filtre en tente de trois texels) : le bord
     * de l'ombre est une rampe, sans les marches des texels de la carte. */
    "    if (soft <= 0.0) {\n"
    "        var hard = 0.0;\n"
    "        for (var y = -1; y <= 1; y++) {\n"
    "            for (var x = -1; x <= 1; x++) {\n"
    "                hard += textureSampleCompareLevel(shadow_map, shadow_sampler, uv + vec2f(f32(x), f32(y)) / size, layer, depth);\n"
    "            }\n"
    "        }\n"
    "        return hard / 9.0;\n"
    "    }\n"
    /* Ombres douces (docs/ATMOSPHERE_PLAN.md, étape 2) : profondeur moyenne des obstacles autour du
     * point (8 lectures en spirale), puis pénombre d'autant plus large que l'obstacle est loin au-dessus
     * (effects.w : profondeur de la carte en unités du monde), filtrée par 12 comparaisons lissées en
     * spirale. Nette au pied des objets (pénombre de deux texels au moins : pas de marches), floue plus
     * loin ; mêmes largeurs dans le monde aux deux cascades. */
    "    let search = max((3.0 + 9.0 * soft) * view.effects.z / texel, 1.0);\n"
    "    var blockers = 0.0;\n"
    "    var sum = 0.0;\n"
    "    for (var i = 0; i < 8; i++) {\n"
    "        let a = f32(i) * 2.39996;\n"
    "        let r = sqrt((f32(i) + 0.5) / 8.0) * search;\n"
    "        let at = clamp(vec2i(uv * size + vec2f(cos(a), sin(a)) * r), vec2i(0), vec2i(i32(size) - 1));\n"
    "        let d = textureLoad(shadow_map, at, layer, 0);\n"
    "        if (d < depth) {\n"
    "            blockers += 1.0;\n"
    "            sum += d;\n"
    "        }\n"
    "    }\n"
    "    if (blockers == 0.0) {\n"
    "        return 1.0;\n"
    "    }\n"
    "    let gap = (depth - sum / blockers) * view.effects.w;\n"
    "    let radius = clamp((0.5 + gap * 0.05) * soft / texel, 2.0, 14.0);\n"
    "    var lit = 0.0;\n"
    "    for (var i = 0; i < 12; i++) {\n"
    "        let a = f32(i) * 2.39996 + 0.7;\n"
    "        let r = sqrt((f32(i) + 0.5) / 12.0) * radius;\n"
    "        lit += textureSampleCompareLevel(shadow_map, shadow_sampler, uv + vec2f(cos(a), sin(a)) * r / size, layer, depth);\n"
    "    }\n"
    "    return lit / 12.0;\n"
    "}\n"
    ,
    /* Ombres en cascade : la carte fine près de la caméra, la carte large au-delà, fondues l'une dans
     * l'autre ; la carte large s'efface sur son dernier dixième, sans ligne au bord. Profondeur commune ;
     * texel quatre fois plus grand au loin, d'où un biais plus fort. */
    "fn sun_shadow(view: View, world: vec3f) -> f32 {\n"
    "    let p = vec3f(dot(view.shadow0.xyz, world) + view.shadow0.w, dot(view.shadow1.xyz, world) + view.shadow1.w,\n"
    "                  dot(view.shadow2.xyz, world) + view.shadow2.w);\n"
    "    let reach = max(abs(p.x), abs(p.y));\n"
    "    let far_reach = reach * SHADOW_FAR_SCALE;\n"
    "    if (far_reach > 1.0 || p.z > 1.0 || p.z < 0.0) {\n"
    "        return 1.0;\n"
    "    }\n"
    "    let layer = i32(view.shadow_info.y);\n"
    "    let blend = smoothstep(0.75, 0.95, reach);\n"
    "    var lit = 1.0;\n"
    "    if (blend < 1.0) {\n"
    "        lit = cascade_shadow(view, p, layer, view.effects.z, view.shadow_info.z);\n"
    "    }\n"
    "    if (blend > 0.0) {\n"
    "        let far = cascade_shadow(view, vec3f(p.xy * SHADOW_FAR_SCALE, p.z), layer + 2,\n"
    "                                 view.effects.z / SHADOW_FAR_SCALE, view.shadow_info.z * 2.5);\n"
    "        lit = mix(lit, far, blend);\n"
    "    }\n"
    "    return mix(lit, 1.0, smoothstep(0.9, 1.0, max(far_reach, p.z)));\n"
    "}\n"
    /* Sources de lumière (étape 8) : portée décroissante, cône des phares ; un peu de lumière même
     * de biais, pour que la route devant les phares s'éclaire. Reflet de finesse exponent. */
    "fn point_lights(view: View, world: vec3f, normal: vec3f, gloss: vec3f, exponent: f32,\n"
    "                shine: ptr<function, vec3f>) -> vec3f {\n"
    "    var sum = vec3f(0.0);\n"
    "    let first = u32(view.lights.x);\n"
    "    let count = u32(view.lights.y);\n"
    "    for (var index = 0u; index < count; index = index + 1u) {\n"
    "        let light = lights[first + index];\n"
    "        let offset = light.position.xyz - world;\n"
    "        let distance = length(offset);\n"
    "        if (distance >= light.position.w) {\n"
    "            continue;\n"
    "        }\n"
    "        let toward = offset / max(distance, 0.001);\n"
    "        var falloff = 1.0 - distance / light.position.w;\n"
    "        falloff = falloff * falloff;\n"
    /* Phare : bord du faisceau adouci, centre plus fort (point chaud du réflecteur). */
    "        if (light.color.w > 0.5) {\n"
    "            let c = dot(-toward, light.direction.xyz);\n"
    "            falloff *= smoothstep(light.direction.w, light.direction.w + 0.12, c) *\n"
    "                       (0.6 + 0.4 * smoothstep(light.direction.w + 0.1, 1.0, c));\n"
    "        }\n"
    "        sum = sum + light.color.rgb * falloff * (0.25 + 0.75 * max(dot(normal, toward), 0.0));\n"
    "        if (gloss.x > 0.0) {\n"
    "            *shine += light.color.rgb * falloff * pow(max(dot(normal, normalize(toward - normalize(world))), 0.0), exponent);\n"
    "        }\n"
    "    }\n"
    "    return sum;\n"
    "}\n"
    ,
    /* Lumières sur l'eau, en un seul parcours : celles de point_lights, avec la lueur (finesse 40) et le
     * reflet net (finesse 900) de la surface. */
    "fn water_lights(view: View, world: vec3f, normal: vec3f, glow: ptr<function, vec3f>, shine: ptr<function, vec3f>) -> vec3f {\n"
    "    var sum = vec3f(0.0);\n"
    "    let first = u32(view.lights.x);\n"
    "    let count = u32(view.lights.y);\n"
    "    for (var index = 0u; index < count; index = index + 1u) {\n"
    "        let light = lights[first + index];\n"
    "        let offset = light.position.xyz - world;\n"
    "        let distance = length(offset);\n"
    "        if (distance >= light.position.w) {\n"
    "            continue;\n"
    "        }\n"
    "        let toward = offset / max(distance, 0.001);\n"
    "        var falloff = 1.0 - distance / light.position.w;\n"
    "        falloff = falloff * falloff;\n"
    "        if (light.color.w > 0.5) {\n"
    "            let c = dot(-toward, light.direction.xyz);\n"
    "            falloff *= smoothstep(light.direction.w, light.direction.w + 0.12, c) *\n"
    "                       (0.6 + 0.4 * smoothstep(light.direction.w + 0.1, 1.0, c));\n"
    "        }\n"
    "        sum = sum + light.color.rgb * falloff * (0.25 + 0.75 * max(dot(normal, toward), 0.0));\n"
    "        let half_way = max(dot(normal, normalize(toward - normalize(world))), 0.0);\n"
    "        *glow += light.color.rgb * falloff * pow(half_way, 40.0);\n"
    "        *shine += light.color.rgb * falloff * pow(half_way, 900.0);\n"
    "    }\n"
    "    return sum;\n"
    "}\n"
    ,
    "fn apply_light(input: VertexOutput, color: vec4f, wx: vec3f, wy: vec3f, tx: vec2f, ty: vec2f) -> vec4f {\n"
    "    let view = views[input.view];\n"
    "    if (view.sun.w <= 0.0) {\n"
    "        return color;\n"
    "    }\n"
    "    var normal = normalize(cross(wx, wy));\n"
    "    if (dot(normal, input.world) > 0.0) {\n"
    "        normal = -normal;\n"
    "    }\n"
    "    let face_normal = normal;\n"
    /* Surfaces lisses : la normale lissée du coin, du côté de la face, pour la lumière (soleil, ambiance,
     * relief, lampes) ; l'orientation de la face reste celle qui reconnaît le sol plat. */
    "    if ((u32(view.shadow_info.w) & 32u) != 0u && dot(input.smooth_normal, input.smooth_normal) > 0.0) {\n"
    "        normal = normalize(input.smooth_normal);\n"
    "        if (dot(normal, face_normal) < 0.0) {\n"
    "            normal = -normal;\n"
    "        }\n"
    "    }\n"
    "    let shade_normal = normal;\n"
    "    let material = input.page >> 24u;\n"
    /* Eau (rivières, mer ; faces animées par le jeu ou pages qui changent) : un miroir à plat, avec ou
     * sans pluie. */
    "    var flat_water = 0.0;\n"
    "    if ((u32(view.shadow_info.w) & 1u) != 0u && is_water(input)) {\n"
    "        flat_water = smoothstep(0.6, 0.85, abs(face_normal.y));\n"
    "    }\n"
    /* Mer et lacs du décor (Snake Island : genre 79, texture fixe, que le jeu ne distingue pas du reste
     * du décor) : faces de décor à plat dont le texel est bleu ou cyan (bleu et vert nettement au-dessus
     * du rouge) ; l'écume blanche reste posée dessus. */
    "    var open = flat_water;\n"
    "    if ((u32(view.shadow_info.w) & 1u) != 0u && material == 0u) {\n"
    "        let tint = color.rgb;\n"
    "        open = max(open, smoothstep(0.08, 0.2, tint.b - tint.r) * smoothstep(0.0, 0.06, tint.g - tint.r) *\n"
    "                         smoothstep(0.6, 0.8, abs(face_normal.y)));\n"
    "    }\n"
    /* Avant le reste : relief, flaques et reflets du sol ne la concernent pas. */
    "    if (open > 0.01) {\n"
    "        var water_shadow = 1.0;\n"
    "        if (view.shadow_info.x > 0.5) {\n"
    "            water_shadow = sun_shadow(view, input.world);\n"
    "        }\n"
    "        let open_water = puddle_water(input, view, color.rgb, open, wx, 1.0, water_shadow);\n"
    "        return vec4f(film(view, open_water.rgb), open_water.a);\n"
    "    }\n"
    /* Force du relief (curseur, docs/ATMOSPHERE_PLAN.md) : 0,4 le relief d'origine de la route et du
     * sol ; strong, la part au-delà, le marque plus et l'étend au décor. */
    "    let relief = view.effects.x;\n"
    "    let strong = clamp((relief - 0.4) / 0.6, 0.0, 1.0);\n"
    "    let has_relief = (u32(view.shadow_info.w) & 2u) != 0u && (material == 1u || material == 2u || (strong > 0.0 && material == 0u));\n"
    "    if (has_relief) {\n"
    "        normal = relief_normal(input, normal, wx, wy, tx, ty, 10.0 * relief);\n"
    "    }\n"
    /* Relief fort : grain fin du sol (gravier, mottes) tiré d'un bruit fixe dans le monde, là où la
     * texture, trop lisse ou trop agrandie, n'en donne pas ; effacé au loin (scintillement). */
    "    if (has_relief && strong > 0.0 && material != 0u) {\n"
    "        let g = (input.world.xz + view.camera.xz) / 1.6;\n"
    "        let n0 = value_noise(g);\n"
    "        let slope = vec2f(value_noise(g + vec2f(0.35, 0.0)), value_noise(g + vec2f(0.0, 0.35))) - n0;\n"
    "        let near = 1.0 - smoothstep(0.15, 0.6, length(wx));\n"
    "        normal = normalize(normal - vec3f(slope.x, 0.0, slope.y) * strong * near * abs(face_normal.y));\n"
    "    }\n"
    "    var shadow = 1.0;\n"
    "    if (view.shadow_info.x > 0.5) {\n"
    "        shadow = sun_shadow(view, input.world);\n"
    "    }\n"
    "    let direct = max(dot(shade_normal, view.sun.xyz), 0.0) * shadow;\n"
    /* Flaques en volume : le miroir là où le contour le dit, sur le sol plat et mouillé ; autour, une
     * frange d'asphalte trempé, plus sombre. */
    "    var soaked = 1.0;\n"
    "    if ((u32(view.shadow_info.w) & 9u) == 9u && (material == 1u || material == 2u) && view.sky.w > 0.5) {\n"
    "        let cover = puddle_cover(input, view, face_normal, wx);\n"
    "        if (cover.x > 0.01) {\n"
    "            let water = puddle_water(input, view, color.rgb, cover.x, wx, 0.0, shadow);\n"
    "            return vec4f(film(view, water.rgb), water.a);\n"
    "        }\n"
    "        soaked = cover.y;\n"
    "    }\n"
    "    let puddle = puddle_amount(input, view, face_normal);\n"
    "    var gloss = surface_gloss(input, view);\n"
    "    gloss = mix(gloss, vec3f(1.6, 240.0, 0.4), puddle);\n"
    "    let is_ground = material == 1u || material == 2u;\n"
    "    var flat_wet = 0.0;\n"
    "    if ((u32(view.shadow_info.w) & 1u) != 0u && is_ground) {\n"
    "        flat_wet = view.sky.w * smoothstep(0.6, 0.85, abs(face_normal.y));\n"
    "    }\n"
    "    let level = max(flat_wet * mix(0.15, 1.0, puddle), flat_water);\n"
    "    var mirror = normalize(mix(normal, vec3f(0.0, sign(face_normal.y), 0.0), level));\n"
    /* Impacts de pluie (ligne à part, bit 4), sur le sol mouillé et l'eau : ils inclinent le miroir. Effacés
     * au loin, où leurs crêtes fines tiendraient dans moins de deux pixels (scintillement). */
    "    var crest = 0.0;\n"
    "    let rain = select(0.0, 1.0, (u32(view.shadow_info.w) & 4u) != 0u) * level *\n"
    "               (1.0 - smoothstep(0.4, 0.9, length(wx)));\n"
    "    if (rain > 0.0) {\n"
    "        let ripple = rain_ripple(input.world.xz + view.camera.xz, view.camera.w, rain_amount(view)) * rain;\n"
    "        mirror = normalize(mirror + vec3f(ripple.x, 0.0, ripple.y) * 0.35);\n"
    "        crest = min(ripple.z, 1.0);\n"
    "    }\n"
    ,
    "    var shine = vec3f(0.0);\n"
    /* L'eau fonce le sol, y compris sous les phares et les lampadaires (moins qu'au ciel) : sur
     * l'asphalte mouillé, la lumière se voit surtout par ses reflets. Ceux des phares s'étalent sur le
     * sol ; sur les voitures, ils restent fins. L'eau laisse passer la lumière des phares plus qu'elle
     * ne la renvoie : elle s'éclaire peu et se voit par ses reflets. */
    "    let points = point_lights(view, input.world, mirror, gloss, gloss.y * select(1.0, 0.35, is_ground), &shine);\n"
    /* Ambiance : celle du ciel sur les faces tournées vers le haut, celle du sol vers le bas
     * (docs/ATMOSPHERE_PLAN.md, étape 1 ; les mêmes en lumière douce). */
    "    let ambient = mix(view.ambient_ground.rgb, view.ambient_sky.rgb, normal.y * 0.5 + 0.5);\n"
    "    let light = (ambient + direct * view.sun_color.rgb) * gloss.z +\n"
    "                points * mix(1.0, gloss.z, 0.6) * (1.0 - 0.7 * flat_water);\n"
    "    var lit = color.rgb * mix(vec3f(gloss.z), light, view.sun.w) * soaked;\n"
    /* Relief : ombrage à part, rapport de la lumière du soleil sur la normale inclinée à celle sur la
     * face plate ; les creux foncent et les bosses s'éclairent, quel que soit l'ombrage peint. Relief
     * fort : écart plus grand, et un petit reflet du soleil sur les bosses au soleil. */
    "    if (has_relief) {\n"
    "        let base = 0.3 - 0.15 * strong;\n"
    "        let bumped_light = base + (1.0 - base) * max(dot(normal, view.sun.xyz), 0.0) * shadow;\n"
    "        let flat_light = base + (1.0 - base) * max(dot(shade_normal, view.sun.xyz), 0.0) * shadow;\n"
    "        lit *= clamp(bumped_light / flat_light, 0.5 - 0.15 * strong, 1.5 + 0.4 * strong);\n"
    "        let half_way = normalize(view.sun.xyz - normalize(input.world));\n"
    "        lit += view.sun_color.rgb * shadow * pow(max(dot(normal, half_way), 0.0), 18.0) * 0.12 * strong * view.sun.w;\n"
    "    }\n"
    "    if (gloss.x > 0.0) {\n"
    "        let eye = -normalize(input.world);\n"
    "        if (dot(mirror, view.sun.xyz) > 0.0) {\n"
    "            shine += view.sun_color.rgb * shadow * pow(max(dot(mirror, normalize(view.sun.xyz + eye)), 0.0), gloss.y);\n"
    "        }\n"
    "        let fresnel = mix(0.35, 1.0, pow(1.0 - max(dot(mirror, eye), 0.0), 5.0));\n"
    "        lit += shine * gloss.x * fresnel;\n"
    /* Sol mouillé : il renvoie la lumière du ciel (ambiante et soleil), d'autant plus qu'il est vu
     * de loin ; la nuit, ce reflet est sombre. Sol sec : poids nul, le ciel n'est pas calculé. */
    "        let sky_weight = fresnel * (view.sky.w * 0.08 + puddle * 0.35 + flat_water * 0.3 + crest * 0.15) * step(0.5, gloss.x);\n"
    "        if (sky_weight > 0.0) {\n"
    "            var sky_light = (vec3f(view.sun_color.a) * 1.4 + view.sun_color.rgb * 0.5) * view.sky.rgb;\n"
    "            if (view.sky_zenith.a >= 1.0) {\n"
    "                sky_light = sky_color(view, reflect(-eye, mirror));\n"
    "            }\n"
    "            lit = mix(lit, sky_light, sky_weight);\n"
    "        }\n"
    "        if (material == 3u) {\n"
    "            lit = car_coat(view, lit, color.rgb, mirror, eye, shadow, input.world);\n"
    "        }\n"
    "    }\n"
    /* Marquage dans l'alpha pour la passe des reflets du décor (ft_render_webgpu_post.c) : 1 sec ; de 1 à
     * 0,5 sol mouillé et à plat (route, bas-côtés), sous 0,5 eau ; l'écart à 1 ou à 0,5 donne la force du
     * reflet, troublée par les ronds des gouttes. */
    "    var mark = 1.0;\n"
    "    if (flat_water > 0.0) {\n"
    "        mark = 0.5 - 0.4 * flat_water * (1.0 - 0.5 * crest);\n"
    "    } else if (view.sky.w >= 0.5) {\n"
    "        mark = 1.0 - 0.5 * flat_wet * mix(0.25, 1.0, puddle);\n"
    "    }\n"
    "    return vec4f(film(view, lit), mark);\n"
    "}\n"
    ,
    /* Flaques (Driveclub pour référence) : de l'eau claire sur l'asphalte. Elle renvoie le ciel (et le
     * décor : reflets en espace écran, qui remplacent ce ciel là où ils touchent) d'autant plus qu'elle
     * est vue à ras (Fresnel) ; vue d'en haut, on voit à travers l'asphalte trempé. Les phares et les
     * lampadaires éclairent ce fond et font briller la surface (reflet net et halo). Ronds de pluie, petit
     * clapot et rides des roues (wake_slope) agitent la surface. water : part d'eau du pixel (bord
     * adouci). Rend la couleur et le marquage des reflets (sous 0,5 : eau ; plus près de 0,5 quand
     * l'eau est vue d'en haut ou agitée, ce qui affaiblit le reflet du décor). */
    "fn puddle_water(input: VertexOutput, view: View, albedo: vec3f, water: f32, wx: vec3f, open: f32, shadow: f32) -> vec4f {\n"
    "    let ground = input.world.xz + view.camera.xz;\n"
    "    let eye = normalize(input.world);\n"
    "    var normal = vec3f(0.0, 1.0, 0.0);\n"
    "    let near = 1.0 - smoothstep(0.4, 0.9, length(wx));\n"
    "    if ((u32(view.shadow_info.w) & 4u) != 0u) {\n"
    "        let ripple = rain_ripple(ground, view.camera.w, rain_amount(view)) * near;\n"
    "        normal = normalize(normal + vec3f(ripple.x, 0.0, ripple.y) * 0.18);\n"
    "    }\n"
    "    let chop = vec2f(value_noise(ground / 9.0 + view.camera.w * 0.6), value_noise(ground / 9.0 + vec2f(5.0, 3.0) - view.camera.w * 0.5)) - 0.5;\n"
    "    normal = normalize(normal + vec3f(chop.x, 0.0, chop.y) * mix(0.03, 0.1, open) * near);\n"
    "    let swell = vec2f(value_noise(ground / 70.0 + view.camera.w * 0.12), value_noise(ground / 70.0 + vec2f(11.0, 7.0) - view.camera.w * 0.1)) - 0.5;\n"
    "    normal = normalize(normal + vec3f(swell.x, 0.0, swell.y) * 0.12 * open);\n"
    "    let wake = wake_slope(view, input.world.xz, ground) * mix(0.35, 1.0, near);\n"
    "    normal = normalize(normal + vec3f(wake.x, 0.0, wake.y) * 0.6);\n"
    "    var glow = vec3f(0.0);\n"
    "    var lamp_shine = vec3f(0.0);\n"
    "    let lamps = water_lights(view, input.world, normal, &glow, &lamp_shine);\n"
    "    let sunlight = max(view.sun.y, 0.0) * shadow;\n"
    "    let floor_light = vec3f(view.sun_color.a) + view.sun_color.rgb * sunlight + lamps * 1.1;\n"
    "    let floor_color = albedo * floor_light * mix(mix(0.42, 0.34, water), 1.0, open);\n"
    "    let r = reflect(eye, normal);\n"
    "    let zenith = (vec3f(view.sun_color.a) * 1.2 + view.sun_color.rgb * 0.35) * view.sky.rgb;\n"
    "    var env = vec3f(0.0);\n"
    "    if (view.sky_zenith.a < 1.0) {\n"
    "        let sky_point = r.xz / (r.y + 0.25) * 2.2 + view.camera.xz / 900.0 + vec2f(view.camera.w * 0.02, 0.0);\n"
    "        let clouds = value_noise(sky_point) * 0.6 + value_noise(sky_point * 2.3 + vec2f(3.0, 1.0)) * 0.4;\n"
    "        let sky_top = mix(zenith * vec3f(0.38, 0.43, 0.52), zenith * vec3f(1.05, 1.08, 1.12), smoothstep(0.35, 0.8, clouds));\n"
    "        env = mix(zenith * vec3f(0.95, 1.0, 1.08), sky_top, smoothstep(0.0, 0.7, r.y));\n"
    "    } else {\n"
    "        env = sky_color(view, r);\n"
    "    }\n"
    "    let fresnel = pow(1.0 - clamp(dot(normal, -eye), 0.0, 1.0), 4.0);\n"
    "    let mirror = water * mix(mix(0.2, 0.95, fresnel), mix(0.06, 0.9, fresnel), open);\n"
    "    var shine = vec3f(0.0);\n"
    "    shine += lamp_shine;\n"
    "    shine += view.sun_color.rgb * sunlight * pow(max(dot(r, view.sun.xyz), 0.0), mix(600.0, 2500.0, open)) * 4.0;\n"
    "    var color = mix(floor_color, env, mirror) + (shine * 3.0 + glow * 0.35) * water;\n"
    /* Rides vues d'en haut, où l'eau reflète peu : les pentes tournées vers la caméra renvoient plus de
     * ciel (claires), les autres moins (sombres) ; l'eau brassée blanchit un peu. */
    "    let facing = dot(wake.xy, -normalize(eye.xz + vec2f(1e-4, 0.0)));\n"
    "    color *= 1.0 + clamp(facing, -1.0, 1.0) * 0.45 * water;\n"
    "    color = mix(color, floor_light * vec3f(0.55, 0.58, 0.6) + env * 0.3, min(wake.z * 0.25, 0.35) * water);\n"
    "    return vec4f(color, 0.5 - 0.49 * water * mix(mix(0.15, 0.06, open), 1.0, fresnel) * (1.0 - 0.6 * min(wake.z, 1.0)));\n"
    "}\n"
    ,
    /* Rides des roues (ft_render_splashes.c, GpuView.wakes) : depuis chaque point de passage, un train
     * de crêtes espacées d'environ 1,2 m qui s'élargit (environ 3 m/s) et s'amortit avec le temps et la distance ; tout près et
     * juste après le passage, l'eau est brassée (bruit). at : pixel par rapport à la caméra ; ground :
     * le même dans le monde. Rend la pente de la surface (xy) et son agitation (z). */
    "fn wake_slope(view: View, at: vec2f, ground: vec2f) -> vec3f {\n"
    "    var slope = vec2f(0.0);\n"
    "    var stir = 0.0;\n"
    "    let count = min(u32(view.ambient_sky.w), 48u);\n"
    "    for (var index = 0u; index < count; index = index + 1u) {\n"
    "        let wake = view.wakes[index];\n"
    "        if (wake.w <= 0.0) {\n"
    "            continue;\n"
    "        }\n"
    "        let delta = at - wake.xy;\n"
    "        let d = max(length(delta), 0.001);\n"
    "        let radius = 4.0 + wake.z * 30.0;\n"
    "        let behind = radius - d;\n"
    "        if (behind < -3.0) {\n"
    "            continue;\n"
    "        }\n"
    "        let fade = wake.w * exp(-wake.z * 1.1) / (1.0 + d * 0.015);\n"
    "        let train = smoothstep(-3.0, 0.0, behind) * (1.0 - smoothstep(6.0, 6.0 + radius * 0.7, behind));\n"
    "        slope += delta / d * train * sin(behind * 0.55) * fade;\n"
    "        let churn = fade * exp(-wake.z * 4.0) * (1.0 - smoothstep(4.0, 14.0, d));\n"
    "        slope += (vec2f(value_noise(ground / 4.0 + f32(index) * 7.3 + wake.z * 2.0), value_noise(ground / 4.0 + vec2f(4.1, 9.7) - wake.z * 2.0)) - 0.5) * churn * 2.0;\n"
    "        stir += train * fade + churn;\n"
    "    }\n"
    "    return vec3f(slope, stir);\n"
    "}\n"
    /* Contour des flaques : bruit fixe dans le monde, déformé (bords irréguliers), en taches de
     * quelques longueurs de voiture. */
    /* Hachage des cases du contour : x puis y mélangés l'un après l'autre. Celui de noise_hash (x et y
     * multipliés puis combinés) laisse des alignements, qui coupaient les flaques en ligne droite. */
    "fn shape_hash(cell: vec2f) -> f32 {\n"
    "    var h = bitcast<u32>(i32(cell.x)) * 0x8da6b343u;\n"
    "    h = (h ^ (h >> 16u)) * 0x7feb352du;\n"
    "    h = h ^ (bitcast<u32>(i32(cell.y)) * 0xd8163841u);\n"
    "    h = (h ^ (h >> 15u)) * 0x846ca68bu;\n"
    "    return f32((h ^ (h >> 16u)) & 0xffffu) / 65535.0;\n"
    "}\n"
    "fn shape_noise(point: vec2f) -> f32 {\n"
    "    let cell = floor(point);\n"
    "    let t = fract(point);\n"
    "    let s = t * t * (3.0 - 2.0 * t);\n"
    "    return mix(mix(shape_hash(cell), shape_hash(cell + vec2f(1.0, 0.0)), s.x),\n"
    "               mix(shape_hash(cell + vec2f(0.0, 1.0)), shape_hash(cell + vec2f(1.0, 1.0)), s.x), s.y);\n"
    "}\n"
    "fn rain_amount(view: View) -> f32 {\n"
    "    return select(1.0, view.grade.w, view.grade.w > 0.0);\n"
    "}\n"
    "fn puddle_shape(view: View, world: vec3f) -> f32 {\n"
    "    let ground = world.xz + view.camera.xz;\n"
    "    let q = ground / 130.0 + vec2f(shape_noise(ground / 260.0), shape_noise(ground / 260.0 + vec2f(9.0, 4.0))) * 1.3;\n"
    "    return shape_noise(q) * 0.72 + shape_noise(q * 2.7) * 0.22 + shape_noise(q * 9.0) * 0.06;\n"
    "}\n"
    ,
    /* Part d'eau du pixel (x) et assombrissement de la frange trempée autour (y) : contour fixe dans le
     * monde, sur le sol à plat (la route admet de légères pentes, les bas-côtés non) ; bord adouci
     * selon la taille du pixel au sol. Le seuil suit la force de la pluie : flaques plus grandes sous
     * un déluge, petites et rares sous la bruine. */
    "fn puddle_cover(input: VertexOutput, view: View, face_normal: vec3f, wx: vec3f) -> vec2f {\n"
    "    let road = (input.page >> 24u) == 1u;\n"
    "    let level_ground = smoothstep(select(0.93, 0.55, road), select(0.97, 0.7, road), abs(face_normal.y));\n"
    "    let shape = puddle_shape(view, input.world);\n"
    "    let edge = 0.012 + length(wx) * 0.0015;\n"
    "    let rise = 0.06 * clamp((rain_amount(view) - 1.0) / 1.6, -1.0, 1.0);\n"
    "    return vec2f(smoothstep(0.61 - rise - edge, 0.61 - rise + edge, shape) * level_ground,\n"
    "                 1.0 - 0.4 * smoothstep(0.5 - rise, 0.6 - rise, shape) * level_ground);\n"
    "}\n"
    "fn demo_puddle_shade(input: VertexOutput, front_facing: bool, wx: vec3f, wy: vec3f, tx: vec2f, ty: vec2f, depth_gradient: vec2f) -> vec4f {\n"
    "    let view = views[input.view];\n"
    "    let depth = max(input.puddle_depth, 0.0);\n"
    "    if ((u32(view.shadow_info.w) & 16u) != 0u) {\n"
    "        return vec4f(mix(vec3f(0.02, 0.15, 0.8), vec3f(1.0, 0.7, 0.05), clamp(depth / 30.0, 0.0, 1.0)), 1.0);\n"
    "    }\n"
    "    var bottom = input;\n"
    "    bottom.page = (input.page & 0xffffffu) | (1u << 24u);\n"
    "    let albedo = opaque_color(bottom, front_facing, tx, ty).rgb;\n"
    "    return puddle_water(input, view, albedo, smoothstep(0.0, 0.6, depth), wx, 0.0,\n"
    "                        select(1.0, sun_shadow(view, input.world), view.shadow_info.x > 0.5));\n"
    "}\n"
    ,
    "@fragment fn fragment_opaque(input: VertexOutput, @builtin(front_facing) front_facing: bool)\n"
    "    -> @location(0) vec4f {\n"
    "    return opaque_shade(input, front_facing);\n"
    "}\n"
    "fn opaque_shade(input: VertexOutput, front_facing: bool) -> vec4f {\n"
    "    let wx = dpdx(input.world);\n"
    "    let wy = dpdy(input.world);\n"
    "    let tx = dpdx(input.texel);\n"
    "    let ty = dpdy(input.texel);\n"
    "    let depth_gradient = vec2f(dpdx(input.puddle_depth), dpdy(input.puddle_depth));\n"
    "    if ((input.page >> 24u) == 7u) {\n"
    "        return weather_tint(input, demo_puddle_shade(input, front_facing, wx, wy, tx, ty, depth_gradient));\n"
    "    }\n"
    "    let color = opaque_color(input, front_facing, tx, ty);\n"
    "    if (views[input.view].lights.z > 0.5) {\n"
    "        return material_view(select(input.page >> 24u, 5u, is_water(input)), color, u32(views[input.view].lights.w));\n"
    "    }\n"
    "    return weather_tint(input, apply_light(input, color, wx, wy, tx, ty));\n"
    "}\n"
    ,
    /* Reflets en espace écran (docs/SSR_PLAN.md) : la couleur, plus la position du pixel par rapport à
     * la caméra et le rang de sa vue plus un. */
    "struct OpaqueOutput { @location(0) color: vec4f, @location(1) position: vec4f };\n"
    "@fragment fn fragment_opaque_positions(input: VertexOutput, @builtin(front_facing) front_facing: bool)\n"
    "    -> OpaqueOutput {\n"
    "    var output: OpaqueOutput;\n"
    "    output.color = opaque_shade(input, front_facing);\n"
    "    output.position = vec4f(input.world, f32(input.view + 1u));\n"
    "    return output;\n"
    "}\n"
    ,
    /* Relief (docs/MATERIALS_PLAN.md, étape 4) : la clarté de la page en couleurs vraies (lissée, au
     * niveau réduit qui convient à la distance) tient lieu de hauteur, clair en saillie ; sa pente,
     * mesurée dans la texture entre les voisins d'un texel (ou de l'empreinte du pixel au loin), incline
     * la normale le long des axes de la texture sur la face (repère tiré des dérivées de la position et
     * des coordonnées, d'après Schüler, « Normal Mapping Without Precomputed Tangents », 2013). Relief
     * doux de près, effacé au loin, sans scintillement. */
    "fn relief_height(input: VertexOutput, texel: vec2f, tx: vec2f, ty: vec2f) -> f32 {\n"
    "    let low = floor(input.bounds.xy) + vec2f(0.5);\n"
    "    let high = max(low, ceil(input.bounds.zw) - vec2f(0.5));\n"
    "    let c = textureSampleGrad(colors, color_sampler, clamp(texel, low, high) / 256.0,\n"
    "                              i32(input.page & 0xffffu), tx / 256.0, ty / 256.0).rgb;\n"
    "    return dot(c, vec3f(0.3, 0.59, 0.11));\n"
    "}\n"
    "fn relief_normal(input: VertexOutput, normal: vec3f, wx: vec3f, wy: vec3f, tx: vec2f, ty: vec2f, gain: f32) -> vec3f {\n"
    "    let step = max(1.0, max(length(tx), length(ty)));\n"
    "    let du = vec2f(step, 0.0);\n"
    "    let dv = vec2f(0.0, step);\n"
    "    let gu = (relief_height(input, input.texel + du, tx, ty) - relief_height(input, input.texel - du, tx, ty)) / (2.0 * step);\n"
    "    let gv = (relief_height(input, input.texel + dv, tx, ty) - relief_height(input, input.texel - dv, tx, ty)) / (2.0 * step);\n"
    "    let p1 = cross(wy, normal);\n"
    "    let p2 = cross(normal, wx);\n"
    "    let t = p1 * tx.x + p2 * ty.x;\n"
    "    let b = p1 * tx.y + p2 * ty.y;\n"
    "    let scale = inverseSqrt(max(max(dot(t, t), dot(b, b)), 1e-20));\n"
    "    return normalize(normal - (gu * t + gv * b) * scale * gain);\n"
    "}\n"
    ,
    /* Impacts de pluie (d'après l'effet Pluie de codex-glass, rendu au plus près du réel) : trois couches
     * décalées de cases de 40 unités, une goutte par case et par cycle (1,25 par seconde), tombée à un
     * endroit et un instant tirés au hasard, d'une taille au hasard (de 0,35 à 1). Son onde part vite puis
     * ralentit ; derrière le front, deux ou trois crêtes fines (longueur d'onde de 2,5 unités) qui
     * s'aplatissent en s'élargissant. Rend la pente de la surface d'eau (xy, plan x, z) et la hauteur des
     * crêtes (z). L'onde reste dans sa case. Force de la pluie (amount, 1 pour celle d'origine) : trois
     * couches par unité, jusqu'à six ; la dernière, partielle, a des ondes plus faibles. */
    "fn rain_ripple(ground: vec2f, time: f32, amount: f32) -> vec3f {\n"
    "    var result = vec3f(0.0);\n"
    "    let layers = 3.0 * amount;\n"
    "    for (var layer = 0; layer < 6; layer++) {\n"
    "        let weight = clamp(layers - f32(layer), 0.0, 1.0);\n"
    "        if (weight <= 0.0) {\n"
    "            break;\n"
    "        }\n"
    "        let p = ground / 40.0 + vec2f(f32(layer) * 0.33, f32(layer) * 0.61);\n"
    "        let cell = floor(p);\n"
    "        let cycle = time * 1.25 + noise_hash(cell + vec2f(f32(layer) * 101.0, 7.0));\n"
    "        let seed = cell + vec2f(floor(cycle) * 17.0, f32(layer) * 53.0);\n"
    "        let center = cell + 0.1 + 0.8 * vec2f(noise_hash(seed), noise_hash(seed + vec2f(31.0, 0.0)));\n"
    "        let size = 0.35 + 0.65 * noise_hash(seed + vec2f(0.0, 47.0));\n"
    "        let age = fract(cycle);\n"
    "        let delta = (p - center) * 40.0;\n"
    "        let d = max(length(delta), 0.001);\n"
    "        let behind = 1.0 + 14.0 * size * pow(age, 0.6) - d;\n"
    "        let train = smoothstep(-0.8, 0.0, behind) * (1.0 - smoothstep(2.0, 7.0, behind));\n"
    "        let wave = train * sin(behind * 2.5) * size * (1.0 - age) * (1.0 - age) * weight;\n"
    "        result += vec3f(delta / d * wave, max(wave, 0.0));\n"
    "    }\n"
    "    return result;\n"
    "}\n"
    ,
    /* Flaques (docs/MATERIALS_PLAN.md, étape 2) : sur la route et les bas-côtés mouillés, à plat, là où
     * un bruit fixe dans le monde (plan horizontal x, z) dépasse un seuil ; bord adouci. Hachage en
     * entiers : un sinus de grand argument n'est pas assez précis loin de l'origine (bords en escalier). */
    "fn noise_hash(cell: vec2f) -> f32 {\n"
    "    var h = bitcast<u32>(i32(cell.x)) * 0x8da6b343u ^ bitcast<u32>(i32(cell.y)) * 0xd8163841u;\n"
    "    h = (h ^ (h >> 15u)) * 0x2c1b3c6du;\n"
    "    h = (h ^ (h >> 12u)) * 0x297a2d39u;\n"
    "    return f32((h ^ (h >> 15u)) & 0xffffu) / 65535.0;\n"
    "}\n"
    "fn value_noise(point: vec2f) -> f32 {\n"
    "    let cell = floor(point);\n"
    "    let t = fract(point);\n"
    "    let s = t * t * (3.0 - 2.0 * t);\n"
    "    return mix(mix(noise_hash(cell), noise_hash(cell + vec2f(1.0, 0.0)), s.x),\n"
    "               mix(noise_hash(cell + vec2f(0.0, 1.0)), noise_hash(cell + vec2f(1.0, 1.0)), s.x), s.y);\n"
    "}\n"
    "fn puddle_amount(input: VertexOutput, view: View, normal: vec3f) -> f32 {\n"
    "    let material = input.page >> 24u;\n"
    "    if ((u32(view.shadow_info.w) & 1u) == 0u || view.sky.w < 0.5 || (material != 1u && material != 2u)) {\n"
    "        return 0.0;\n"
    "    }\n"
    /* Flaques en volume : contour et eau à part (puddle_shape, puddle_water). */
    "    if ((u32(view.shadow_info.w) & 8u) != 0u) {\n"
    "        return 0.0;\n"
    "    }\n"
    "    let ground = (input.world.xz + view.camera.xz) / 260.0;\n"
    "    let n = value_noise(ground) * 0.65 + value_noise(ground * 2.7 + vec2f(17.0, 5.0)) * 0.35;\n"
    "    return smoothstep(0.55, 0.63, n) * view.sky.w * smoothstep(0.85, 0.95, abs(normal.y));\n"
    "}\n"
    /* Reflet de la face (docs/MATERIALS_PLAN.md) : force (x), finesse (y), clarté de la couleur (z) ;
     * le sol mouillé (sky.w) brille davantage et fonce. */
    "fn surface_gloss(input: VertexOutput, view: View) -> vec3f {\n"
    "    if ((u32(view.shadow_info.w) & 1u) == 0u) {\n"
    "        return vec3f(0.0, 1.0, 1.0);\n"
    "    }\n"
    "    let wet = view.sky.w;\n"
    "    if (is_water(input)) {\n"
    "        return vec3f(1.0, 150.0, 0.85);\n"
    "    }\n"
    "    switch (input.page >> 24u) {\n"
    "        case 1u: { return vec3f(mix(0.12, 2.5, wet), mix(24.0, 90.0, wet), mix(1.0, 0.45, wet)); }\n"
    "        case 2u: { return vec3f(mix(0.04, 1.0, wet), mix(10.0, 30.0, wet), mix(1.0, 0.7, wet)); }\n"
    "        case 3u: { return vec3f(0.45 + 0.15 * wet, 220.0, 1.0); }\n"
    "        case 4u: { return vec3f(mix(0.03, 0.08, wet), mix(8.0, 20.0, wet), mix(1.0, 0.8, wet)); }\n"
    "        default: { return vec3f(mix(0.03, 0.25, wet), mix(10.0, 20.0, wet), mix(1.0, 0.8, wet)); }\n"
    "    }\n"
    "}\n"
    "fn is_water(input: VertexOutput) -> bool {\n"
    "    if ((input.page >> 24u) == 5u || (input.page >> 24u) == 7u) {\n"
    "        return true;\n"
    "    }\n"
    "    let page = input.page & 0xffffu;\n"
    "    return ((animated_pages[page / 128u][(page / 32u) % 4u] >> (page % 32u)) & 1u) != 0u;\n"
    "}\n"
    "fn material_view(material: u32, color: vec4f, only: u32) -> vec4f {\n"
    "    let h = (material * 2654435761u) >> 8u;\n"
    "    var tone = vec3f(f32(h & 255u), f32((h >> 8u) & 255u), f32((h >> 16u) & 255u)) / 255.0;\n"
    "    if (only < 256u) {\n"
    "        tone = select(vec3f(0.15), vec3f(1.0), material == only);\n"
    "    }\n"
    "    return vec4f(tone * (0.6 + 0.4 * dot(color.rgb, vec3f(0.33))), 1.0);\n"
    "}\n"
    "fn opaque_color(input: VertexOutput, front_facing: bool, ddx: vec2f, ddy: vec2f) -> vec4f {\n"
    "    if (is_back_face(input, front_facing)) {\n"
    "        discard;\n"
    "    }\n"
    /* Face 19 du 3dfx : la couleur 0 est découpée. */
    "    if (((input.page >> 16u) & 0xffu) == 8u && texel_index(input) == 0u) {\n"
    "        discard;\n"
    "    }\n"
    "    if ((input.cull & 8u) != 0u || pack_layer(input) != 0u) {\n"
    "        return sample_colors(input, ddx, ddy);\n"
    "    }\n"
    "    if (is_smooth(input)) {\n"
    "        return smooth_palette(input);\n"
    "    }\n"
    "    return palette_color(input.view, texel_index(input));\n"
    "}\n"
    ,
    "@fragment fn fragment_blended(input: VertexOutput, @builtin(front_facing) front_facing: bool)\n"
    "    -> @location(0) vec4f {\n"
    "    let wx = dpdx(input.world);\n"
    "    let wy = dpdy(input.world);\n"
    "    let color = blended_color(input, front_facing, dpdx(input.texel), dpdy(input.texel));\n"
    /* Sprites de taille fixe (flèche du joueur, noms, éclats des lampadaires) et sprites lumineux
     * (étoiles du turbo, éclats des plots) : repères et lueurs, ni assombris par le moment ni teintés
     * par la météo. */
    "    let kind = (input.page >> 16u) & 0xffu;\n"
    "    if (kind == 5u) {\n"
    "        return color;\n"
    "    }\n"
    /* Lueur : la nuit, elle s'ajoute à la lumière au lieu de la masquer (son fond gris assombrissait la
     * route éclairée par les phares), d'autant plus que la nuit est sombre ; de jour, inchangée. */
    "    if ((input.page >> 24u) == 6u) {\n"
    "        let daylight = clamp(dot(views[input.view].sky.rgb, vec3f(0.299, 0.587, 0.114)), 0.0, 1.0);\n"
    "        return vec4f(color.rgb * mix(0.6, 1.0, daylight), color.a * daylight);\n"
    "    }\n"
    "    var rgb = color.rgb * views[input.view].sky.rgb;\n"
    /* Faces translucides ou en surimpression texturées (corps des plots, drapeau de départ) et sprites de
     * fumée : éclairés aussi par les lumières de la scène (phares, lampes, plots), la nuit. */
    "    if (kind <= 1u && color.a > 0.0) {\n"
    "        var normal = normalize(cross(wx, wy));\n"
    "        if (dot(normal, input.world) > 0.0) {\n"
    "            normal = -normal;\n"
    "        }\n"
    "        if ((u32(views[input.view].shadow_info.w) & 32u) != 0u && dot(input.smooth_normal, input.smooth_normal) > 0.0) {\n"
    "            normal = normalize(input.smooth_normal) * sign(dot(input.smooth_normal, normal));\n"
    "        }\n"
    "        var shine = vec3f(0.0);\n"
    "        rgb += color.rgb * point_lights(views[input.view], input.world, normal, vec3f(0.0), 1.0, &shine);\n"
    "    }\n"
    "    return weather_tint(input, vec4f(rgb, color.a));\n"
    "}\n"
    /** @brief Calcule la contribution premultipliee et l'opacite du fragment.
     * @param input Fragment et coordonnees de texture.
     * @param front_facing Orientation de la face.
     * @param ddx Derivee horizontale de la texture.
     * @param ddy Derivee verticale de la texture.
     * @return RGB emis et alpha d'absorption, conserves sans pack. */
    "fn blended_color(input: VertexOutput, front_facing: bool, ddx: vec2f, ddy: vec2f) -> vec4f {\n"
    /* Ombres dynamiques actives : les ombres d'origine (faces sombres posées au sol, tracées à la
     * façon du jeu logiciel ou de la version 3dfx) disparaissent. */
    "    let original_shadow = ((input.page >> 16u) & 0xffu) == 2u || ((input.page >> 16u) & 0xffu) == 11u;\n"
    "    if (original_shadow && views[input.view].shadow_info.x > 0.5) {\n"
    "        discard;\n"
    "    }\n"
    "    if (is_back_face(input, front_facing)) {\n"
    "        discard;\n"
    "    }\n"
    "    let kind = (input.page >> 16u) & 0xffu;\n"
    "    var row: u32;\n"
    /* Mélanges 3dfx : additif (alpha nul : écran + couleur) ; assombrissant (noir d'alpha l'intensité). */
    "    if (kind == 10u) {\n"
    "        return vec4f(mix(vec3f(0.0, 0.0, 1.0), vec3f(1.0), input.texel.y) * (128.0 / 255.0), 0.0);\n"
    "    }\n"
    "    if (kind == 11u) {\n"
    "        let shade = palette_color(input.view, input.page & 255u);\n"
    "        return vec4f(shade.rgb * (127.0 / 255.0), 127.0 / 255.0);\n"
    "    }\n"
    "    if (kind == 6u || kind == 7u) {\n"
    /* Découpe sur la couleur 0, comme les sprites du 3dfx (commandes 26 et 27). */
    "        if (texel_index(input) == 0u) { discard; }\n"
    "        var texel = palette_color(input.view, texel_index(input));\n"
    "        if (is_smooth(input)) { texel = smooth_palette(input); }\n"
    /* Le pack fournit aussi la couleur des effets 3dfx, avec le meme melange
     * et la meme decoupe ; un alpha HD nul garde la couleur du jeu. */
    "        if (pack_layer(input) != 0u) {\n"
    "            let pack = sample_pack(input, ddx, ddy);\n"
    "            texel = vec4f(mix(texel.rgb, to_srgb(pack.rgb), pack.a), texel.a);\n"
    "        }\n"
    "        if (kind == 6u) { return vec4f(texel.rgb, 0.0); }\n"
    "        return vec4f(0.0, 0.0, 0.0, dot(texel.rgb, vec3f(0.299, 0.587, 0.114)));\n"
    "    }\n"
    "    if (kind == 3u) {\n"
    "        let color = palette[input.view * 256u + (input.page & 255u)];\n"
    "        return vec4f(f32((color >> 16u) & 255u), f32((color >> 8u) & 255u), f32(color & 255u), 255.0) / 255.0;\n"
    "    }\n"
    "    if (kind == 12u) {\n"
    "        let first = f32(input.page & 255u);\n"
    "        let last = f32((input.page >> 8u) & 255u);\n"
    "        row = 256u + u32(round(mix(first, last, clamp(input.texel.y, 0.0, 1.0))));\n"
    "    } else if (kind == 2u || kind == 4u) {\n"
    "        row = 256u + (input.page & 255u);\n"
    "    } else if (kind == 5u) {\n"
    "        if (is_smooth(input)) {\n"
    "            return smooth_material(input, 512u);\n"
    "        }\n"
    "        row = 512u + texel_index(input);\n"
    "    } else {\n"
    /* Faces translucides ou en surimpression texturées (drapeau de la ligne de départ, couleur 0
     * découpée) : l'image du pack donne la couleur ; la transparence reste celle du texel d'origine
     * (couleur prémultipliée, comme les lignes de mélange). Une case sans image dans le pack garde la
     * couleur du mélange du jeu, pas celle de son texel : le feuillage de Lost Ruins, aux texels dorés,
     * est vert une fois mélangé. */
    "        var material = materials[input.view * 768u + kind * 256u + texel_index(input)];\n"
    "        if (is_smooth(input)) {\n"
    "            material = smooth_material(input, kind * 256u);\n"
    "        }\n"
    /* Les sprites peuvent emettre plus que leur alpha, voire avec un alpha nul.
     * Separer force lumineuse et opacite conserve cette composante additive.
     * Les faces de maillage gardent leur convention premultipliee. */
    "        let sprite = (input.cull & 1u) == 0u;\n"
    "        if (pack_layer(input) != 0u && (material.a > 0.0 || sprite)) {\n"
    "            let pack = sample_pack(input, ddx, ddy);\n"
    "            let strength = select(material.a, max(material.a, max(material.r, max(material.g, material.b))), sprite);\n"
    "            return vec4f(mix(material.rgb, to_srgb(pack.rgb) * strength, pack.a), material.a);\n"
    "        }\n"
    "        return material;\n"
    "    }\n"
    "    return materials[input.view * 768u + row];\n"
    "}\n"
    ,
    /* Ciel (docs/SKY_PLAN.md) dans une direction du monde (y vers le haut) : dégradé de l'horizon au
     * zénith, brume plus sombre sous l'horizon, soleil (disque et halo) caché sous les nuages ; nuages
     * fixes dans le ciel, couches de bruit projetées sur un plafond, d'autant plus denses que la
     * couverture est forte, éclairés du côté du soleil ; étoiles de nuit par ciel clair. */
    "fn sky_color(view: View, direction: vec3f) -> vec3f {\n"
    "    let up = direction.y;\n"
    "    let zenith = view.sky_zenith.rgb;\n"
    "    let horizon = view.sky_horizon.rgb;\n"
    "    let cover = view.sky_horizon.a;\n"
    "    var color = mix(horizon, zenith, pow(clamp(up, 0.0, 1.0), 0.55));\n"
    "    color = mix(color, horizon * 0.55, smoothstep(0.0, 0.25, -up));\n"
    "    let toward = max(dot(direction, view.sun.xyz), 0.0);\n"
    "    let sun_visible = (1.0 - cover) * smoothstep(-0.05, 0.05, view.sun.y) * (1.0 - step(1.5, view.sky_zenith.a));\n"
    "    color += view.sun_color.rgb * sun_visible * (pow(toward, 8.0) * 0.18 + pow(toward, 90.0) * 0.5 + smoothstep(0.9993, 0.9997, toward) * 2.5);\n"
    /* La lune (docs/ATMOSPHERE_PLAN.md, étape 4) : la nuit, dans la direction de la lumière de la nuit,
     * un disque gris-bleu aux mers sombres (bruit fixe sur le disque) dont la part éclairée suit sa
     * phase (ambient_ground.w : position du terminateur, de -1 nouvelle lune à 1 pleine lune ; 0,55
     * gibbeuse), et un halo léger ; voilée par les nuages. */
    "    var moon = vec4f(0.0);\n"
    "    var moon_halo = vec3f(0.0);\n"
    "    if (view.sky_zenith.a >= 1.5 && view.sun.y > 0.0) {\n"
    "        let side = normalize(cross(view.sun.xyz, vec3f(0.0, 1.0, 0.0)));\n"
    "        let lp = vec2f(dot(direction, side), dot(direction, cross(side, view.sun.xyz))) / 0.021;\n"
    "        let r2 = dot(lp, lp);\n"
    "        let lit = smoothstep(-0.15, 0.15, lp.x + view.ambient_ground.w * sqrt(max(1.0 - r2, 0.0)));\n"
    "        let seas = 0.78 + 0.22 * value_noise(lp * 2.5 + vec2f(3.0, 7.0));\n"
    "        let veil = 1.0 - 0.85 * cover;\n"
    "        moon = vec4f(vec3f(0.86, 0.88, 0.95) * seas * mix(0.06, 1.0, lit),\n"
    "                     (1.0 - smoothstep(0.85, 1.0, r2)) * step(0.5, toward) * veil);\n"
    "        moon_halo = vec3f(0.35, 0.4, 0.55) * (pow(toward, 600.0) * 0.25 + pow(toward, 60.0) * 0.04) * veil;\n"
    "    }\n"
    "    if (up > 0.0) {\n"
    "        let plane = direction.xz / (up + 0.12) * 1.6 - view.grade.yz * view.camera.w;\n"
    "        let n = value_noise(plane) * 0.5 + value_noise(plane * 2.1 + vec2f(5.0, 2.0)) * 0.3 + value_noise(plane * 5.3 + vec2f(1.0, 9.0)) * 0.2;\n"
    "        let density = smoothstep(1.0 - cover - 0.1, 1.0 - cover + 0.3, n) * smoothstep(0.0, 0.12, up);\n"
    "        let lit = 0.75 + 0.35 * pow(toward, 3.0) * (1.0 - cover);\n"
    "        let cloud = mix(horizon, vec3f(dot(horizon, vec3f(0.33))), 0.5) * lit * mix(1.15, 0.8, cover * n);\n"
    "        color = mix(color, cloud, density);\n"
    "        let star = step(0.997, noise_hash(floor((plane + view.grade.yz * view.camera.w) * 60.0))) * (view.sky_zenith.a - 1.0) * (1.0 - density);\n"
    "        color += vec3f(star * smoothstep(0.1, 0.4, up));\n"
    "    }\n"
    /* La lune n'est pas assombrie comme le ciel de nuit (multiplicateur sky). */
    "    return mix(color * view.sky.rgb, moon.rgb, moon.a) + moon_halo;\n"
    "}\n"
    /* Fond d'une vue élargie : un triangle qui couvre la fenêtre de la vue, de la couleur de son
     * fond dans la palette (les vues ne sont lues qu'au traitement des sommets) ; avec le ciel
     * (docs/SKY_PLAN.md), le ciel dans la direction de chaque pixel. */
    "struct FillOutput { @builtin(position) position: vec4f, @location(0) @interpolate(flat) color: u32,\n"
    "    @location(1) @interpolate(flat) tint: vec4f, @location(2) ndc: vec2f, @location(3) @interpolate(flat) view: u32 };\n"
    "@vertex fn vertex_fill(@builtin(vertex_index) index: u32, @builtin(instance_index) view_index: u32)\n"
    "    -> FillOutput {\n"
    "    let corner = vec2f(f32((index << 1u) & 2u), f32(index & 2u));\n"
    "    var output: FillOutput;\n"
    "    output.position = vec4f(corner * 2.0 - 1.0, 0.0, 1.0);\n"
    "    output.ndc = corner * 2.0 - 1.0;\n"
    "    output.view = view_index;\n"
    "    output.color = view_index * 256u + (u32(views[view_index].fill.x) & 255u);\n"
    "    output.tint = vec4f(views[view_index].tint.rgb * views[view_index].sky.rgb, views[view_index].tint.a);\n"
    "    return output;\n"
    "}\n"
    "@fragment fn fragment_fill(input: FillOutput) -> @location(0) vec4f {\n"
    "    let view = views[input.view];\n"
    "    if (view.sky_zenith.a >= 1.0) {\n"
    "        let along = vec2f((input.ndc.x - view.projection.x) / view.projection.y,\n"
    "                          (input.ndc.y - view.projection.z) / view.projection.w);\n"
    "        let direction = normalize(view.r0.xyz * along.x + view.r1.xyz * along.y + view.r2.xyz);\n"
    "        return vec4f(film(view, sky_color(view, direction)) * view.tint.rgb + vec3f(view.tint.a), 1.0);\n"
    "    }\n"
    "    let color = palette[input.color];\n"
    "    let rgb = vec3f(f32((color >> 16u) & 255u), f32((color >> 8u) & 255u), f32(color & 255u)) / 255.0;\n"
    "    return vec4f(rgb * input.tint.rgb + vec3f(input.tint.a), 1.0);\n"
    "}\n"
};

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
 * @brief Tampon de la carte graphique, rempli par la file de commandes.
 * @param size Taille en octets.
 * @param usage Emplois du tampon.
 * @return Le tampon.
 */
static WGPUBuffer create_buffer(uint64_t size, WGPUBufferUsage usage)
{
    WGPUBufferDescriptor descriptor = WGPU_BUFFER_DESCRIPTOR_INIT;

    descriptor.size = size;
    descriptor.usage = usage | WGPUBufferUsage_CopyDst;
    return wgpuDeviceCreateBuffer(s_device, &descriptor);
}

/**
 * @brief Shader WGSL entier : les morceaux de s_shader_vertex_source puis de s_shader_fragment_source.
 * @return Chaîne à libérer par SDL_free, ou NULL si la mémoire manque.
 */
static char *join_shader_source(void)
{
    size_t size = 1;
    size_t index;
    char *source;

    for (index = 0; index < SDL_arraysize(s_shader_vertex_source); ++index) {
        size += SDL_strlen(s_shader_vertex_source[index]);
    }
    for (index = 0; index < SDL_arraysize(s_shader_fragment_source); ++index) {
        size += SDL_strlen(s_shader_fragment_source[index]);
    }
    source = (char *)SDL_malloc(size);
    if (source == NULL) {
        return NULL;
    }
    source[0] = '\0';
    for (index = 0; index < SDL_arraysize(s_shader_vertex_source); ++index) {
        SDL_strlcat(source, s_shader_vertex_source[index], size);
    }
    for (index = 0; index < SDL_arraysize(s_shader_fragment_source); ++index) {
        SDL_strlcat(source, s_shader_fragment_source[index], size);
    }
    return source;
}

/**
 * @brief Crée un pipeline du tracé des vues dans ses quatre variantes : un échantillon par pixel ou
 *        quatre (MSAA), puis les mêmes avec la cible des positions en deuxième cible.
 * @param descriptor Description du pipeline à un échantillon, sans la cible des positions.
 * @param positions_entry Point d'entrée du fragment qui écrit aussi la position, ou NULL : la cible
 *        des positions est alors gardée telle quelle (faces mélangées, fond, particules).
 * @param pipelines Les quatre variantes (index : MSAA + 2 × positions), compilées à leur premier usage.
 * @param recipe Reçoit la recette du jeu.
 */
static void create_pipeline_set(const WGPURenderPipelineDescriptor *descriptor, const char *positions_entry,
                                 WGPURenderPipeline pipelines[4], PipelineRecipe *recipe)
{
    recipe->descriptor = *descriptor;
    recipe->fragment = *descriptor->fragment;
    recipe->target = descriptor->fragment->targets[0];
    recipe->has_blend = recipe->target.blend != NULL;
    if (recipe->has_blend) {
        recipe->blend = *recipe->target.blend;
        recipe->target.blend = &recipe->blend;
    }
    recipe->fragment.targets = &recipe->target;
    recipe->descriptor.fragment = &recipe->fragment;
    recipe->depth = *descriptor->depthStencil;
    recipe->descriptor.depthStencil = &recipe->depth;
    if (recipe->descriptor.vertex.bufferCount > 0) {
        recipe->descriptor.vertex.buffers = &s_vertex_layout;
    }
    wgpuPipelineLayoutAddRef(recipe->descriptor.layout);
    wgpuShaderModuleAddRef(recipe->descriptor.vertex.module);
    recipe->positions_entry = positions_entry;
    recipe->pipelines = pipelines;
}

/**
 * @brief Variante d'un jeu de pipelines, compilée à son premier usage : à quatre échantillons par
 *        pixel (MSAA) si demandé, avec la cible des positions en deuxième cible si demandé.
 * @param recipe Recette du jeu.
 * @param index Variante (MSAA + 2 × positions).
 * @return Le pipeline, ou NULL s'il ne se compile pas.
 */
static WGPURenderPipeline pipeline_variant(PipelineRecipe *recipe, int index)
{
    WGPURenderPipelineDescriptor variant;
    WGPUFragmentState fragment;
    WGPUColorTargetState targets[2];

    if (recipe->pipelines == NULL || recipe->pipelines[index] != NULL) {
        return recipe->pipelines != NULL ? recipe->pipelines[index] : NULL;
    }
    variant = recipe->descriptor;
    fragment = recipe->fragment;
    targets[0] = recipe->target;
    targets[1] = targets[0];
    targets[1].format = WGPUTextureFormat_RGBA16Float;
    targets[1].blend = NULL;
    targets[1].writeMask = recipe->positions_entry != NULL ? WGPUColorWriteMask_All : WGPUColorWriteMask_None;
    variant.multisample.count = (index & 1) != 0 ? FT_RENDER_WEBGPU_POST_SAMPLES : 1;
    if ((index & 2) != 0) {
        fragment.targetCount = 2;
        fragment.targets = targets;
        if (recipe->positions_entry != NULL) {
            fragment.entryPoint = string_view(recipe->positions_entry);
        }
    }
    variant.fragment = &fragment;
    recipe->pipelines[index] = wgpuDeviceCreateRenderPipeline(s_device, &variant);
    return recipe->pipelines[index];
}

/**
 * @brief Libère une recette et les variantes compilées.
 * @param recipe Recette.
 */
static void release_recipe(PipelineRecipe *recipe)
{
    int index;

    if (recipe->pipelines != NULL) {
        for (index = 0; index < 4; ++index) {
            if (recipe->pipelines[index] != NULL) {
                wgpuRenderPipelineRelease(recipe->pipelines[index]);
                recipe->pipelines[index] = NULL;
            }
        }
        wgpuPipelineLayoutRelease(recipe->descriptor.layout);
        wgpuShaderModuleRelease(recipe->descriptor.vertex.module);
    }
    SDL_zerop(recipe);
}

/**
 * @brief Pipelines du tracé 3D (faces opaques, faces mélangées, fond, cartes d'ombre) et
 *        dispositions des liaisons.
 * @param color_format Format de la surface de la fenêtre.
 * @return 1 en cas de succès, 0 sinon.
 */
static int create_pipelines(WGPUTextureFormat color_format)
{
    WGPUShaderSourceWGSL wgsl = WGPU_SHADER_SOURCE_WGSL_INIT;
    WGPUShaderModuleDescriptor module_descriptor = WGPU_SHADER_MODULE_DESCRIPTOR_INIT;
    WGPUShaderModule module;
    WGPUBindGroupLayoutEntry frame_entries[8] = { WGPU_BIND_GROUP_LAYOUT_ENTRY_INIT,
        WGPU_BIND_GROUP_LAYOUT_ENTRY_INIT, WGPU_BIND_GROUP_LAYOUT_ENTRY_INIT,
        WGPU_BIND_GROUP_LAYOUT_ENTRY_INIT, WGPU_BIND_GROUP_LAYOUT_ENTRY_INIT,
        WGPU_BIND_GROUP_LAYOUT_ENTRY_INIT, WGPU_BIND_GROUP_LAYOUT_ENTRY_INIT,
        WGPU_BIND_GROUP_LAYOUT_ENTRY_INIT };
    WGPUBindGroupLayoutEntry page_entries[5] = { WGPU_BIND_GROUP_LAYOUT_ENTRY_INIT,
        WGPU_BIND_GROUP_LAYOUT_ENTRY_INIT, WGPU_BIND_GROUP_LAYOUT_ENTRY_INIT, WGPU_BIND_GROUP_LAYOUT_ENTRY_INIT,
        WGPU_BIND_GROUP_LAYOUT_ENTRY_INIT };
    WGPUBindGroupLayoutDescriptor layout_descriptor = WGPU_BIND_GROUP_LAYOUT_DESCRIPTOR_INIT;
    WGPUBindGroupLayout layouts[2];
    WGPUPipelineLayoutDescriptor pipeline_layout_descriptor = WGPU_PIPELINE_LAYOUT_DESCRIPTOR_INIT;
    WGPUPipelineLayout pipeline_layout;
    WGPUVertexAttribute *attributes = s_vertex_attributes;
    WGPUVertexBufferLayout vertex_layout = WGPU_VERTEX_BUFFER_LAYOUT_INIT;
    WGPUColorTargetState target = WGPU_COLOR_TARGET_STATE_INIT;
    WGPUBlendState blend = WGPU_BLEND_STATE_INIT;
    WGPUFragmentState fragment = WGPU_FRAGMENT_STATE_INIT;
    WGPUDepthStencilState depth = WGPU_DEPTH_STENCIL_STATE_INIT;
    WGPURenderPipelineDescriptor pipeline_descriptor = WGPU_RENDER_PIPELINE_DESCRIPTOR_INIT;
    int index;
    char *source = join_shader_source();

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

    for (index = 0; index < 4; ++index) {
        frame_entries[index].binding = (uint32_t)index;
        frame_entries[index].visibility = index >= 2 ? WGPUShaderStage_Fragment : WGPUShaderStage_Vertex;
        frame_entries[index].buffer.type = WGPUBufferBindingType_ReadOnlyStorage;
    }
    /* Échantillonneur des pages en couleurs vraies (mipmaps). */
    frame_entries[4].binding = 4;
    frame_entries[4].visibility = WGPUShaderStage_Fragment;
    frame_entries[4].sampler.type = WGPUSamplerBindingType_Filtering;
    /* Les vues servent aussi aux pixels (soleil, carte d'ombre) ; cartes d'ombre et leur comparaison. */
    frame_entries[0].visibility = WGPUShaderStage_Vertex | WGPUShaderStage_Fragment;
    frame_entries[5].binding = 5;
    frame_entries[5].visibility = WGPUShaderStage_Fragment;
    frame_entries[5].texture.sampleType = WGPUTextureSampleType_Depth;
    frame_entries[5].texture.viewDimension = WGPUTextureViewDimension_2DArray;
    frame_entries[6].binding = 6;
    frame_entries[6].visibility = WGPUShaderStage_Fragment;
    frame_entries[6].sampler.type = WGPUSamplerBindingType_Comparison;
    /* Sources de lumière de l'image (étape 8). */
    frame_entries[7].binding = 7;
    frame_entries[7].visibility = WGPUShaderStage_Vertex | WGPUShaderStage_Fragment;
    frame_entries[7].buffer.type = WGPUBufferBindingType_ReadOnlyStorage;
    layout_descriptor.entryCount = 8;
    layout_descriptor.entries = frame_entries;
    s_frame_layout = wgpuDeviceCreateBindGroupLayout(s_device, &layout_descriptor);
    /* Pages du jeu (numéros de couleur), puis les mêmes en couleurs vraies avec leurs niveaux. */
    page_entries[0].binding = 0;
    page_entries[0].visibility = WGPUShaderStage_Fragment;
    page_entries[0].texture.sampleType = WGPUTextureSampleType_Uint;
    page_entries[0].texture.viewDimension = WGPUTextureViewDimension_2DArray;
    page_entries[1].binding = 1;
    page_entries[1].visibility = WGPUShaderStage_Fragment;
    page_entries[1].texture.sampleType = WGPUTextureSampleType_Float;
    page_entries[1].texture.viewDimension = WGPUTextureViewDimension_2DArray;
    /* Images du pack de textures (les pages en couleurs vraies sans pack). */
    page_entries[2] = page_entries[1];
    page_entries[2].binding = 2;
    /* Pages animées (eau), bit par page (docs/MATERIALS_PLAN.md). */
    page_entries[3].binding = 3;
    page_entries[3].visibility = WGPUShaderStage_Fragment;
    page_entries[3].buffer.type = WGPUBufferBindingType_Uniform;
    /* Couche du pack de chaque page (docs/TEXTURE_PACKS_PLAN.md). */
    page_entries[4] = page_entries[3];
    page_entries[4].binding = 4;
    layout_descriptor.entryCount = 5;
    layout_descriptor.entries = page_entries;
    s_pages_layout = wgpuDeviceCreateBindGroupLayout(s_device, &layout_descriptor);
    layouts[0] = s_frame_layout;
    layouts[1] = s_pages_layout;
    pipeline_layout_descriptor.bindGroupLayoutCount = 2;
    pipeline_layout_descriptor.bindGroupLayouts = layouts;
    pipeline_layout = wgpuDeviceCreatePipelineLayout(s_device, &pipeline_layout_descriptor);

    for (index = 0; index < (int)SDL_arraysize(s_vertex_attributes); ++index) {
        WGPUVertexAttribute blank = WGPU_VERTEX_ATTRIBUTE_INIT;

        s_vertex_attributes[index] = blank;
    }
    attributes[0].format = WGPUVertexFormat_Float32x3;
    attributes[0].offset = 0;
    attributes[0].shaderLocation = 0;
    attributes[1].format = WGPUVertexFormat_Float32x2;
    attributes[1].offset = 12;
    attributes[1].shaderLocation = 1;
    attributes[2].format = WGPUVertexFormat_Uint32;
    attributes[2].offset = 20;
    attributes[2].shaderLocation = 2;
    attributes[3].format = WGPUVertexFormat_Float32x2;
    attributes[3].offset = 24;
    attributes[3].shaderLocation = 3;
    attributes[4].format = WGPUVertexFormat_Float32x3;
    attributes[4].offset = 32;
    attributes[4].shaderLocation = 4;
    attributes[5].format = WGPUVertexFormat_Float32x3;
    attributes[5].offset = 44;
    attributes[5].shaderLocation = 5;
    attributes[6].format = WGPUVertexFormat_Float32x4;
    attributes[6].offset = 56;
    attributes[6].shaderLocation = 6;
    attributes[7].format = WGPUVertexFormat_Float32;
    attributes[7].offset = offsetof(SceneVertex, puddle_depth);
    attributes[7].shaderLocation = 7;
    attributes[8].format = WGPUVertexFormat_Float32x3;
    attributes[8].offset = offsetof(SceneVertex, normal);
    attributes[8].shaderLocation = 8;
    vertex_layout.stepMode = WGPUVertexStepMode_Vertex;
    vertex_layout.arrayStride = sizeof(SceneVertex);
    vertex_layout.attributeCount = SDL_arraysize(s_vertex_attributes);
    vertex_layout.attributes = attributes;
    s_vertex_layout = vertex_layout;

    target.format = color_format;
    fragment.module = module;
    fragment.entryPoint = string_view("fragment_opaque");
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
    create_pipeline_set(&pipeline_descriptor, "fragment_opaque_positions", s_opaque_pipelines, &s_recipes[0]);

    /* Faces mélangées : couleur + (1 - a) × écran, sans écrire la profondeur ; légèrement
     * avancées pour ne pas se battre avec le sol (ombres posées dessus). */
    blend.color.operation = WGPUBlendOperation_Add;
    blend.color.srcFactor = WGPUBlendFactor_One;
    blend.color.dstFactor = WGPUBlendFactor_OneMinusSrcAlpha;
    blend.alpha.operation = WGPUBlendOperation_Add;
    blend.alpha.srcFactor = WGPUBlendFactor_Zero;
    blend.alpha.dstFactor = WGPUBlendFactor_One;
    target.blend = &blend;
    fragment.entryPoint = string_view("fragment_blended");
    depth.depthWriteEnabled = WGPUOptionalBool_False;
    depth.depthCompare = WGPUCompareFunction_GreaterEqual;
    depth.depthBiasSlopeScale = 1.0f;
    create_pipeline_set(&pipeline_descriptor, NULL, s_blended_pipelines, &s_recipes[1]);
    wgpuPipelineLayoutRelease(pipeline_layout);

    /* Fond des vues élargies : seulement les tampons de l'image (groupe 0), sans profondeur ni
     * tampon de sommets. */
    pipeline_layout_descriptor.bindGroupLayoutCount = 1;
    pipeline_layout = wgpuDeviceCreatePipelineLayout(s_device, &pipeline_layout_descriptor);
    target.blend = NULL;
    fragment.entryPoint = string_view("fragment_fill");
    depth.depthWriteEnabled = WGPUOptionalBool_False;
    depth.depthCompare = WGPUCompareFunction_Always;
    depth.depthBiasSlopeScale = 0.0f;
    pipeline_descriptor.layout = pipeline_layout;
    pipeline_descriptor.vertex.entryPoint = string_view("vertex_fill");
    pipeline_descriptor.vertex.bufferCount = 0;
    pipeline_descriptor.vertex.buffers = NULL;
    create_pipeline_set(&pipeline_descriptor, NULL, s_fill_pipelines, &s_recipes[2]);
    /* Carte d'ombre : profondeur seule, vue du soleil (la plus petite l'emporte), sans pixels ; son
     * groupe 0 n'a que les vues et les objets. */
    wgpuPipelineLayoutRelease(pipeline_layout);
    layout_descriptor.entryCount = 2;
    layout_descriptor.entries = frame_entries;
    s_shadow_frame_layout = wgpuDeviceCreateBindGroupLayout(s_device, &layout_descriptor);
    /* Groupe 1 : les pages du jeu de textures, pour le test des faces découpées. */
    layouts[0] = s_shadow_frame_layout;
    layouts[1] = s_pages_layout;
    pipeline_layout_descriptor.bindGroupLayoutCount = 2;
    pipeline_layout_descriptor.bindGroupLayouts = layouts;
    pipeline_layout = wgpuDeviceCreatePipelineLayout(s_device, &pipeline_layout_descriptor);
    pipeline_descriptor.layout = pipeline_layout;
    pipeline_descriptor.vertex.bufferCount = 1;
    pipeline_descriptor.vertex.buffers = &vertex_layout;
    pipeline_descriptor.fragment = &fragment;
    fragment.targetCount = 0;
    fragment.targets = NULL;
    depth.depthWriteEnabled = WGPUOptionalBool_True;
    depth.depthCompare = WGPUCompareFunction_Less;
    for (index = 0; index < 2; ++index) {
        fragment.entryPoint = string_view(index == 0 ? "fragment_shadow_opaque" : "fragment_shadow_blended");
        pipeline_descriptor.vertex.entryPoint = string_view("vertex_shadow");
        s_shadow_pipelines[index][0] = wgpuDeviceCreateRenderPipeline(s_device, &pipeline_descriptor);
        pipeline_descriptor.vertex.entryPoint = string_view("vertex_shadow_far");
        s_shadow_pipelines[index][1] = wgpuDeviceCreateRenderPipeline(s_device, &pipeline_descriptor);
    }
    pipeline_descriptor.fragment = NULL;
    wgpuPipelineLayoutRelease(pipeline_layout);
    wgpuShaderModuleRelease(module);
    /* La variante la plus simple tout de suite : elle vérifie que le shader se compile. */
    if (pipeline_variant(&s_recipes[0], 0) == NULL) {
        return 0;
    }
    return s_shadow_pipelines[0][0] != NULL && s_shadow_pipelines[0][1] != NULL && s_shadow_pipelines[1][0] != NULL &&
           s_shadow_pipelines[1][1] != NULL;
}

/** Côté d'une couche de la carte d'ombre, en texels. */
#define SHADOW_MAP_SIZE 2048
/** Tuiles par côté d'une couche quand les vues ombrées sont plus nombreuses que les couches. */
#define SHADOW_TILES_PER_SIDE 2

/** Tuile de la carte d'ombre d'une vue : sa couche (-1 : vue sans ombre), son coin et son côté en
 *  fraction de la couche. */
typedef struct ShadowTile {
    int layer;
    float x;
    float y;
    float size;
} ShadowTile;

/**
 * @brief Budget des ombres (docs/MULTIPLAYER_PLAN.md, étape 6) : tuile de la n-ième vue ombrée. Jusqu'à
 *        SHADOW_LAYERS vues, chacune a une couche entière ; au-delà (écran partagé à plusieurs), chaque
 *        couche est coupée en tuiles d'un quart : toutes les vues gardent leur ombre, moins fine, sans
 *        mémoire de plus.
 * @param rank Rang de la vue parmi les vues ombrées.
 * @param count Nombre de vues ombrées de l'image.
 * @return Sa tuile, ou une tuile sans couche s'il n'en reste pas.
 */
static ShadowTile shadow_tile(int rank, int count)
{
    ShadowTile tile = { -1, 0.0f, 0.0f, 1.0f };
    int per_layer = SHADOW_TILES_PER_SIDE * SHADOW_TILES_PER_SIDE;

    if (count <= SHADOW_LAYERS) {
        tile.layer = rank;
    } else if (rank < SHADOW_LAYERS * per_layer) {
        tile.layer = rank / per_layer;
        tile.size = 1.0f / SHADOW_TILES_PER_SIDE;
        tile.x = (float)(rank % SHADOW_TILES_PER_SIDE) * tile.size;
        tile.y = (float)(rank % per_layer / SHADOW_TILES_PER_SIDE) * tile.size;
    }
    return tile;
}
/** Demi-largeur couverte autour de la caméra par la cascade fine, en unités du monde ; la cascade large
 *  en couvre SHADOW_FAR_FACTOR fois plus (SHADOW_FAR_SCALE du shader : son inverse). */
#define SHADOW_HALF_WIDTH 1000.0
#define SHADOW_FAR_FACTOR 4.0
/** Profondeur couverte vue du soleil, en unités du monde, devant la caméra (côté soleil) et derrière
 *  elle. Très large côté soleil : la coupure suit la caméra, et une haute falaise coupée ne porterait
 *  que l'ombre de son pied, qui s'allongerait à mesure que la caméra approche. */
#define SHADOW_DEPTH_TOWARD_SUN 20000.0
#define SHADOW_DEPTH_BEYOND 3000.0

/**
 * @brief Crée les cartes d'ombre (SHADOW_LAYERS couches, partagées en tuiles entre les vues de course
 *        ombrées : shadow_tile) et leur comparaison de profondeur.
 * @return 1 en cas de succès, 0 sinon.
 */
static int create_shadow_resources(void)
{
    WGPUTextureDescriptor descriptor = WGPU_TEXTURE_DESCRIPTOR_INIT;
    WGPUTextureViewDescriptor view_descriptor = WGPU_TEXTURE_VIEW_DESCRIPTOR_INIT;
    WGPUSamplerDescriptor sampler_descriptor = WGPU_SAMPLER_DESCRIPTOR_INIT;
    int layer;

    descriptor.usage = WGPUTextureUsage_RenderAttachment | WGPUTextureUsage_TextureBinding;
    descriptor.dimension = WGPUTextureDimension_2D;
    descriptor.size.width = SHADOW_MAP_SIZE;
    descriptor.size.height = SHADOW_MAP_SIZE;
    descriptor.size.depthOrArrayLayers = SHADOW_LAYERS * SHADOW_CASCADES;
    descriptor.format = WGPUTextureFormat_Depth32Float;
    s_shadow_texture = wgpuDeviceCreateTexture(s_device, &descriptor);
    if (s_shadow_texture == NULL) {
        return 0;
    }
    view_descriptor.dimension = WGPUTextureViewDimension_2DArray;
    view_descriptor.arrayLayerCount = SHADOW_LAYERS * SHADOW_CASCADES;
    s_shadow_array_view = wgpuTextureCreateView(s_shadow_texture, &view_descriptor);
    for (layer = 0; layer < SHADOW_LAYERS * SHADOW_CASCADES; ++layer) {
        view_descriptor.dimension = WGPUTextureViewDimension_2D;
        view_descriptor.baseArrayLayer = (uint32_t)layer;
        view_descriptor.arrayLayerCount = 1;
        s_shadow_layer_views[layer] = wgpuTextureCreateView(s_shadow_texture, &view_descriptor);
    }
    /* Comparaison lissée : quatre texels voisins (bord d'ombre adouci). */
    sampler_descriptor.magFilter = WGPUFilterMode_Linear;
    sampler_descriptor.minFilter = WGPUFilterMode_Linear;
    sampler_descriptor.compare = WGPUCompareFunction_LessEqual;
    s_shadow_sampler = wgpuDeviceCreateSampler(s_device, &sampler_descriptor);
    return s_shadow_array_view != NULL && s_shadow_sampler != NULL;
}

/** @brief Libère les cartes d'ombre, leurs vues, leur comparaison et leur tracé. */
static void release_shadow_resources(void)
{
    int layer;

    for (layer = 0; layer < SHADOW_LAYERS * SHADOW_CASCADES; ++layer) {
        if (s_shadow_layer_views[layer] != NULL) {
            wgpuTextureViewRelease(s_shadow_layer_views[layer]);
            s_shadow_layer_views[layer] = NULL;
        }
    }
    if (s_shadow_array_view != NULL) {
        wgpuTextureViewRelease(s_shadow_array_view);
        s_shadow_array_view = NULL;
    }
    if (s_shadow_texture != NULL) {
        wgpuTextureRelease(s_shadow_texture);
        s_shadow_texture = NULL;
    }
    if (s_shadow_sampler != NULL) {
        wgpuSamplerRelease(s_shadow_sampler);
        s_shadow_sampler = NULL;
    }
    for (layer = 0; layer < SHADOW_CASCADES * 2; ++layer) {
        if (s_shadow_pipelines[layer / SHADOW_CASCADES][layer % SHADOW_CASCADES] != NULL) {
            wgpuRenderPipelineRelease(s_shadow_pipelines[layer / SHADOW_CASCADES][layer % SHADOW_CASCADES]);
            s_shadow_pipelines[layer / SHADOW_CASCADES][layer % SHADOW_CASCADES] = NULL;
        }
    }
    if (s_shadow_frame_group != NULL) {
        wgpuBindGroupRelease(s_shadow_frame_group);
        s_shadow_frame_group = NULL;
    }
    if (s_shadow_frame_layout != NULL) {
        wgpuBindGroupLayoutRelease(s_shadow_frame_layout);
        s_shadow_frame_layout = NULL;
    }
}

/**
 * @brief Ciel d'une vue (docs/SKY_PLAN.md) : couleurs du circuit au moment choisi ; sous la pluie et
 *        l'orage, couvert gris et sombre, sous la neige couvert clair ; nuages épars sinon.
 * @param sun Soleil du circuit.
 * @param out Vue, dont sky_zenith et sky_horizon sont remplis.
 */
static void set_view_sky(const FtRenderSun *sun, GpuView *out)
{
    int weather = ft_render_option_get(FT_RENDER_OPTION_WEATHER);
    float grey = weather == 3 ? 0.78f : weather == 2 ? 0.34f : 0.5f;
    float overcast = weather != 0 ? 1.0f : 0.0f;
    float light = sun->stars > 0.0f ? 0.06f : 0.35f + 0.65f * sun->ambient;
    float cover = weather != 0 ? (weather == 2 ? 0.95f : 0.85f) : 0.35f;
    float chosen = (float)ft_render_lights_cloud_cover();
    int channel;

    /* NUAGES (docs/ATMOSPHERE_PLAN.md, étape 5) : la couverture choisie ; au-delà de 0,6, le ciel se
     * couvre de gris. */
    if (chosen >= 0.0f) {
        float grey_share = (chosen - 0.6f) / 0.4f;

        cover = chosen;
        grey_share = grey_share < 0.0f ? 0.0f : grey_share;
        overcast = overcast > grey_share ? overcast : grey_share;
    }
    for (channel = 0; channel < 3; ++channel) {
        float zenith = sun->zenith[channel] + (grey * light * 0.85f - sun->zenith[channel]) * overcast;
        float horizon = sun->horizon[channel] + (grey * light * 1.25f - sun->horizon[channel]) * overcast;

        out->sky_zenith[channel] = zenith;
        out->sky_horizon[channel] = horizon;
    }
    out->sky_zenith[3] = 1.0f + sun->stars * (1.0f - overcast);
    out->sky_horizon[3] = cover;
}

/**
 * @brief Soleil et carte d'ombre d'une vue (étape 7) : direction et couleur du soleil du circuit, axes
 *        de la projection orthogonale vue du soleil, centrée sur la caméra et calée sur les texels
 *        de la carte (l'ombre ne scintille pas quand la caméra avance).
 * @param view Vue de la scène (position de sa caméra).
 * @param tile Tuile de la carte d'ombre de la vue (couche -1 : sans ombre).
 * @param out Vue pour le shader, dont les champs sun, sun_color, shadow_axes, shadow_info et shadow_tile
 *        sont remplis.
 */
static void build_light(const FtRenderSceneView *view, const ShadowTile *tile, GpuView *out)
{
    FtRenderSun sun;
    double forward[3];
    double right[3];
    double up[3];
    double length;
    double texel = 2.0 * SHADOW_HALF_WIDTH / (SHADOW_MAP_SIZE * tile->size);
    double far_texel = texel * SHADOW_FAR_FACTOR;
    int shadows = ft_render_option_effective(FT_RENDER_OPTION_SHADOWS);
    int axis;

    if (ft_render_option_get(FT_RENDER_OPTION_LIGHTING) == 0 || !view->is_race_view) {
        return;
    }
    ft_render_lights_sun(&sun);
    if (ft_render_option_effective(FT_RENDER_OPTION_SKY) != 0) {
        set_view_sky(&sun, out);
    }
    out->sky[0] = sun.sky[0];
    out->sky[1] = sun.sky[1];
    out->sky[2] = sun.sky[2];
    out->sun[0] = sun.direction[0];
    out->sun[1] = sun.direction[1];
    out->sun[2] = sun.direction[2];
    out->sun[3] = sun.strength;
    out->sun_color[0] = sun.color[0];
    out->sun_color[1] = sun.color[1];
    out->sun_color[2] = sun.color[2];
    out->sun_color[3] = sun.ambient;
    for (axis = 0; axis < 3; ++axis) {
        out->ambient_sky[axis] = sun.ambient_sky[axis];
        out->ambient_ground[axis] = sun.ambient_ground[axis];
    }
    /* Phase de la lune (PHASE DE LA LUNE) : terminateur à 2 × part éclairée - 1 (pleine : un peu au-delà
     * du bord, aucune ombre sur le disque) ; d'origine, gibbeuse. */
    {
        int phase = ft_render_option_effective(FT_RENDER_OPTION_MOON_PHASE);

        out->ambient_ground[3] = phase == 0 ? 0.55f : phase == 10 ? 1.3f : 0.2f * (float)phase - 1.0f;
    }
    out->grade[0] = ft_render_option_effective(FT_RENDER_OPTION_FILM_LOOK) != 0 ? 1.0f : 0.0f;
    /* Force de la pluie (RAIN AMOUNT) : impacts au sol et taille des flaques. */
    out->grade[3] = (float)ft_render_lights_rain_amount();
    /* NUAGES choisis : au-delà de 0,35 de couverture, ils voilent le soleil (moins de lumière directe,
     * un peu plus de lumière du ciel) ; le vent les fait dériver (grade.yz, en unités du plan des
     * nuages par seconde, docs/ATMOSPHERE_PLAN.md, étape 5). */
    {
        double cover = ft_render_lights_cloud_cover();
        double wind[2];

        if (cover >= 0.0) {
            float veil = cover > 0.35 ? (float)((cover - 0.35) / 0.65) : 0.0f;

            for (axis = 0; axis < 3; ++axis) {
                out->sun_color[axis] *= 1.0f - 0.65f * veil;
                out->ambient_sky[axis] *= 1.0f + 0.35f * veil;
            }
        }
        ft_render_lights_wind(wind);
        out->grade[1] = (float)(wind[0] * 0.0001);
        out->grade[2] = (float)(wind[1] * 0.0001);
    }
    /* Reflets selon la matière et relief (docs/MATERIALS_PLAN.md) ; avec les reflets, la pluie et l'orage
     * ajoutés mouillent le sol, la neige un peu. */
    if (ft_render_option_effective(FT_RENDER_OPTION_REFLECTIONS) != 0) {
        int weather = ft_render_option_get(FT_RENDER_OPTION_WEATHER);

        out->shadow_info[3] = 1.0f;
        out->sky[3] = weather == 1 || weather == 2 ? 1.0f : weather == 3 ? 0.3f : 0.0f;
        /* Flaques (docs/SKY_PLAN.md, étape 3) : miroirs au contour fixe sur le sol mouillé, à la place
         * des taches de puddle_amount. */
        out->shadow_info[3] += 8.0f;
    }
    if (ft_render_option_effective(FT_RENDER_OPTION_RELIEF) != 0) {
        out->shadow_info[3] += 2.0f;
        out->effects[0] = (float)ft_render_option_effective(FT_RENDER_OPTION_RELIEF) /
                          (float)(ft_render_option_value_count(FT_RENDER_OPTION_RELIEF) - 1);
    }
    if (ft_render_option_effective(FT_RENDER_OPTION_RIPPLES) != 0) {
        out->shadow_info[3] += 4.0f;
    }
    /* Surfaces lisses (bit 32) : la lumière suit les normales lissées des coins. */
    if (ft_render_option_effective(FT_RENDER_OPTION_SMOOTH_SURFACES) != 0) {
        out->shadow_info[3] += 32.0f;
    }
    if (shadows == 0 || tile->layer < 0) {
        return;
    }
    /* Axes vus du soleil : regard vers -soleil, droite horizontale, haut perpendiculaire. */
    forward[0] = -sun.direction[0];
    forward[1] = -sun.direction[1];
    forward[2] = -sun.direction[2];
    right[0] = forward[2];
    right[1] = 0.0;
    right[2] = -forward[0];
    length = sqrt(right[0] * right[0] + right[2] * right[2]);
    if (length < 1e-6) {
        right[0] = 1.0;
        right[2] = 0.0;
        length = 1.0;
    }
    right[0] /= length;
    right[2] /= length;
    up[0] = right[1] * forward[2] - right[2] * forward[1];
    up[1] = right[2] * forward[0] - right[0] * forward[2];
    up[2] = right[0] * forward[1] - right[1] * forward[0];
    for (axis = 0; axis < 3; ++axis) {
        out->shadow_axes[0][axis] = (float)(right[axis] / SHADOW_HALF_WIDTH);
        out->shadow_axes[1][axis] = (float)(up[axis] / SHADOW_HALF_WIDTH);
        out->shadow_axes[2][axis] = (float)(forward[axis] / (SHADOW_DEPTH_TOWARD_SUN + SHADOW_DEPTH_BEYOND));
    }
    /* Calage sur les texels : les deux cascades, de même centre, suivent la caméra par pas d'un texel
     * de la cascade large, multiple de celui de la fine. */
    {
        const double *camera = view->camera.position;
        double along_right = right[0] * camera[0] + right[1] * camera[1] + right[2] * camera[2];
        double along_up = up[0] * camera[0] + up[1] * camera[1] + up[2] * camera[2];

        out->shadow_axes[0][3] = (float)((along_right - floor(along_right / far_texel) * far_texel) / SHADOW_HALF_WIDTH);
        out->shadow_axes[1][3] = (float)((along_up - floor(along_up / far_texel) * far_texel) / SHADOW_HALF_WIDTH);
    }
    out->shadow_axes[2][3] = (float)(SHADOW_DEPTH_TOWARD_SUN / (SHADOW_DEPTH_TOWARD_SUN + SHADOW_DEPTH_BEYOND));
    out->shadow_info[0] = 1.0f;
    out->shadow_info[1] = (float)tile->layer;
    out->shadow_tile[0] = tile->x;
    out->shadow_tile[1] = tile->y;
    out->shadow_tile[2] = tile->size;
    out->shadow_tile[3] = 0.5f / (SHADOW_MAP_SIZE * tile->size);
    /* Biais de profondeur : 3,6 unités du monde en ombres détaillées, 1,2 sinon. */
    out->shadow_info[2] = (float)((shadows == 2 ? 3.6 : 1.2) / (SHADOW_DEPTH_TOWARD_SUN + SHADOW_DEPTH_BEYOND));
    /* Ombres douces (curseur, docs/ATMOSPHERE_PLAN.md) : force, texel et profondeur de la carte en
     * unités du monde. */
    out->effects[1] = (float)ft_render_option_effective(FT_RENDER_OPTION_SOFT_SHADOWS) /
                      (float)(ft_render_option_value_count(FT_RENDER_OPTION_SOFT_SHADOWS) - 1);
    out->effects[2] = (float)texel;
    out->effects[3] = (float)(SHADOW_DEPTH_TOWARD_SUN + SHADOW_DEPTH_BEYOND);
}

/**
 * @brief (Re)crée le groupe 0 du tracé : vues, objets, palettes, lignes de mélange, et
 *        l'échantillonneur des pages en couleurs vraies, refait quand l'anisotrope change.
 * @param anisotropy Anisotrope de l'échantillonneur (1 : aucun, jusqu'à 16).
 * @return 1 en cas de succès, 0 sinon.
 */
static int create_frame_group(int anisotropy)
{
    WGPUBindGroupEntry entries[8] = { WGPU_BIND_GROUP_ENTRY_INIT, WGPU_BIND_GROUP_ENTRY_INIT,
                                      WGPU_BIND_GROUP_ENTRY_INIT, WGPU_BIND_GROUP_ENTRY_INIT,
                                      WGPU_BIND_GROUP_ENTRY_INIT, WGPU_BIND_GROUP_ENTRY_INIT,
                                      WGPU_BIND_GROUP_ENTRY_INIT, WGPU_BIND_GROUP_ENTRY_INIT };
    WGPUBindGroupDescriptor descriptor = WGPU_BIND_GROUP_DESCRIPTOR_INIT;
    WGPUSamplerDescriptor sampler_descriptor = WGPU_SAMPLER_DESCRIPTOR_INIT;

    if (s_frame_group != NULL) {
        wgpuBindGroupRelease(s_frame_group);
        s_frame_group = NULL;
    }
    if (s_color_sampler != NULL) {
        wgpuSamplerRelease(s_color_sampler);
    }
    /* Pages bouclées comme dans le jeu ; lissage entre texels et entre niveaux. */
    sampler_descriptor.addressModeU = WGPUAddressMode_Repeat;
    sampler_descriptor.addressModeV = WGPUAddressMode_Repeat;
    sampler_descriptor.magFilter = WGPUFilterMode_Linear;
    sampler_descriptor.minFilter = WGPUFilterMode_Linear;
    sampler_descriptor.mipmapFilter = WGPUMipmapFilterMode_Linear;
    sampler_descriptor.maxAnisotropy = (uint16_t)anisotropy;
    s_color_sampler = wgpuDeviceCreateSampler(s_device, &sampler_descriptor);
    s_color_sampler_anisotropy = anisotropy;
    entries[0].binding = 0;
    entries[0].buffer = s_view_buffer;
    entries[0].size = sizeof(GpuView) * FT_RENDER_SCENE_MAX_VIEWS;
    entries[1].binding = 1;
    entries[1].buffer = s_object_buffer;
    entries[1].size = sizeof(s_frame_objects);
    entries[2].binding = 2;
    entries[2].buffer = s_palette_buffer;
    entries[2].size = sizeof(s_view_palettes);
    entries[3].binding = 3;
    entries[3].buffer = s_material_buffer;
    entries[3].size = sizeof(s_materials);
    entries[4].binding = 4;
    entries[4].sampler = s_color_sampler;
    entries[5].binding = 5;
    entries[5].textureView = s_shadow_array_view;
    entries[6].binding = 6;
    entries[6].sampler = s_shadow_sampler;
    entries[7].binding = 7;
    entries[7].buffer = s_light_buffer;
    entries[7].size = sizeof(s_lights);
    descriptor.layout = s_frame_layout;
    descriptor.entryCount = 8;
    descriptor.entries = entries;
    s_frame_group = wgpuDeviceCreateBindGroup(s_device, &descriptor);
    if (s_shadow_frame_group == NULL && s_shadow_frame_layout != NULL) {
        descriptor.layout = s_shadow_frame_layout;
        descriptor.entryCount = 2;
        s_shadow_frame_group = wgpuDeviceCreateBindGroup(s_device, &descriptor);
    }
    return s_frame_group != NULL;
}

/**
 * @brief Prépare le tracé 3D (pipeline, tampons).
 * @param device Périphérique WebGPU.
 * @param queue File de commandes.
 * @param color_format Format de la surface de la fenêtre.
 * @return 1 en cas de succès, 0 sinon.
 */
int ft_render_webgpu_scene_create(WGPUDevice device, WGPUQueue queue, WGPUTextureFormat color_format)
{
    const char *puddle_mode = SDL_getenv("FT_RENDER_PUDDLE_DEMO");
    const char *puddle_fill = SDL_getenv("FT_RENDER_PUDDLE_FILL");

    s_puddle_demo = FT_PUDDLE_DEMO_OFF;
    if (puddle_mode != NULL) {
        if (SDL_strcmp(puddle_mode, "volume") == 0) s_puddle_demo = FT_PUDDLE_DEMO_VOLUME;
        if (SDL_strcmp(puddle_mode, "empty") == 0) s_puddle_demo = FT_PUDDLE_DEMO_EMPTY;
        if (SDL_strcmp(puddle_mode, "depth") == 0) s_puddle_demo = FT_PUDDLE_DEMO_DEPTH;
    }
    s_puddle_fill = puddle_fill != NULL ? SDL_clamp((float)SDL_atof(puddle_fill), 0.0f, 1.0f) : 0.90f;

    s_device = device;
    s_queue = queue;
    SDL_zeroa(s_has_materials);
    if (!create_pipelines(color_format)) {
        return 0;
    }
    s_view_buffer = create_buffer(sizeof(GpuView) * FT_RENDER_SCENE_MAX_VIEWS, WGPUBufferUsage_Storage);
    s_viewport_buffer = create_buffer(4 * sizeof(float) * FT_RENDER_SCENE_MAX_VIEWS, WGPUBufferUsage_Storage);
    s_object_buffer = create_buffer(sizeof(s_frame_objects), WGPUBufferUsage_Storage);
    s_palette_buffer = create_buffer(sizeof(s_view_palettes), WGPUBufferUsage_Storage);
    s_material_buffer = create_buffer(sizeof(s_materials), WGPUBufferUsage_Storage);
    s_light_buffer = create_buffer(sizeof(s_lights), WGPUBufferUsage_Storage);
    ft_render_webgpu_colors_create(s_device, s_queue, s_frame_layout);
    ft_render_webgpu_particles_create(s_device, s_queue, s_frame_layout, color_format);
    if (!create_shadow_resources()) {
        return 0;
    }
    return create_frame_group(1);
}


/**
 * @brief Libère la texture et la liaison d'un jeu de pages.
 * @param set Jeu de pages.
 */
static void release_texture_set(TextureSet *set)
{
    ft_render_webgpu_colors_release_pages(&set->colors);
    if (set->animated_buffer != NULL) {
        wgpuBufferRelease(set->animated_buffer);
        set->animated_buffer = NULL;
    }
    if (set->pack_layer_buffer != NULL) {
        wgpuBufferRelease(set->pack_layer_buffer);
        set->pack_layer_buffer = NULL;
    }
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

/**
 * @brief Libère un tampon de la carte graphique s'il existe.
 * @param buffer Tampon, remis à NULL.
 */
static void release_buffer(WGPUBuffer *buffer)
{
    if (*buffer != NULL) {
        wgpuBufferRelease(*buffer);
        *buffer = NULL;
    }
}

/**
 * @brief Oublie ce qui a été lu dans une zone que le jeu vient de libérer (ft_render_resources) :
 * maillages convertis, jeux de pages, lignes de mélange des vues. Leurs places resservent.
 * @param resource Numéro de la zone, ou -1 pour tout oublier.
 */
void ft_render_webgpu_scene_forget_resource(int resource)
{
    int index;

    for (index = 0; index < s_mesh_count; ++index) {
        if (s_meshes[index].mesh != NULL && (resource < 0 || s_meshes[index].resource == resource)) {
            release_buffer(&s_meshes[index].vertices);
            s_meshes[index].mesh = NULL;
        }
    }
    for (index = 0; index < s_texture_set_count; ++index) {
        if (s_texture_sets[index].base != 0 && (resource < 0 || s_texture_sets[index].resource == resource)) {
            release_texture_set(&s_texture_sets[index]);
            s_texture_sets[index].base = 0;
        }
    }
    while (s_mesh_count > 0 && s_meshes[s_mesh_count - 1].mesh == NULL) {
        --s_mesh_count;
    }
    while (s_texture_set_count > 0 && s_texture_sets[s_texture_set_count - 1].base == 0) {
        --s_texture_set_count;
    }
    /* Une table de couleurs a pu partir : les lignes de mélange des vues sont refaites. */
    SDL_memset(s_has_materials, 0, sizeof(s_has_materials));
}

/** @brief Libère maillages, textures et pipelines du tracé 3D. */
void ft_render_webgpu_scene_destroy(void)
{
    int index;

    ft_render_webgpu_scene_forget_resource(-1);
    free_track_shapes();
    s_has_track_shapes = 0;
    for (index = 0; index < 2; ++index) {
        if (s_depth_views[index] != NULL) {
            wgpuTextureViewRelease(s_depth_views[index]);
            s_depth_views[index] = NULL;
        }
        if (s_depth_textures[index] != NULL) {
            wgpuTextureRelease(s_depth_textures[index]);
            s_depth_textures[index] = NULL;
        }
        s_depth_widths[index] = 0;
        s_depth_heights[index] = 0;
        if (s_position_views[index] != NULL) {
            wgpuTextureViewRelease(s_position_views[index]);
            s_position_views[index] = NULL;
        }
        if (s_position_textures[index] != NULL) {
            wgpuTextureRelease(s_position_textures[index]);
            s_position_textures[index] = NULL;
        }
        s_position_widths[index] = 0;
        s_position_heights[index] = 0;
    }
    for (index = 0; index < (int)SDL_arraysize(s_recipes); ++index) {
        release_recipe(&s_recipes[index]);
    }
    release_buffer(&s_viewport_buffer);
    if (s_frame_group != NULL) {
        wgpuBindGroupRelease(s_frame_group);
        s_frame_group = NULL;
    }
    if (s_color_sampler != NULL) {
        wgpuSamplerRelease(s_color_sampler);
        s_color_sampler = NULL;
    }
    ft_render_webgpu_colors_destroy();
    ft_render_webgpu_particles_destroy();
    release_shadow_resources();
    release_buffer(&s_view_buffer);
    release_buffer(&s_object_buffer);
    release_buffer(&s_palette_buffer);
    release_buffer(&s_material_buffer);
    release_buffer(&s_light_buffer);
    if (s_frame_layout != NULL) {
        wgpuBindGroupLayoutRelease(s_frame_layout);
        s_frame_layout = NULL;
    }
    if (s_pages_layout != NULL) {
        wgpuBindGroupLayoutRelease(s_pages_layout);
        s_pages_layout = NULL;
    }
}

/**
 * @brief Outil de contrôle (FT_RENDER_RESOURCE_CHECK=fichier) : note un pointeur du jeu qu'aucune zone
 * déclarée vivante ne contient (les 64 premiers seulement).
 * @param what Ce que le pointeur devait désigner (« table translucide »...).
 * @param address Le pointeur reçu du jeu.
 */
static void log_unresolved(const char *what, const void *address)
{
    static int s_logged;
    const char *path = SDL_getenv("FT_RENDER_RESOURCE_CHECK");
    SDL_IOStream *log;

    if (path == NULL || address == NULL || s_logged >= 64) {
        return;
    }
    ++s_logged;
    log = SDL_IOFromFile(path, "ab");
    if (log != NULL) {
        SDL_IOprintf(log, "non déclaré : %s %p\n", what, address);
        SDL_CloseIO(log);
    }
}

/**
 * @brief Jeu de pages commençant à la page de base (créé à la première rencontre).
 * @param texture_set Page de base.
 * @return Son rang, ou -1 si ses pages ne sont pas dans une zone de pages de texture déclarée vivante.
 */
static int find_texture_set(const uint8_t *texture_set)
{
    uintptr_t base = (uintptr_t)texture_set & ~(uintptr_t)(PAGE_BYTES - 1u);
    size_t offset = 0;
    int resource = ft_render_resource_find(FT_RENDER_RESOURCE_TEXTURE_PAGES, texture_set, 1, &offset);
    uintptr_t resource_base;
    uintptr_t resource_end;
    int index;
    int slot = -1;

    if (resource < 0) {
        log_unresolved("pages de texture", texture_set);
        return -1;
    }
    resource_base = (uintptr_t)ft_render_resource_base(resource);
    resource_end = resource_base + ft_render_resource_size(resource);
    if (base < resource_base) {
        return -1;
    }
    for (index = 0; index < s_texture_set_count; ++index) {
        if (s_texture_sets[index].base == base) {
            return index;
        }
        if (s_texture_sets[index].base == 0 && slot < 0) {
            slot = index;
        }
    }
    if (slot < 0) {
        if (s_texture_set_count == MAX_TEXTURE_SETS) {
            return -1;
        }
        slot = s_texture_set_count++;
    }
    SDL_zero(s_texture_sets[slot]);
    s_texture_sets[slot].base = base;
    s_texture_sets[slot].resource = resource;
    /* Pages lisibles : celles de la zone, la dernière éventuellement partielle. */
    s_texture_sets[slot].available_bytes = (size_t)(resource_end - base);
    return slot;
}

/**
 * @brief Donne à chaque sommet d'une face les positions des deux autres.
 * @param triangle Trois sommets de la face.
 */
static void link_triangle(SceneVertex *triangle)
{
    int corner;

    for (corner = 0; corner < 3; ++corner) {
        SDL_memcpy(triangle[corner].others[0], triangle[(corner + 1) % 3].position, sizeof(float) * 3);
        SDL_memcpy(triangle[corner].others[1], triangle[(corner + 2) % 3].position, sizeof(float) * 3);
    }
}

/** Une cuvette par morceau de chaussée, huit triangles d'origine au plus subdivisés. */
enum FtPuddleDemoBudget { FT_PUDDLE_GRID = 20, FT_PUDDLE_FACE_LIMIT = 8,
       FT_PUDDLE_MAX_VERTICES = FT_PUDDLE_GRID * FT_PUDDLE_GRID * 9 };

/** Cuvette partagée : repère du maillage (+Y vers le bas), niveau horizontal de l'eau. */
typedef struct FtPuddleBasin {
    float center[3];
    float radius;
    float depth;
    float water_y;
    float phase;
} FtPuddleBasin;

/**
 * @brief Interpole un sommet de route en conservant sa matière et son rectangle de texture.
 * @param first Premier sommet.
 * @param second Second sommet.
 * @param fraction Fraction du segment.
 * @return Sommet interpolé ; les autres sommets du triangle sont reliés après assemblage.
 */
static SceneVertex interpolate_puddle_vertex(const SceneVertex *first, const SceneVertex *second,
                                             float fraction)
{
    SceneVertex result = *first;
    int axis;
    for (axis = 0; axis < 3; ++axis) {
        result.position[axis] += (second->position[axis] - first->position[axis]) * fraction;
    }
    for (axis = 0; axis < 2; ++axis) {
        result.texel[axis] += (second->texel[axis] - first->texel[axis]) * fraction;
    }
    result.puddle_depth += (second->puddle_depth - first->puddle_depth) * fraction;
    return result;
}

/**
 * @brief Ajoute le fond puis découpe son triangle humide au niveau horizontal de l'eau.
 * @param output Destination, avec place pour neuf sommets.
 * @param triangle Triangle du fond, remplacant une partie de la face initiale.
 * @param water_y Niveau constant de cette cuvette (+Y vers le bas).
 * @param has_water Non nul dans la cuvette ; le raccord extérieur ne porte jamais d'eau.
 * @return Nombre de sommets écrits (fond et eau).
 */
static uint32_t add_puddle_triangle(SceneVertex *output, const SceneVertex *triangle, float water_y, int has_water)
{
    SceneVertex clipped[4];
    int count = 0;
    int corner;
    uint32_t written = 3;
    SDL_memcpy(output, triangle, sizeof(SceneVertex) * 3);
    link_triangle(output);
    if (!has_water || s_puddle_demo == FT_PUDDLE_DEMO_EMPTY || s_puddle_fill <= 0.0f) return written;
    for (corner = 0; corner < 3; ++corner) {
        const SceneVertex *first = &triangle[corner];
        const SceneVertex *second = &triangle[(corner + 1) % 3];
        float first_depth = first->position[1] - water_y;
        float second_depth = second->position[1] - water_y;
        if (first_depth > 0.0f) clipped[count++] = *first;
        if ((first_depth > 0.0f) != (second_depth > 0.0f)) {
            clipped[count++] = interpolate_puddle_vertex(first, second, first_depth / (first_depth - second_depth));
        }
    }
    for (corner = 0; corner < count; ++corner) {
        clipped[corner].puddle_depth = SDL_max(0.0f, clipped[corner].position[1] - water_y);
        clipped[corner].position[1] = water_y;
        clipped[corner].page = (clipped[corner].page & 0xffffffu) | ((uint32_t)MATERIAL_PUDDLE << 24);
    }
    for (corner = 1; corner + 1 < count; ++corner) {
        output[written] = clipped[0];
        output[written + 1] = clipped[corner];
        output[written + 2] = clipped[corner + 1];
        link_triangle(output + written);
        written += 3;
    }
    return written;
}

/**
 * @brief Mesure la pente d'un triangle texturé de chaussée.
 * @param triangle Trois sommets convertis.
 * @return Pente, ou une grande valeur pour une face non admissible.
 */
static float puddle_road_slope(const SceneVertex *triangle)
{
    float ax = triangle[1].position[0] - triangle[0].position[0];
    float az = triangle[1].position[2] - triangle[0].position[2];
    float bx = triangle[2].position[0] - triangle[0].position[0];
    float bz = triangle[2].position[2] - triangle[0].position[2];
    float area = ax * bz - az * bx;
    float ay = triangle[1].position[1] - triangle[0].position[1];
    float by = triangle[2].position[1] - triangle[0].position[1];
    float sx, sz;
    if ((triangle[0].page >> 24) != MATERIAL_ROAD ||
        ((triangle[0].page >> 16) & 255u) != 0u || fabsf(area) < 1.0f) return 1e9f;
    sx = (ay * bz - by * az) / area;
    sz = (ax * by - bx * ay) / area;
    return sqrtf(sx * sx + sz * sz);
}

/**
 * @brief Hauteur de la route sous le centre candidat, par coordonnées barycentriques XZ.
 * @param triangle Triangle original de chaussée.
 * @param x Abscisse du candidat.
 * @param z Ordonnée du candidat.
 * @param height Reçoit le Y interpolé si le point appartient au triangle.
 * @return Non nul si le candidat appartient au triangle.
 */
static int puddle_road_height(const SceneVertex *triangle, float x, float z, float *height)
{
    float ax = triangle[1].position[0] - triangle[0].position[0];
    float az = triangle[1].position[2] - triangle[0].position[2];
    float bx = triangle[2].position[0] - triangle[0].position[0];
    float bz = triangle[2].position[2] - triangle[0].position[2];
    float dx = x - triangle[0].position[0], dz = z - triangle[0].position[2];
    float area = ax * bz - az * bx;
    float u = (dx * bz - dz * bx) / area;
    float v = (ax * dz - az * dx) / area;
    if (u < 0.0f || v < 0.0f || u + v > 1.0f) return 0;
    *height = triangle[0].position[1] + u * (triangle[1].position[1] - triangle[0].position[1]) +
              v * (triangle[2].position[1] - triangle[0].position[1]);
    return 1;
}

/**
 * @brief Distance XZ d'un candidat à un segment du bord de la chaussée.
 * @param center Candidat dans le repère du maillage.
 * @param first Premier sommet du segment.
 * @param second Second sommet du segment.
 * @return Distance en unités du jeu.
 */
static float puddle_edge_distance(const float *center, const float *first, const float *second)
{
    float dx = second[0] - first[0], dz = second[2] - first[2];
    float fraction = SDL_clamp(((center[0] - first[0]) * dx + (center[2] - first[2]) * dz) /
                              SDL_max(dx * dx + dz * dz, 0.001f), 0.0f, 1.0f);
    float x = center[0] - first[0] - fraction * dx;
    float z = center[2] - first[2] - fraction * dz;
    return sqrtf(x * x + z * z);
}

/**
 * @brief Reconnaît un sommet partagé sans dépendre des coupures d'UV du maillage.
 * @param first Première position.
 * @param second Seconde position.
 * @return Non nul pour la même position locale.
 */
static int same_puddle_position(const float *first, const float *second)
{
    return first[0] == second[0] && first[1] == second[1] && first[2] == second[2];
}

/**
 * @brief Dépression douce et irrégulière partagée par toutes les faces d'une cuvette.
 * @param basin Cuvette du morceau de chaussée.
 * @param position Position locale à évaluer.
 * @return Déplacement positif vers le bas, exactement nul à l'extérieur.
 */
static float puddle_depression(const FtPuddleBasin *basin, const float *position)
{
    float dx = position[0] - basin->center[0], dz = position[2] - basin->center[2];
    float angle = atan2f(dz, dx);
    float border = basin->radius * (1.0f + 0.22f * sinf(angle * 2.0f + basin->phase) +
                    0.13f * sinf(angle * 3.0f - basin->phase) + 0.07f * cosf(angle * 5.0f + basin->phase));
    float bowl = SDL_max(0.0f, 1.0f - (dx * dx + dz * dz) / (border * border));
    return basin->depth * bowl * bowl;
}

/**
 * @brief Construit un sommet de la grille triangulaire, avec le relief partagé du fond.
 * @param triangle Triangle original.
 * @param basin Cuvette commune aux triangles voisins.
 * @param u Première coordonnée barycentrique entière.
 * @param v Seconde coordonnée barycentrique entière.
 * @return Sommet texturé du fond ; puddle_depth porte temporairement sa dépression.
 */
static SceneVertex make_puddle_grid_vertex(const SceneVertex *triangle, const FtPuddleBasin *basin, int u, int v)
{
    SceneVertex result = triangle[0];
    float first = (float)u / FT_PUDDLE_GRID, second = (float)v / FT_PUDDLE_GRID;
    int axis;
    for (axis = 0; axis < 3; ++axis) {
        result.position[axis] += first * (triangle[1].position[axis] - triangle[0].position[axis]) +
                                 second * (triangle[2].position[axis] - triangle[0].position[axis]);
    }
    for (axis = 0; axis < 2; ++axis) {
        result.texel[axis] += first * (triangle[1].texel[axis] - triangle[0].texel[axis]) +
                              second * (triangle[2].texel[axis] - triangle[0].texel[axis]);
    }
    result.puddle_depth = puddle_depression(basin, result.position);
    result.position[1] += result.puddle_depth;
    return result;
}

/**
 * @brief Remplace un triangle par une grille creusée et son eau, sans inonder les raccords secs.
 * @param output Destination, FT_PUDDLE_MAX_VERTICES places libres.
 * @param source Triangle original.
 * @param basin Cuvette commune.
 * @return Nombre de sommets écrits.
 */
static uint32_t build_puddle_basin(SceneVertex *output, const SceneVertex *source, const FtPuddleBasin *basin)
{
    uint32_t written = 0;
    int u, v;
    for (u = 0; u < FT_PUDDLE_GRID; ++u) {
        for (v = 0; v + u < FT_PUDDLE_GRID; ++v) {
            SceneVertex triangle[3];
            int part;
            triangle[0] = make_puddle_grid_vertex(source, basin, u, v);
            triangle[1] = make_puddle_grid_vertex(source, basin, u + 1, v);
            triangle[2] = make_puddle_grid_vertex(source, basin, u, v + 1);
            for (part = 0; part < (u + v + 1 < FT_PUDDLE_GRID ? 2 : 1); ++part) {
                if (part == 1) {
                    triangle[0] = triangle[1];
                    triangle[1] = make_puddle_grid_vertex(source, basin, u + 1, v + 1);
                }
                written += add_puddle_triangle(output + written, triangle, basin->water_y,
                    triangle[0].puddle_depth > 0.0f || triangle[1].puddle_depth > 0.0f || triangle[2].puddle_depth > 0.0f);
            }
        }
    }
    return written;
}

/**
 * @brief Creuse une cuvette continue dans un morceau de route, bornée par ses bords extérieurs.
 * @param vertices Tableau des triangles opaques ; remplacé uniquement en cas de succès.
 * @param count Nombre de sommets, mis à jour.
 * @param placement_seed Variation déterministe par placement, même si le MSH est réutilisé.
 */
static void build_puddle_demo_mesh(SceneVertex **vertices, uint32_t *count, uint32_t placement_seed)
{
    uint32_t road[FT_PUDDLE_FACE_LIMIT];
    int road_count = 0, index, corner;
    float low[3] = { 1e9f, 1e9f, 1e9f }, high[3] = { -1e9f, -1e9f, -1e9f };
    float radius = 1e9f, height, max_slope = 0.0f;
    uint32_t read_index, written = 0;
    SceneVertex *result;
    FtPuddleBasin basin;
    uint32_t seed = (placement_seed ^ (placement_seed >> 15)) * 0x2c1b3c6du;
    if ((seed & 7u) < 2u) return;
    for (read_index = 0; read_index + 2 < *count; read_index += 3) {
        float slope = puddle_road_slope(*vertices + read_index);
        if (slope < 0.06f) {
            max_slope = SDL_max(max_slope, slope);
            if (road_count == FT_PUDDLE_FACE_LIMIT) return;
            road[road_count++] = read_index;
            for (corner = 0; corner < 3; ++corner) {
                int axis;
                for (axis = 0; axis < 3; ++axis) {
                    float coordinate = (*vertices)[read_index + (uint32_t)corner].position[axis];
                    low[axis] = SDL_min(low[axis], coordinate);
                    high[axis] = SDL_max(high[axis], coordinate);
                }
            }
        }
    }
    if (road_count == 0) return;
    basin.center[0] = low[0] + (high[0] - low[0]) * (0.35f + 0.3f * (float)(seed & 255u) / 255.0f);
    basin.center[2] = low[2] + (high[2] - low[2]) * (0.35f + 0.3f * (float)((seed >> 8) & 255u) / 255.0f);
    basin.center[1] = 1e9f;
    for (index = 0; index < road_count; ++index) {
        if (puddle_road_height(*vertices + road[index], basin.center[0], basin.center[2], &height)) {
            basin.center[1] = SDL_min(basin.center[1], height);
        }
    }
    if (basin.center[1] == 1e9f) return;
    for (index = 0; index < road_count; ++index) {
        for (corner = 0; corner < 3; ++corner) {
            const float *first = (*vertices)[road[index] + (uint32_t)corner].position;
            const float *second = (*vertices)[road[index] + (uint32_t)((corner + 1) % 3)].position;
            int other, shared = 0;
            for (other = 0; other < road_count && !shared; ++other) {
                int other_corner;
                if (other == index) continue;
                for (other_corner = 0; other_corner < 3; ++other_corner) {
                    const float *a = (*vertices)[road[other] + (uint32_t)other_corner].position;
                    const float *b = (*vertices)[road[other] + (uint32_t)((other_corner + 1) % 3)].position;
                    if ((same_puddle_position(first, a) && same_puddle_position(second, b)) ||
                        (same_puddle_position(first, b) && same_puddle_position(second, a))) shared = 1;
                }
            }
            if (!shared) radius = SDL_min(radius, puddle_edge_distance(basin.center, first, second));
        }
    }
    basin.radius = SDL_min(radius * 0.69f, 280.0f);
    if (basin.radius < 18.0f) return;
    basin.depth = basin.radius * 0.012f;
    basin.phase = (float)((seed >> 16) & 65535u) * 0.0001f;
    /* Borne conservatrice du déversoir : pente maximale des faces, rayon maximal, marge de berge. */
    basin.water_y = basin.center[1] + basin.depth * (1.0f - s_puddle_fill) +
                    (basin.radius * max_slope * 1.42f + basin.depth * 0.04f) * s_puddle_fill;
    result = (SceneVertex *)SDL_malloc(((size_t)*count + (size_t)road_count * FT_PUDDLE_MAX_VERTICES) * sizeof(SceneVertex));
    if (result == NULL) return;
    for (read_index = 0; read_index + 2 < *count; read_index += 3) {
        int selected = 0;
        for (index = 0; index < road_count; ++index) selected |= road[index] == read_index;
        if (selected) {
            written += build_puddle_basin(result + written, *vertices + read_index, &basin);
        } else {
            SDL_memcpy(result + written, *vertices + read_index, sizeof(SceneVertex) * 3);
            written += 3;
        }
    }
    if (SDL_getenv("FT_RENDER_PUDDLE_LOG") != NULL) SDL_Log("puddle demo: radius %.1f, %u -> %u vertices", basin.radius, *count, written);
    SDL_free(*vertices);
    *vertices = result;
    *count = written;
}

/**
 * @brief Ajoute les trois sommets d'une face texturée, avec le rectangle de ses coordonnées de
 *        texture (bornes du filtrage lissé).
 * @param out Reçoit les trois sommets.
 * @param vertices Sommets du maillage (x, y, z entiers).
 * @param face Face du jeu : code, trois rangs de sommets, puis u et v de chaque sommet (256e de
 *        texel) à partir du mot 4.
 * @param page Page de texture (16 bits bas) et sorte de mélange (bits 16 et suivants).
 */
static void add_textured_face(SceneVertex *out, const int32_t *vertices, const int32_t *face,
                              uint32_t page)
{
    float bounds[4];
    int corner;

    bounds[0] = bounds[2] = (float)face[4] / 256.0f;
    bounds[1] = bounds[3] = (float)face[5] / 256.0f;
    for (corner = 1; corner < 3; ++corner) {
        float u = (float)face[4 + corner * 2] / 256.0f;
        float v = (float)face[5 + corner * 2] / 256.0f;

        bounds[0] = SDL_min(bounds[0], u);
        bounds[1] = SDL_min(bounds[1], v);
        bounds[2] = SDL_max(bounds[2], u);
        bounds[3] = SDL_max(bounds[3], v);
    }

    for (corner = 0; corner < 3; ++corner) {
        const int32_t *vertex = vertices + face[1 + corner] * 3;

        out[corner].position[0] = (float)vertex[0];
        out[corner].position[1] = (float)vertex[1];
        out[corner].position[2] = (float)vertex[2];
        /* Coordonnées de texture en 256e de texel. */
        out[corner].texel[0] = (float)face[4 + corner * 2] / 256.0f;
        out[corner].texel[1] = (float)face[5 + corner * 2] / 256.0f;
        out[corner].page = page;
        out[corner].corner[0] = 0.0f;
        out[corner].corner[1] = 0.0f;
        SDL_memcpy(out[corner].bounds, bounds, sizeof(bounds));
    }
    link_triangle(out);
}

/**
 * @brief Ajoute un sprite (code 7) : deux triangles autour d'un sommet. Le jeu donne le rectangle
 * de texture (u gauche, v haut, u droit, v bas, en 256e de texel) et deux facteurs ; à l'écran,
 * la demi-largeur vaut demi-largeur de texture × facteur a / (65536 × profondeur) en 256e de
 * pixel (facteur b pour la hauteur), soit, en pixels × profondeur, (u droit - u gauche) / 2 × a /
 * (256 × 65536). Le rectangle de texture borne aussi le filtrage lissé.
 * @param out Reçoit les six sommets.
 * @param vertices Sommets du maillage (x, y, z entiers).
 * @param face Face du jeu : code, rang du sommet, rectangle de texture (mots 2 à 5), facteurs.
 * @param page Page de texture du jeu de textures de l'objet.
 * @param kind Sorte de mélange (SCENE_BLEND_OVERLAY ou SCENE_BLEND_COLOR).
 * @param scale_x Facteur a de la demi-largeur.
 * @param scale_y Facteur b de la demi-hauteur.
 */
static void add_sprite(SceneVertex *out, const int32_t *vertices, const int32_t *face, uint32_t page,
                       uint32_t kind, double scale_x, double scale_y)
{
    static const int corners[6][2] = { { 0, 0 }, { 1, 0 }, { 0, 1 }, { 1, 0 }, { 1, 1 }, { 0, 1 } };
    const int32_t *vertex = vertices + face[1] * 3;
    double half_width = (double)((face[2] + face[4]) / 2 - face[2]) * scale_x / (256.0 * 65536.0);
    double half_height = (double)((face[3] + face[5]) / 2 - face[3]) * scale_y / (256.0 * 65536.0);
    int index;

    for (index = 0; index < 6; ++index) {
        int right = corners[index][0];
        int bottom = corners[index][1];

        out[index].position[0] = (float)vertex[0];
        out[index].position[1] = (float)vertex[1];
        out[index].position[2] = (float)vertex[2];
        out[index].texel[0] = (float)(right ? face[4] : face[2]) / 256.0f;
        out[index].texel[1] = (float)(bottom ? face[5] : face[3]) / 256.0f;
        out[index].page = (kind << 16) | page;
        out[index].corner[0] = (float)(right ? half_width : -half_width);
        out[index].corner[1] = (float)(bottom ? half_height : -half_height);
        out[index].bounds[0] = (float)SDL_min(face[2], face[4]) / 256.0f;
        out[index].bounds[1] = (float)SDL_min(face[3], face[5]) / 256.0f;
        out[index].bounds[2] = (float)SDL_max(face[2], face[4]) / 256.0f;
        out[index].bounds[3] = (float)SDL_max(face[3], face[5]) / 256.0f;
    }
}

/** Réglages 3DFX qui changent la conversion des faces (MeshEntry.faces_3dfx). */
#define FACES_3DFX_SCENERY 1
#define FACES_3DFX_RAIN 2
#define FACES_3DFX_SHADOWS 4
/** Météo d'origine (pas de météo ajoutée) : les gouttes du jeu (face 13) sont tracées. */
#define FACES_GAME_RAIN 8
/** Formes arrondies (FT_RENDER_OPTION_ROUNDED_SHAPES) : faces du décor découpées et bombées ; la position du
 *  curseur (son seuil d'angle) suit, à partir du bit FACES_ROUNDED_SHIFT. */
#define FACES_ROUNDED 16
#define FACES_ROUNDED_SHIFT 5

/**
 * @brief Seuil des normales lissées : deux faces vont ensemble si leur angle est plus petit. Formes
 *        arrondies : 25° + 5° par position du curseur (4 : 45°, 10 : 75°) ; sinon 45°.
 * @return Le cosinus du seuil.
 */
static double smooth_cosine(void)
{
    int position = ft_render_option_get(FT_RENDER_OPTION_ROUNDED_SHAPES);
    double degrees = position > 0 ? 25.0 + 5.0 * position : 45.0;

    return ft_cos(degrees * 0.017453292519943295);
}

/**
 * @brief Réglages en service qui changent la conversion des faces d'un maillage : ceux du 3DFX, la
 *        météo (une météo ajoutée remplace les gouttes du jeu) et les formes arrondies.
 * @return Bits FACES_3DFX_*, FACES_GAME_RAIN et FACES_ROUNDED.
 */
static int faces_3dfx_mask(void)
{
    return (ft_render_option_get(FT_RENDER_OPTION_WEATHER) == 0 ? FACES_GAME_RAIN : 0) |
           (ft_render_option_effective(FT_RENDER_OPTION_3DFX_SCENERY) != 0 ? FACES_3DFX_SCENERY : 0) |
           (ft_render_option_effective(FT_RENDER_OPTION_3DFX_RAIN) != 0 ? FACES_3DFX_RAIN : 0) |
           (ft_render_option_effective(FT_RENDER_OPTION_3DFX_SHADOWS) != 0 ? FACES_3DFX_SHADOWS : 0) |
           (ft_render_option_get(FT_RENDER_OPTION_ROUNDED_SHAPES) != 0 ?
                FACES_ROUNDED | ft_render_option_get(FT_RENDER_OPTION_ROUNDED_SHAPES) << FACES_ROUNDED_SHIFT : 0);
}

/**
 * @brief Goutte de pluie : bande d'un pixel de large entre deux sommets, en deux triangles. Chaque
 *        sommet porte la position de son bout (position) et celle de l'autre (other0) : le traitement
 *        des sommets l'écarte d'un demi-pixel perpendiculairement au trait à l'écran ; texel.y vaut 0
 *        au premier sommet et 1 au second (3dfx : du bleu au blanc ; jeu : d'une ligne de la table à
 *        l'autre).
 * @param out Six sommets écrits.
 * @param top Premier sommet de la goutte (le haut).
 * @param bottom Second sommet.
 * @param page Sorte de mélange et lignes (SceneVertex::page).
 */
static void add_rain_streak(SceneVertex *out, const int32_t *top, const int32_t *bottom, uint32_t page)
{
    static const int ends[6] = { 0, 0, 1, 0, 1, 1 };
    static const float sides[6] = { -0.5f, 0.5f, -0.5f, 0.5f, 0.5f, -0.5f };
    int index;

    for (index = 0; index < 6; ++index) {
        const int32_t *self = ends[index] ? bottom : top;
        const int32_t *other = ends[index] ? top : bottom;

        SDL_zerop(&out[index]);
        out[index].position[0] = (float)self[0];
        out[index].position[1] = (float)self[1];
        out[index].position[2] = (float)self[2];
        out[index].others[0][0] = (float)other[0];
        out[index].others[0][1] = (float)other[1];
        out[index].others[0][2] = (float)other[2];
        out[index].texel[1] = (float)ends[index];
        out[index].page = page;
        out[index].corner[0] = sides[index];
        out[index].corner[1] = 0.0f;
    }
}

/**
 * @brief Taille d'un maillage : en-tête, sommets, faces jusqu'à l'arrêt de la liste.
 * @param mesh Premier mot du maillage (nombre de sommets).
 * @param available Octets lisibles de sa zone à partir de mesh.
 * @return Taille en octets, ou 0 si le maillage déborde de sa zone (il n'est alors pas lu).
 */
static size_t mesh_extent(const int32_t *mesh, size_t available)
{
    size_t bytes = 2 * sizeof(int32_t);
    const int32_t *face;
    int32_t face_index;

    if (available < bytes || mesh[0] < 0 || mesh[1] < 0) {
        return 0;
    }
    bytes += (size_t)mesh[0] * 3 * sizeof(int32_t);
    if (bytes > available) {
        return 0;
    }
    face = mesh + 2 + mesh[0] * 3;
    for (face_index = 0; face_index < mesh[1]; ++face_index) {
        int code;
        size_t face_bytes;

        if (bytes + sizeof(int32_t) > available) {
            return 0;
        }
        code = (signed char)(face[0] & 0xff);
        if (code < 0 || code >= FACE_CODE_COUNT || s_face_code_dwords[code] == 0) {
            break;
        }
        face_bytes = (size_t)s_face_code_dwords[code] * sizeof(int32_t);
        if (bytes + face_bytes > available) {
            return 0;
        }
        bytes += face_bytes;
        face += s_face_code_dwords[code];
    }
    return bytes;
}

/**
 * @brief Empreinte du contenu d'un maillage (en-tête, sommets, faces jusqu'à l'arrêt de la liste).
 * @param mesh Maillage.
 * @return L'empreinte.
 */
static uint32_t hash_mesh(const int32_t *mesh)
{
    uint32_t hash = 2166136261u;
    const int32_t *word = mesh;
    const int32_t *face = mesh + 2 + mesh[0] * 3;
    int32_t face_index;

    if (mesh[0] < 0 || mesh[1] < 0) {
        return 0;
    }
    while (word < face) {
        hash = (hash ^ (uint32_t)*word++) * 16777619u;
    }
    for (face_index = 0; face_index < mesh[1]; ++face_index) {
        int code = (signed char)(face[0] & 0xff);
        int count;

        if (code < 0 || code >= FACE_CODE_COUNT || s_face_code_dwords[code] == 0) {
            break;
        }
        for (count = 0; count < s_face_code_dwords[code]; ++count) {
            hash = (hash ^ (uint32_t)face[count]) * 16777619u;
        }
        face += s_face_code_dwords[code];
    }
    return hash;
}

/**
 * @brief Empreinte d'octets (FNV-1a), pour le relevé des vues.
 * @param bytes Octets.
 * @param count Nombre d'octets.
 * @param hash Empreinte de départ.
 * @return L'empreinte.
 */
static uint32_t hash_bytes(const uint8_t *bytes, size_t count, uint32_t hash)
{
    size_t index;

    for (index = 0; index < count; ++index) {
        hash = (hash ^ bytes[index]) * 16777619u;
    }
    return hash;
}

/**
 * @brief Outil d'essai (FT_RENDER_SCENE_DUMP=fichier) : ajoute au fichier, pour chaque image, les vues qui ne
 *        sont pas des vues de course (aperçu des voitures des menus) avec le contenu de ce que la carte
 *        graphique en trace : caméra, palette, et pour chaque objet sa place et l'empreinte de son maillage
 *        et de sa première page de texture.
 * @param views Vues de l'image.
 * @param view_count Nombre de vues.
 */
static void dump_preview_views(const FtRenderSceneView *views, int view_count)
{
    const char *path = SDL_getenv("FT_RENDER_SCENE_DUMP");
    SDL_IOStream *file;
    int view_index;
    int index;

    if (path == NULL) {
        return;
    }
    file = SDL_IOFromFile(path, "ab");
    if (file == NULL) {
        return;
    }
    for (view_index = 0; view_index < view_count; ++view_index) {
        const FtRenderSceneView *view = &views[view_index];
        const FtRenderCamera *camera = &view->camera;

        if (view->is_race_view || !view->is_world_drawn) {
            continue;
        }
        SDL_IOprintf(file, "vue %d,%d-%d,%d caméra %.3f %.3f %.3f %.3f %.3f %.3f %.3f %d %d %d %d %d palette %08x\n",
                     view->viewport.left, view->viewport.top, view->viewport.right, view->viewport.bottom,
                     camera->position[0], camera->position[1], camera->position[2],
                     camera->angles_tenth_degree[0], camera->angles_tenth_degree[1],
                     camera->angles_tenth_degree[2], camera->projection_scale, camera->scale_x, camera->scale_y,
                     camera->depth_bias, camera->center_x, camera->center_y,
                     hash_bytes((const uint8_t *)s_view_palettes[view_index], sizeof(s_view_palettes[view_index]),
                                2166136261u));
        for (index = 0; index < view->object_count; ++index) {
            const FtRenderObject *object = &view->objects[index];
            const uint8_t *page = (const uint8_t *)((uintptr_t)object->texture_set & ~(uintptr_t)(PAGE_BYTES - 1u));
            size_t offset = 0;
            int mesh_resource = ft_render_resource_find(FT_RENDER_RESOURCE_MESHES, object->mesh, 2 * sizeof(int32_t),
                                                        &offset);
            int is_mesh_readable = mesh_resource >= 0 &&
                mesh_extent((const int32_t *)object->mesh, ft_render_resource_size(mesh_resource) - offset) != 0;
            int is_page_readable = object->texture_set != NULL &&
                ft_render_resource_find(FT_RENDER_RESOURCE_TEXTURE_PAGES, page, PAGE_BYTES, NULL) >= 0;

            SDL_IOprintf(file, "  objet %d %d %d angles %d %d %d genre %d maillage %08x texture %08x\n",
                         object->position[0], object->position[1], object->position[2], object->angles[0],
                         object->angles[1], object->angles[2], object->tag,
                         is_mesh_readable ? hash_mesh(object->mesh) : 0u,
                         is_page_readable ? hash_bytes(page, PAGE_BYTES, 2166136261u) : 0u);
        }
    }
    SDL_CloseIO(file);
}

/** Roues rondes (FT_RENDER_OPTION_ROUND_WHEELS) : segments du pourtour. */
#define ROUND_WHEEL_SEGMENTS 20
/** Roues suivies pour leur rotation. */
#define MAX_WHEEL_SPINS 128
/** Plus grande rotation d'une roue en une image, en radians : au-delà, à grande vitesse, l'œil verrait
 *  la jante tourner à l'envers (effet stroboscopique). */
#define MAX_WHEEL_STEP 0.6f

/** Rotation d'une roue (étiquette 210), retrouvée par son maillage : chaque roue a le sien. */
typedef struct WheelSpin {
    const int *mesh;   /* NULL : place libre. */
    int position[3];   /* Position de l'objet à la dernière image. */
    float angle;       /* Angle de la roue autour de son axe, en radians. */
    uint32_t clock;    /* Image (s_clock) de la dernière mise à jour. */
} WheelSpin;

static WheelSpin s_wheel_spins[MAX_WHEEL_SPINS];

/**
 * @brief Angle d'une roue, avancé une fois par image d'après le déplacement de son objet : la distance
 *        parcourue le long de l'axe avant de la voiture (x du maillage, sens de marche compris), divisée
 *        par le rayon de la roue (demi-hauteur du maillage).
 * @param object Objet de la roue.
 * @return L'angle, en radians.
 */
static float wheel_spin(const FtRenderObject *object)
{
    const int32_t *mesh = (const int32_t *)object->mesh;
    WheelSpin *spin = NULL;
    int index;
    int32_t low = 0;
    int32_t high = 0;
    double heading = object->angles[1] * (3.14159265358979323846 / 1800.0);
    double dx;
    double dz;
    float radius;
    float step;

    for (index = 0; index < MAX_WHEEL_SPINS; ++index) {
        if (s_wheel_spins[index].mesh == object->mesh) {
            spin = &s_wheel_spins[index];
            break;
        }
        if (spin == NULL || s_wheel_spins[index].mesh == NULL ||
            (spin->mesh != NULL && s_wheel_spins[index].clock < spin->clock)) {
            spin = &s_wheel_spins[index];
        }
    }
    if (spin->mesh != object->mesh) {
        spin->mesh = object->mesh;
        SDL_memcpy(spin->position, object->position, sizeof(spin->position));
        spin->angle = 0.0f;
        spin->clock = s_clock;
    }
    if (spin->clock == s_clock) {
        return spin->angle;
    }
    for (index = 0; index < mesh[0]; ++index) {
        low = index == 0 ? mesh[3] : SDL_min(low, mesh[3 + index * 3]);
        high = index == 0 ? mesh[3] : SDL_max(high, mesh[3 + index * 3]);
    }
    radius = SDL_max((float)(high - low) * 0.5f, 4.0f);
    dx = (double)(object->position[0] - spin->position[0]);
    dz = (double)(object->position[2] - spin->position[2]);
    /* Une voiture replacée (saut) ne fait pas tourner ses roues. */
    if (SDL_fabs(dx) + SDL_fabs(dz) < 300.0) {
        /* x du maillage dans le monde : (cos cap, sin cap) ; en avançant, le haut de la roue va vers
         * l'avant, l'angle (compté de l'avant vers le haut) diminue. */
        step = -(float)(dx * SDL_cos(heading) + dz * SDL_sin(heading)) / radius;
        step = SDL_clamp(step, -MAX_WHEEL_STEP, MAX_WHEEL_STEP);
        spin->angle = SDL_fmodf(spin->angle + step, 6.2831853f);
    }
    SDL_memcpy(spin->position, object->position, sizeof(spin->position));
    spin->clock = s_clock;
    return spin->angle;
}

/**
 * @brief Produit vectoriel.
 * @param a Premier vecteur.
 * @param b Second vecteur.
 * @param out Reçoit a × b.
 */
static void cross3(const float a[3], const float b[3], float out[3])
{
    out[0] = a[1] * b[2] - a[2] * b[1];
    out[1] = a[2] * b[0] - a[0] * b[2];
    out[2] = a[0] * b[1] - a[1] * b[0];
}

/**
 * @brief Produit scalaire.
 * @param a Premier vecteur.
 * @param b Second vecteur.
 * @return a · b.
 */
static float dot3(const float a[3], const float b[3])
{
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

/**
 * @brief Normale (non unitaire) d'un triangle de sommets convertis.
 * @param triangle Les trois sommets.
 * @param out Reçoit la normale.
 */
static void triangle_normal(const SceneVertex *triangle, float out[3])
{
    float a[3];
    float b[3];
    int axis;

    for (axis = 0; axis < 3; ++axis) {
        a[axis] = triangle[1].position[axis] - triangle[0].position[axis];
        b[axis] = triangle[2].position[axis] - triangle[0].position[axis];
    }
    cross3(a, b, out);
}

/**
 * @brief Dit si un sommet du maillage est un moyeu : tous les triangles qui le portent sont dans le même
 *        plan (l'éventail d'un flanc), au moins trois.
 * @param vertices Triangles opaques convertis.
 * @param count Nombre de sommets.
 * @param point Position examinée.
 * @return Nombre de triangles de l'éventail, 0 si ce n'est pas un moyeu.
 */
static int hub_fan_size(const SceneVertex *vertices, uint32_t count, const float point[3])
{
    float first[3] = { 0.0f, 0.0f, 0.0f };
    int fan = 0;
    uint32_t index;

    for (index = 0; index + 2 < count; index += 3) {
        int corner;
        int has_point = 0;

        for (corner = 0; corner < 3; ++corner) {
            has_point |= SDL_memcmp(vertices[index + (uint32_t)corner].position, point, sizeof(float) * 3) == 0;
        }
        if (has_point) {
            float normal[3];
            float length;

            triangle_normal(vertices + index, normal);
            length = SDL_sqrtf(dot3(normal, normal));
            if (length <= 0.0f) {
                continue;
            }
            normal[0] /= length;
            normal[1] /= length;
            normal[2] /= length;
            if (fan == 0) {
                SDL_memcpy(first, normal, sizeof(first));
            } else if (SDL_fabsf(dot3(first, normal)) < 0.98f) {
                return 0;
            }
            ++fan;
        }
    }
    return fan >= 3 ? fan : 0;
}

/** Ce que la roue ronde reprend de la roue d'origine. */
typedef struct WheelShape {
    float center[3];     /* Milieu de l'axe. */
    float axle[3];       /* Axe, unitaire, du premier moyeu vers le second. */
    float half_width;    /* Demi-largeur de la roue. */
    float radius;        /* Rayon moyen des sommets du pourtour. */
    float forward[3];    /* Direction de roulement (avant de la voiture), unitaire, perpendiculaire à l'axe. */
    float up[3];         /* Haut de la roue, unitaire, perpendiculaire à l'axe et à forward. */
    const SceneVertex *hub_vertex[2]; /* Sommet de chaque moyeu (texture et page du flanc). */
    float side_map[2][2][2]; /* Flancs : texel = moyeu + map × (avant, haut), en unités du maillage. */
    const SceneVertex *tread_vertex;  /* Un sommet de la bande de roulement (page). */
    float tread_low[2];  /* Rectangle de texture de la bande (texels). */
    float tread_high[2];
    int across_axis;     /* Axe de texture (0 u, 1 v) qui traverse la bande, d'un flanc à l'autre. */
    float outward_sign;  /* Signe de normale · (centre du triangle - centre) des triangles d'origine. */
} WheelShape;

/**
 * @brief Relève la forme d'une roue d'origine : deux moyeux (éventails des flancs), le pourtour autour,
 *        la texture des flancs (jante) et celle de la bande de roulement.
 * @param vertices Triangles opaques convertis de la roue.
 * @param count Nombre de sommets.
 * @param shape Reçoit la forme.
 * @return Non nul si la roue a bien deux moyeux et une bande.
 */
static int measure_wheel(const SceneVertex *vertices, uint32_t count, WheelShape *shape)
{
    const SceneVertex *hubs[2] = { NULL, NULL };
    float sum[2][2][2] = { { { 0 } } };
    float spread[2][2][2] = { { { 0 } } };
    float across[2] = { 0.0f, 0.0f };
    float radius_sum = 0.0f;
    float length;
    float down[3] = { 0.0f, -1.0f, 0.0f };
    float ahead[3] = { 1.0f, 0.0f, 0.0f };
    int radius_count = 0;
    int tread_count = 0;
    int hub_count = 0;
    uint32_t index;
    int axis;
    int side;

    for (index = 0; index < count && hub_count < 2; ++index) {
        if ((hubs[0] == NULL || SDL_memcmp(hubs[0]->position, vertices[index].position, sizeof(float) * 3) != 0) &&
            hub_fan_size(vertices, count, vertices[index].position) > 0) {
            hubs[hub_count++] = &vertices[index];
        }
    }
    if (hub_count < 2) {
        return 0;
    }
    for (axis = 0; axis < 3; ++axis) {
        shape->axle[axis] = hubs[1]->position[axis] - hubs[0]->position[axis];
        shape->center[axis] = (hubs[0]->position[axis] + hubs[1]->position[axis]) * 0.5f;
    }
    length = SDL_sqrtf(dot3(shape->axle, shape->axle));
    if (length <= 0.0f) {
        return 0;
    }
    for (axis = 0; axis < 3; ++axis) {
        shape->axle[axis] /= length;
    }
    shape->half_width = length * 0.5f;
    /* Avant : x du maillage, rendu perpendiculaire à l'axe (roue braquée) ; haut : y du maillage vers le
     * bas, d'où -y. Roue couchée (voiture écrasée, axe vertical) : un avant quelconque. */
    for (axis = 0; axis < 3; ++axis) {
        shape->forward[axis] = ahead[axis] - shape->axle[axis] * shape->axle[0];
    }
    if (dot3(shape->forward, shape->forward) < 0.01f) {
        shape->forward[0] = 0.0f;
        shape->forward[1] = 0.0f;
        shape->forward[2] = 1.0f;
        for (axis = 0; axis < 3; ++axis) {
            shape->forward[axis] -= shape->axle[axis] * shape->axle[2];
        }
    }
    length = SDL_sqrtf(dot3(shape->forward, shape->forward));
    for (axis = 0; axis < 3; ++axis) {
        shape->forward[axis] /= length;
    }
    cross3(shape->axle, shape->forward, shape->up);
    if (dot3(shape->up, down) < 0.0f) {
        for (axis = 0; axis < 3; ++axis) {
            shape->up[axis] = -shape->up[axis];
        }
    }
    shape->hub_vertex[0] = hubs[0];
    shape->hub_vertex[1] = hubs[1];
    shape->tread_vertex = NULL;
    shape->outward_sign = 1.0f;
    for (index = 0; index + 2 < count; index += 3) {
        const SceneVertex *triangle = vertices + index;
        int hub = -1;
        int corner;

        for (side = 0; side < 2; ++side) {
            for (corner = 0; corner < 3; ++corner) {
                if (SDL_memcmp(triangle[corner].position, hubs[side]->position, sizeof(float) * 3) == 0) {
                    hub = side;
                }
            }
        }
        for (corner = 0; corner < 3; ++corner) {
            float offset[3];
            float along;

            for (axis = 0; axis < 3; ++axis) {
                offset[axis] = triangle[corner].position[axis] - shape->center[axis];
            }
            along = dot3(offset, shape->axle);
            for (axis = 0; axis < 3; ++axis) {
                offset[axis] -= shape->axle[axis] * along;
            }
            if (dot3(offset, offset) > 1.0f) {
                radius_sum += SDL_sqrtf(dot3(offset, offset));
                ++radius_count;
            }
            if (hub >= 0 && SDL_memcmp(triangle[corner].position, hubs[hub]->position, sizeof(float) * 3) != 0) {
                /* Flanc : relation linéaire entre la position autour du moyeu et la texture (moindres
                 * carrés), qui garde le sens et l'échelle de la jante peinte. */
                float local[2];
                float texel[2];
                int row;
                int column;

                for (axis = 0; axis < 3; ++axis) {
                    offset[axis] = triangle[corner].position[axis] - hubs[hub]->position[axis];
                }
                local[0] = dot3(offset, shape->forward);
                local[1] = dot3(offset, shape->up);
                texel[0] = triangle[corner].texel[0] - hubs[hub]->texel[0];
                texel[1] = triangle[corner].texel[1] - hubs[hub]->texel[1];
                for (row = 0; row < 2; ++row) {
                    for (column = 0; column < 2; ++column) {
                        sum[hub][row][column] += texel[row] * local[column];
                        spread[hub][row][column] += local[row] * local[column];
                    }
                }
            }
        }
        if (hub < 0) {
            /* Bande de roulement : rectangle de texture, et l'axe de texture qui suit la largeur. */
            for (corner = 0; corner < 3; ++corner) {
                const SceneVertex *a = &triangle[corner];
                const SceneVertex *b = &triangle[(corner + 1) % 3];
                float offset[3];
                float width;

                for (axis = 0; axis < 3; ++axis) {
                    offset[axis] = b->position[axis] - a->position[axis];
                }
                width = SDL_fabsf(dot3(offset, shape->axle));
                across[0] += SDL_fabsf(b->texel[0] - a->texel[0]) * width;
                across[1] += SDL_fabsf(b->texel[1] - a->texel[1]) * width;
                for (axis = 0; axis < 2; ++axis) {
                    shape->tread_low[axis] = tread_count == 0 && corner == 0 ? a->texel[axis] :
                                             SDL_min(shape->tread_low[axis], a->texel[axis]);
                    shape->tread_high[axis] = tread_count == 0 && corner == 0 ? a->texel[axis] :
                                              SDL_max(shape->tread_high[axis], a->texel[axis]);
                }
            }
            shape->tread_vertex = triangle;
            ++tread_count;
        } else {
            float normal[3];
            float outward[3];

            triangle_normal(triangle, normal);
            for (axis = 0; axis < 3; ++axis) {
                outward[axis] = (triangle[0].position[axis] + triangle[1].position[axis] + triangle[2].position[axis]) / 3.0f -
                                shape->center[axis];
            }
            shape->outward_sign = dot3(normal, outward) < 0.0f ? -1.0f : 1.0f;
        }
    }
    if (tread_count == 0 || radius_count == 0) {
        return 0;
    }
    shape->radius = radius_sum / (float)radius_count;
    shape->across_axis = across[1] > across[0] ? 1 : 0;
    for (side = 0; side < 2; ++side) {
        /* map = sum × spread⁻¹ (matrices 2 × 2). */
        float determinant = spread[side][0][0] * spread[side][1][1] - spread[side][0][1] * spread[side][1][0];
        int row;

        if (SDL_fabsf(determinant) < 1e-6f) {
            return 0;
        }
        for (row = 0; row < 2; ++row) {
            shape->side_map[side][row][0] = (sum[side][row][0] * spread[side][1][1] - sum[side][row][1] * spread[side][1][0]) / determinant;
            shape->side_map[side][row][1] = (sum[side][row][1] * spread[side][0][0] - sum[side][row][0] * spread[side][0][1]) / determinant;
        }
    }
    return 1;
}

/**
 * @brief Pose un sommet de la roue ronde.
 * @param out Sommet.
 * @param position Position.
 * @param texel Coordonnées de texture.
 * @param model Sommet d'origine dont il reprend la page (et la matière).
 * @param bounds Rectangle de texture de la face.
 */
static void set_wheel_vertex(SceneVertex *out, const float position[3], const float texel[2], const SceneVertex *model,
                             const float bounds[4])
{
    SDL_zerop(out);
    SDL_memcpy(out->position, position, sizeof(out->position));
    SDL_memcpy(out->texel, texel, sizeof(out->texel));
    SDL_memcpy(out->bounds, bounds, sizeof(out->bounds));
    out->page = model->page;
}

/**
 * @brief Ferme un triangle de la roue ronde : sommets liés, et tourné comme ceux d'origine (même sens de
 *        la normale par rapport au centre de la roue).
 * @param triangle Les trois sommets.
 * @param shape Forme de la roue.
 */
static void close_wheel_triangle(SceneVertex *triangle, const WheelShape *shape)
{
    float normal[3];
    float outward[3];
    int axis;

    triangle_normal(triangle, normal);
    for (axis = 0; axis < 3; ++axis) {
        outward[axis] = (triangle[0].position[axis] + triangle[1].position[axis] + triangle[2].position[axis]) / 3.0f -
                        shape->center[axis];
    }
    if (dot3(normal, outward) * shape->outward_sign < 0.0f) {
        SceneVertex swap = triangle[1];

        triangle[1] = triangle[2];
        triangle[2] = swap;
    }
    link_triangle(triangle);
}

/**
 * @brief Remplace une roue d'origine (prisme à cinq pans) par une roue ronde de même taille, à la même
 *        place : deux flancs en disque (la jante peinte, réduite au cercle inscrit dans le pentagone) et
 *        une bande de roulement, tournés de l'angle donné autour de l'axe. Une roue que la mesure ne
 *        reconnaît pas reste telle quelle.
 * @param vertices Triangles opaques convertis ; remplacés en cas de succès.
 * @param count Nombre de sommets, mis à jour.
 * @param angle Rotation de la roue, en radians (wheel_spin).
 */
static void build_round_wheel(SceneVertex **vertices, uint32_t *count, float angle)
{
    WheelShape shape;
    SceneVertex *result;
    float rim[ROUND_WHEEL_SEGMENTS + 1][2][3];
    float side_bounds[2][4];
    float tread_bounds[4];
    uint32_t written = 0;
    int segment;
    int side;
    int axis;

    if (!measure_wheel(*vertices, *count, &shape)) {
        return;
    }
    result = (SceneVertex *)SDL_malloc(sizeof(SceneVertex) * ROUND_WHEEL_SEGMENTS * 12);
    if (result == NULL) {
        return;
    }
    for (side = 0; side < 2; ++side) {
        /* Rectangle de la jante sur la texture : le cercle inscrit (cinq pans : cos 36°). */
        float reach_u = (SDL_fabsf(shape.side_map[side][0][0]) + SDL_fabsf(shape.side_map[side][0][1])) * shape.radius;
        float reach_v = (SDL_fabsf(shape.side_map[side][1][0]) + SDL_fabsf(shape.side_map[side][1][1])) * shape.radius;

        side_bounds[side][0] = shape.hub_vertex[side]->texel[0] - reach_u;
        side_bounds[side][1] = shape.hub_vertex[side]->texel[1] - reach_v;
        side_bounds[side][2] = shape.hub_vertex[side]->texel[0] + reach_u;
        side_bounds[side][3] = shape.hub_vertex[side]->texel[1] + reach_v;
    }
    tread_bounds[0] = shape.tread_low[0];
    tread_bounds[1] = shape.tread_low[1];
    tread_bounds[2] = shape.tread_high[0];
    tread_bounds[3] = shape.tread_high[1];
    for (segment = 0; segment <= ROUND_WHEEL_SEGMENTS; ++segment) {
        float theta = 6.2831853f * (float)segment / (float)ROUND_WHEEL_SEGMENTS + angle;

        for (side = 0; side < 2; ++side) {
            float along = side == 0 ? -shape.half_width : shape.half_width;

            for (axis = 0; axis < 3; ++axis) {
                rim[segment][side][axis] = shape.center[axis] + shape.axle[axis] * along +
                    (shape.forward[axis] * SDL_cosf(theta) + shape.up[axis] * SDL_sinf(theta)) * shape.radius;
            }
        }
    }
    for (segment = 0; segment < ROUND_WHEEL_SEGMENTS; ++segment) {
        /* Angle sur la texture, sans la rotation : la jante tourne avec la roue. */
        float theta[2];
        int end;

        theta[0] = 6.2831853f * (float)segment / (float)ROUND_WHEEL_SEGMENTS;
        theta[1] = 6.2831853f * (float)(segment + 1) / (float)ROUND_WHEEL_SEGMENTS;
        for (side = 0; side < 2; ++side) {
            const SceneVertex *hub = shape.hub_vertex[side];
            float hub_position[3];
            float texel[2];

            for (axis = 0; axis < 3; ++axis) {
                hub_position[axis] = shape.center[axis] + shape.axle[axis] * (side == 0 ? -shape.half_width : shape.half_width);
            }
            set_wheel_vertex(&result[written], hub_position, hub->texel, hub, side_bounds[side]);
            for (end = 0; end < 2; ++end) {
                float local[2] = { SDL_cosf(theta[end]) * shape.radius * 0.809f, SDL_sinf(theta[end]) * shape.radius * 0.809f };

                texel[0] = hub->texel[0] + shape.side_map[side][0][0] * local[0] + shape.side_map[side][0][1] * local[1];
                texel[1] = hub->texel[1] + shape.side_map[side][1][0] * local[0] + shape.side_map[side][1][1] * local[1];
                set_wheel_vertex(&result[written + 1 + (uint32_t)end], rim[segment + end][side], texel, hub, side_bounds[side]);
            }
            close_wheel_triangle(&result[written], &shape);
            written += 3;
        }
        /* Bande de roulement : la texture d'origine fait une fois le tour de la roue. */
        {
            float texel[2][2][2];
            int corner;

            for (end = 0; end < 2; ++end) {
                for (side = 0; side < 2; ++side) {
                    int around = 1 - shape.across_axis;
                    float fraction = (float)(segment + end) / (float)ROUND_WHEEL_SEGMENTS;

                    texel[end][side][around] = shape.tread_low[around] + (shape.tread_high[around] - shape.tread_low[around]) * fraction;
                    texel[end][side][shape.across_axis] = side == 0 ? shape.tread_low[shape.across_axis] :
                                                                     shape.tread_high[shape.across_axis];
                }
            }
            for (corner = 0; corner < 2; ++corner) {
                static const int quad[2][3][2] = { { { 0, 0 }, { 1, 0 }, { 1, 1 } }, { { 0, 0 }, { 1, 1 }, { 0, 1 } } };
                int vertex;

                for (vertex = 0; vertex < 3; ++vertex) {
                    int at_end = quad[corner][vertex][0];
                    int at_side = quad[corner][vertex][1];

                    set_wheel_vertex(&result[written + (uint32_t)vertex], rim[segment + at_end][at_side],
                                     texel[at_end][at_side], shape.tread_vertex, tread_bounds);
                }
                close_wheel_triangle(&result[written], &shape);
                written += 3;
            }
        }
    }
    SDL_free(*vertices);
    *vertices = result;
    *count = written;
}

/**
 * @brief Matière d'une face (docs/MATERIALS_PLAN.md, étape 0).
 * @param object_tag Étiquette de l'objet (voitures : 100 et plus).
 * @param genre Genre de la face (16 bits hauts de son premier mot, lu par la collision du jeu).
 * @return Une SceneMaterial.
 */
static uint32_t face_material(int object_tag, uint32_t genre)
{
    if (object_tag >= 100 && object_tag < 100 + FT_RENDER_SCENE_MAX_CARS) {
        return MATERIAL_CAR;
    }
    if (object_tag == 210) {
        return MATERIAL_TYRE;
    }
    if (object_tag >= 100) {
        return MATERIAL_DECOR;
    }
    /* Genre lu par la collision du jeu : 0 la route ; 79 ce qui ne se touche pas (palmiers, poteaux,
     * eau) ; le reste, bas-côtés, falaises et murs. */
    /* La collision reconnaît aussi les genres 1..39, hors terminaisons 5, 6, 7.
     * Démo seulement : garder le classement historique strictement identique sinon. */
    if (s_puddle_demo != FT_PUDDLE_DEMO_OFF && genre < 40u && genre % 10u != 5u &&
        genre % 10u != 6u && genre % 10u != 7u) {
        return MATERIAL_ROAD;
    }
    return genre == 0u ? MATERIAL_ROAD : genre == 79u ? MATERIAL_DECOR : MATERIAL_GROUND;
}

/** Découpages successifs d'une face arrondie : chacun en fait quatre (deux : seize faces). */
#define ROUND_LEVELS 2

/** Coin d'une face pendant l'arrondi (FORMES ARRONDIES). */
typedef struct RoundCorner {
    double position[3];
    float texel[2];
    double normal[3];
    int is_free; /* Sommet libre (ft_render_smooth_normals.h) : ses arêtes vers un autre sommet libre se
                    bombent. */
} RoundCorner;

/**
 * @brief Milieu d'une arête d'une face arrondie. Entre deux sommets libres, le milieu de la courbe
 *        d'un triangle PN (Vlachos et al., 2001) : (P0 + P1) / 2 - (w01 N0 + w10 N1) / 8, avec
 *        w01 = (P1 - P0) . N0 et w10 = (P0 - P1) . N1 ; sinon (arête vive, bord vers la route) le
 *        milieu du segment, que la face voisine partage sans fente. Le calcul ne dépend que des deux
 *        bouts, dans un ordre fixe : les deux faces d'une arête trouvent le même point.
 * @param a Premier bout.
 * @param b Second bout.
 * @return Le milieu.
 */
static RoundCorner round_midpoint(const RoundCorner *a, const RoundCorner *b)
{
    const RoundCorner *p = a;
    const RoundCorner *q = b;
    RoundCorner middle;
    double length;
    int axis;

    for (axis = 0; axis < 3; ++axis) {
        if (a->position[axis] != b->position[axis]) {
            if (b->position[axis] < a->position[axis]) {
                p = b;
                q = a;
            }
            break;
        }
    }
    middle.is_free = p->is_free && q->is_free;
    middle.texel[0] = (p->texel[0] + q->texel[0]) * 0.5f;
    middle.texel[1] = (p->texel[1] + q->texel[1]) * 0.5f;
    for (axis = 0; axis < 3; ++axis) {
        middle.position[axis] = (p->position[axis] + q->position[axis]) * 0.5;
        middle.normal[axis] = p->normal[axis] + q->normal[axis];
    }
    if (middle.is_free) {
        double w01 = 0.0;
        double w10 = 0.0;

        for (axis = 0; axis < 3; ++axis) {
            w01 += (q->position[axis] - p->position[axis]) * p->normal[axis];
            w10 += (p->position[axis] - q->position[axis]) * q->normal[axis];
        }
        for (axis = 0; axis < 3; ++axis) {
            middle.position[axis] -= (w01 * p->normal[axis] + w10 * q->normal[axis]) / 8.0;
        }
    }
    length = SDL_sqrt(middle.normal[0] * middle.normal[0] + middle.normal[1] * middle.normal[1] +
                      middle.normal[2] * middle.normal[2]);
    for (axis = 0; axis < 3; ++axis) {
        middle.normal[axis] = length > 0.0 ? middle.normal[axis] / length : p->normal[axis];
    }
    return middle;
}

/**
 * @brief Découpe une face arrondie en quatre, autant de fois que demandé, et écrit les faces obtenues.
 * @param cursor Prochaine place libre ; avancée des sommets écrits.
 * @param model Sommet d'origine de la face (page, rectangle de texture, matière).
 * @param corners Les trois coins, dans l'ordre de la face.
 * @param levels Découpages encore à faire.
 */
static void round_triangle(SceneVertex **cursor, const SceneVertex *model, const RoundCorner corners[3], int levels)
{
    if (levels == 0) {
        SceneVertex *out = *cursor;
        int corner;
        int axis;

        for (corner = 0; corner < 3; ++corner) {
            out[corner] = *model;
            for (axis = 0; axis < 3; ++axis) {
                out[corner].position[axis] = (float)corners[corner].position[axis];
                out[corner].normal[axis] = (float)corners[corner].normal[axis];
            }
            out[corner].texel[0] = corners[corner].texel[0];
            out[corner].texel[1] = corners[corner].texel[1];
        }
        link_triangle(out);
        *cursor += 3;
        return;
    }
    {
        RoundCorner ab = round_midpoint(&corners[0], &corners[1]);
        RoundCorner bc = round_midpoint(&corners[1], &corners[2]);
        RoundCorner ca = round_midpoint(&corners[2], &corners[0]);
        RoundCorner part[3];

        part[0] = corners[0], part[1] = ab, part[2] = ca;
        round_triangle(cursor, model, part, levels - 1);
        part[0] = ab, part[1] = corners[1], part[2] = bc;
        round_triangle(cursor, model, part, levels - 1);
        part[0] = ca, part[1] = bc, part[2] = corners[2];
        round_triangle(cursor, model, part, levels - 1);
        part[0] = ab, part[1] = bc, part[2] = ca;
        round_triangle(cursor, model, part, levels - 1);
    }
}

/**
 * @brief Formes arrondies (FT_RENDER_OPTION_ROUNDED_SHAPES) : remplace chaque face opaque arrondissable
 *        par seize faces bombées selon les normales lissées de ses coins ; les autres sont gardées.
 * @param vertices Faces opaques (trois sommets chacune) ; remplacées par le nouveau tableau.
 * @param count Nombre de sommets ; mis à jour.
 * @param is_roundable Par face : non nul si elle s'arrondit.
 * @param is_free Par sommet : non nul si son coin est libre (ft_render_smooth_normals.h).
 */
static void round_faces(SceneVertex **vertices, uint32_t *count, const unsigned char *is_roundable,
                        const unsigned char *is_free)
{
    uint32_t pieces = 1u << (2 * ROUND_LEVELS);
    uint32_t total = 0;
    uint32_t face;
    SceneVertex *result;
    SceneVertex *cursor;

    for (face = 0; face < *count / 3; ++face) {
        total += is_roundable[face] ? pieces * 3 : 3;
    }
    if (total == *count) {
        return;
    }
    result = (SceneVertex *)SDL_malloc((size_t)total * sizeof(SceneVertex));
    if (result == NULL) {
        return;
    }
    cursor = result;
    for (face = 0; face < *count / 3; ++face) {
        const SceneVertex *source = *vertices + face * 3;

        if (is_roundable[face]) {
            RoundCorner corners[3];
            int corner;
            int axis;

            for (corner = 0; corner < 3; ++corner) {
                for (axis = 0; axis < 3; ++axis) {
                    corners[corner].position[axis] = source[corner].position[axis];
                    corners[corner].normal[axis] = source[corner].normal[axis];
                }
                corners[corner].texel[0] = source[corner].texel[0];
                corners[corner].texel[1] = source[corner].texel[1];
                corners[corner].is_free = is_free[face * 3 + (uint32_t)corner];
            }
            round_triangle(&cursor, source, corners, ROUND_LEVELS);
        } else {
            SDL_memcpy(cursor, source, sizeof(SceneVertex) * 3);
            cursor += 3;
        }
    }
    SDL_free(*vertices);
    *vertices = result;
    *count = total;
}

/**
 * @brief Écrit les normales lissées des coins d'une face texturée qui vient d'être ajoutée.
 * @param out Ses trois sommets.
 * @param corners Ses coins (ft_render_smooth_normals).
 */
static void set_corner_normals(SceneVertex *out, const FtSmoothCorners *corners)
{
    int corner;

    for (corner = 0; corner < 3; ++corner) {
        SDL_memcpy(out[corner].normal, corners->normals[corner], sizeof(out[corner].normal));
    }
}

/**
 * @brief Faces texturées d'un maillage pour le lissage (ft_render_smooth_normals) : leurs coins, et
 *        celles qui s'arrondissent (FORMES ARRONDIES : faces opaques du décor fixe, ni route, ni eau, ni
 *        lueur, ni objet mobile).
 * @param mesh Maillage.
 * @param object_tag Étiquette de l'objet.
 * @param is_rounded Non nul si les formes arrondies sont en service.
 * @param is_glowing Non nul pour un maillage lumineux.
 * @param faces Reçoit les faces texturées (mesh[1] places au plus).
 * @return Nombre de faces texturées, dans l'ordre du maillage.
 */
static int collect_smooth_faces(const int32_t *mesh, int object_tag, int is_rounded, int is_glowing,
                                FtSmoothFace *faces)
{
    const int32_t *vertices = mesh + 2;
    const int32_t *face = mesh + 2 + mesh[0] * 3;
    int count = 0;
    int32_t index;

    for (index = 0; index < mesh[1]; ++index) {
        int code = (signed char)(face[0] & 0xff);

        if (code < 0 || code >= FACE_CODE_COUNT || s_face_code_dwords[code] == 0) {
            break;
        }
        if (s_face_code_dwords[code] == 11) {
            FtSmoothFace *out = &faces[count++];
            int corner;

            SDL_zerop(out);
            out->is_used = 1;
            for (corner = 0; corner < 3; ++corner) {
                if (face[1 + corner] < 0 || face[1 + corner] >= mesh[0]) {
                    out->is_used = 0;
                } else {
                    SDL_memcpy(out->corners[corner], vertices + face[1 + corner] * 3, sizeof(out->corners[corner]));
                }
            }
            if (out->is_used && is_rounded && !is_glowing && object_tag < 100 && (code == 17 || code == 21) &&
                !ft_render_scene_is_water_face(face)) {
                uint32_t material = face_material(object_tag, (uint32_t)face[0] >> 16);

                out->is_roundable = material == MATERIAL_DECOR || material == MATERIAL_GROUND;
            }
        }
        face += s_face_code_dwords[code];
    }
    return count;
}

/**
 * @brief Coins calculés sur tout le circuit d'un maillage de tronçon, s'il en a.
 * @param mesh Maillage.
 * @param face_count Nombre de ses faces texturées (collect_smooth_faces).
 * @return Ses coins, ou NULL (maillage hors du circuit, ou posé plusieurs fois).
 */
static const FtSmoothCorners *track_corners(const int32_t *mesh, int face_count)
{
    int index;

    for (index = 0; index < s_track_shape_count; ++index) {
        if (s_track_shapes[index].mesh == mesh) {
            return s_track_shapes[index].face_count == face_count ? s_track_shapes[index].corners : NULL;
        }
    }
    return NULL;
}

/**
 * @brief Recalcule, après une nouvelle déclaration des tronçons du circuit (ft_render_scene_set_track_objects),
 *        les normales lissées et les sommets libres de toutes leurs faces d'un coup, dans le repère du
 *        monde : un sommet partagé par deux tronçons y est un seul sommet. Les tronçons ne sont pas
 *        tournés (position + x, position - y, position + z, comme build_object sans angle) ; un maillage
 *        posé plusieurs fois garde son calcul à lui. Les maillages déjà convertis sont à reconvertir.
 */
static void update_track_shapes(void)
{
    int count;
    unsigned int generation;
    const FtRenderObject *objects = ft_render_scene_track_objects(&count, &generation);
    unsigned char *is_unique;
    int *first_face;
    int *face_counts;
    FtSmoothFace *faces;
    FtSmoothCorners *corners;
    int total = 0;
    int object;
    int other;
    int index;

    double cosine = smooth_cosine();

    if (s_has_track_shapes && generation == s_track_shape_generation && cosine == s_track_shape_cosine) {
        return;
    }
    s_has_track_shapes = 1;
    s_track_shape_generation = generation;
    s_track_shape_cosine = cosine;
    free_track_shapes();
    for (index = 0; index < s_mesh_count; ++index) {
        s_meshes[index].faces_3dfx = -1; /* reconversion */
    }
    is_unique = (unsigned char *)SDL_calloc((size_t)(count > 0 ? count : 1), 1);
    first_face = (int *)SDL_calloc((size_t)(count > 0 ? count : 1), sizeof(int));
    face_counts = (int *)SDL_calloc((size_t)(count > 0 ? count : 1), sizeof(int));
    if (is_unique == NULL || first_face == NULL || face_counts == NULL) {
        SDL_free(is_unique);
        SDL_free(first_face);
        SDL_free(face_counts);
        return;
    }
    for (object = 0; object < count; ++object) {
        const int32_t *mesh = (const int32_t *)objects[object].mesh;

        is_unique[object] = mesh != NULL && mesh[0] > 0 && mesh[1] > 0;
        for (other = 0; other < count && is_unique[object]; ++other) {
            is_unique[object] = other == object || objects[other].mesh != objects[object].mesh;
        }
        if (is_unique[object]) {
            first_face[object] = total;
            total += mesh[1];
        }
    }
    faces = (FtSmoothFace *)SDL_malloc((size_t)(total > 0 ? total : 1) * sizeof(FtSmoothFace));
    corners = (FtSmoothCorners *)SDL_malloc((size_t)(total > 0 ? total : 1) * sizeof(FtSmoothCorners));
    s_track_shapes = (TrackShape *)SDL_calloc((size_t)(count > 0 ? count : 1), sizeof(TrackShape));
    if (faces != NULL && corners != NULL && s_track_shapes != NULL) {
        int used = 0;

        for (object = 0; object < count; ++object) {
            int face;
            int corner;

            if (!is_unique[object]) {
                continue;
            }
            first_face[object] = used;
            face_counts[object] = collect_smooth_faces((const int32_t *)objects[object].mesh, objects[object].tag, 1, 0,
                                                       faces + used);
            for (face = used; face < used + face_counts[object]; ++face) {
                for (corner = 0; corner < 3; ++corner) {
                    faces[face].corners[corner][0] += objects[object].position[0];
                    faces[face].corners[corner][1] = objects[object].position[1] - faces[face].corners[corner][1];
                    faces[face].corners[corner][2] += objects[object].position[2];
                }
            }
            used += face_counts[object];
        }
        ft_render_smooth_normals(faces, used, cosine, corners);
        for (object = 0; object < count; ++object) {
            TrackShape *shape = &s_track_shapes[s_track_shape_count];
            int face;
            int corner;

            if (!is_unique[object]) {
                continue;
            }
            shape->mesh = (const int32_t *)objects[object].mesh;
            shape->face_count = face_counts[object];
            shape->corners = (FtSmoothCorners *)SDL_malloc((size_t)(face_counts[object] > 0 ? face_counts[object] : 1) *
                                                           sizeof(FtSmoothCorners));
            if (shape->corners == NULL) {
                continue;
            }
            SDL_memcpy(shape->corners, corners + first_face[object], (size_t)face_counts[object] * sizeof(FtSmoothCorners));
            /* Retour au repère du maillage : y inversé. */
            for (face = 0; face < face_counts[object]; ++face) {
                for (corner = 0; corner < 3; ++corner) {
                    shape->corners[face].normals[corner][1] = -shape->corners[face].normals[corner][1];
                }
            }
            ++s_track_shape_count;
        }
    }
    SDL_free(faces);
    SDL_free(corners);
    SDL_free(is_unique);
    SDL_free(first_face);
    SDL_free(face_counts);
}

/**
 * @brief Convertit un maillage du jeu : faces opaques (17, 21), translucides (18, 19, 22, 23)
 * et ombres (20) ; les autres codes sont comptés mais pas tracés.
 * @param mesh Maillage, dont la taille a été vérifiée (mesh_extent).
 * @param texture_set Première page du jeu de textures de l'objet, ou NULL.
 * @param slot Place de s_meshes où ranger la conversion.
 * @param content_hash Empreinte du contenu (zone dynamique), ou 0.
 * @param resource Numéro de la zone qui contient le maillage (ft_render_resources.h).
 * @param view Vue où l'objet est tracé (tailles des sprites de taille fixe).
 * @param object_tag Étiquette de l'objet (voitures : 100 et plus), pour la matière de ses faces.
 * @param is_level_object Objet sans tangage ni roulis : eau horizontale dans le monde.
 * @param puddle_seed Variation par placement pour la démonstration, zéro sinon.
 * @param wheel_angle Roue à tracer ronde (FT_RENDER_OPTION_ROUND_WHEELS) : son angle en radians ; NULL
 *        pour garder le maillage d'origine.
 * @return slot, ou -1 si la conversion échoue (place, mémoire).
 */
static int convert_mesh(const int32_t *mesh, const uint8_t *texture_set, int slot, uint32_t content_hash,
                        int resource, const FtRenderSceneView *view, int object_tag, int is_level_object, uint32_t puddle_seed,
                        const float *wheel_angle)
{
    uint64_t size;
    MeshEntry *entry;
    const int32_t *vertices = mesh + 2;
    const int32_t *face = mesh + 2 + mesh[0] * 3;
    int32_t face_count = mesh[1];
    SceneVertex *opaque;
    SceneVertex *blended;
    uint32_t opaque_count = 0;
    uint32_t blended_count = 0;
    int set_index = -1;
    int mesh_page_count = 0;
    uintptr_t base = 0;
    int32_t face_index;
    int has_water = 0;
    int is_glowing = ft_render_scene_is_glowing_mesh(mesh);
    /* Réglages 3DFX : faces tracées comme la commande du même code de fun_3dfx.exe. */
    int faces_3dfx = faces_3dfx_mask();
    WGPUBufferDescriptor descriptor = WGPU_BUFFER_DESCRIPTOR_INIT;
    FtSmoothFace *smooth_faces;
    FtSmoothCorners *smooth_corners;
    unsigned char *opaque_roundable;
    unsigned char *opaque_free;
    int textured_count;
    int textured_index = 0;

    if (slot >= MAX_MESHES || mesh[0] < 0 || face_count < 0) {
        return -1;
    }
    if (texture_set != NULL) {
        set_index = find_texture_set(texture_set);
        if (set_index >= 0) {
            base = s_texture_sets[set_index].base;
        }
    }
    opaque = (SceneVertex *)SDL_calloc((size_t)(face_count > 0 ? face_count : 1) * 3, sizeof(SceneVertex));
    blended = (SceneVertex *)SDL_calloc((size_t)(face_count > 0 ? face_count : 1) * 6, sizeof(SceneVertex));
    /* Normales lissées des faces texturées (SURFACES LISSES, FORMES ARRONDIES), et pour l'arrondi, par
     * face opaque et par sommet : arrondissable, libre. */
    smooth_faces = (FtSmoothFace *)SDL_malloc((size_t)(face_count > 0 ? face_count : 1) * sizeof(FtSmoothFace));
    smooth_corners = (FtSmoothCorners *)SDL_malloc((size_t)(face_count > 0 ? face_count : 1) * sizeof(FtSmoothCorners));
    opaque_roundable = (unsigned char *)SDL_calloc((size_t)(face_count > 0 ? face_count : 1), 1);
    opaque_free = (unsigned char *)SDL_calloc((size_t)(face_count > 0 ? face_count : 1) * 3, 1);
    if (opaque == NULL || blended == NULL || smooth_faces == NULL || smooth_corners == NULL ||
        opaque_roundable == NULL || opaque_free == NULL) {
        SDL_free(opaque);
        SDL_free(blended);
        SDL_free(smooth_faces);
        SDL_free(smooth_corners);
        SDL_free(opaque_roundable);
        SDL_free(opaque_free);
        return -1;
    }
    textured_count = collect_smooth_faces(mesh, object_tag, (faces_3dfx & FACES_ROUNDED) != 0, is_glowing, smooth_faces);
    /* Tronçon du circuit : ses coins calculés sur tout le circuit ; sinon, sur le maillage seul. */
    {
        const FtSmoothCorners *track = object_tag < 100 ? track_corners(mesh, textured_count) : NULL;

        if (track != NULL) {
            SDL_memcpy(smooth_corners, track, (size_t)textured_count * sizeof(FtSmoothCorners));
        } else {
            ft_render_smooth_normals(smooth_faces, textured_count, smooth_cosine(), smooth_corners);
        }
    }
    for (face_index = 0; face_index < face_count; ++face_index) {
        int code = (signed char)(face[0] & 0xff);
        uint32_t first_opaque = opaque_count;
        uint32_t first_blended = blended_count;
        uint32_t material;
        int textured;

        if (code < 0 || code >= FACE_CODE_COUNT || s_face_code_dwords[code] == 0) {
            break; /* Le jeu arrête la liste. */
        }
        /* Rang de la face parmi les faces texturées (collect_smooth_faces suit le même ordre). */
        textured = s_face_code_dwords[code] == 11 && textured_index < textured_count ? textured_index++ : -1;
        if (++s_face_code_counts[code] == 1 && SDL_getenv("FT_RENDER_SCENE_LOG") != NULL) {
            SDL_Log("tracé 3D : première face de code %d", code);
        }
        {
            /* Sommets lus par la face : un indice hors du maillage la fait sauter. */
            int used = (code == 2 || code == 7 || code == 8) ? 1 : code == 13 ? 2 : 3;
            int corner;
            int is_valid = 1;

            if (code == 2 || code == 7 || code == 8 || code == 13 || code == 15 || code == 20 ||
                s_face_code_dwords[code] == 11) {
                for (corner = 0; corner < used; ++corner) {
                    if (face[1 + corner] < 0 || face[1 + corner] >= mesh[0]) {
                        is_valid = 0;
                    }
                }
            }
            if (!is_valid) {
                face += s_face_code_dwords[code];
                continue;
            }
        }
        if (code == 13 && (faces_3dfx & FACES_3DFX_RAIN) != 0) {
            /* Goutte de la pluie du circuit (3dfx, commande 13) : trait entre les deux sommets de la
             * face, du bleu au blanc, d'un pixel de large. */
            add_rain_streak(&blended[blended_count], vertices + face[1] * 3, vertices + face[2] * 3,
                            (uint32_t)SCENE_BLEND_RAIN << 16);
            blended_count += 6;
        } else if (code == 13 && (faces_3dfx & FACES_GAME_RAIN) != 0) {
            /* Goutte de la pluie du circuit, comme le jeu logiciel (commande 13) : trait d'un pixel,
             * mélangé par la table de surimpression, d'une ligne (ombre de départ, mot 3) à l'autre
             * (ombre d'arrivée, mot 4). */
            add_rain_streak(&blended[blended_count], vertices + face[1] * 3, vertices + face[2] * 3,
                            ((uint32_t)SCENE_BLEND_LINE << 16) | (((uint32_t)face[4] >> 8 & 0xFFu) << 8) |
                                ((uint32_t)face[3] >> 8 & 0xFFu));
            blended_count += 6;
        } else if (code == 20) {
            /* Ombre : trois sommets et une ligne de la table de surimpression ; 3dfx (commande 20) :
             * triangle de la couleur de cette ligne, à moitié transparent. */
            int corner;
            uint32_t shadow_kind = (faces_3dfx & FACES_3DFX_SHADOWS) != 0 ? SCENE_BLEND_SHADE : SCENE_BLEND_SHADOW;

            for (corner = 0; corner < 3; ++corner) {
                const int32_t *vertex = vertices + face[1 + corner] * 3;
                SceneVertex *out = &blended[blended_count + (uint32_t)corner];

                out->position[0] = (float)vertex[0];
                out->position[1] = (float)vertex[1];
                out->position[2] = (float)vertex[2];
                out->texel[0] = 0.0f;
                out->texel[1] = 0.0f;
                out->page = (shadow_kind << 16) | ((uint32_t)face[4] & 0xffu);
                out->corner[0] = 0.0f;
                out->corner[1] = 0.0f;
            }
            link_triangle(&blended[blended_count]);
            blended_count += 3;
        } else if (code == 7 && set_index >= 0) {
            /* Sprite : page du jeu de textures + décalage (mot 6). */
            uint32_t page = (uint32_t)((((uintptr_t)texture_set + (uint32_t)face[6]) &
                                        ~(uintptr_t)(PAGE_BYTES - 1u)) - base) / PAGE_BYTES;

            if (page < MAX_PAGES) {
                if ((int)page + 1 > mesh_page_count) {
                    mesh_page_count = (int)page + 1;
                }
                if ((int)page + 1 > s_texture_sets[set_index].needed_page_count) {
                    s_texture_sets[set_index].needed_page_count = (int)page + 1;
                }
                /* Sprite d'un atlas d'effets déclaré par le jeu : mélange de l'édition 3dfx. */
                int blend = ft_render_scene_sprite_blend(texture_set + (uint32_t)face[6]);
                uint32_t kind = blend == FT_RENDER_SPRITE_BLEND_ADD ? SCENE_BLEND_ADD :
                                blend == FT_RENDER_SPRITE_BLEND_DARKEN ? SCENE_BLEND_DARKEN : SCENE_BLEND_OVERLAY;

                add_sprite(&blended[blended_count], vertices, face, page, kind, (double)face[7], (double)face[8]);
                blended_count += 6;
            }
        } else if (code == 8 && set_index >= 0) {
            /* Sprite de taille fixe : facteurs du jeu, focale verticale × 1/253 et × 1/207,46. */
            uint32_t page = (uint32_t)((((uintptr_t)texture_set + (uint32_t)face[6]) &
                                        ~(uintptr_t)(PAGE_BYTES - 1u)) - base) / PAGE_BYTES;

            if (page < MAX_PAGES) {
                if ((int)page + 1 > mesh_page_count) {
                    mesh_page_count = (int)page + 1;
                }
                if ((int)page + 1 > s_texture_sets[set_index].needed_page_count) {
                    s_texture_sets[set_index].needed_page_count = (int)page + 1;
                }
                add_sprite(&blended[blended_count], vertices, face, page, SCENE_BLEND_COLOR,
                           (double)(long)((0.003952569328248501f * (float)view->camera.scale_y) * (double)face[7]),
                           (double)(long)(((double)view->camera.scale_y * 0.004820206304829848) * (double)face[8]));
                blended_count += 6;
            }
        } else if (code == 15 && view->tables.shade != NULL) {
            /* Triangle d'une couleur : table d'ombrage[couleur × 256]. */
            int corner;
            uint32_t color = view->tables.shade[((uint32_t)face[4] & 0xffu) * 256u];

            for (corner = 0; corner < 3; ++corner) {
                const int32_t *vertex = vertices + face[1 + corner] * 3;
                SceneVertex *out = &blended[blended_count + (uint32_t)corner];

                out->position[0] = (float)vertex[0];
                out->position[1] = (float)vertex[1];
                out->position[2] = (float)vertex[2];
                out->texel[0] = 0.0f;
                out->texel[1] = 0.0f;
                out->page = ((uint32_t)SCENE_BLEND_FLAT << 16) | color;
                out->corner[0] = 0.0f;
                out->corner[1] = 0.0f;
            }
            link_triangle(&blended[blended_count]);
            blended_count += 3;
        } else if (code == 2) {
            /* Point : un pixel du jeu, teinté par la table de surimpression (ligne du mot 2). */
            static const int corners[6][2] = { { 0, 0 }, { 1, 0 }, { 0, 1 }, { 1, 0 }, { 1, 1 }, { 0, 1 } };
            const int32_t *vertex = vertices + face[1] * 3;
            int index;

            for (index = 0; index < 6; ++index) {
                SceneVertex *out = &blended[blended_count + (uint32_t)index];

                out->position[0] = (float)vertex[0];
                out->position[1] = (float)vertex[1];
                out->position[2] = (float)vertex[2];
                out->texel[0] = 0.0f;
                out->texel[1] = 0.0f;
                out->page = ((uint32_t)SCENE_BLEND_POINT << 16) | ((uint32_t)face[2] & 0xffu);
                out->corner[0] = corners[index][0] ? 0.5f : -0.5f;
                out->corner[1] = corners[index][1] ? 0.5f : -0.5f;
            }
            blended_count += 6;
        } else if (s_face_code_dwords[code] == 11 && set_index >= 0) {
            /* Page : adresse du jeu + décalage de la face, seuls les 16 bits hauts comptent. */
            uint32_t page = (uint32_t)((((uintptr_t)texture_set + (uint32_t)face[10]) &
                                        ~(uintptr_t)(PAGE_BYTES - 1u)) - base) / PAGE_BYTES;

            if (page < MAX_PAGES) {
                if ((int)page + 1 > mesh_page_count) {
                    mesh_page_count = (int)page + 1;
                }
                if ((int)page + 1 > s_texture_sets[set_index].needed_page_count) {
                    s_texture_sets[set_index].needed_page_count = (int)page + 1;
                }
                if (code == 17 || code == 21) {
                    add_textured_face(&opaque[opaque_count], vertices, face, page);
                    if (textured >= 0) {
                        set_corner_normals(&opaque[opaque_count], &smooth_corners[textured]);
                        opaque_roundable[opaque_count / 3] = (unsigned char)smooth_faces[textured].is_roundable;
                        SDL_memcpy(&opaque_free[opaque_count], smooth_corners[textured].is_free, 3);
                    }
                    opaque_count += 3;
                } else if ((faces_3dfx & FACES_3DFX_SCENERY) != 0 && (code == 19 || code == 23)) {
                    /* 3dfx : les cases redessinées des circuits (mer de Snake Island, feuillage de Lost
                     * Ruins) sont des faces 19 (23 : la même, coordonnées de texture sur 14 bits) ; leur texture est peinte pour être posée opaque, couleur 0
                     * découpée (comparée à l'original en course ; la table de mélange du jeu les
                     * brunissait). Les faces 18 (lueurs des lampadaires) gardent le mélange du jeu. */
                    add_textured_face(&opaque[opaque_count], vertices, face, ((uint32_t)SCENE_BLEND_CUTOUT << 16) | page);
                    if (textured >= 0) {
                        set_corner_normals(&opaque[opaque_count], &smooth_corners[textured]);
                    }
                    opaque_count += 3;
                } else {
                    uint32_t kind = (code == 18 || code == 22) ? SCENE_BLEND_TRANSLUCENT : SCENE_BLEND_OVERLAY;

                    add_textured_face(&blended[blended_count], vertices, face, (kind << 16) | page);
                    if (textured >= 0) {
                        set_corner_normals(&blended[blended_count], &smooth_corners[textured]);
                    }
                    blended_count += 3;
                }
            }
        }
        /* Matière de la face (docs/MATERIALS_PLAN.md), dans les bits 24 à 31 de ses sommets. */
        if (is_glowing) {
            material = MATERIAL_GLOW;
        } else if (ft_render_scene_is_water_face(face)) {
            material = MATERIAL_WATER;
            has_water = 1;
        } else {
            material = face_material(object_tag, (uint32_t)face[0] >> 16);
        }
        while (first_opaque < opaque_count) {
            opaque[first_opaque++].page |= material << 24;
        }
        while (first_blended < blended_count) {
            blended[first_blended++].page |= material << 24;
        }
        face += s_face_code_dwords[code];
    }
    if ((faces_3dfx & FACES_ROUNDED) != 0) {
        round_faces(&opaque, &opaque_count, opaque_roundable, opaque_free);
    }
    SDL_free(smooth_faces);
    SDL_free(smooth_corners);
    SDL_free(opaque_roundable);
    SDL_free(opaque_free);
    if (s_puddle_demo != FT_PUDDLE_DEMO_OFF && s_puddle_demo != FT_PUDDLE_DEMO_VOLUME && object_tag < 100 && is_level_object) {
        build_puddle_demo_mesh(&opaque, &opaque_count, puddle_seed);
    }
    if (wheel_angle != NULL && opaque_count > 0) {
        build_round_wheel(&opaque, &opaque_count, *wheel_angle);
    }
    entry = &s_meshes[slot];
    /* Même taille (roue qui tourne, roue braquée) : le tampon est gardé et réécrit. */
    size = (uint64_t)(opaque_count + blended_count) * sizeof(SceneVertex);
    if (entry->vertices != NULL && (size == 0 || wgpuBufferGetSize(entry->vertices) != size)) {
        release_buffer(&entry->vertices);
    }
    entry->content_hash = content_hash;
    entry->faces_3dfx = faces_3dfx;
    entry->mesh = mesh;
    entry->resource = resource;
    entry->check_hash = 0u;
    entry->texture_set = set_index;
    entry->puddle_seed = puddle_seed;
    entry->page_count = mesh_page_count;
    entry->has_water = has_water;
    entry->water_generation = ft_render_scene_water_generation();
    entry->opaque_count = opaque_count;
    entry->blended_count = blended_count;
    if (opaque_count + blended_count > 0) {
        if (entry->vertices == NULL) {
            descriptor.size = size;
            descriptor.usage = WGPUBufferUsage_Vertex | WGPUBufferUsage_CopyDst;
            entry->vertices = wgpuDeviceCreateBuffer(s_device, &descriptor);
        }
        if (opaque_count > 0) {
            wgpuQueueWriteBuffer(s_queue, entry->vertices, 0, opaque, opaque_count * sizeof(SceneVertex));
        }
        if (blended_count > 0) {
            wgpuQueueWriteBuffer(s_queue, entry->vertices, opaque_count * sizeof(SceneVertex), blended,
                                 blended_count * sizeof(SceneVertex));
        }
    }
    SDL_free(opaque);
    SDL_free(blended);
    if (slot == s_mesh_count) {
        ++s_mesh_count;
    }
    return slot;
}

/**
 * @brief Outil de contrôle (FT_RENDER_RESOURCE_CHECK=fichier) : un maillage d'une zone statique ne
 * doit jamais changer après sa conversion ; tout changement est noté dans le fichier (une fois).
 * @param entry Maillage converti.
 * @param is_dynamic Non nul si sa zone est déclarée dynamique (rien n'est alors vérifié).
 */
static void check_static_mesh(MeshEntry *entry, int is_dynamic)
{
    const char *path = SDL_getenv("FT_RENDER_RESOURCE_CHECK");
    uint32_t hash;

    if (path == NULL || is_dynamic || entry->check_hash == 1u) {
        return;
    }
    hash = hash_mesh(entry->mesh) | 2u;
    if (entry->check_hash == 0u) {
        entry->check_hash = hash;
    } else if (entry->check_hash != hash) {
        SDL_IOStream *log = SDL_IOFromFile(path, "ab");

        if (log != NULL) {
            SDL_IOprintf(log, "maillage statique changé : zone %d, décalage %ld\n", entry->resource,
                         (long)((const unsigned char *)entry->mesh - ft_render_resource_base(entry->resource)));
            SDL_CloseIO(log);
        }
        entry->check_hash = 1u; /* noté une fois */
    }
}

/**
 * @brief Maillage converti d'un objet : retrouvé, ou converti depuis sa zone déclarée.
 * @param object Objet.
 * @param view Vue de l'objet.
 * @return Le rang du maillage, ou -1 si son maillage n'est dans aucune zone vivante ou en déborde.
 */
static int find_mesh(const FtRenderObject *object, const FtRenderSceneView *view)
{
    size_t offset = 0;
    int resource = ft_render_resource_find(FT_RENDER_RESOURCE_MESHES, object->mesh, 2 * sizeof(int32_t), &offset);
    /* Seul un maillage réécrit par le jeu (zone dynamique : roues, ombres) est relu à chaque image ;
     * les autres sont convertis une fois, jusqu'à la libération de leur zone. */
    int is_dynamic = ft_render_resource_is_dynamic(resource);
    uint32_t content_hash = 0;
    /* Le même maillage peut revenir avec d'autres pages de texture (voiture de l'aperçu rechargée
     * avec les menus) : le maillage converti garde son jeu de pages, à vérifier aussi. */
    int texture_set;
    int index;
    int slot = -1;
    uint32_t puddle_seed = 0;
    float wheel_angle = 0.0f;
    /* Roue ronde : son angle change à chaque image où elle roule, et la fait reconvertir. */
    int is_round_wheel = object->tag == 210 && ft_render_option_get(FT_RENDER_OPTION_ROUND_WHEELS) != 0;
    if (s_puddle_demo != FT_PUDDLE_DEMO_OFF && object->tag < 100) {
        puddle_seed = (uint32_t)object->position[0] * 0x8da6b343u ^
                      (uint32_t)object->position[2] * 0xd8163841u ^ (uint32_t)object->position[1];
    }

    if (resource < 0 ||
        mesh_extent((const int32_t *)object->mesh, ft_render_resource_size(resource) - offset) == 0) {
        log_unresolved(resource < 0 ? (object->tag >= 100 ? "maillage d'objet mobile" : "maillage de décor")
                                    : "maillage débordant", object->mesh);
        return -1; /* Maillage hors des zones déclarées, ou qui en déborde : pas lu. */
    }
    texture_set = object->texture_set != NULL ? find_texture_set(object->texture_set) : -1;
    if (is_dynamic || is_round_wheel) {
        content_hash = hash_mesh(object->mesh);
    }
    if (is_round_wheel) {
        wheel_angle = wheel_spin(object);
        content_hash = (content_hash ^ 0x5bd1e995u) + (uint32_t)(wheel_angle * 4096.0f) * 0x9e3779b1u;
    }
    for (index = 0; index < s_mesh_count; ++index) {
        if (s_meshes[index].mesh == object->mesh && s_meshes[index].puddle_seed == puddle_seed) {
            /* Eau (docs/MATERIALS_PLAN.md) : le jeu fait glisser sa texture d'une image à l'autre ; son
             * maillage est relu comme un maillage dynamique. Une nouvelle déclaration de l'eau le fait
             * reconvertir. */
            int is_water_mesh = !is_dynamic && !is_round_wheel && s_meshes[index].has_water;
            uint32_t hash = is_water_mesh ? hash_mesh(object->mesh) : content_hash;

            if (s_meshes[index].content_hash == hash && s_meshes[index].texture_set == texture_set &&
                s_meshes[index].water_generation == ft_render_scene_water_generation() &&
                s_meshes[index].faces_3dfx == faces_3dfx_mask()) {
                check_static_mesh(&s_meshes[index], is_dynamic || is_water_mesh);
                return index;
            }
            return convert_mesh(object->mesh, object->texture_set, index, hash, resource, view, object->tag,
                                object->angles[0] == 0 && object->angles[2] == 0, puddle_seed,
                                is_round_wheel ? &wheel_angle : NULL);
        }
        if (s_meshes[index].mesh == NULL && slot < 0) {
            slot = index;
        }
    }
    if (slot < 0) {
        slot = s_mesh_count;
    }
    if (slot < MAX_MESHES) {
        s_meshes[slot].vertices = NULL;
    }
    return convert_mesh(object->mesh, object->texture_set, slot, content_hash, resource, view, object->tag,
                                object->angles[0] == 0 && object->angles[2] == 0, puddle_seed,
                                is_round_wheel ? &wheel_angle : NULL);
}

/**
 * @brief Repère les pages animées d'un jeu de textures (eau, docs/MATERIALS_PLAN.md) : une page dont
 *        l'empreinte change d'un envoi à l'autre le reste ; le shader en reçoit la liste. L'empreinte
 *        lit un octet sur 61, assez pour voir l'eau bouger.
 * @param set Jeu de textures, ses pages entières venant d'être envoyées.
 * @param page_count Pages entières envoyées.
 */
static void update_animated_pages(TextureSet *set, int page_count)
{
    int is_changed = 0;
    int page;

    for (page = 0; page < page_count && page < MAX_PAGES; ++page) {
        const uint8_t *bytes = (const uint8_t *)(set->base + (uintptr_t)page * PAGE_BYTES);
        uint32_t hash = 2166136261u;
        uint32_t offset;

        for (offset = 0; offset < PAGE_BYTES; offset += 61u) {
            hash = (hash ^ bytes[offset]) * 16777619u;
        }
        if (set->page_hashes[page] != 0u && set->page_hashes[page] != hash &&
            (set->animated[page / 32] & (1u << (page % 32))) == 0u) {
            set->animated[page / 32] |= 1u << (page % 32);
            is_changed = 1;
        }
        set->page_hashes[page] = hash;
    }
    if (is_changed && set->animated_buffer != NULL) {
        wgpuQueueWriteBuffer(s_queue, set->animated_buffer, 0, set->animated, sizeof(set->animated));
    }
}

/**
 * @brief Lie les textures et les tables d'un jeu de pages pour le tracé (groupe 1) : pages du jeu, en
 *        couleurs vraies, images du pack, pages animées et couches du pack.
 * @param set Jeu de pages, texture et tampons créés.
 */
static void bind_texture_set(TextureSet *set)
{
    WGPUTextureViewDescriptor view_descriptor = WGPU_TEXTURE_VIEW_DESCRIPTOR_INIT;
    WGPUBindGroupEntry entries[5] = { WGPU_BIND_GROUP_ENTRY_INIT, WGPU_BIND_GROUP_ENTRY_INIT, WGPU_BIND_GROUP_ENTRY_INIT,
                                      WGPU_BIND_GROUP_ENTRY_INIT, WGPU_BIND_GROUP_ENTRY_INIT };
    WGPUBindGroupDescriptor group_descriptor = WGPU_BIND_GROUP_DESCRIPTOR_INIT;
    int entry;

    if (set->bind_group != NULL) {
        wgpuBindGroupRelease(set->bind_group);
        set->bind_group = NULL;
    }
    view_descriptor.dimension = WGPUTextureViewDimension_2DArray;
    view_descriptor.arrayLayerCount = (uint32_t)set->page_count;
    entries[0].textureView = wgpuTextureCreateView(set->texture, &view_descriptor);
    entries[1].textureView = ft_render_webgpu_colors_create_view(&set->colors);
    entries[2].textureView = ft_render_webgpu_pack_pages_create_view(&set->colors.pack);
    if (entries[2].textureView == NULL && entries[1].textureView != NULL) {
        /* Sans pack : la liaison des images du pack reçoit les pages en couleurs vraies (jamais lue). */
        entries[2].textureView = ft_render_webgpu_colors_create_view(&set->colors);
    }
    entries[3].buffer = set->animated_buffer;
    entries[3].size = sizeof(set->animated);
    entries[4].buffer = set->pack_layer_buffer;
    entries[4].size = sizeof(set->colors.pack.layers);
    for (entry = 0; entry < 5; ++entry) {
        entries[entry].binding = (uint32_t)entry;
    }
    group_descriptor.layout = s_pages_layout;
    group_descriptor.entryCount = 5;
    group_descriptor.entries = entries;
    if (entries[0].textureView != NULL && entries[1].textureView != NULL && entries[2].textureView != NULL) {
        set->bind_group = wgpuDeviceCreateBindGroup(s_device, &group_descriptor);
    }
    for (entry = 0; entry < 3; ++entry) {
        if (entries[entry].textureView != NULL) {
            wgpuTextureViewRelease(entries[entry].textureView);
        }
    }
    set->bound_pack_serial = set->colors.pack.texture_serial;
}

/**
 * @brief Relie un jeu de pages dont la texture du pack a été refaite, et renvoie la table des couches du
 *        pack si elle a changé (après ft_render_webgpu_colors_refresh, avant le tracé).
 * @param set Jeu de pages.
 */
static void update_pack_layers(TextureSet *set)
{
    if (set->texture == NULL) {
        return;
    }
    if (set->colors.pack.texture_serial != set->bound_pack_serial) {
        bind_texture_set(set);
    }
    if (set->colors.pack.are_layers_changed && set->pack_layer_buffer != NULL) {
        set->colors.pack.are_layers_changed = 0;
        wgpuQueueWriteBuffer(s_queue, set->pack_layer_buffer, 0, set->colors.pack.layers,
                             sizeof(set->colors.pack.layers));
    }
}

/**
 * @brief Charge les pages d'un jeu de textures ; recrée la texture si des pages s'ajoutent. Les pages sont
 *        renvoyées à chaque image : les textures animées du jeu (eau) suivent. Seules les pages lues par les
 *        objets de l'image le sont : un ancien monde rangé à la même adresse pouvait en avoir davantage.
 * @param set Jeu de pages.
 * @param frame_page_count Nombre de pages lues par les objets de l'image.
 */
static void upload_texture_set(TextureSet *set, int frame_page_count)
{
    WGPUTextureDescriptor descriptor = WGPU_TEXTURE_DESCRIPTOR_INIT;
    WGPUTexelCopyTextureInfo destination = WGPU_TEXEL_COPY_TEXTURE_INFO_INIT;
    WGPUTexelCopyBufferLayout layout = WGPU_TEXEL_COPY_BUFFER_LAYOUT_INIT;
    WGPUExtent3D size = WGPU_EXTENT_3D_INIT;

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
        /* Les mêmes pages en couleurs vraies (mipmaps), remplies sur la carte graphique. */
        ft_render_webgpu_colors_create_pages(&set->colors, set->texture, set->needed_page_count);
        SDL_zeroa(set->page_hashes);
        SDL_zeroa(set->animated);
        set->animated_buffer = create_buffer(sizeof(set->animated), WGPUBufferUsage_Uniform);
        wgpuQueueWriteBuffer(s_queue, set->animated_buffer, 0, set->animated, sizeof(set->animated));
        set->pack_layer_buffer = create_buffer(sizeof(set->colors.pack.layers), WGPUBufferUsage_Uniform);
        wgpuQueueWriteBuffer(s_queue, set->pack_layer_buffer, 0, set->colors.pack.layers,
                             sizeof(set->colors.pack.layers));
        set->colors.pack.are_layers_changed = 0;
        set->page_count = set->needed_page_count;
        bind_texture_set(set);
    }
    destination.texture = set->texture;
    layout.bytesPerRow = 256;
    layout.rowsPerImage = 256;
    size.width = 256;
    size.height = 256;
    if (frame_page_count > set->page_count) {
        frame_page_count = set->page_count;
    }
    /* Pages entières de la zone, puis la dernière, partielle, complétée de zéros ; rien au-delà. */
    {
        int whole_pages = (int)(set->available_bytes / PAGE_BYTES);
        size_t rest = set->available_bytes % PAGE_BYTES;

        if (whole_pages > frame_page_count) {
            whole_pages = frame_page_count;
        }
        uint64_t start = ft_render_count_start();

        if (whole_pages > 0) {
            size.depthOrArrayLayers = (uint32_t)whole_pages;
            wgpuQueueWriteTexture(s_queue, &destination, (const void *)set->base,
                                  (size_t)whole_pages * PAGE_BYTES, &layout, &size);
            ft_render_count(FT_RENDER_COUNTER_PAGE_BYTES, (double)whole_pages * PAGE_BYTES);
        }
        if (whole_pages < frame_page_count && rest > 0) {
            static uint8_t s_last_page[PAGE_BYTES];

            SDL_memset(s_last_page, 0, sizeof(s_last_page));
            SDL_memcpy(s_last_page, (const void *)(set->base + (uintptr_t)whole_pages * PAGE_BYTES), rest);
            destination.origin.z = (uint32_t)whole_pages;
            size.depthOrArrayLayers = 1;
            wgpuQueueWriteTexture(s_queue, &destination, s_last_page, PAGE_BYTES, &layout, &size);
            ft_render_count(FT_RENDER_COUNTER_PAGE_BYTES, PAGE_BYTES);
        }
        ft_render_count_since(FT_RENDER_COUNTER_PAGE_MS, start);
        update_animated_pages(set, whole_pages);
    }
}

/**
 * @brief Ajuste une ligne d'une table du jeu : sortie ≈ c + k × écran (k commun aux trois
 * composantes, borné à [0, 1]) par moindres carrés sur les 256 couleurs ; rend c et a = 1 - k.
 * @param row Ligne de 256 octets (couleur à l'écran → couleur écrite).
 * @param palette Palette, 256 mots 0xAARRGGBB.
 * @param out Reçoit c (rouge, vert, bleu, de 0 à 1) puis a.
 */
void ft_render_webgpu_fit_blend_row(const uint8_t *row, const uint32_t *palette, float *out)
{
    ft_render_webgpu_fit_blend_row_weighted(row, palette, NULL, out);
}

/** @brief Ajustement pondéré d'une ligne de table (voir ft_render_webgpu_scene.h). */
void ft_render_webgpu_fit_blend_row_weighted(const uint8_t *row, const uint32_t *palette,
                                             const double *weights, float *out)
{
    double mean_in[3] = { 0.0, 0.0, 0.0 };
    double mean_out[3] = { 0.0, 0.0, 0.0 };
    double covariance = 0.0;
    double variance = 0.0;
    double total = 0.0;
    double keep;
    int color;
    int channel;

    for (color = 0; color < 256; ++color) {
        double weight = weights != NULL ? weights[color] : 1.0;

        total += weight;
        for (channel = 0; channel < 3; ++channel) {
            int shift = 16 - 8 * channel;

            mean_in[channel] += weight * (double)((palette[color] >> shift) & 255u) / 255.0;
            mean_out[channel] += weight * (double)((palette[row[color]] >> shift) & 255u) / 255.0;
        }
    }
    for (channel = 0; channel < 3; ++channel) {
        mean_in[channel] /= total;
        mean_out[channel] /= total;
    }
    for (color = 0; color < 256; ++color) {
        double weight = weights != NULL ? weights[color] : 1.0;

        for (channel = 0; channel < 3; ++channel) {
            int shift = 16 - 8 * channel;
            double in = (double)((palette[color] >> shift) & 255u) / 255.0 - mean_in[channel];
            double result = (double)((palette[row[color]] >> shift) & 255u) / 255.0 - mean_out[channel];

            covariance += weight * in * result;
            variance += weight * in * in;
        }
    }
    keep = variance > 0.0 ? covariance / variance : 0.0;
    if (keep < 0.0) keep = 0.0;
    if (keep > 1.0) keep = 1.0;
    for (channel = 0; channel < 3; ++channel) {
        double value = mean_out[channel] - keep * mean_in[channel];

        out[channel] = (float)(value < 0.0 ? 0.0 : (value > 1.0 ? 1.0 : value));
    }
    out[3] = (float)(1.0 - keep);
}

/**
 * @brief Poids des couleurs de la palette pour l'ajustement des tables d'une vue : leur part dans les pages
 *        de texture de ses objets (ce que ses faces translucides recouvrent surtout), plus un petit plancher
 *        pour les autres.
 * @param mesh_of_object Maillage de chaque objet de la vue.
 * @param object_count Nombre d'objets.
 * @param weights Reçoit les 256 poids.
 * @return L'empreinte des textures prises en compte.
 */
static uint32_t view_color_weights(const int *mesh_of_object, int object_count, double *weights)
{
    static int pages_of_set[MAX_TEXTURE_SETS];
    uint32_t key = 2166136261u;
    double total = 0.0;
    int index;
    int color;

    SDL_memset(pages_of_set, 0, sizeof(pages_of_set));
    for (index = 0; index < object_count; ++index) {
        int mesh_index = mesh_of_object[index];

        if (mesh_index >= 0 && s_meshes[mesh_index].texture_set >= 0 &&
            s_meshes[mesh_index].page_count > pages_of_set[s_meshes[mesh_index].texture_set]) {
            pages_of_set[s_meshes[mesh_index].texture_set] = s_meshes[mesh_index].page_count;
        }
    }
    for (color = 0; color < 256; ++color) {
        weights[color] = 0.0;
    }
    for (index = 0; index < s_texture_set_count; ++index) {
        TextureSet *set = &s_texture_sets[index];

        if (pages_of_set[index] == 0) {
            continue;
        }
        if (set->histogram_pages < pages_of_set[index]) {
            const uint8_t *texels = (const uint8_t *)set->base;
            size_t count = SDL_min((size_t)pages_of_set[index] * PAGE_BYTES, set->available_bytes);
            size_t texel;

            SDL_memset(set->histogram, 0, sizeof(set->histogram));
            for (texel = 0; texel < count; ++texel) {
                ++set->histogram[texels[texel]];
            }
            set->histogram_pages = pages_of_set[index];
        }
        key = (key ^ (uint32_t)set->base) * 16777619u;
        key = (key ^ (uint32_t)set->histogram_pages) * 16777619u;
        for (color = 0; color < 256; ++color) {
            weights[color] += (double)set->histogram[color];
        }
    }
    for (color = 0; color < 256; ++color) {
        total += weights[color];
    }
    for (color = 0; color < 256; ++color) {
        /* Plancher : une couleur absente compte 1/64 d'une couleur moyenne (sans texture : égales). */
        weights[color] += total > 0.0 ? total / (256.0 * 64.0) : 1.0;
    }
    return key;
}

/**
 * @brief Refait les lignes de mélange d'une vue si sa palette, ses tables ou ses textures ont changé.
 * @param view Vue.
 * @param slot Emplacement de la vue.
 * @param palette Palette de la vue.
 * @param mesh_of_object Maillage de chaque objet de la vue.
 * @param object_count Nombre d'objets.
 */
static void update_materials(const FtRenderSceneView *view, int slot, const uint32_t *palette,
                             const int *mesh_of_object, int object_count)
{
    const uint8_t *tables[3];
    uint32_t hashes[3];
    double weights[256];
    uint32_t weight_key = view_color_weights(mesh_of_object, object_count, weights);
    int table;
    int row;

    tables[0] = view->tables.translucent;
    tables[1] = view->tables.overlay;
    tables[2] = view->tables.color_blend;
    for (table = 0; table < 3; ++table) {
        /* Seule une table que le jeu réécrit est relue ; une autre ne change qu'en étant libérée, ce qui
         * efface les lignes des vues (forget_resource). */
        int resource = ft_render_resource_find(FT_RENDER_RESOURCE_COLOR_TABLE, tables[table], 65536u, NULL);

        hashes[table] = ft_render_resource_is_dynamic(resource) ? hash_bytes(tables[table], 65536u, 2166136261u)
                                                                 : 0u;
    }
    if (s_has_materials[slot] && tables[0] == s_material_tables[slot][0] &&
        tables[1] == s_material_tables[slot][1] && tables[2] == s_material_tables[slot][2] &&
        memcmp(hashes, s_material_hashes[slot], sizeof(hashes)) == 0 &&
        weight_key == s_material_weight_keys[slot] &&
        memcmp(palette, s_material_palette[slot], sizeof(s_material_palette[slot])) == 0) {
        return;
    }
    memcpy(s_material_hashes[slot], hashes, sizeof(hashes));
    s_material_weight_keys[slot] = weight_key;
    for (table = 0; table < 3; ++table) {
        for (row = 0; row < 256; ++row) {
            float *out = s_materials[slot][table * 256 + row];

            if (tables[table] == NULL) {
                out[0] = out[1] = out[2] = 0.0f;
                out[3] = 0.0f; /* Sans table : rien n'est tracé. */
            } else {
                ft_render_webgpu_fit_blend_row_weighted(tables[table] + row * 256, palette, weights, out);
            }
        }
    }
    memcpy(s_material_palette[slot], palette, sizeof(s_material_palette[slot]));
    s_material_tables[slot][0] = tables[0];
    s_material_tables[slot][1] = tables[1];
    s_material_tables[slot][2] = tables[2];
    s_has_materials[slot] = 1;
    wgpuQueueWriteBuffer(s_queue, s_material_buffer, sizeof(s_materials[0]) * (size_t)slot, s_materials[slot],
                         sizeof(s_materials[slot]));
}

/**
 * @brief Copie d'une vue dont les tables de couleurs sont dans des zones déclarées vivantes ; une
 * table hors de ces zones (pointeur resté sur une course libérée) est ignorée, pas lue.
 * @param view Vue donnée par le jeu.
 * @param out Reçoit la copie, tables non déclarées mises à NULL.
 */
static void resolve_view_tables(const FtRenderSceneView *view, FtRenderSceneView *out)
{
    *out = *view;
    if (ft_render_resource_find(FT_RENDER_RESOURCE_COLOR_TABLE, view->tables.translucent, 65536u, NULL) < 0) {
        log_unresolved("table translucide", view->tables.translucent);
        out->tables.translucent = NULL;
    }
    if (ft_render_resource_find(FT_RENDER_RESOURCE_COLOR_TABLE, view->tables.overlay, 65536u, NULL) < 0) {
        log_unresolved("table de surimpression", view->tables.overlay);
        out->tables.overlay = NULL;
    }
    if (ft_render_resource_find(FT_RENDER_RESOURCE_COLOR_TABLE, view->tables.color_blend, 65536u, NULL) < 0) {
        log_unresolved("table de mélange", view->tables.color_blend);
        out->tables.color_blend = NULL;
    }
    /* Table d'ombrage : lue en couleur × 256 (couleurs 0 à 255). */
    if (ft_render_resource_find(FT_RENDER_RESOURCE_COLOR_TABLE, view->tables.shade, 255u * 256u + 1u, NULL) < 0) {
        log_unresolved("table d'ombrage", view->tables.shade);
        out->tables.shade = NULL;
    }
}

/**
 * @brief Palette d'une vue : la sienne (256 couleurs RVB), sinon la palette affichée.
 * @param view Vue.
 * @param display_palette Palette affichée.
 * @param out Reçoit la palette, 256 mots 0xAARRGGBB.
 */
static void view_palette(const FtRenderSceneView *view, const uint32_t *display_palette, uint32_t *out)
{
    int index;

    if (view->tables.palette == NULL) {
        memcpy(out, display_palette, 256 * sizeof(uint32_t));
        return;
    }
    for (index = 0; index < 256; ++index) {
        const unsigned char *rgb = view->tables.palette + 3 * index;

        out[index] = 0xff000000u | ((uint32_t)rgb[0] << 16) | ((uint32_t)rgb[1] << 8) | (uint32_t)rgb[2];
    }
}

/**
 * @brief Écart de la palette d'une vue sur la palette de ses textures, pour les images du pack (en vraies
 *        couleurs, elles ne suivent pas la palette) : le jeu éclaircit toute la palette vers le blanc pour
 *        le flash d'un éclair, l'assombrit pour un fondu. Droite des moindres carrés, pente commune aux
 *        trois canaux : couleur affichée ≈ couleur de la texture × pente + décalage du canal.
 * @param base Palette des textures (256 couleurs RVB), ou NULL (aucun écart).
 * @param palette Palette de la vue (256 mots 0xAARRGGBB).
 * @param shift Reçoit le décalage de chaque canal (rgb, de 0 à 1) et la pente (w).
 */
static void palette_shift(const unsigned char *base, const uint32_t *palette, float shift[4])
{
    double mean_base[3] = { 0.0, 0.0, 0.0 };
    double mean_view[3] = { 0.0, 0.0, 0.0 };
    double covariance = 0.0;
    double variance = 0.0;
    double slope;
    int channel;
    int index;

    shift[0] = shift[1] = shift[2] = 0.0f;
    shift[3] = 1.0f;
    if (base == NULL) {
        return;
    }
    for (index = 0; index < 256; ++index) {
        for (channel = 0; channel < 3; ++channel) {
            mean_base[channel] += base[3 * index + channel] / 256.0;
            mean_view[channel] += (palette[index] >> (16 - 8 * channel) & 0xffu) / 256.0;
        }
    }
    for (index = 0; index < 256; ++index) {
        for (channel = 0; channel < 3; ++channel) {
            double from = base[3 * index + channel] - mean_base[channel];

            covariance += from * ((palette[index] >> (16 - 8 * channel) & 0xffu) - mean_view[channel]);
            variance += from * from;
        }
    }
    slope = variance > 0.0 ? covariance / variance : 1.0;
    for (channel = 0; channel < 3; ++channel) {
        shift[channel] = (float)((mean_view[channel] - slope * mean_base[channel]) / 255.0);
    }
    shift[3] = (float)slope;
}

/**
 * @brief Texture de profondeur des vues à la taille de la surface.
 * @param variant 0 pour un échantillon par pixel, 1 pour quatre (MSAA).
 * @param width Largeur de la surface en pixels.
 * @param height Hauteur de la surface en pixels.
 */
static void ensure_depth_texture(int variant, int width, int height)
{
    WGPUTextureDescriptor descriptor = WGPU_TEXTURE_DESCRIPTOR_INIT;

    if (s_depth_textures[variant] != NULL && width == s_depth_widths[variant] &&
        height == s_depth_heights[variant]) {
        return;
    }
    if (s_depth_views[variant] != NULL) {
        wgpuTextureViewRelease(s_depth_views[variant]);
    }
    if (s_depth_textures[variant] != NULL) {
        wgpuTextureRelease(s_depth_textures[variant]);
    }
    descriptor.usage = WGPUTextureUsage_RenderAttachment;
    descriptor.dimension = WGPUTextureDimension_2D;
    descriptor.size.width = (uint32_t)width;
    descriptor.size.height = (uint32_t)height;
    descriptor.size.depthOrArrayLayers = 1;
    descriptor.format = WGPUTextureFormat_Depth32Float;
    descriptor.sampleCount = variant != 0 ? FT_RENDER_WEBGPU_POST_SAMPLES : 1;
    s_depth_textures[variant] = wgpuDeviceCreateTexture(s_device, &descriptor);
    s_depth_views[variant] = wgpuTextureCreateView(s_depth_textures[variant], NULL);
    s_depth_widths[variant] = width;
    s_depth_heights[variant] = height;
}

/**
 * @brief Cible des positions à la taille de la surface (docs/SSR_PLAN.md, étape 1), créée au besoin.
 * @param variant 0 pour un échantillon par pixel, 1 pour quatre (MSAA).
 * @param width Largeur de la surface en pixels.
 * @param height Hauteur de la surface en pixels.
 */
static void ensure_position_texture(int variant, int width, int height)
{
    WGPUTextureDescriptor descriptor = WGPU_TEXTURE_DESCRIPTOR_INIT;

    if (s_position_textures[variant] != NULL && width == s_position_widths[variant] &&
        height == s_position_heights[variant]) {
        return;
    }
    if (s_position_views[variant] != NULL) {
        wgpuTextureViewRelease(s_position_views[variant]);
    }
    if (s_position_textures[variant] != NULL) {
        wgpuTextureRelease(s_position_textures[variant]);
    }
    descriptor.usage = WGPUTextureUsage_RenderAttachment | (variant == 0 ? WGPUTextureUsage_TextureBinding : 0);
    descriptor.dimension = WGPUTextureDimension_2D;
    descriptor.size.width = (uint32_t)width;
    descriptor.size.height = (uint32_t)height;
    descriptor.size.depthOrArrayLayers = 1;
    descriptor.format = WGPUTextureFormat_RGBA16Float;
    descriptor.sampleCount = variant != 0 ? FT_RENDER_WEBGPU_POST_SAMPLES : 1;
    s_position_textures[variant] = wgpuDeviceCreateTexture(s_device, &descriptor);
    s_position_views[variant] = wgpuTextureCreateView(s_position_textures[variant], NULL);
    s_position_widths[variant] = width;
    s_position_heights[variant] = height;
}

/** @brief Cible des positions de l'image (voir ft_render_webgpu_scene.h). */
WGPUTextureView ft_render_webgpu_scene_positions(void)
{
    return s_position_views[0];
}

/** @brief Tampon des vues de l'image (voir ft_render_webgpu_scene.h). */
WGPUBuffer ft_render_webgpu_scene_views(void)
{
    return s_view_buffer;
}

/** @brief Fenêtres des vues sur la surface (voir ft_render_webgpu_scene.h). */
WGPUBuffer ft_render_webgpu_scene_viewports(void)
{
    return s_viewport_buffer;
}

/**
 * @brief Rectangle de la vue sur la surface, en pixels (gauche, haut, largeur, hauteur). Dans l'image 4:3,
 *        celui de son rectangle dans l'image du jeu. Une vue de course en écran large garde sa hauteur et
 *        prend, dans la largeur offerte, la même part que dans l'image : une vue pleine remplit l'écran, une
 *        vue réduite garde le rapport de la fenêtre.
 * @param view Vue.
 * @param area Zone d'affichage.
 * @param rect Reçoit le rectangle.
 */
static void view_rect(const FtRenderSceneView *view, const FtRenderDisplayArea *area, float rect[4])
{
    float scale_x = area->width / (float)area->image_width;
    float scale_y = area->height / (float)area->image_height;

    if (view->is_race_view && area->wide_width > area->width) {
        rect[0] = area->wide_x + area->wide_width * (float)view->viewport.left / (float)area->image_width;
        rect[2] = area->wide_width * (float)(view->viewport.right + 1 - view->viewport.left) / (float)area->image_width;
    } else {
        rect[0] = area->x + (float)view->viewport.left * scale_x;
        rect[2] = (float)(view->viewport.right + 1 - view->viewport.left) * scale_x;
    }
    rect[1] = area->y + (float)view->viewport.top * scale_y;
    rect[3] = (float)(view->viewport.bottom + 1 - view->viewport.top) * scale_y;
}

/**
 * @brief Caméra du jeu pour le shader : lignes de sa rotation (0x00449FA0, sans les facteurs d'échelle) et
 *        projection vers l'image du jeu, en coordonnées normalisées de la fenêtre de tracé. Le centre de
 *        projection garde sa place relative dans le rectangle de la vue ; la focale reste celle du jeu, en
 *        pixels de l'écran : une vue élargie montre plus de décor sur les côtés (« Hor+ »), sans rien étirer.
 * @param view Vue.
 * @param area Zone d'affichage.
 * @param rect Rectangle de la vue (view_rect).
 * @param viewport Fenêtre de tracé (le rectangle rogné à la surface).
 * @param out Reçoit la caméra du shader.
 */
static void build_view(const FtRenderSceneView *view, const FtRenderDisplayArea *area, const float rect[4],
                       const float viewport[4], GpuView *out)
{
    const FtRenderCamera *camera = &view->camera;
    double scale_x = (double)area->width / (double)area->image_width;
    double scale_y = (double)area->height / (double)area->image_height;
    double view_width = (double)(view->viewport.right + 1 - view->viewport.left);
    double center_x = rect[0] + (double)rect[2] * (camera->center_x - view->viewport.left) / view_width;
    double center_y = rect[1] + scale_y * (camera->center_y - view->viewport.top);
    double pitch = camera->angles_tenth_degree[0] * (-0.0017453292519943333);
    double yaw = camera->angles_tenth_degree[1] * (-0.0017453292519943333);
    double roll = camera->angles_tenth_degree[2] * (-0.0017453292519943333);
    double cp = ft_cos(pitch), sp = ft_sin(pitch);
    double cy = ft_cos(yaw), sy = ft_sin(yaw);
    double cr = ft_cos(roll), sr = ft_sin(roll);

    SDL_zerop(out);
    out->sky[0] = out->sky[1] = out->sky[2] = 1.0f;
    out->camera[0] = (float)view->camera.position[0];
    out->camera[1] = (float)view->camera.position[1];
    out->camera[2] = (float)view->camera.position[2];
    out->camera[3] = (float)(SDL_fmod(s_step_clock, (double)(RIPPLE_CLOCK_PERIOD * RIPPLE_FRAMES_PER_SECOND)) /
                             (double)RIPPLE_FRAMES_PER_SECOND);
    {
        /* Les rides les plus proches de la caméra : chaque place garde la plus proche, la plus lointaine
         * des places prises cède la sienne. */
        int wake_count;
        const FtRenderWake *wakes = ft_render_splashes_wakes(&wake_count);
        float distances[VIEW_WAKES];
        int used = 0;
        int index;

        for (index = 0; index < wake_count; ++index) {
            float x = (float)(wakes[index].position[0] - view->camera.position[0]);
            float z = (float)(wakes[index].position[1] - view->camera.position[2]);
            float distance = x * x + z * z;
            int slot = used;
            int other;

            if (used == VIEW_WAKES) {
                slot = 0;
                for (other = 1; other < VIEW_WAKES; ++other) {
                    slot = distances[other] > distances[slot] ? other : slot;
                }
                if (distances[slot] <= distance) {
                    continue;
                }
            } else {
                ++used;
            }
            distances[slot] = distance;
            out->wakes[slot][0] = x;
            out->wakes[slot][1] = z;
            out->wakes[slot][2] = wakes[index].age;
            out->wakes[slot][3] = wakes[index].strength;
        }
        /* Places prises, à la suite : le shader (wake_slope) ne lit qu'elles. */
        out->ambient_sky[3] = (float)used;
    }
    /* Vue en fausses couleurs des matières (docs/MATERIALS_PLAN.md, étape 0), pour vérifier leur table. */
    out->lights[2] = SDL_getenv("FT_RENDER_MATERIAL_VIEW") != NULL ? 1.0f : 0.0f;
    /* Une valeur en chiffres n'allume que cette matière ; sinon (« tout »), une couleur par matière. */
    out->lights[3] = out->lights[2] > 0.0f && SDL_isdigit(SDL_getenv("FT_RENDER_MATERIAL_VIEW")[0]) ?
                     (float)SDL_atoi(SDL_getenv("FT_RENDER_MATERIAL_VIEW")) : 999.0f;
    out->rows[0][0] = (float)(cr * cy - sp * sy * sr);
    out->rows[0][1] = (float)(-cp * sr);
    out->rows[0][2] = (float)(cr * sy + sp * cy * sr);
    out->rows[1][0] = (float)(cy * sr + sp * sy * cr);
    out->rows[1][1] = (float)(cp * cr);
    out->rows[1][2] = (float)(sr * sy - sp * cy * cr);
    out->rows[2][0] = (float)(-sy * cp);
    out->rows[2][1] = (float)sp;
    out->rows[2][2] = (float)(cy * cp);
    out->projection[0] = (float)(2.0 * (center_x - viewport[0]) / viewport[2] - 1.0);
    out->projection[1] = (float)(-2.0 * camera->scale_x * camera->projection_scale * scale_x / viewport[2]);
    out->projection[2] = (float)(1.0 - 2.0 * (center_y - viewport[1]) / viewport[3]);
    out->projection[3] = (float)(2.0 * camera->scale_y * scale_y / viewport[3]);
    out->misc[0] = (float)camera->depth_bias;
    out->misc[1] = NEAR_PLANE;
    out->misc[2] = (float)(2.0 * scale_x / viewport[2]);
    out->misc[3] = (float)(2.0 * scale_y / viewport[3]);
    out->fill[0] = (float)view->background;
    out->fill[1] = (float)ft_render_option_effective(FT_RENDER_OPTION_FILTERING);
    out->fill[2] = (float)ft_render_option_effective(FT_RENDER_OPTION_MIPMAPS);
}

/**
 * @brief Objet pour le shader : position relative à la caméra et rotation de l'objet (0x0044AA30 ; sans
 *        rotation, y du maillage inversé). Les angles sont en dixièmes de degré.
 * @param object Objet.
 * @param camera Caméra de la vue.
 * @param view_index Rang de la vue.
 * @param out Reçoit l'objet du shader.
 */
static void build_object(const FtRenderObject *object, const FtRenderCamera *camera, int view_index,
                         GpuObject *out)
{
    double degree_tenth = 0.0017453292519943333;
    double cp = ft_cos(object->angles[0] * degree_tenth), sp = -ft_sin(object->angles[0] * degree_tenth);
    double cy = ft_cos(object->angles[1] * degree_tenth), sy = -ft_sin(object->angles[1] * degree_tenth);
    double cr = ft_cos(object->angles[2] * degree_tenth), sr = ft_sin(object->angles[2] * degree_tenth);

    out->offset[0] = (float)(object->position[0] - camera->position[0]);
    out->offset[1] = (float)(object->position[1] - camera->position[1]);
    out->offset[2] = (float)(object->position[2] - camera->position[2]);
    out->offset[3] = (float)view_index;
    /* Colonne de x, de y et de z du maillage, dans le repère du monde. */
    out->columns[0][0] = (float)(cy * cr + sr * sp * sy);
    out->columns[0][1] = (float)(-(sr * cp));
    out->columns[0][2] = (float)(sp * cy * sr - sy * cr);
    /* Avance de profondeur des objets mobiles : leurs faces sont classées 76 cases plus près (une
     * case : 16 quarts d'unité de la somme des trois profondeurs), soit 1216 / 12 unités par sommet
     * (0x0044D030). */
    out->columns[0][3] = object->tag >= 100 ? 1216.0f / 12.0f : 0.0f;
    out->columns[1][0] = (float)(sp * sy * cr - sr * cy);
    out->columns[1][1] = (float)(-(cp * cr));
    out->columns[1][2] = (float)(sy * sr + sp * cy * cr);
    out->columns[1][3] = 0.0f;
    out->columns[2][0] = (float)(cp * sy);
    out->columns[2][1] = (float)sp;
    out->columns[2][2] = (float)(cp * cy);
    out->columns[2][3] = 0.0f;
    /* Suspension (réglage SUSPENSION) : la caisse d'une voiture tourne autour de son axe de côté (z du
     * maillage, tangage : l'avant, x, plonge vers le bas du maillage, y), puis de son axe avant (x,
     * roulis) ; les roues, objets à part, restent. */
    if (object->tag >= 100 && object->tag < 100 + FT_RENDER_SCENE_MAX_CARS) {
        double roll;
        double pitch;

        if (ft_render_suspension_tilt(object->tag - 100, &roll, &pitch)) {
            double cos_roll = ft_cos(roll), sin_roll = ft_sin(roll);
            double cos_pitch = ft_cos(pitch), sin_pitch = ft_sin(pitch);
            int axis;

            for (axis = 0; axis < 3; ++axis) {
                double x = out->columns[0][axis];
                double y = out->columns[1][axis];
                double z = out->columns[2][axis];
                double pitched_y = y * cos_pitch - x * sin_pitch;

                out->columns[0][axis] = (float)(x * cos_pitch + y * sin_pitch);
                out->columns[1][axis] = (float)(pitched_y * cos_roll + z * sin_roll);
                out->columns[2][axis] = (float)(z * cos_roll - pitched_y * sin_roll);
            }
        }
    }
}

/**
 * @brief Rectangle de la vue (view_rect) rogné à la surface, en pixels entiers.
 * @param view Rectangle de la vue.
 * @param surface_width Largeur de la surface.
 * @param surface_height Hauteur de la surface.
 * @param rect Reçoit le rectangle rogné.
 * @return Non nul, ou 0 s'il est vide.
 */
static int view_scissor(const float view[4], int surface_width, int surface_height, uint32_t rect[4])
{
    float left = view[0];
    float top = view[1];
    float right = view[0] + view[2];
    float bottom = view[1] + view[3];

    if (left < 0.0f) left = 0.0f;
    if (top < 0.0f) top = 0.0f;
    if (right > (float)surface_width) right = (float)surface_width;
    if (bottom > (float)surface_height) bottom = (float)surface_height;
    if (right <= left || bottom <= top) {
        return 0;
    }
    rect[0] = (uint32_t)left;
    rect[1] = (uint32_t)top;
    rect[2] = (uint32_t)(right - left);
    rect[3] = (uint32_t)(bottom - top);
    return 1;
}

/** Vues de l'image préparées par ft_render_webgpu_scene_prepare, pour les deux calques. */
typedef struct PreparedFrame {
    int view_count;
    /* Fenêtre de tracé de chaque vue (rectangle rogné à la surface) et rognage entier ; vide : vue
     * hors de la surface. */
    float viewports[FT_RENDER_SCENE_MAX_VIEWS][4];
    uint32_t scissors[FT_RENDER_SCENE_MAX_VIEWS][4];
    int is_visible[FT_RENDER_SCENE_MAX_VIEWS];
    /* Fond de la vue tracé par la carte graphique (couleur unie). */
    int is_filled[FT_RENDER_SCENE_MAX_VIEWS];
    /* Premier objet de chaque vue dans s_frame_objects. */
    int first_object[FT_RENDER_SCENE_MAX_VIEWS];
    int mesh_of_object[MAX_FRAME_OBJECTS];
    /* Pages lues par l'image, par jeu de textures (0 : jeu absent de l'image). */
    int page_counts[MAX_TEXTURE_SETS];
    /* Non nul tant que les pages en couleurs vraies de l'image restent à refaire (mipmaps). */
    int is_color_refresh_pending;
    /* Couche de la carte d'ombre de chaque vue (-1 : sans ombre). */
    ShadowTile shadow_tiles[FT_RENDER_SCENE_MAX_VIEWS];
} PreparedFrame;

static PreparedFrame s_frame;

/** Axe de visée de la vue dont les sources sont posées (build_scene_lights), ou NULL. */
static const float *s_view_forward;

/**
 * @brief Ajoute une source de lumière à la liste de l'image, si la vue en a encore la place.
 * @param view_lights Premier rang des sources de la vue dans s_lights.
 * @param count Nombre de sources de la vue, augmenté de un si la source est ajoutée.
 * @param position Position par rapport à la caméra.
 * @param radius Portée en unités du monde.
 * @param color Couleur et force.
 * @param direction Axe du cône d'un phare, ou NULL pour une lumière ronde.
 * @param cone_cosine Cosinus du demi-angle extérieur du cône.
 */
static void add_light(int view_lights, int *count, const float position[3], float radius, const float color[3],
                      const float direction[3], float cone_cosine)
{
    GpuLight *light;
    int axis;

    if (*count >= MAX_VIEW_LIGHTS) {
        return;
    }
    /* Source dont toute la portée est derrière la caméra : elle n'éclaire rien de visible ; chaque
     * pixel parcourt les sources de sa vue, la liste reste courte. */
    if (s_view_forward != NULL &&
        position[0] * s_view_forward[0] + position[1] * s_view_forward[1] + position[2] * s_view_forward[2] < -radius) {
        return;
    }
    light = &s_lights[view_lights + *count];
    for (axis = 0; axis < 3; ++axis) {
        light->position[axis] = position[axis];
        light->color[axis] = color[axis];
        light->direction[axis] = direction != NULL ? direction[axis] : 0.0f;
    }
    light->position[3] = radius;
    light->color[3] = direction != NULL ? 1.0f : 0.0f;
    light->direction[3] = cone_cosine;
    ++*count;
}

/** Allumage des feux stop de chaque voiture (de 0 à 1), et image de sa dernière mise à jour. */
static float s_brake_levels[FT_RENDER_SCENE_MAX_CARS];
static uint32_t s_brake_clocks[FT_RENDER_SCENE_MAX_CARS];

/**
 * @brief Allumage des feux stop d'une voiture : une ampoule monte et descend en un dixième de seconde
 *        environ, au lieu de passer d'un coup ; mis à jour une fois par image, quel que soit le nombre de
 *        vues.
 * @param car Rang de la voiture.
 * @param is_braking Non nul si elle freine.
 * @return Allumage, de 0 (feux de position) à 1 (freinage).
 */
static float brake_level(int car, int is_braking)
{
    if (s_brake_clocks[car] != s_clock) {
        /* 35 % du chemin par pas du jeu, quelle que soit la part de pas de l'image. */
        float weight = 1.0f - powf(0.65f, (float)ft_render_frame_steps());

        s_brake_clocks[car] = s_clock;
        s_brake_levels[car] += ((is_braking ? 1.0f : 0.0f) - s_brake_levels[car]) * weight;
    }
    return s_brake_levels[car];
}

/**
 * @brief Part d'un feu vue par la caméra : une lampe derrière son réflecteur et sa glace n'éblouit que
 *        de face ; de dos, on n'en voit presque rien.
 * @param position Feu, par rapport à la caméra.
 * @param axis Direction où il éclaire.
 * @return De 0 (vu de dos ou de côté) à 1 (vu de face).
 */
static float lamp_facing(const float position[3], const float axis[3])
{
    float length = sqrtf(position[0] * position[0] + position[1] * position[1] + position[2] * position[2]);
    float facing = length > 0.0f ?
        -(position[0] * axis[0] + position[1] * axis[1] + position[2] * axis[2]) / length : 0.0f;
    float t = SDL_clamp(facing / 0.8f, 0.0f, 1.0f);

    return t * t * (3.0f - 2.0f * t);
}

/** Distance à la caméra où les feux d'une voiture commencent à s'estomper, puis s'éteignent. */
#define CAR_LIGHT_FADE_START 1800.0f
#define CAR_LIGHT_FADE_END 2600.0f

/** Plus grand nombre de feux d'une voiture. */
#define MAX_CAR_LAMPS 16

/**
 * @brief Feux supposés d'une voiture dont le jeu n'a pas déclaré les feux : deux phares et deux feux
 *        arrière aux coins avant et arrière de la boîte de son maillage.
 * @param low Coin bas de la boîte du maillage (x arrière, y haut, z gauche).
 * @param high Coin haut de la boîte du maillage (x avant, y bas, z droite).
 * @param lamps Reçoit les quatre feux.
 * @return Nombre de feux (4).
 */
static int guess_car_lamps(const float low[3], const float high[3], FtRenderCarLamp lamps[4])
{
    int side;

    for (side = 0; side < 2; ++side) {
        float z = (side == 0 ? low[2] : high[2]) * 0.6f;

        lamps[side].kind = FT_RENDER_CAR_LAMP_HEAD;
        lamps[side].position[0] = high[0];
        lamps[side].position[1] = high[1] + (low[1] - high[1]) * 0.35f;
        lamps[side].position[2] = z;
        /* Feux arrière plus haut que les phares, à mi-hauteur de la caisse. */
        lamps[2 + side].kind = FT_RENDER_CAR_LAMP_TAIL;
        lamps[2 + side].position[0] = low[0];
        lamps[2 + side].position[1] = high[1] + (low[1] - high[1]) * 0.6f;
        lamps[2 + side].position[2] = z;
        /* Glaces moyennes des voitures du jeu. */
        lamps[side].size[0] = 5.0f;
        lamps[side].size[1] = 3.5f;
        lamps[2 + side].size[0] = 5.0f;
        lamps[2 + side].size[1] = 3.0f;
        lamps[side].shape = FT_RENDER_CAR_LAMP_RECTANGLE;
        lamps[2 + side].shape = FT_RENDER_CAR_LAMP_RECTANGLE;
    }
    return 4;
}

/**
 * @brief Place un point du maillage d'une caisse par rapport à la caméra.
 * @param gpu Caisse placée par rapport à la caméra (build_object).
 * @param local Point en coordonnées du maillage.
 * @param out Reçoit le point placé.
 */
static void place_car_point(const GpuObject *gpu, const float local[3], float out[3])
{
    int axis;

    for (axis = 0; axis < 3; ++axis) {
        out[axis] = gpu->offset[axis] + gpu->columns[0][axis] * local[0] + gpu->columns[1][axis] * local[1] +
                    gpu->columns[2][axis] * local[2];
    }
}

/**
 * @brief Phares (cônes) et feux arrière d'une voiture, plus forts au freinage. Les feux sont ceux que
 *        le jeu a déclarés pour son modèle (ft_render_scene_set_car_lamps), posés sur leurs dessins ;
 *        à défaut, ils sont supposés aux coins de la boîte du maillage (guess_car_lamps). Chaque feu
 *        a son halo ; la route est éclairée par une source par genre et par côté, au milieu des feux de
 *        ce côté (les doubles phares ne coûtent pas de source de plus).
 * @param view_lights Première place de la vue dans s_lights.
 * @param count Nombre de sources de la vue, augmenté.
 * @param view_index Rang de la vue (halos).
 * @param mesh Maillage de la caisse (allongée selon son x local, l'avant vers les x positifs ; son y
 *        local est vers le bas).
 * @param gpu Caisse placée par rapport à la caméra (build_object).
 * @param brake Allumage des feux stop, de 0 (feux de position) à 1 (freinage ; voir brake_level).
 * @param is_turbo Non nul pendant le turbo : ses étoiles (sprites lumineux) éclairent derrière la
 *        voiture, en vacillant.
 * @param fade Force des feux, de 0 (éteints) à 1 : ils s'estompent avec la distance.
 */
static void add_car_lights(int view_lights, int *count, int view_index, const int32_t *mesh, const GpuObject *gpu,
                           float brake, int is_turbo, float fade)
{
    const int32_t *vertex = mesh + 2;
    float low[3] = { 1e9f, 1e9f, 1e9f };
    float high[3] = { -1e9f, -1e9f, -1e9f };
    float forward[3];
    float backward[3];
    float beam[3];
    /* Lampes à incandescence des années 1990 : blanc chaud. */
    float head_color[3] = { 2.4f, 2.1f, 1.6f };
    float head_halo[3] = { 1.1f, 0.95f, 0.75f };
    /* Feux de position rouges, trois à quatre fois plus forts au freinage. */
    float tail_color[3] = { 0.35f + 1.25f * brake, 0.02f + 0.06f * brake, 0.015f + 0.035f * brake };
    float tail_halo[3] = { 1.6f + 1.4f * brake, 0.12f + 0.10f * brake, 0.06f + 0.05f * brake };
    /* Feux de gabarit : petites lampes ambrées. */
    float marker_halo[3] = { 0.9f, 0.65f, 0.3f };
    FtRenderCarLamp guessed[4];
    const FtRenderCarLamp *lamps;
    /* Somme des centres et nombre des phares [0] et feux arrière [1], côté gauche [0] et droit [1]. */
    float sums[2][2][4];
    int lamp_count;
    int vertex_index;
    int index;
    int kind;
    int side;
    int axis;

    for (vertex_index = 0; vertex_index < mesh[0]; ++vertex_index, vertex += 3) {
        for (axis = 0; axis < 3; ++axis) {
            low[axis] = SDL_min(low[axis], (float)vertex[axis]);
            high[axis] = SDL_max(high[axis], (float)vertex[axis]);
        }
    }
    lamps = ft_render_scene_car_lamps(mesh, &lamp_count);
    if (lamps == NULL) {
        lamp_count = guess_car_lamps(low, high, guessed);
        lamps = guessed;
    }
    lamp_count = SDL_min(lamp_count, MAX_CAR_LAMPS);
    /* Une voiture est allongée selon le x de son maillage, l'avant vers les x positifs (mesuré : la
     * caméra qui suit le joueur regarde selon ce x) ; z est sa largeur. */
    for (axis = 0; axis < 3; ++axis) {
        forward[axis] = gpu->columns[0][axis];
        backward[axis] = -forward[axis];
        /* Faisceau de croisement, un peu baissé vers la route (y local vers le bas). */
        beam[axis] = forward[axis] + 0.06f * gpu->columns[1][axis];
        head_color[axis] *= fade;
        head_halo[axis] *= fade;
        tail_color[axis] *= fade;
        tail_halo[axis] *= fade;
        marker_halo[axis] *= fade;
    }
    SDL_zeroa(sums);
    for (index = 0; index < lamp_count; ++index) {
        if (lamps[index].kind != FT_RENDER_CAR_LAMP_MARKER) {
            float *sum = sums[lamps[index].kind == FT_RENDER_CAR_LAMP_TAIL][lamps[index].position[2] >= 0.0f];

            for (axis = 0; axis < 3; ++axis) {
                sum[axis] += lamps[index].position[axis];
            }
            sum[3] += 1.0f;
        }
    }
    /* Halos, un par feu dessiné, de sa taille et de sa forme : sa glace allumée, posée sur le dessin
     * dans le plan du feu (y, z du maillage), et une lueur autour (les halos sont avancés vers la
     * caméra au tracé : la caisse ne les cache pas). Éblouissants de face, presque rien de dos (une
     * lueur reste visible de côté). */
    for (index = 0; index < lamp_count; ++index) {
        /* Coins de la glace, dans l'ordre du tour : demi-largeur selon z, demi-hauteur selon y. */
        static const float k_corner_signs[4][2] = { { -1.0f, -1.0f }, { 1.0f, -1.0f }, { 1.0f, 1.0f }, { -1.0f, 1.0f } };
        const FtRenderCarLamp *lamp = &lamps[index];
        const float *facing = lamp->kind == FT_RENDER_CAR_LAMP_HEAD ||
                              (lamp->kind == FT_RENDER_CAR_LAMP_MARKER && lamp->position[0] > 0.0f) ?
                              forward : backward;
        float corners[4][3];
        float at[3];
        float halo[3];
        float glare;
        int corner;

        for (corner = 0; corner < 4; ++corner) {
            float local[3];

            local[0] = lamp->position[0];
            local[1] = lamp->position[1] + k_corner_signs[corner][1] * 0.5f * lamp->size[1];
            local[2] = lamp->position[2] + k_corner_signs[corner][0] * 0.5f * lamp->size[0];
            place_car_point(gpu, local, corners[corner]);
        }
        place_car_point(gpu, lamp->position, at);
        glare = lamp_facing(at, facing);
        if (lamp->kind == FT_RENDER_CAR_LAMP_MARKER) {
            for (axis = 0; axis < 3; ++axis) {
                halo[axis] = marker_halo[axis] * (0.3f + 0.7f * glare);
            }
        } else if (lamp->kind == FT_RENDER_CAR_LAMP_HEAD) {
            for (axis = 0; axis < 3; ++axis) {
                halo[axis] = head_halo[axis] * (0.05f + 0.95f * glare);
            }
        } else {
            for (axis = 0; axis < 3; ++axis) {
                halo[axis] = tail_halo[axis] * (0.15f + 0.85f * glare);
            }
        }
        ft_render_webgpu_particles_add_lamp_halo(view_index, (const float (*)[3])corners, halo, gpu->columns[0][3],
                                                 lamp->shape == FT_RENDER_CAR_LAMP_RECTANGLE);
    }
    /* Sources de lumière : une par genre et par côté, au milieu de ses feux. */
    for (kind = 0; kind < 2; ++kind) {
        for (side = 0; side < 2; ++side) {
            const float *sum = sums[kind][side];
            float center[3];
            float at[3];

            if (sum[3] <= 0.0f) {
                continue;
            }
            for (axis = 0; axis < 3; ++axis) {
                center[axis] = sum[axis] / sum[3];
            }
            place_car_point(gpu, center, at);
            if (kind == 0) {
                add_light(view_lights, count, at, 1100.0f, head_color, beam, 0.80f);
            } else {
                /* Feux arrière : un faisceau court vers l'arrière, une lueur rouge sur la route derrière
                 * la voiture, et non une flaque tout autour. */
                add_light(view_lights, count, at, 80.0f + 120.0f * brake, tail_color, backward, 0.5f);
            }
        }
    }
    if (is_turbo) {
        /* Étoiles du turbo (sprites lumineux) : elles éclairent la route derrière la voiture, en
         * vacillant. */
        float flicker = 0.75f + 0.25f * sinf((float)SDL_fmod(s_step_clock * 1.7, 6.283185307179586) + (float)gpu->offset[0] * 0.01f);
        float flame[3] = { 2.2f * flicker * fade, 1.1f * flicker * fade, 0.35f * flicker * fade };
        float exhaust_local[3] = { low[0] - 20.0f, high[1] + (low[1] - high[1]) * 0.35f, 0.0f };
        float exhaust[3];

        place_car_point(gpu, exhaust_local, exhaust);
        add_light(view_lights, count, exhaust, 450.0f, flame, NULL, 0.0f);
    }
}

/**
 * @brief Force des feux d'une voiture selon sa distance à la caméra : pleine de près, nulle au-delà
 *        de CAR_LIGHT_FADE_END (ses feux ne disparaissent pas d'un coup).
 * @param gpu Caisse placée par rapport à la caméra.
 * @return Force, de 0 à 1.
 */
static float car_light_fade(const GpuObject *gpu)
{
    float distance = sqrtf(gpu->offset[0] * gpu->offset[0] + gpu->offset[1] * gpu->offset[1] +
                           gpu->offset[2] * gpu->offset[2]);
    float t = SDL_clamp((distance - CAR_LIGHT_FADE_START) / (CAR_LIGHT_FADE_END - CAR_LIGHT_FADE_START), 0.0f, 1.0f);

    return 1.0f - t * t * (3.0f - 2.0f * t);
}

/**
 * @brief Dit si un joueur a basculé les phares d'une voiture déclarée (action PHARES) : de jour, ses
 *        phares s'allument alors.
 * @return 1 si oui, 0 sinon.
 */
static int any_headlights_flipped(void)
{
    int car;

    for (car = 0; car < ft_render_scene_car_count(); ++car) {
        if (ft_render_scene_car_headlights_flipped(car)) {
            return 1;
        }
    }
    return 0;
}

/**
 * @brief Halo d'un plot lumineux pendant son éclat (clignotement), de jour comme de nuit.
 * @param view Vue de la scène.
 * @param view_index Rang de la vue.
 * @param beacon Rang du plot (moins que ft_render_scene_beacon_count).
 * @param offset Reçoit la place de la lampe par rapport à la caméra.
 * @param flash Reçoit la force de l'éclat (de 0 à 1).
 * @return 1 si le plot brille (halo posé), 0 sinon.
 */
static int beacon_halo(const FtRenderSceneView *view, int view_index, int beacon, float offset[3], float *flash)
{
    const int *position = ft_render_scene_beacon(beacon, flash);
    FtRenderObject lamp;
    GpuObject gpu;
    float halo[3];

    if (position == NULL || *flash <= 0.0f) {
        return 0;
    }
    halo[0] = 1.8f * *flash;
    halo[1] = 1.2f * *flash;
    halo[2] = 0.3f * *flash;
    SDL_zero(lamp);
    SDL_memcpy(lamp.position, position, sizeof(lamp.position));
    build_object(&lamp, &view->camera, view_index, &gpu);
    ft_render_webgpu_particles_add_halo(view_index, gpu.offset, 36.0f, halo, 0.0f);
    SDL_memcpy(offset, gpu.offset, 3 * sizeof(float));
    return 1;
}

/**
 * @brief Sources de lumière d'une vue de course (étape 8) : feux des voitures, puis lampadaires du
 *        circuit. En course, les voitures sont celles que le jeu déclare, vues ou non (une voiture
 *        derrière la caméra éclaire la route devant), de la plus proche à la plus lointaine, leurs
 *        feux estompés avec la distance ; sans déclaration (course de démo des menus), celles de la
 *        vue.
 * @param view Vue de la scène.
 * @param view_index Rang de la vue.
 * @param lights_on Sources allumées selon l'heure : 0 aucune (de jour, seules les voitures dont le
 *        joueur a allumé les phares), 1 voitures, 2 voitures et lampadaires.
 * @param out Vue pour le shader, dont le champ lights est rempli.
 */
static void build_scene_lights(const FtRenderSceneView *view, int view_index, int lights_on, GpuView *out)
{
    /* Axe de visée de la vue : troisième ligne de sa rotation (déjà calculée dans out). */
    s_view_forward = out->rows[2];
    static const float k_lamp_color[3] = { 1.8f, 1.5f, 1.0f };
    static const float k_lamp_halo[3] = { 0.8f, 0.65f, 0.4f };
    const void *lamp_mesh = ft_render_scene_lamp_mesh();
    int view_lights = view_index * MAX_VIEW_LIGHTS;
    int car_count = ft_render_scene_car_count();
    int count = 0;
    int index;

    if (car_count > 0) {
        GpuObject cars[FT_RENDER_SCENE_MAX_CARS];
        int braking[FT_RENDER_SCENE_MAX_CARS];
        int turbos[FT_RENDER_SCENE_MAX_CARS];
        int ranks[FT_RENDER_SCENE_MAX_CARS];
        const int32_t *meshes[FT_RENDER_SCENE_MAX_CARS];
        float distances[FT_RENDER_SCENE_MAX_CARS];
        int order[FT_RENDER_SCENE_MAX_CARS];
        int used = 0;

        for (index = 0; index < car_count; ++index) {
            const FtRenderObject *body = ft_render_scene_car(index, &braking[used], &turbos[used]);
            const int32_t *mesh = body != NULL ? (const int32_t *)body->mesh : NULL;
            int place;

            if (mesh == NULL || mesh[0] <= 0 || mesh[0] > 4096) {
                continue;
            }
            build_object(body, &view->camera, view_index, &cars[used]);
            meshes[used] = mesh;
            ranks[used] = index;
            distances[used] = cars[used].offset[0] * cars[used].offset[0] + cars[used].offset[1] * cars[used].offset[1] +
                              cars[used].offset[2] * cars[used].offset[2];
            /* Rangées de la plus proche à la plus lointaine : les places de sources vont d'abord aux
             * voitures proches. */
            for (place = used; place > 0 && distances[order[place - 1]] > distances[used]; --place) {
                order[place] = order[place - 1];
            }
            order[place] = used;
            ++used;
        }
        for (index = 0; index < used; ++index) {
            float fade = car_light_fade(&cars[order[index]]);
            /* Phares : allumés de nuit, éteints de jour, inversés par l'action PHARES du joueur. */
            int is_on = (lights_on > 0) != (ft_render_scene_car_headlights_flipped(ranks[order[index]]) != 0);

            if (fade > 0.0f && is_on) {
                add_car_lights(view_lights, &count, view_index, meshes[order[index]], &cars[order[index]],
                               brake_level(ranks[order[index]], braking[order[index]]), turbos[order[index]], fade);
            }
        }
    } else if (lights_on > 0) {
        for (index = 0; index < view->object_count; ++index) {
            const FtRenderObject *object = &view->objects[index];
            const int32_t *mesh = (const int32_t *)object->mesh;

            if (object->tag >= 100 && object->tag < 100 + FT_RENDER_SCENE_MAX_CARS && mesh != NULL && mesh[0] > 0 &&
                mesh[0] <= 4096) {
                add_car_lights(view_lights, &count, view_index, mesh,
                               &s_frame_objects[s_frame.first_object[view_index] + index], 0.0f, 0, 1.0f);
            }
        }
    }
    /* Lampes (lampadaires, plots lumineux) : chacune garde son halo ; les sources qui restent vont aux
     * plus proches de la caméra, pas aux premières de la liste du jeu (les plots voisins restaient
     * sans lumière quand des lampes lointaines prenaient les places). */
    if (lights_on >= 2 && lamp_mesh != NULL) {
        int lamps[MAX_VIEW_LIGHTS];
        float lamp_distances[MAX_VIEW_LIGHTS];
        int lamp_count = 0;

        for (index = 0; index < view->object_count; ++index) {
            const GpuObject *gpu = &s_frame_objects[s_frame.first_object[view_index] + index];
            float distance;
            int place;

            if (view->objects[index].mesh != lamp_mesh) {
                continue;
            }
            ft_render_webgpu_particles_add_halo(view_index, gpu->offset, 46.0f, k_lamp_halo, 0.0f);
            distance = gpu->offset[0] * gpu->offset[0] + gpu->offset[1] * gpu->offset[1] +
                       gpu->offset[2] * gpu->offset[2];
            place = SDL_min(lamp_count, MAX_VIEW_LIGHTS - 1);
            if (lamp_count == MAX_VIEW_LIGHTS && distance >= lamp_distances[place]) {
                continue;
            }
            for (; place > 0 && lamp_distances[place - 1] > distance; --place) {
                lamps[place] = lamps[place - 1];
                lamp_distances[place] = lamp_distances[place - 1];
            }
            lamps[place] = index;
            lamp_distances[place] = distance;
            lamp_count = SDL_min(lamp_count + 1, MAX_VIEW_LIGHTS);
        }
        for (index = 0; index < lamp_count; ++index) {
            add_light(view_lights, &count, s_frame_objects[s_frame.first_object[view_index] + lamps[index]].offset,
                      900.0f, k_lamp_color, NULL, 0.0f);
        }
    }
    /* Plots lumineux déclarés par le jeu : ils n'éclairent que pendant leur éclat (clignotement). */
    for (index = 0; index < ft_render_scene_beacon_count() && lights_on >= 2; ++index) {
        float flash = 0.0f;
        float offset[3];
        float color[3];

        if (beacon_halo(view, view_index, index, offset, &flash)) {
            color[0] = 3.4f * flash;
            color[1] = 2.3f * flash;
            color[2] = 0.7f * flash;
            add_light(view_lights, &count, offset, 700.0f, color, NULL, 0.0f);
        }
    }
    out->lights[0] = (float)view_lights;
    out->lights[1] = (float)count;
    s_view_forward = NULL;
}

/** Vues de l'image telles que tracées : celles de la scène, caméras secouées (ft_render_camera_shake.h). */
static FtRenderSceneView s_shown_views[FT_RENDER_SCENE_MAX_VIEWS];
static int s_shown_view_count;

/**
 * @brief Vues de l'image telles que tracées : copies de celles de la scène, avec les secousses de la caméra.
 * @param view_count Reçoit le nombre de vues.
 * @param is_new_frame Non nul au début de la préparation d'une image : les copies sont refaites ; sinon,
 *        celles de la préparation sont rendues.
 * @return Les vues.
 */
static const FtRenderSceneView *shown_views(int *view_count, int is_new_frame)
{
    if (is_new_frame) {
        const FtRenderSceneView *views = ft_render_scene_get_views(&s_shown_view_count);

        if (s_shown_view_count > FT_RENDER_SCENE_MAX_VIEWS) {
            s_shown_view_count = FT_RENDER_SCENE_MAX_VIEWS;
        }
        SDL_memcpy(s_shown_views, views, (size_t)s_shown_view_count * sizeof(FtRenderSceneView));
        ft_render_camera_shake_apply(s_shown_views, s_shown_view_count);
    }
    *view_count = s_shown_view_count;
    return s_shown_views;
}

/**
 * @brief Prépare les vues de la scène de l'image (ft_render_scene) : caméras, objets, maillages
 * convertis, pages de texture et palettes envoyées à la carte graphique.
 * @param surface_width Largeur de la surface en pixels.
 * @param surface_height Hauteur de la surface en pixels.
 * @param area Zone d'affichage de l'image du jeu, pour les vues de course.
 * @param image_area Place de l'image du jeu à l'écran (réduite pour les menus), pour les autres vues.
 * @param palette Palette courante, 256 mots 0xAARRGGBB.
 */
void ft_render_webgpu_scene_prepare(int surface_width, int surface_height, const FtRenderDisplayArea *area,
                                    const FtRenderDisplayArea *image_area, const uint32_t *palette)
{
    const FtRenderSceneView *views;
    int view_count;
    int view_index;
    int object_total = 0;
    int index;
    int shadow_count = 0;
    int shadow_rank = 0;
    GpuView gpu_views[FT_RENDER_SCENE_MAX_VIEWS];

    ft_render_scene_apply_car_viewer();
    ft_render_suspension_update();
    ft_render_camera_shake_update();
    update_track_shapes();
    views = shown_views(&view_count, 1);
    /* Horloge partant d'un point tiré au hasard au lancement (ft_render_random_seed). */
    if (s_clock == 0) {
        s_clock = ft_render_random_seed() % (RIPPLE_CLOCK_PERIOD * RIPPLE_FRAMES_PER_SECOND);
        s_step_clock = (double)s_clock;
    }
    ++s_clock;
    s_step_clock += ft_render_frame_steps();
    s_frame.view_count = s_opaque_pipelines[0] != NULL ? view_count : 0;
    if (s_frame.view_count == 0) {
        return;
    }
    /* Météo ajoutée (étape 6) : particules et teinte de chaque vue de course, autour de sa caméra. */
    {
        double camera_positions[FT_WEBGPU_PARTICLES_MAX_VIEWS][3];
        int is_race_views[FT_WEBGPU_PARTICLES_MAX_VIEWS];
        int weather_views = SDL_min(view_count, FT_WEBGPU_PARTICLES_MAX_VIEWS);

        for (view_index = 0; view_index < weather_views; ++view_index) {
            SDL_memcpy(camera_positions[view_index], views[view_index].camera.position, sizeof(camera_positions[0]));
            is_race_views[view_index] = views[view_index].is_race_view;
        }
        /* Éclaboussures (docs/SKY_PLAN.md, étape 5) : là où les flaques sont tracées (bit 8, avec
         * les reflets, sous la pluie et l'orage ajoutés). */
        if (ft_render_is_step_frame()) {
            ft_render_splashes_update(ft_render_option_effective(FT_RENDER_OPTION_REFLECTIONS) != 0 &&
                                      (ft_render_option_get(FT_RENDER_OPTION_WEATHER) == 1 ||
                                       ft_render_option_get(FT_RENDER_OPTION_WEATHER) == 2));
        }
        ft_render_webgpu_particles_prepare(ft_render_option_get(FT_RENDER_OPTION_WEATHER),
                                         (const double (*)[3])camera_positions, is_race_views, weather_views);
    }
    /* Vues ombrées de l'image : leur nombre fixe la taille des tuiles de la carte (shadow_tile). */
    if (ft_render_option_effective(FT_RENDER_OPTION_SHADOWS) != 0) {
        for (view_index = 0; view_index < view_count; ++view_index) {
            shadow_count += views[view_index].is_race_view != 0;
        }
    }
    /* Objets de toutes les vues, maillages convertis et pages chargées. */
    for (view_index = 0; view_index < view_count; ++view_index) {
        static FtRenderSceneView s_resolved_views[FT_RENDER_SCENE_MAX_VIEWS];
        const FtRenderSceneView *view = &s_resolved_views[view_index];

        resolve_view_tables(&views[view_index], &s_resolved_views[view_index]);
        /* Les vues de course prennent toute la zone ; l'aperçu des menus suit l'image du jeu. */
        const FtRenderDisplayArea *view_area = view->is_race_view ? area : image_area;
        float rect[4];
        uint32_t *scissor = s_frame.scissors[view_index];
        float *viewport = s_frame.viewports[view_index];

        view_rect(view, view_area, rect);
        s_frame.is_visible[view_index] = view_scissor(rect, surface_width, surface_height, scissor);
        viewport[0] = (float)scissor[0];
        viewport[1] = (float)scissor[1];
        viewport[2] = s_frame.is_visible[view_index] ? (float)scissor[2] : 1.0f;
        viewport[3] = s_frame.is_visible[view_index] ? (float)scissor[3] : 1.0f;
        /* Écran large : le fond d'une vue de course élargie, d'une seule couleur, est prolongé sur
         * toute sa largeur (dans l'image 4:3, l'image du jeu le porte déjà, sauf pour une vue qui a
         * sa propre palette : course de démo des menus). */
        s_frame.is_filled[view_index] =
            (area->wide_width > area->width ? view->is_race_view : view->tables.palette != NULL) &&
            view->background >= 0;
        /* Ciel (docs/SKY_PLAN.md) : il remplace le fond de toute vue de course. */
        if (view->is_race_view && ft_render_option_get(FT_RENDER_OPTION_LIGHTING) != 0 &&
            ft_render_option_effective(FT_RENDER_OPTION_SKY) != 0) {
            s_frame.is_filled[view_index] = 1;
        }
        build_view(view, view_area, rect, viewport, &gpu_views[view_index]);
        ft_render_webgpu_particles_tint(view_index, gpu_views[view_index].tint);
        /* Ombres : une tuile de la carte pour chaque vue de course (shadow_tile). */
        s_frame.shadow_tiles[view_index] = shadow_tile(-1, 0);
        if (view->is_race_view && ft_render_option_effective(FT_RENDER_OPTION_SHADOWS) != 0) {
            s_frame.shadow_tiles[view_index] = shadow_tile(shadow_rank++, shadow_count);
        }
        build_light(view, &s_frame.shadow_tiles[view_index], &gpu_views[view_index]);
        if (s_puddle_demo != FT_PUDDLE_DEMO_OFF) {
            gpu_views[view_index].shadow_info[3] = (float)((unsigned int)gpu_views[view_index].shadow_info[3] |
                (s_puddle_demo == FT_PUDDLE_DEMO_DEPTH ? 16u : 0u));
        }
        view_palette(view, palette, s_view_palettes[view_index]);
        palette_shift(view->tables.base_palette, s_view_palettes[view_index], gpu_views[view_index].palette_shift);
        s_frame.first_object[view_index] = object_total;
        for (index = 0; index < view->object_count && object_total < MAX_FRAME_OBJECTS; ++index) {
            build_object(&view->objects[index], &view->camera, view_index, &s_frame_objects[object_total]);
            s_frame.mesh_of_object[object_total] = find_mesh(&view->objects[index], view);
            ++object_total;
        }
        /* Nuit (étape 8) : phares, feux et lampadaires, une fois les objets de la vue placés. */
        if (view->is_race_view && ft_render_option_get(FT_RENDER_OPTION_LIGHTING) != 0) {
            FtRenderSun sun;

            ft_render_lights_sun(&sun);
            if (sun.lights_on > 0 || any_headlights_flipped()) {
                build_scene_lights(view, view_index, sun.lights_on, &gpu_views[view_index]);
            }
            /* De jour, les plots lumineux gardent le halo de leur éclat (sans éclairer la route). */
            if (sun.lights_on < 2) {
                int beacon;
                float offset[3];
                float flash;

                for (beacon = 0; beacon < ft_render_scene_beacon_count(); ++beacon) {
                    beacon_halo(view, view_index, beacon, offset, &flash);
                }
            }
        }
        if (view->is_world_drawn) {
            update_materials(view, view_index, s_view_palettes[view_index],
                             s_frame.mesh_of_object + s_frame.first_object[view_index],
                             object_total - s_frame.first_object[view_index]);
        }
    }
    dump_preview_views(views, view_count);
    /* Seuls les jeux de textures des objets de l'image sont renvoyés : la mémoire d'un monde libéré
     * (course finie, course de démo des menus arrêtée) ne doit plus être lue. */
    {
        int palette_views[MAX_TEXTURE_SETS];
        /* Les pages en couleurs vraies servent aux mipmaps ; leurs empreintes, au pack de textures. */
        int is_mipmapped = ft_render_option_effective(FT_RENDER_OPTION_MIPMAPS) != 0 ||
                           ft_render_texture_pack_page_size(FT_TEXTURE_PACK_TEXTURES) > 0;
        int anisotropy = 1 << ft_render_option_effective(FT_RENDER_OPTION_ANISOTROPY);

        /* Pack de textures : un autre choix refait les jeux de pages (au prochain envoi). */
        if (ft_render_texture_pack_serial() != s_texture_pack_serial) {
            s_texture_pack_serial = ft_render_texture_pack_serial();
            for (index = 0; index < s_texture_set_count; ++index) {
                if (s_texture_sets[index].base != 0) {
                    release_texture_set(&s_texture_sets[index]);
                }
            }
        }
        SDL_memset(s_frame.page_counts, 0, sizeof(s_frame.page_counts));
        for (view_index = 0; view_index < view_count; ++view_index) {
            for (index = s_frame.first_object[view_index];
                 index < object_total && (view_index + 1 == view_count || index < s_frame.first_object[view_index + 1]);
                 ++index) {
                int mesh_index = s_frame.mesh_of_object[index];
                int set_index = mesh_index >= 0 ? s_meshes[mesh_index].texture_set : -1;

                if (set_index >= 0 && s_meshes[mesh_index].page_count > s_frame.page_counts[set_index]) {
                    /* Les pages en couleurs vraies prennent la palette de la première vue qui les montre. */
                    if (s_frame.page_counts[set_index] == 0) {
                        palette_views[set_index] = view_index;
                    }
                    s_frame.page_counts[set_index] = s_meshes[mesh_index].page_count;
                }
            }
        }
        for (index = 0; index < s_texture_set_count; ++index) {
            if (s_frame.page_counts[index] > 0) {
                TextureSet *set = &s_texture_sets[index];

                upload_texture_set(set, s_frame.page_counts[index]);
                if (is_mipmapped) {
                    uint64_t start = ft_render_count_start();

                    ft_render_webgpu_colors_note_pages(&set->colors, (const uint8_t *)set->base,
                                                       s_frame.page_counts[index], set->available_bytes,
                                                       palette_views[index], s_view_palettes[palette_views[index]]);
                    ft_render_count_since(FT_RENDER_COUNTER_PAGE_HASH_MS, start);
                }
            }
        }
        s_frame.is_color_refresh_pending = is_mipmapped;
        /* Anisotrope : l'échantillonneur du groupe 0 est refait quand le réglage change. */
        if (anisotropy != s_color_sampler_anisotropy) {
            create_frame_group(anisotropy);
        }
    }
    ft_render_webgpu_particles_upload();
    /* Météo sur la caméra (étape 10) : gouttes sur l'objectif de chaque vue de course tracée. */
    {
        double camera_positions[FT_WEBGPU_LENS_MAX_VIEWS][3];
        int is_race_views[FT_WEBGPU_LENS_MAX_VIEWS];
        int lens_views = SDL_min(view_count, FT_WEBGPU_LENS_MAX_VIEWS);

        for (view_index = 0; view_index < lens_views; ++view_index) {
            SDL_memcpy(camera_positions[view_index], views[view_index].camera.position, sizeof(camera_positions[0]));
            is_race_views[view_index] = views[view_index].is_race_view && views[view_index].is_world_drawn &&
                                        s_frame.is_visible[view_index];
        }
        ft_render_webgpu_lens_prepare(ft_render_option_get(FT_RENDER_OPTION_WEATHER),
                                      (const float (*)[4])s_frame.viewports, (const double (*)[3])camera_positions,
                                      is_race_views, lens_views);
    }
    wgpuQueueWriteBuffer(s_queue, s_light_buffer, 0, s_lights, sizeof(GpuLight) * MAX_VIEW_LIGHTS * (size_t)view_count);
    wgpuQueueWriteBuffer(s_queue, s_view_buffer, 0, gpu_views, sizeof(GpuView) * (size_t)view_count);
    if (object_total > 0) {
        wgpuQueueWriteBuffer(s_queue, s_object_buffer, 0, s_frame_objects,
                             sizeof(GpuObject) * (size_t)object_total);
    }
    wgpuQueueWriteBuffer(s_queue, s_palette_buffer, 0, s_view_palettes,
                         sizeof(s_view_palettes[0]) * (size_t)view_count);
    ensure_depth_texture(0, surface_width, surface_height);
    if (ft_render_option_effective(FT_RENDER_OPTION_REFLECTIONS) >= 2) {
        ensure_position_texture(0, surface_width, surface_height);
        if (ft_render_option_effective(FT_RENDER_OPTION_ANTIALIASING) == FT_RENDER_ANTIALIASING_MSAA) {
            ensure_position_texture(1, surface_width, surface_height);
        }
    }
    wgpuQueueWriteBuffer(s_queue, s_viewport_buffer, 0, s_frame.viewports,
                         sizeof(s_frame.viewports[0]) * (size_t)s_frame.view_count);
    /* Quatre échantillons : scène de course en MSAA, et aperçus des voitures des menus avec tout
     * anticrénelage (ft_render_webgpu_post_overlay_begin). */
    if (ft_render_option_effective(FT_RENDER_OPTION_ANTIALIASING) != FT_RENDER_ANTIALIASING_NONE) {
        ensure_depth_texture(1, surface_width, surface_height);
    }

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

/**
 * @brief Trace la carte d'ombre d'une vue : la profondeur, vue du soleil, des faces opaques des objets
 *        qui portent une ombre (voitures et objets mobiles ; tout le décor avec les ombres détaillées).
 * @param encoder Encodeur de commandes de l'image.
 * @param view Vue de la scène (étiquettes de ses objets).
 * @param view_index Rang de la vue.
 * @param tile Tuile de la vue dans la carte d'ombre.
 * @param cascade Cascade tracée : 0 la fine, 1 la large (SHADOW_CASCADES).
 * @param is_first_of_layer Non nul pour la première tuile tracée de sa couche, qui efface la couche.
 */
static void draw_shadow_map(WGPUCommandEncoder encoder, const FtRenderSceneView *view, int view_index,
                            const ShadowTile *tile, int cascade, int is_first_of_layer)
{
    WGPURenderPassDepthStencilAttachment depth = WGPU_RENDER_PASS_DEPTH_STENCIL_ATTACHMENT_INIT;
    WGPURenderPassDescriptor pass_descriptor = WGPU_RENDER_PASS_DESCRIPTOR_INIT;
    WGPURenderPassEncoder pass;
    int is_detailed = ft_render_option_effective(FT_RENDER_OPTION_SHADOWS) == 2;
    int first_object = s_frame.first_object[view_index];
    int pass_index;
    int index;

    float left = tile->x * SHADOW_MAP_SIZE;
    float top = tile->y * SHADOW_MAP_SIZE;
    float side = tile->size * SHADOW_MAP_SIZE;

    depth.view = s_shadow_layer_views[tile->layer + cascade * SHADOW_LAYERS];
    /* Les tuiles d'une couche sont tracées l'une après l'autre : seule la première l'efface. */
    depth.depthLoadOp = is_first_of_layer ? WGPULoadOp_Clear : WGPULoadOp_Load;
    depth.depthStoreOp = WGPUStoreOp_Store;
    depth.depthClearValue = 1.0f;
    pass_descriptor.depthStencilAttachment = &depth;
    pass = wgpuCommandEncoderBeginRenderPass(encoder, &pass_descriptor);
    wgpuRenderPassEncoderSetBindGroup(pass, 0, s_shadow_frame_group, 0, NULL);
    wgpuRenderPassEncoderSetViewport(pass, left, top, side, side, 0.0f, 1.0f);
    wgpuRenderPassEncoderSetScissorRect(pass, (uint32_t)left, (uint32_t)top, (uint32_t)side, (uint32_t)side);
    /* Faces opaques, puis faces mélangées (découpées : sapins, bandeau de départ, grilles). */
    for (pass_index = 0; pass_index < 2; ++pass_index) {
        wgpuRenderPassEncoderSetPipeline(pass, s_shadow_pipelines[pass_index][cascade]);
        for (index = first_object; index < first_object + view->object_count && index < MAX_FRAME_OBJECTS; ++index) {
            int mesh_index = s_frame.mesh_of_object[index];
            const MeshEntry *mesh;
            uint32_t count;

            if (mesh_index < 0 || (!is_detailed && view->objects[index - first_object].tag < 100)) {
                continue;
            }
            mesh = &s_meshes[mesh_index];
            count = pass_index == 0 ? mesh->opaque_count : mesh->blended_count;
            if (count == 0 || mesh->texture_set < 0 || s_texture_sets[mesh->texture_set].bind_group == NULL) {
                continue;
            }
            wgpuRenderPassEncoderSetBindGroup(pass, 1, s_texture_sets[mesh->texture_set].bind_group, 0, NULL);
            wgpuRenderPassEncoderSetVertexBuffer(pass, 0, mesh->vertices, 0, WGPU_WHOLE_SIZE);
            wgpuRenderPassEncoderDraw(pass, count, 1, pass_index == 0 ? 0u : mesh->opaque_count, (uint32_t)index);
        }
    }
    wgpuRenderPassEncoderEnd(pass);
    wgpuRenderPassEncoderRelease(pass);
}

/**
 * @brief Trace une vue préparée dans une passe ouverte : sa fenêtre de tracé, son fond, ses faces
 *        opaques puis mélangées, et sa météo.
 * @param pass Passe de tracé (groupe 0 lié).
 * @param view Vue de la scène.
 * @param view_index Rang de la vue.
 * @param variant Variante des pipelines (anticrénelage, cible des positions).
 */
static void draw_view(WGPURenderPassEncoder pass, const FtRenderSceneView *view, int view_index, int variant)
{
    const float *viewport = s_frame.viewports[view_index];
    const uint32_t *scissor = s_frame.scissors[view_index];
    int first_object = s_frame.first_object[view_index];
    int pass_index;
    int index;

    /* Chaque vue a sa fenêtre de tracé (projection relative à elle, build_view). */
    wgpuRenderPassEncoderSetViewport(pass, viewport[0], viewport[1], viewport[2], viewport[3], 0.0f, 1.0f);
    wgpuRenderPassEncoderSetScissorRect(pass, scissor[0], scissor[1], scissor[2], scissor[3]);
    if (s_frame.is_filled[view_index]) {
        wgpuRenderPassEncoderSetPipeline(pass, pipeline_variant(&s_recipes[2], variant));
        wgpuRenderPassEncoderDraw(pass, 3, 1, 0, (uint32_t)view_index);
    }
    /* Faces opaques, puis faces mélangées (translucides, ombres). */
    for (pass_index = 0; pass_index < 2; ++pass_index) {
        wgpuRenderPassEncoderSetPipeline(pass, pipeline_variant(&s_recipes[pass_index], variant));
        for (index = first_object; index < first_object + view->object_count && index < MAX_FRAME_OBJECTS; ++index) {
            int mesh_index = s_frame.mesh_of_object[index];

            if (mesh_index >= 0 && s_meshes[mesh_index].texture_set >= 0 &&
                s_texture_sets[s_meshes[mesh_index].texture_set].bind_group != NULL) {
                const MeshEntry *mesh = &s_meshes[mesh_index];
                uint32_t first = pass_index == 0 ? 0u : mesh->opaque_count;
                uint32_t count = pass_index == 0 ? mesh->opaque_count : mesh->blended_count;

                if (count > 0) {
                    wgpuRenderPassEncoderSetBindGroup(pass, 1, s_texture_sets[mesh->texture_set].bind_group, 0, NULL);
                    wgpuRenderPassEncoderSetVertexBuffer(pass, 0, mesh->vertices, 0, WGPU_WHOLE_SIZE);
                    wgpuRenderPassEncoderDraw(pass, count, 1, first, (uint32_t)index);
                }
            }
        }
    }
    /* Météo ajoutée : gouttes ou flocons, cachés par le décor. */
    ft_render_webgpu_particles_draw(pass, s_frame_group, view_index, variant);
}

/**
 * @brief Trace par-dessus la surface les vues préparées d'un calque : les vues de course, sous
 * l'interface, ou les autres vues (aperçu des voitures des menus), posées sur l'interface.
 * @param encoder Encodeur de commandes de l'image.
 * @param color_view Image de la surface (son contenu est gardé), ou texture à quatre échantillons
 *        par pixel (MSAA) quand resolve_view est donnée.
 * @param resolve_view Image où ramener la texture à quatre échantillons après chaque vue, ou NULL
 *        pour un tracé direct.
 * @param is_race_layer Non nul pour les vues de course, nul pour les autres.
 * @param has_positions Non nul pour écrire aussi la cible des positions (docs/SSR_PLAN.md).
 */
void ft_render_webgpu_scene_draw(WGPUCommandEncoder encoder, WGPUTextureView color_view,
                                 WGPUTextureView resolve_view, int is_race_layer, int has_positions)
{
    const FtRenderSceneView *views;
    int view_count;
    int view_index;
    int index;
    WGPURenderPassColorAttachment colors[2] = { WGPU_RENDER_PASS_COLOR_ATTACHMENT_INIT,
                                                WGPU_RENDER_PASS_COLOR_ATTACHMENT_INIT };
    WGPURenderPassColorAttachment *color = &colors[0];
    WGPURenderPassDepthStencilAttachment depth = WGPU_RENDER_PASS_DEPTH_STENCIL_ATTACHMENT_INIT;
    WGPURenderPassDescriptor pass_descriptor = WGPU_RENDER_PASS_DESCRIPTOR_INIT;
    WGPURenderPassEncoder pass;
    int msaa = resolve_view != NULL;
    int variant;

    views = shown_views(&view_count, 0);
    if (view_count > s_frame.view_count) {
        view_count = s_frame.view_count;
    }
    /* Mipmaps : pages en couleurs vraies refaites une fois par image, avant le premier tracé. */
    if (s_frame.is_color_refresh_pending) {
        s_frame.is_color_refresh_pending = 0;
        for (index = 0; index < s_texture_set_count; ++index) {
            if (s_frame.page_counts[index] > 0) {
                ft_render_webgpu_colors_refresh(encoder, s_frame_group, &s_texture_sets[index].colors);
                update_pack_layers(&s_texture_sets[index]);
            }
        }
    }
    /* Cartes d'ombre (étape 7) : la profondeur de chaque vue ombrée vue du soleil, avant sa scène. */
    if (is_race_layer) {
        int is_layer_cleared[SHADOW_LAYERS * SHADOW_CASCADES] = { 0 };
        int cascade;

        for (view_index = 0; view_index < view_count; ++view_index) {
            const ShadowTile *tile = &s_frame.shadow_tiles[view_index];

            for (cascade = 0; tile->layer >= 0 && cascade < SHADOW_CASCADES; ++cascade) {
                int layer = tile->layer + cascade * SHADOW_LAYERS;

                draw_shadow_map(encoder, &views[view_index], view_index, tile, cascade, !is_layer_cleared[layer]);
                is_layer_cleared[layer] = 1;
            }
        }
    }
    color->view = color_view;
    color->resolveTarget = msaa ? resolve_view : NULL;
    color->loadOp = WGPULoadOp_Load;
    color->storeOp = WGPUStoreOp_Store;
    /* Cible des positions (reflets en espace écran) : effacée à la première vue, gardée ensuite. */
    has_positions = has_positions && is_race_layer && s_position_views[0] != NULL &&
                    (!msaa || s_position_views[1] != NULL);
    variant = msaa + (has_positions ? 2 : 0);
    if (has_positions) {
        colors[1].view = s_position_views[msaa];
        colors[1].resolveTarget = msaa ? s_position_views[0] : NULL;
        colors[1].loadOp = WGPULoadOp_Clear;
        colors[1].storeOp = WGPUStoreOp_Store;
    }
    depth.view = s_depth_views[msaa];
    depth.depthLoadOp = WGPULoadOp_Clear;
    depth.depthStoreOp = WGPUStoreOp_Discard;
    depth.depthClearValue = 0.0f;
    pass_descriptor.colorAttachmentCount = has_positions ? 2 : 1;
    pass_descriptor.colorAttachments = colors;
    pass_descriptor.depthStencilAttachment = &depth;
    /* Vues de course : une seule passe pour toutes. Leurs rectangles ne se recouvrent pas : une seule
     * remise à zéro de la profondeur suffit, et l'image n'est chargée, rangée (et ramenée de ses
     * quatre échantillons) qu'une fois, quel que soit le nombre de joueurs. Autres vues (la course de
     * démo des menus et les voitures de l'aperçu par-dessus) : une passe chacune, chacune avec sa
     * profondeur remise à zéro, pour qu'elles ne se cachent pas. */
    pass = NULL;
    for (view_index = 0; view_index < view_count; ++view_index) {
        const FtRenderSceneView *view = &views[view_index];

        /* Seules les vues dont le décor est gardé pour le calque d'interface passent en 3D. */
        if ((view->is_race_view != 0) != (is_race_layer != 0) || !view->is_world_drawn ||
            !s_frame.is_visible[view_index]) {
            continue;
        }
        if (pass == NULL) {
            pass = wgpuCommandEncoderBeginRenderPass(encoder, &pass_descriptor);
            wgpuRenderPassEncoderSetBindGroup(pass, 0, s_frame_group, 0, NULL);
        }
        draw_view(pass, view, view_index, variant);
        if (!is_race_layer) {
            wgpuRenderPassEncoderEnd(pass);
            wgpuRenderPassEncoderRelease(pass);
            pass = NULL;
            colors[1].loadOp = WGPULoadOp_Load;
        }
    }
    if (pass != NULL) {
        wgpuRenderPassEncoderEnd(pass);
        wgpuRenderPassEncoderRelease(pass);
    }
}
