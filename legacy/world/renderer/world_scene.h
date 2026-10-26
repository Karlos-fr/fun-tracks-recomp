#ifndef FUNTRACKS_WORLD_SCENE_H
#define FUNTRACKS_WORLD_SCENE_H

#include "world/world.h"
#include "renderer/software_render_parameters.h"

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
    int32_t unknown_6c;                /* +0x6C */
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

typedef char FtWorldRendererState_size_must_be_168[(sizeof(FtWorldRendererState) == 168) ? 1 : -1];

extern int32_t g_raster_clip_min_x_fixed;
extern int32_t g_raster_clip_min_y_fixed;
extern int32_t g_raster_clip_max_x_fixed;
extern int32_t g_raster_clip_max_y_fixed;
extern int32_t g_scene_memory_sample_frame;
extern FtWorldRendererState *g_world_renderer_state;
extern FtRendererBucketNode **g_gfx_spatial_bucket_head_table_base;
extern void **g_world_record_pool_base;
/* Keep the measured order of these existing pool declarations: MSVC 4.2
 * uses it for allocation captures in ft_scene_initialize_world_memory_pools. */
extern uint8_t *g_render_command_write_cursor;
extern float *g_world_sine_table_base;
extern float *g_world_sine_table_offset900;
extern FtRendererBucketNode *g_world_eight_byte_record_pool;
extern uint8_t **g_world_dword_pool1000;
extern FtSpatialObject **g_world_dword_pool1500;
extern void **g_world_owned_allocation_table;
extern FtAddress32 g_world_dword_pool3000;
extern FtWorldMemoryRegionDescriptor g_world_memory_region_descriptors[500];
extern int32_t g_world_memory_pool_descriptor_count;
extern FtAddress32 g_world_twelve_byte_record_pool;
extern int32_t g_world_owned_allocation_count;
extern int32_t g_scene_texture_detail_enabled;
extern FtSpatialObject **g_world_spatial_cell_heads;
extern int32_t g_world_spatial_grid_width;
extern FtSpatialObject **g_world_spatial_free_list;
extern FtSpatialObject *g_world_spatial_object_pool;
extern FtSpatialObject **g_world_spatial_free_cursor;
extern int32_t g_world_spatial_width_units;
extern int32_t g_world_spatial_height_units;

void **ft_scene_render_current_world_scene(void);
FtWorldRendererState *__cdecl ft_scene_initialize_world_memory_pools(void);
void ft_scene_shutdown_world_memory_pools(void);
int32_t ft_scene_initialize_world_spatial_index(
    int32_t world_width,
    int32_t world_height,
    int32_t object_capacity);
int32_t ft_scene_allocate_world_spatial_object(
    FtAnimatedObjectTransform *owner,
    const FtWorldMesh *mesh,
    int32_t user,
    uint32_t object_tag,
    uint32_t placement_component,
    int32_t radius,
    uint32_t visibility_group);
int32_t ft_scene_insert_world_spatial_object(FtAnimatedObjectTransform *owner);
int32_t ft_scene_move_world_object(FtAnimatedObjectTransform *transform);
int ft_scene_initialize_spatial_object(
    FtAnimatedObjectTransform *owner,
    const FtWorldMesh *mesh,
    int32_t user,
    unsigned short object_id,
    unsigned short placement_component,
    short radius_or_auto,
    unsigned short visibility_group);
int32_t __cdecl ft_scene_remove_world_spatial_object(FtAnimatedObjectTransform *owner);
int32_t ft_scene_return_world_spatial_object_to_pool(FtAnimatedObjectTransform *owner);
int32_t ft_scene_configure_world_renderer_dimensions(int32_t width, int32_t height);

void ft_scene_accumulate_random_world_memory_samples(int32_t);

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

typedef struct FtRgbInt32 {
    int32_t red;
    int32_t green;
    int32_t blue;
} FtRgbInt32;

typedef struct FtRgb8 {
    unsigned char red;
    unsigned char green;
    unsigned char blue;
} FtRgb8;

typedef struct FtPaletteRgbBytes {
    unsigned char values[768];
} FtPaletteRgbBytes;

extern int32_t g_scene_texel_variants_disabled;


