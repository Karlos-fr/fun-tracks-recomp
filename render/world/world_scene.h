/**
 * @file world_scene.h
 * @brief Monde du jeu : scène, réserves mémoire, grille spatiale, textures et commandes de rendu.
 */
#ifndef FUNTRACKS_WORLD_SCENE_H
#define FUNTRACKS_WORLD_SCENE_H

#include "game/world/world.h"
#include "render/software/software_render_parameters.h"

/* Nœud d'un seau de profondeur : commande de rendu et nœud suivant. */
typedef struct FtRendererBucketNode {
    void *payload;
    struct FtRendererBucketNode *next;
} FtRendererBucketNode;

/* Zone de mémoire lue au hasard par la scène (bizarrerie d'origine sans effet). */
typedef struct FtWorldMemoryRegionDescriptor {
    const signed char *base;
    int32_t size;
} FtWorldMemoryRegionDescriptor;

/*
 * État du rendu du monde (g_world_renderer_state, 168 octets), vu ici par plusieurs structures
 * partielles. Disposition établie :
 *   +0x00 position x, y, z (double) ; +0x18 angles x, y, z en dixièmes de degré (double) ;
 *   +0x30 échelle de projection (double, +1 ou -1 : miroir) ;
 *   +0x38, +0x3C, +0x40, +0x50, +0x54 : étapes activées (orientation, vue, polygones, commandes,
 *   collecte des seaux) ; +0x58 : polygones en perspective (profondeurs interpolées) ;
 *   +0x5C nombre de sommets projetés ; +0x60 nombre d'objets proches ; +0x64 sa copie ;
 *   +0x68 nombre de seaux émis ; +0x70 cible x, y, z, +0x7C roulis voulu (entiers) ;
 *   +0x80, +0x84 échelles de projection ; +0x88 profondeur minimale ; +0x9C, +0xA0 centre de
 *   l'écran ; +0xA4 portée de vue en cellules (0 : fenêtre selon la direction).
 */
/* Étapes du rendu du monde (FtWorldRendererState.stage_enabled). */
enum FtWorldRendererStage {
    FT_WORLD_STAGE_ORIENTATION = 0,
    FT_WORLD_STAGE_VIEW = 1,
    FT_WORLD_STAGE_POLYGONS = 2,
    FT_WORLD_STAGE_COMMANDS = 6,
    FT_WORLD_STAGE_COLLECT = 7,
    FT_WORLD_STAGE_PERSPECTIVE = 8
};

typedef struct FtWorldRendererState {
    double position[3];                /* +0x00 */
    double angles[3];                  /* +0x18, dixièmes de degré */
    double projection_scale;           /* +0x30, 1 ou -1 (miroir) */
    int32_t stage_enabled[9];          /* +0x38, FtWorldRendererStage */
    int32_t projected_vertex_count;    /* +0x5C */
    int32_t near_object_count;         /* +0x60 */
    int32_t near_object_count_copy;    /* +0x64 */
    int32_t emitted_bucket_count;      /* +0x68 */
    int32_t unread_6c;                 /* +0x6C, aucun lecteur connu */
    int32_t target[3];                 /* +0x70 */
    int32_t roll;                      /* +0x7C */
    int32_t scaled_width;              /* +0x80 */
    int32_t scaled_height;             /* +0x84 */
    int32_t combined_dimension_scale;  /* +0x88 */
    int32_t flags_8c[3];               /* +0x8C, 1 ; aucun lecteur connu */
    int32_t value_98;                  /* +0x98, 10 ; aucun lecteur connu */
    int32_t half_width;                /* +0x9C */
    int32_t half_height;               /* +0xA0 */
    int32_t view_cell_span;            /* +0xA4 */
} FtWorldRendererState;

FT_LAYOUT32_CHECK(FtWorldRendererState_size_must_be_168, (sizeof(FtWorldRendererState) == 168));

/** Bord gauche de la découpe (16.16). */
extern int32_t g_raster_clip_min_x_fixed;
/** Bord haut de la découpe (16.16). */
extern int32_t g_raster_clip_min_y_fixed;
/** Bord droit de la découpe (16.16). */
extern int32_t g_raster_clip_max_x_fixed;
/** Bord bas de la découpe (16.16). */
extern int32_t g_raster_clip_max_y_fixed;
/** Compteur d'images de l'échantillonnage de la mémoire du monde (1 à 99, 0 : arrêté). */
extern int32_t g_scene_memory_sample_frame;
/** État du rendu du monde (vue, projection, angles). */
extern FtWorldRendererState *g_world_renderer_state;
/** Table des sinus du monde (8 100 floats). */
extern float *g_world_sine_table_base;
/** Table des sinus décalée de 900 (cosinus). */
extern float *g_world_sine_table_offset900;
/** Nœuds des seaux de profondeur (14 000). */
extern FtRendererBucketNode *g_world_eight_byte_record_pool;
/** Textures du monde (1 000 adresses). */
extern uint8_t **g_world_dword_pool1000;
/** Objets spatiaux visibles (1 500). */
extern FtSpatialObject **g_world_dword_pool1500;
/** Allocations du monde, libérées avec lui. */
extern void **g_world_owned_allocation_table;
/** Listes de commandes de rendu des objets (1 500). */
extern struct FtRendererCommandListEntry *g_world_object_command_lists;
/** Régions mémoire du monde échantillonnées (500). */
extern FtWorldMemoryRegionDescriptor g_world_memory_region_descriptors[500];
/** Nombre de mots de description des régions mémoire. */
extern int32_t g_world_memory_pool_descriptor_count;
/** Sommets projetés (x, y, profondeur) des objets visibles, à la suite. */
extern int32_t *g_world_projected_vertices;
/** Nombre d'allocations du monde. */
extern int32_t g_world_owned_allocation_count;
/** 1 une fois des niveaux de détail construits : les émetteurs choisissent le
 *  niveau de chaque triangle. */
extern int32_t g_scene_texture_detail_enabled;
/** Têtes des listes d'objets de chaque case de la grille spatiale. */
extern FtSpatialObject **g_world_spatial_cell_heads;
/** Largeur de la grille spatiale, en cases. */
extern int32_t g_world_spatial_grid_width;
/** Liste des objets spatiaux libres. */
extern FtSpatialObject **g_world_spatial_free_list;
/** Réserve des objets spatiaux. */
extern FtSpatialObject *g_world_spatial_object_pool;
/** Prochain objet spatial libre. */
extern FtSpatialObject **g_world_spatial_free_cursor;
/** Largeur du monde, en unités. */
extern int32_t g_world_spatial_width_units;
/** Hauteur du monde, en unités. */
extern int32_t g_world_spatial_height_units;
/** Recomp : hauteur de la grille spatiale, en cases. */
extern int32_t g_world_spatial_grid_height;
/** Recomp : palette des vues 3D du monde (256 couleurs RVB), ou NULL pour la palette affichée. */
extern const unsigned char *g_world_scene_palette;

/**
 * @brief Fixe les limites du découpage, exécute les étapes activées du rendu du monde, puis range dans
 *        g_world_record_pool_base les commandes des seaux de profondeur, du plus lointain au plus proche. Lit
 *        aussi au hasard quelques octets des réserves de mémoire (bizarrerie d'origine sans effet).
 * @return La liste des commandes, terminée par un pointeur nul.
 */
void **ft_scene_render_current_world_scene(void);
/**
 * @brief Alloue les réserves du monde, les inscrit, règle l'état du rendu par défaut et calcule la table des
 *        sinus (8100 valeurs, de -180 à 630 degrés par dixième).
 * @return L'état du rendu, ou 0.
 */
FtWorldRendererState *__cdecl ft_scene_initialize_world_memory_pools(void);
/** Libère les allocations inscrites et leur table, puis remet à zéro les compteurs et les drapeaux. */
void ft_scene_shutdown_world_memory_pools(void);
/**
 * @brief Crée la grille (cellules de 256 unités) et la pile des objets spatiaux libres.
 * @param world_width Largeur du monde.
 * @param world_height Profondeur du monde.
 * @param object_capacity Nombre d'objets spatiaux.
 * @return 0, ou -1 si une allocation échoue.
 */