int32_t ft_scene_build_texture_mipmaps(
    FtAddress32 *texture_slot, int32_t scale_seed, int32_t unused_parameter,
    int32_t mip_level_count, int32_t source_width, int32_t source_height,
    int32_t plane_height, const void *unused_context,
    const unsigned char *palette_rgb);
void ft_scene_build_palette_interpolated_texture_blocks(
    const unsigned char *source_indices, const unsigned char *palette_rgba,
    int unused_width, int source_height, FtAddress32 *output_block_planes);
void ft_scene_copy_rgb_palette_to_four_byte_entries(
    const unsigned char *source_rgb, unsigned char *destination_entries);
void ft_scene_convert_indexed_image_with_optional_radius_dither(
    const unsigned char *source, unsigned char *destination,
    int32_t width, int32_t height, int32_t row_stride,
    const unsigned char *palette_entries, const void *unused_context, int32_t radius);
void ft_scene_convert_indexed_image_with_palette_dither(
    const unsigned char *source, unsigned char *destination,
    int32_t width, int32_t height, int32_t row_stride,
    const unsigned char *palette_entries, const void *unused_context);
void ft_scene_convert_indexed_image_with_radius_palette_dither(
    const unsigned char *source, unsigned char *destination,
    int32_t width, int32_t height, int32_t row_stride,
    const unsigned char *palette_entries, const void *unused_context, int32_t radius);
void ft_scene_load_or_build_palette_conversion_table(
    void *unused_workspace, const unsigned char *palette);
int32_t ft_scene_find_nearest_palette_color_index(
    const FtRgbInt32 *target, const FtRgb8 *palette);


/* World renderer geometry (same original file). */
typedef struct FtOrientationState {
    double position_x;             /* 0x00 */
    double position_y;             /* 0x08 */
    double position_z;             /* 0x10 */
    double pitch_tenths;           /* 0x18 */
    double heading_tenths;         /* 0x20 */
    double roll_tenths;            /* 0x28 */
    unsigned char projection_and_stages[0x40]; /* 0x30..0x6f */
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


int32_t ft_scene_update_orientation_angles(void);
int32_t __cdecl ft_scene_collect_nearby_world_spatial_objects(void);
int32_t __cdecl ft_scene_build_world_renderer_view_transform(void);
int32_t __cdecl ft_scene_build_world_renderer_visible_primitive_list(void);
void __cdecl ft_scene_build_world_renderer_polygon_commands(void);
int32_t __cdecl ft_scene_process_world_renderer_polygon_batch(void);
int32_t __cdecl ft_scene_transform_world_renderer_polygon_variant_a(
    int32_t dx,int32_t dy,int32_t dz,FtSpatialObject *object,int32_t *mesh);
int32_t __cdecl ft_scene_transform_world_renderer_polygon_variant_b(
    int32_t dx,int32_t dy,int32_t dz,FtSpatialObject *object,int32_t *mesh);
int32_t ft_scene_return_zero_before_renderer_rotation_matrix_build(void);
void ft_scene_build_world_renderer_fixed_rotation_matrix_3x3(
    FtFixedRotationMatrix3x3 *matrix);

/* World renderer commands (same original file). */
/* Native x86 views used by renderer command dispatch and bucket payloads. */

typedef void (__cdecl *FtRendererOpcodeCallback)(void);

typedef struct FtValueNode {
    uint32_t value;
    struct FtValueNode *next;
} FtValueNode;

typedef struct FtBucketNode {
    int32_t *payload;
    struct FtBucketNode *next;
} FtBucketNode;

typedef struct FtRendererBucketNodeType2 {
    void *payload;
    struct FtRendererBucketNodeType2 *next;
} FtRendererBucketNodeType2;

typedef struct FtRendererType2Payload {
    int32_t kind;
    int32_t triplet_x;
    int32_t triplet_y;
    int32_t command_value;
    unsigned char *render_data;
} FtRendererType2Payload;

typedef struct FtRendererCommandPayload24 {
    uint32_t command_tag;
    int32_t triplet_x;
    int32_t triplet_y;
    uint32_t triplet_z_unwritten; /* +0x0C, laissé tel quel par l'émetteur */
    int32_t command_value;
    uint32_t zero_14;
} FtRendererCommandPayload24;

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

typedef struct FtWorldRendererDispatchState {
    unsigned char camera_and_stages[96]; /* +0x00..+0x5F */
    int command_list_count;      /* 96 : nombre d'objets proches, une liste chacun */
    int nearby_count_mirror;     /* 100 */
    int emitted_bucket_count;    /* 104 */
} FtWorldRendererDispatchState;

/** En-tête du maillage d'un objet : les commandes suivent les vertex_count sommets (x, y, z). */
typedef struct FtRendererCommandListHeader {
    int vertex_count;            /* 0 */
    int command_count;           /* 4 */
} FtRendererCommandListHeader;

typedef struct FtRendererCommandListEntry {
    uint32_t command_list;    /* 0 */
    uint32_t triplet_table;   /* 4 */
} FtRendererCommandListEntry;

/** Début d'un objet spatial (FtSpatialObject) : son troisième mot désigne la ressource de rendu. */
typedef struct FtRendererWorldRecordHeader {
    int link_or_self;            /* 0 */
    int mesh;                    /* 4 */
    int resource_index;          /* 8 : user_08 de FtSpatialObject */
} FtRendererWorldRecordHeader;

typedef struct FtRendererBucketNodeOpcode7 {
    void *payload;
    struct FtRendererBucketNodeOpcode7 *next;
} FtRendererBucketNodeOpcode7;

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
    int32_t resource_offset_2c;
    unsigned char *render_data_30;
    int32_t perspective_a_34;
    int32_t zero_38;
    int32_t zero_3c;
    int32_t perspective_b_40;
} FtRendererOpcode7Payload;