int32_t ft_scene_initialize_world_spatial_index(
    int32_t world_width,
    int32_t world_height,
    int32_t object_capacity);
/**
 * @brief Prend un objet spatial libre pour un propriétaire.
 * @param owner Propriétaire (objet animé du monde).
 * @param mesh Maillage.
 * @param user Valeur de l'appelant gardée dans l'objet.
 * @param object_tag Étiquette de l'objet.
 * @param placement_component Composante de placement.
 * @param radius Rayon, ou -1 pour le calculer d'après les sommets.
 * @param visibility_group Groupe de visibilité.
 * @return 0, ou -1 si la réserve est vide.
 */
int32_t ft_scene_allocate_world_spatial_object(
    FtAnimatedObjectTransform *owner,
    const FtWorldMesh *mesh,
    int32_t user,
    uint32_t object_tag,
    uint32_t placement_component,
    int32_t radius,
    uint32_t visibility_group);
/**
 * @brief Recopie la position et l'orientation du propriétaire dans son objet spatial, puis l'ajoute en tête
 *        de sa cellule, sauf s'il y est déjà (movement_mode à 1).
 * @param owner Propriétaire.
 * @return 0.
 */
int32_t ft_scene_insert_world_spatial_object(FtAnimatedObjectTransform *owner);
/**
 * @brief Déplace l'objet spatial du propriétaire à sa position ; s'il est dans la grille et change de
 *        cellule, il y est déplacé.
 * @param transform Propriétaire.
 * @return 0, ou -1 hors du monde (rien n'est alors changé).
 */
int32_t ft_scene_move_world_object(FtAnimatedObjectTransform *transform);
/**
 * @brief Remplace le maillage et les champs courts de l'objet spatial du propriétaire.
 * @param owner Propriétaire.
 * @param mesh Maillage.
 * @param user Valeur de l'appelant gardée dans l'objet.
 * @param object_id Étiquette de l'objet.
 * @param placement_component Composante de placement.
 * @param radius_or_auto Rayon, ou -1 pour le calculer d'après les sommets.
 * @param visibility_group Groupe de visibilité.
 * @return 0.
 */
int ft_scene_initialize_spatial_object(
    FtAnimatedObjectTransform *owner,
    const FtWorldMesh *mesh,
    int32_t user,
    unsigned short object_id,
    unsigned short placement_component,
    short radius_or_auto,
    unsigned short visibility_group);
/**
 * @brief Retire de la grille l'objet spatial du propriétaire, s'il y est.
 * @param owner Propriétaire.
 * @return 0.
 */
int32_t __cdecl ft_scene_remove_world_spatial_object(FtAnimatedObjectTransform *owner);
/**
 * @brief Règle les dimensions de la vue : échelles de projection (253 et 207,46 pour 320 × 200), profondeur
 *        minimale et centre de l'écran.
 * @param width Largeur de la vue.
 * @param height Hauteur de la vue.
 * @return 0.
 */
int32_t ft_scene_configure_world_renderer_dimensions(int32_t width, int32_t height);

/* Indexed texture preparation (same original file). */
/* Four interpolated rows follow the packed key of four source indices. */
typedef struct FtPaletteInterpolationCacheRecord {
    unsigned int source_key;
    unsigned char output[4][4];
} FtPaletteInterpolationCacheRecord;

typedef struct FtRgbInt {
    int red;
    int green;
    int blue;
} FtRgbInt;

/* The ASM walks three adjacent integer components on the stack. */
typedef union FtRgbComponents {
    FtRgbInt rgb;
    int component[3];
} FtRgbComponents;

typedef struct FtPaletteRgbBytes {
    unsigned char values[768];
} FtPaletteRgbBytes;

/** Non nul (toujours) : les émetteurs à texel (genre 22) ne sont pas choisis. */
extern int32_t g_scene_texel_variants_disabled;


/**
 * @brief Construit jusqu'à quatre niveaux réduits d'une texture et, au besoin, ses quatre plans interpolés
 *        par palette.
 * @param texture_slot Pages de la texture.
 * @param scale_seed Budget de conversion (500 ou 800 dans le jeu).
 * @param unused_parameter Ignoré.
 * @param mip_level_count Nombre de niveaux (0 : aucun niveau réduit).
 * @param source_width Largeur de la source.
 * @param source_height Hauteur de la source.
 * @param plane_height Hauteur d'un plan, en lignes de 256 octets.
 * @param unused_context Ignoré.
 * @param palette_rgb Palette du niveau.
 * @return 0.
 */
int32_t ft_scene_build_texture_mipmaps(
    uint8_t **texture_slot, int32_t scale_seed, int32_t unused_parameter,
    int32_t mip_level_count, int32_t source_width, int32_t source_height,
    int32_t plane_height, const void *unused_context,
    const unsigned char *palette_rgb);
/**
 * @brief Construit les plans de texture interpolés par la palette.
 * @param source_indices Texture source (index de couleur).
 * @param palette_rgba Palette RGBA.
 * @param unused_width Ignoré.
 * @param source_height Hauteur de la source.
 * @param output_block_planes Reçoit les plans.
 */
void ft_scene_build_palette_interpolated_texture_blocks(
    const unsigned char *source_indices, const unsigned char *palette_rgba,
    int unused_width, int source_height, uint8_t **output_block_planes);
/**
 * @brief Convertit une image indexée par quatre échantillons voisins de palette, avec diffusion de la moitié
 *        de l'erreur.
 * @param source Image source.
 * @param destination Image convertie.
 * @param width Largeur.
 * @param height Hauteur.
 * @param row_stride Longueur d'une ligne, en octets.
 * @param palette_entries Palette.
 * @param unused_context Ignoré.
 */
void ft_scene_convert_indexed_image_with_palette_dither(
    const unsigned char *source, unsigned char *destination,
    int32_t width, int32_t height, int32_t row_stride,
    const unsigned char *palette_entries, const void *unused_context);
/**
 * @brief Même conversion, avec des échantillons écartés d'un rayon ; rayons x et y bornés par des tests > 0
 *        stricts, comme dans l'original.
 * @param source Image source.
 * @param destination Image convertie.
 * @param width Largeur.
 * @param height Hauteur.
 * @param row_stride Longueur d'une ligne, en octets.
 * @param palette_entries Palette.
 * @param unused_context Ignoré.
 * @param radius Écart des échantillons.
 */
void ft_scene_convert_indexed_image_with_radius_palette_dither(
    const unsigned char *source, unsigned char *destination,
    int32_t width, int32_t height, int32_t row_stride,
    const unsigned char *palette_entries, const void *unused_context, int32_t radius);
/**
 * @brief Charge ou construit la table de conversion de la palette du niveau (LEVELS\<somme>conv.tab).
 * @param unused_workspace Ignoré.
 * @param palette Palette du niveau.
 */
void ft_scene_load_or_build_palette_conversion_table(
    void *unused_workspace, const unsigned char *palette);


/* World renderer geometry (same original file). */
typedef struct FtOrientationState {
    double position_x;             /* 0x00 */
    double position_y;             /* 0x08 */
    double position_z;             /* 0x10 */
    double pitch_tenths;           /* 0x18 */
    double heading_tenths;         /* 0x20 */
    double roll_tenths;            /* 0x28 */
    unsigned char projection_and_stages[64]; /* 0x30..0x6f */
    int32_t target_x;              /* 0x70 */
    int32_t target_y;              /* 0x74 */
    int32_t target_z;              /* 0x78 */
    int32_t target_roll;           /* 0x7c, recopié dans roll_tenths */
} FtOrientationState;

typedef struct FtWorldRendererSpatialCollectState {
    double position_x;
    double position_y;
    double position_z;
    double angle_x;
    double angle_y;
    double angle_z;
    double projection_scale;
    unsigned char stage_flags[0x28];  /* +0x38..+0x5F */
    int32_t nearby_count;         /* +0x60 */
    int32_t nearby_count_mirror;  /* +0x64 */
} FtWorldRendererSpatialCollectState;