typedef struct FtRendererBucketNodeOpcode8 {
    void *payload; /* 0 */
    struct FtRendererBucketNodeOpcode8 *next;   /* 4 */
} FtRendererBucketNodeOpcode8;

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
    int32_t resource_offset_2c; /* 44 */
    unsigned char *render_data_30; /* 48 */
    int32_t converted_a_34;     /* 52 */
    int32_t zero_38;            /* 56 */
    int32_t zero_3c;            /* 60 */
    int32_t converted_b_40;     /* 64 */
} FtRendererOpcode8Payload;

int __cdecl ft_scene_return_zero_before_rasterizer_dispatch_selection(void);
void __cdecl ft_scene_select_world_renderer_rasterizer_callbacks(void);
void ft_scene_stop_command_list(void);
int32_t __cdecl ft_scene_collect_and_clear_renderer_bucket_payloads(void);
void __cdecl ft_scene_emit_tagged_renderer_bucket_payload(void);
void __cdecl ft_scene_emit_paired_triplet_renderer_bucket_payload40_zero_tail(void);
void __cdecl ft_scene_emit_triangle_renderer_bucket_payload48(void);
void __cdecl ft_scene_emit_zero_padded_triangle_renderer_bucket_payload56(void);
void __cdecl ft_scene_emit_depth_interpolated_type17_triangle_command_buckets(void);
int ft_scene_dispatch_world_renderer_command_lists(void);
void __cdecl ft_scene_emit_triangle_command_bucket_payloads(void);
void ft_scene_emit_type17_triangle_command_buckets(void);
void ft_scene_emit_transparent_overlay_triangle(void);
void ft_scene_emit_race_overlay_triangle(void);
void ft_scene_emit_transparent_overlay_triangle_nearer(void);
void ft_scene_emit_race_overlay_triangle_nearer(void);
void __cdecl ft_scene_emit_overlay_triangle(
    uint32_t render_data, int32_t bucket_offset);
void __cdecl ft_scene_emit_triangle_renderer_bucket_payload36(void);
void __cdecl ft_scene_emit_opcode7_renderer_bucket_payload68(void);
void __cdecl ft_scene_emit_renderer_opcode8_primitive(void);
void __cdecl ft_scene_emit_paired_triplet_renderer_bucket_payload36(void);
void __cdecl ft_scene_emit_paired_triplet_renderer_bucket_payload40(void);
void __cdecl ft_scene_process_renderer_opcode21(void);
void __cdecl ft_scene_emit_type2_renderer_bucket_payload(void);
void __cdecl ft_scene_rasterize_world_renderer_triangle_variant_dd_90(void);
void __cdecl ft_scene_emit_resource_detail_interpolated_triangle_commands(void);
void __cdecl ft_scene_emit_biased_resource_detail_triangle_commands(void);

#endif