typedef struct FtWorldRendererViewTransformState {
    double position_x, position_y, position_z;
    double angle_x, angle_y, angle_z;
    double projection_scale;
    unsigned char stage_flags[0x28]; /* +0x38..+0x5F */
    int32_t nearby_count;          /* +0x60 */
    int32_t nearby_count_mirror;   /* +0x64 */
    unsigned char counts_and_target[24]; /* +0x68..+0x7F */
    int32_t projection_scale_x;    /* +0x80 */
    int32_t projection_scale_y;    /* +0x84 */
    int32_t depth_bias;            /* +0x88 */
    unsigned char unused_8c[16];
    int32_t projection_center_x;   /* +0x9C */
    int32_t projection_center_y;   /* +0xA0 */
    int32_t view_cell_span;        /* +0xA4 */
} FtWorldRendererViewTransformState;

typedef struct FtPolygonRendererState {
    double position_x, position_y, position_z;
    double angle_x, angle_y, angle_z;
    double projection_scale;                /* +0x30 */
    unsigned char stage_flags[36];          /* +0x38..+0x5B */
    int32_t vertex_count;                      /* +0x5C */
    int32_t object_count;                      /* +0x60 */
    unsigned char counts_and_target[28];    /* +0x64..+0x7F */
    int32_t scale_x, scale_y, depth_bias;       /* +0x80..88 */
    unsigned char unused_8c[16];
    int32_t center_x, center_y;                /* +0x9C..A0 */
} FtPolygonRendererState;

typedef struct FtPolygonBatchState {
    double position_x, position_y, position_z;
    double angle_x, angle_y, angle_z;
    double projection_scale;                /* +0x30 */
    unsigned char stage_flags[36];          /* +0x38..+0x5B */
    int32_t vertex_count;                      /* +0x5C */
    int32_t object_count;                      /* +0x60 */
    unsigned char counts_and_target[28];    /* +0x64..+0x7F */
    int32_t scale_x, scale_y, depth_bias;       /* +0x80..88 */
    unsigned char unused_8c[16];
    int32_t center_x, center_y;                /* +0x9C..A0 */
} FtPolygonBatchState;

#pragma pack(push, 4)
typedef struct FtWorldRendererStatePartial {
    double position[3];
    double rotation_x_tenths_degrees_18;
    double rotation_y_tenths_degrees_20;
    double rotation_z_tenths_degrees_28;
    unsigned char projection_and_following[0xa8 - 0x30];
} FtWorldRendererStatePartial;
#pragma pack(pop)

typedef struct FtFixedRotationMatrix3x3 {
    int32_t m00;
    int32_t m01;
    int32_t m02;
    int32_t m10;
    int32_t m11;
    int32_t m12;
    int32_t m20;
    int32_t m21;
    int32_t m22;
} FtFixedRotationMatrix3x3;

typedef struct FtPolygonVariantState {
    unsigned char camera_and_stages[92];  /* +0x00..+0x5B */
    int32_t vertex_count;                 /* +0x5C */
} FtPolygonVariantState;


/**
 * @brief Avance les angles d'orientation de la vue.
 * @return 0.
 */
int32_t ft_scene_update_orientation_angles(void);
/**
 * @brief Rassemble les objets spatiaux proches.
 * @return 0.
 */
int32_t __cdecl ft_scene_collect_nearby_world_spatial_objects(void);
/**
 * @brief Construit la transformation de la vue et rassemble les objets visibles.
 * @return 0.
 */
int32_t __cdecl ft_scene_build_world_renderer_view_transform(void);
/** Construit les commandes de rendu des polygones des objets
 *  visibles. */
void __cdecl ft_scene_build_world_renderer_polygon_commands(void);
/**
 * @brief Traite un lot de polygones des objets visibles.
 * @return 0.
 */
int32_t __cdecl ft_scene_process_world_renderer_polygon_batch(void);
/**
 * @brief Transforme le maillage d'un objet (déplacement, angles ramenés dans 0..3600) ; variante A.
 * @param dx Écart en x de l'objet à la caméra.
 * @param dy Écart en y.
 * @param dz Écart en z.
 * @param object Objet spatial.
 * @param mesh Maillage transformé.
 * @return 0.
 */
int32_t __cdecl ft_scene_transform_world_renderer_polygon_variant_a(
    int32_t dx,int32_t dy,int32_t dz,FtSpatialObject *object,int32_t *mesh);
/**
 * @brief Transforme le maillage d'un objet ; variante B.
 * @param dx Écart en x de l'objet à la caméra.
 * @param dy Écart en y.
 * @param dz Écart en z.
 * @param object Objet spatial.
 * @param mesh Maillage transformé.
 * @return 0.
 */
int32_t __cdecl ft_scene_transform_world_renderer_polygon_variant_b(
    int32_t dx,int32_t dy,int32_t dz,FtSpatialObject *object,int32_t *mesh);
/**
 * @brief Construit la matrice de rotation de la vue en virgule fixe (× 16 384).
 * @param matrix Reçoit la matrice.
 */
void ft_scene_build_world_renderer_fixed_rotation_matrix_3x3(
    FtFixedRotationMatrix3x3 *matrix);

/* World renderer commands (same original file). */
/* Native x86 views used by renderer command dispatch and bucket payloads. */

typedef void (__cdecl *FtRendererOpcodeCallback)(void);

typedef struct FtRendererType2Payload {
    int32_t kind;
    int32_t triplet_x;
    int32_t triplet_y;
    int32_t command_value;
    unsigned char *render_data;
} FtRendererType2Payload;

typedef struct FtRendererPairedTripletPayload36 {
    uint32_t command_tag;
    int32_t first_x;
    int32_t first_y;
    uint32_t first_z_unwritten;  /* laissé tel quel par l'émetteur */
    int32_t second_x;
    int32_t second_y;
    uint32_t second_z_unwritten;
    int32_t command_value;
    uint32_t zero_20;
} FtRendererPairedTripletPayload36;

typedef struct FtRendererPairedTripletPayload40 {
    uint32_t command_tag;
    int32_t first_x;
    int32_t first_y;
    uint32_t first_z_unwritten;  /* laissé tel quel par l'émetteur */
    int32_t second_x;
    int32_t second_y;
    uint32_t second_z_unwritten;
    int32_t command_value_1c;
    int32_t command_value_20;
    int32_t command_value_24;
} FtRendererPairedTripletPayload40;

typedef struct FtRendererTrianglePayload36 {
    uint32_t kind;
    int32_t first_x;
    int32_t first_y;
    int32_t second_x;
    int32_t second_y;
    int32_t third_x;
    int32_t third_y;
    int32_t command_value;
    unsigned char *render_data;
} FtRendererTrianglePayload36;

typedef struct FtRendererTrianglePayload48 {
    uint32_t command_tag;
    int32_t first_x;
    int32_t first_y;
    uint32_t first_z_unwritten;  /* laissé tel quel par l'émetteur */
    int32_t second_x;
    int32_t second_y;
    uint32_t second_z_unwritten;
    int32_t third_x;
    int32_t third_y;
    uint32_t third_z_unwritten;
    int32_t command_value;
    uint32_t zero_2c;
} FtRendererTrianglePayload48;

typedef struct FtRendererTrianglePayload56 {
    uint32_t command_tag;
    int32_t first_x;
    int32_t first_y;
    uint32_t first_z_unwritten;  /* laissé tel quel par l'émetteur */
    uint32_t zero_10;
    int32_t second_x;
    int32_t second_y;
    uint32_t second_z_unwritten;
    uint32_t zero_20;
    int32_t third_x;
    int32_t third_y;
    uint32_t third_z_unwritten;
    uint32_t zero_30;
    int32_t command_value;
} FtRendererTrianglePayload56;

/** En-tête du maillage d'un objet : les commandes suivent les vertex_count sommets (x, y, z). */
/** Liste de commandes d'un objet visible : son maillage et ses sommets projetés. */
typedef struct FtRendererCommandListEntry {
    const FtWorldMesh *mesh;
    int32_t *projected_vertices;
} FtRendererCommandListEntry;

/** Début d'un objet spatial (FtSpatialObject) : son troisième mot désigne la ressource de rendu. */
typedef struct FtRendererWorldRecordHeader {
    int link_or_self;            /* 0 */
    int mesh;                    /* 4 */
    int resource_index;          /* 8 : user_08 de FtSpatialObject */
} FtRendererWorldRecordHeader;

typedef struct FtRendererOpcode7Command {
    int32_t opcode_00;
    int32_t triplet_index_04;
    int32_t first_x_08;
    int32_t first_y_0c;
    int32_t second_x_10;
    int32_t second_y_14;
    int32_t resource_offset_18;
    int32_t perspective_a_1c;
    int32_t perspective_b_20;
} FtRendererOpcode7Command;

typedef struct FtRendererOpcode7Payload {
    int32_t kind_00;
    int32_t *first_pair_04;
    int32_t *second_pair_08;
    int32_t triplet_x_0c;
    int32_t triplet_y_10;
    int32_t half_delta_x_14;
    int32_t half_delta_y_18;
    int32_t first_x_1c;
    int32_t first_y_20;
    int32_t second_x_24;
    int32_t second_y_28;
    const uint8_t *texture_page_2c;  /* page de texture du sprite */
    unsigned char *render_data_30;
    int32_t perspective_a_34;
    int32_t zero_38;
    int32_t zero_3c;
    int32_t perspective_b_40;
} FtRendererOpcode7Payload;

typedef struct FtRendererOpcode8Command {
    int32_t opcode_00;          /* 0 */
    int32_t triplet_index_04;   /* 4 */
    int32_t first_x_08;         /* 8 */
    int32_t first_y_0c;         /* 12 */
    int32_t second_x_10;        /* 16 */
    int32_t second_y_14;        /* 20 */
    int32_t resource_offset_18; /* 24 */
    int32_t scale_a_1c;         /* 28 */
    int32_t scale_b_20;         /* 32 */
} FtRendererOpcode8Command;

typedef struct FtRendererOpcode8Payload {
    int32_t kind_00;            /* 0 */
    int32_t *first_pair_04;  /* 4 */
    int32_t *second_pair_08; /* 8 */
    int32_t triplet_x_0c;       /* 12 */
    int32_t triplet_y_10;       /* 16 */
    int32_t half_delta_x_14;    /* 20 */
    int32_t half_delta_y_18;    /* 24 */
    int32_t first_x_1c;         /* 28 */
    int32_t first_y_20;         /* 32 */
    int32_t second_x_24;        /* 36 */
    int32_t second_y_28;        /* 40 */
    const uint8_t *texture_page_2c; /* 44 : page de texture du sprite */
    unsigned char *render_data_30; /* 48 */
    int32_t converted_a_34;     /* 52 */
    int32_t zero_38;            /* 56 */
    int32_t zero_3c;            /* 60 */
    int32_t converted_b_40;     /* 64 */
} FtRendererOpcode8Payload;

/**
 * Choisit deux callbacks de rasterisation selon l'etat courant du renderer et
 * remet deux champs de dispatch a zero.
 *
 * Parameters: none.
 * Returns: nothing.
 */
void __cdecl ft_scene_select_world_renderer_rasterizer_callbacks(void);
/** Émetteur de la table des commandes de rendu : fin de liste. */
void ft_scene_stop_command_list(void);
/** Émetteur de la table des commandes de rendu : commande marquée. */
void __cdecl ft_scene_emit_tagged_renderer_bucket_payload(void);
/** Émetteur de la table des commandes de rendu : paire de points de 40 octets, deux mots
 *  nuls à la fin, si la profondeur dépasse 400. */
void __cdecl ft_scene_emit_paired_triplet_renderer_bucket_payload40_zero_tail(void);
/** Émetteur de la table des commandes de rendu : triangle de 48 octets après découpe et rejet. */
void __cdecl ft_scene_emit_triangle_renderer_bucket_payload48(void);
/** Émetteur de la table des commandes de rendu : triangle de 56 octets après découpe et rejet. */
void __cdecl ft_scene_emit_zero_padded_triangle_renderer_bucket_payload56(void);
/** Émetteur de la table des commandes de rendu : triangles de genre 17, détail selon la
 *  profondeur. */
void __cdecl ft_scene_emit_depth_interpolated_type17_triangle_command_buckets(void);
/**
 * @brief Passe chaque liste de commandes du monde à ses émetteurs et compte les nœuds produits.
 * @return 0.
 */
int ft_scene_dispatch_world_renderer_command_lists(void);
/** Émetteur de la table des commandes de rendu : triangles de genre 17, détail fixe. */
void __cdecl ft_scene_emit_triangle_command_bucket_payloads(void);
/** Émetteur de la table des commandes de rendu : triangles de genre 17, détail calculé. */
void ft_scene_emit_type17_triangle_command_buckets(void);
/** Émetteur de la table des commandes de rendu : triangle transparent. */
void ft_scene_emit_transparent_overlay_triangle(void);
/** Émetteur de la table des commandes de rendu : triangle de surimpression de course. */
void ft_scene_emit_race_overlay_triangle(void);
/** Émetteur de la table des commandes de rendu : triangle transparent, seau rapproché de 80. */
void ft_scene_emit_transparent_overlay_triangle_nearer(void);
/** Émetteur de la table des commandes de rendu : triangle de surimpression, seau rapproché de 80. */
void ft_scene_emit_race_overlay_triangle_nearer(void);
/**
 * @brief Émet un triangle de surimpression.
 * @param render_data Données du triangle.
 * @param bucket_offset Décalage du seau de profondeur.
 */
void __cdecl ft_scene_emit_overlay_triangle(
    const uint8_t *render_data, int32_t bucket_offset);
/** Émetteur de la table des commandes de rendu : triangle de 36 octets. */
void __cdecl ft_scene_emit_triangle_renderer_bucket_payload36(void);
/** Émetteur de la table des commandes de rendu : commande 7 de 68 octets si la profondeur dépasse 200. */
void __cdecl ft_scene_emit_opcode7_renderer_bucket_payload68(void);
/** Émetteur de la table des commandes de rendu : commande 8 si la profondeur dépasse 200. */
void __cdecl ft_scene_emit_renderer_opcode8_primitive(void);
/** Émetteur de la table des commandes de rendu : paire de points si la profondeur dépasse 400. */
void __cdecl ft_scene_emit_paired_triplet_renderer_bucket_payload36(void);
/** Émetteur de la table des commandes de rendu : paire de points de 40 octets si la profondeur
 *  dépasse 400. */
void __cdecl ft_scene_emit_paired_triplet_renderer_bucket_payload40(void);
/** Émetteur de la table des commandes de rendu : triangles de genre 21, seau rapproché de 80. */
void __cdecl ft_scene_process_renderer_opcode21(void);
/** Émetteur de la table des commandes de rendu : commande de genre 2 si la profondeur dépasse 200. */
void __cdecl ft_scene_emit_type2_renderer_bucket_payload(void);
/** Émetteur de la table des commandes de rendu : triangles à texel (genre 17 ou 22). */
void __cdecl ft_scene_rasterize_world_renderer_triangle_variant_dd_90(void);
/** Émetteur de la table des commandes de rendu : triangles à texel, détail selon la
 *  profondeur. */
void __cdecl ft_scene_emit_resource_detail_interpolated_triangle_commands(void);
/** Émetteur de la table des commandes de rendu : triangles à texel, seau rapproché de 80. */
void __cdecl ft_scene_emit_biased_resource_detail_triangle_commands(void);

/** Masque d'orientation des triangles (0 ou -1 selon le signe de la
 *  projection). */
extern int32_t g_render_triangle_orientation_xor_mask;

#endif
