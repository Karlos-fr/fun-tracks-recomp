#ifndef FUNTRACKS_WORLD_SCENE_H
#define FUNTRACKS_WORLD_SCENE_H

#include "world/world.h"
#include "renderer/software_render_parameters.h"

typedef struct FtRendererBucketNodeForScene {
    FtAddress32 payload; /* 0x00 */
    FtAddress32 next;    /* 0x04 */
} FtRendererBucketNodeForScene;


typedef struct FtWorldMemoryRegionDescriptor {
    FtAddress32 base;
    long size;
} FtWorldMemoryRegionDescriptor;

/*
 * Maillage d'un objet du monde, tel que le lisent les routines spatiales et de rendu : nombre de
 * sommets, nombre de commandes de rendu, sommets (x, y, z entiers), puis les commandes.
 */
#pragma pack(push, 4)
typedef struct FtWorldSpatialBoundsPartial {
    long vertex_count_00;
    long command_count;
    long vertices_08[1][3];
} FtWorldSpatialBoundsPartial;
#pragma pack(pop)

/** Propriétaire d'un objet spatial (32 octets, même disposition que FtAnimatedObjectTransform). */
typedef struct FtSpatialOwnerSlot {
    FtAddress32 object;
    long coord_0c;
    long coord_10;
    long coord_14;
    long angle_x;
    long angle_y;
    long angle_z;
    long inserted;
} FtSpatialOwnerSlot;

#pragma pack(push, 4)
typedef struct FtSpatialObjectOwnerPartial {
    FtAddress32 spatial_record_00;
} FtSpatialObjectOwnerPartial;

/** Vue de FtSpatialObject (world.h) employée par ft_scene_initialize_spatial_object. */
typedef struct FtSpatialObjectRecordPartial {
    FtAddress32 link_or_self;
    FtAddress32 mesh_04;
    long user;
    long coord_0c;
    long coord_10;
    long coord_14;
    short angle_x;
    short angle_y;
    short angle_z;
    unsigned short object_id_1e;
    unsigned short placement_component;
    short radius_22;
    unsigned short visibility_group;
} FtSpatialObjectRecordPartial;

typedef struct FtSpatialMeshVertex {
    long x;
    long y;
    long z;
} FtSpatialMeshVertex;

typedef struct FtMeshVertexListPartial {
    long vertex_count_00;
    long command_count;
    FtSpatialMeshVertex vertices_08[1];
} FtMeshVertexListPartial;
#pragma pack(pop)

#pragma pack(push,1)
/** Vue de FtSpatialObject (world.h) employée par ft_scene_remove_world_spatial_object. */
typedef struct FtWorldSpatialObjectLinkPartial {
    FtAddress32 link_or_self;
    FtAddress32 mesh;
    FtAddress32 user;
    long position_x_0c;
    long position_y;
    long position_z_14;
    short angle_x;
    short angle_y;
    short angle_z;
    short object_tag;
    short placement_component;
    short radius;
    short visibility_group;
    struct FtWorldSpatialObjectLinkPartial *next_26;
} FtWorldSpatialObjectLinkPartial;

/** Vue de FtSpatialOwnerSlot employée par ft_scene_remove_world_spatial_object. */
typedef struct FtWorldSpatialOwnerSlotPartial {
    FtWorldSpatialObjectLinkPartial *object_00;
    long position[3];
    long angles[3];
    long inserted_1c;
} FtWorldSpatialOwnerSlotPartial;
#pragma pack(pop)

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
typedef struct FtWorldRendererDimensionFields {
    unsigned char camera_and_stages[0x80]; /**< +0x00..+0x7F, voir la disposition ci-dessus. */
    long scaled_width_80;
    long scaled_height_84;
    long combined_dimension_scale_88;
    unsigned char unused_8c[16];           /**< +0x8C..+0x9B : aucun lecteur connu. */
    long half_width_9c;
    long half_height_a0;
    long view_cell_span;
} FtWorldRendererDimensionFields;

extern long g_FtRendererClipMinimumXFixed;
extern long g_FtRendererClipMinimumYFixed;
extern long g_FtRendererClipMaximumXFixed;
extern long g_FtRendererClipMaximumYFixed;
extern long g_scene_memory_sample_frame;
extern FtAddress32 g_world_renderer_state;
extern FtAddress32 g_gfx_spatial_bucket_head_table_base;
extern FtAddress32 g_world_record_pool_base;
/* Keep the measured order of these existing pool declarations: MSVC 4.2
 * uses it for allocation captures in ft_scene_initialize_world_memory_pools. */
extern FtAddress32 g_render_command_write_cursor;
extern FtAddress32 g_world_sine_table_base;
extern FtAddress32 g_world_sine_table_offset900;
extern FtAddress32 g_world_eight_byte_record_pool;
extern FtAddress32 g_world_dword_pool1000;
extern FtAddress32 g_world_dword_pool1500;
extern FtAddress32 g_world_owned_allocation_table;
extern FtAddress32 g_world_dword_pool3000;
extern FtWorldMemoryRegionDescriptor g_world_memory_region_descriptors[500];
extern long g_world_memory_pool_descriptor_count;
extern FtAddress32 g_world_twelve_byte_record_pool;
extern long g_world_owned_allocation_count;
extern long g_scene_texture_detail_enabled;
extern FtAddress32 g_world_spatial_cell_heads;
extern long g_world_spatial_grid_width;
extern FtAddress32 g_world_spatial_free_list;
extern FtAddress32 g_world_spatial_object_pool;
extern FtAddress32 g_world_spatial_free_cursor;
extern long g_world_spatial_width_units;
extern long g_world_spatial_height_units;

FtAddress32 ft_scene_render_current_world_scene(void);
void *__cdecl ft_scene_initialize_world_memory_pools(void);
void ft_scene_shutdown_world_memory_pools(void);
long ft_scene_initialize_world_spatial_index(
    long world_width,
    long world_height,
    long object_capacity);
long ft_scene_allocate_world_spatial_object(
    FtAddress32 owner_slot,
    FtAddress32 bounds,
    FtAddress32 user,
    unsigned long object_tag,
    unsigned long placement_component,
    long radius,
    unsigned long visibility_group);
long ft_scene_insert_world_spatial_object(FtSpatialOwnerSlot *owner_slot);
long ft_scene_move_world_object(FtAnimatedObjectTransform *transform);
int ft_scene_initialize_spatial_object(
    FtSpatialObjectOwnerPartial *owner,
    FtMeshVertexListPartial *mesh,
    long user,
    unsigned short object_id,
    unsigned short placement_component,
    short radius_or_auto,
    unsigned short visibility_group);
long __cdecl ft_scene_remove_world_spatial_object(FtWorldSpatialOwnerSlotPartial *owner);
long ft_scene_return_world_spatial_object_to_pool(FtAddress32 owner_slot_address);
long ft_scene_configure_world_renderer_dimensions(long width, long height);

void ft_scene_accumulate_random_world_memory_samples(long);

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
    long red;
    long green;
    long blue;
} FtRgbInt32;

typedef struct FtRgb8 {
    unsigned char red;
    unsigned char green;
    unsigned char blue;
} FtRgb8;

typedef struct FtPaletteRgbBytes {
    unsigned char values[768];
} FtPaletteRgbBytes;

extern long g_scene_texel_variants_disabled;


long ft_scene_build_texture_mipmaps(
    FtAddress32 *texture_slot, long scale_seed, long unused_parameter,
    long mip_level_count, long source_width, long source_height,
    long plane_height, const void *unused_context,
    const unsigned char *palette_rgb);
void ft_scene_build_palette_interpolated_texture_blocks(
    const unsigned char *source_indices, const unsigned char *palette_rgba,
    int unused_width, int source_height, FtAddress32 *output_block_planes);
void ft_scene_copy_rgb_palette_to_four_byte_entries(
    const unsigned char *source_rgb, unsigned char *destination_entries);
void ft_scene_convert_indexed_image_with_optional_radius_dither(
    const unsigned char *source, unsigned char *destination,
    long width, long height, long row_stride,
    const unsigned char *palette_entries, const void *unused_context, long radius);
void ft_scene_convert_indexed_image_with_palette_dither(
    const unsigned char *source, unsigned char *destination,
    long width, long height, long row_stride,
    const unsigned char *palette_entries, const void *unused_context);
void ft_scene_convert_indexed_image_with_radius_palette_dither(
    const unsigned char *source, unsigned char *destination,
    long width, long height, long row_stride,
    const unsigned char *palette_entries, const void *unused_context, long radius);
void ft_scene_load_or_build_palette_conversion_table(
    void *unused_workspace, const unsigned char *palette);
long ft_scene_find_nearest_palette_color_index(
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
    long target_x;              /* 0x70 */
    long target_y;              /* 0x74 */
    long target_z;              /* 0x78 */
    long target_roll;           /* 0x7c, recopié dans roll_tenths */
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
    long nearby_count;         /* +0x60 */
    long nearby_count_mirror;  /* +0x64 */
} FtWorldRendererSpatialCollectState;

typedef struct FtWorldRendererViewTransformState {
    double position_x, position_y, position_z;
    double angle_x, angle_y, angle_z;
    double projection_scale;
    unsigned char stage_flags[0x28]; /* +0x38..+0x5F */
    long nearby_count;          /* +0x60 */
    long nearby_count_mirror;   /* +0x64 */
    unsigned char counts_and_target[24]; /* +0x68..+0x7F */
    long projection_scale_x;    /* +0x80 */
    long projection_scale_y;    /* +0x84 */
    long depth_bias;            /* +0x88 */
    unsigned char unused_8c[16];
    long projection_center_x;   /* +0x9C */
    long projection_center_y;   /* +0xA0 */
    long view_cell_span;        /* +0xA4 */
} FtWorldRendererViewTransformState;

typedef struct FtPolygonRendererState {
    double position_x, position_y, position_z;
    double angle_x, angle_y, angle_z;
    double projection_scale;                /* +0x30 */
    unsigned char stage_flags[36];          /* +0x38..+0x5B */
    long vertex_count;                      /* +0x5C */
    long object_count;                      /* +0x60 */
    unsigned char counts_and_target[28];    /* +0x64..+0x7F */
    long scale_x, scale_y, depth_bias;       /* +0x80..88 */
    unsigned char unused_8c[16];
    long center_x, center_y;                /* +0x9C..A0 */
} FtPolygonRendererState;

typedef struct FtPolygonBatchState {
    double position_x, position_y, position_z;
    double angle_x, angle_y, angle_z;
    double projection_scale;                /* +0x30 */
    unsigned char stage_flags[36];          /* +0x38..+0x5B */
    long vertex_count;                      /* +0x5C */
    long object_count;                      /* +0x60 */
    unsigned char counts_and_target[28];    /* +0x64..+0x7F */
    long scale_x, scale_y, depth_bias;       /* +0x80..88 */
    unsigned char unused_8c[16];
    long center_x, center_y;                /* +0x9C..A0 */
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
    long m00;
    long m01;
    long m02;
    long m10;
    long m11;
    long m12;
    long m20;
    long m21;
    long m22;
} FtFixedRotationMatrix3x3;

typedef struct FtPolygonVariantState {
    unsigned char camera_and_stages[92];  /* +0x00..+0x5B */
    long vertex_count;                 /* +0x5C */
} FtPolygonVariantState;


long ft_scene_update_orientation_angles(void);
long __cdecl ft_scene_collect_nearby_world_spatial_objects(void);
long __cdecl ft_scene_build_world_renderer_view_transform(void);
long __cdecl ft_scene_build_world_renderer_visible_primitive_list(void);
void __cdecl ft_scene_build_world_renderer_polygon_commands(void);
long __cdecl ft_scene_process_world_renderer_polygon_batch(void);
long __cdecl ft_scene_transform_world_renderer_polygon_variant_a(
    long dx,long dy,long dz,FtSpatialObject *object,long *mesh);
long __cdecl ft_scene_transform_world_renderer_polygon_variant_b(
    long dx,long dy,long dz,FtSpatialObject *object,long *mesh);
long ft_scene_return_zero_before_renderer_rotation_matrix_build(void);
void ft_scene_build_world_renderer_fixed_rotation_matrix_3x3(
    FtFixedRotationMatrix3x3 *matrix);

/* World renderer commands (same original file). */
/* Native x86 views used by renderer command dispatch and bucket payloads. */

typedef void (__cdecl *FtRendererOpcodeCallback)(void);

typedef struct FtValueNode {
    unsigned long value;
    struct FtValueNode *next;
} FtValueNode;

typedef struct FtBucketNode {
    long *payload;
    struct FtBucketNode *next;
} FtBucketNode;

typedef struct FtRendererBucketNodeType2 {
    void *payload;
    struct FtRendererBucketNodeType2 *next;
} FtRendererBucketNodeType2;

typedef struct FtRendererType2Payload {
    long kind;
    long triplet_x;
    long triplet_y;
    long command_value;
    unsigned char *render_data;
} FtRendererType2Payload;

typedef struct FtRendererCommandPayload24 {
    unsigned long command_tag;
    long triplet_x;
    long triplet_y;
    unsigned long triplet_z_unwritten; /* +0x0C, laissé tel quel par l'émetteur */
    long command_value;
    unsigned long zero_14;
} FtRendererCommandPayload24;

typedef struct FtRendererPairedTripletPayload36 {
    unsigned long command_tag;
    long first_x;
    long first_y;
    unsigned long first_z_unwritten;  /* laissé tel quel par l'émetteur */
    long second_x;
    long second_y;
    unsigned long second_z_unwritten;
    long command_value;
    unsigned long zero_20;
} FtRendererPairedTripletPayload36;

typedef struct FtRendererPairedTripletPayload40 {
    unsigned long command_tag;
    long first_x;
    long first_y;
    unsigned long first_z_unwritten;  /* laissé tel quel par l'émetteur */
    long second_x;
    long second_y;
    unsigned long second_z_unwritten;
    long command_value_1c;
    long command_value_20;
    long command_value_24;
} FtRendererPairedTripletPayload40;

typedef struct FtRendererTrianglePayload36 {
    unsigned long kind;
    long first_x;
    long first_y;
    long second_x;
    long second_y;
    long third_x;
    long third_y;
    long command_value;
    unsigned char *render_data;
} FtRendererTrianglePayload36;

typedef struct FtRendererTrianglePayload48 {
    unsigned long command_tag;
    long first_x;
    long first_y;
    unsigned long first_z_unwritten;  /* laissé tel quel par l'émetteur */
    long second_x;
    long second_y;
    unsigned long second_z_unwritten;
    long third_x;
    long third_y;
    unsigned long third_z_unwritten;
    long command_value;
    unsigned long zero_2c;
} FtRendererTrianglePayload48;

typedef struct FtRendererTrianglePayload56 {
    unsigned long command_tag;
    long first_x;
    long first_y;
    unsigned long first_z_unwritten;  /* laissé tel quel par l'émetteur */
    unsigned long zero_10;
    long second_x;
    long second_y;
    unsigned long second_z_unwritten;
    unsigned long zero_20;
    long third_x;
    long third_y;
    unsigned long third_z_unwritten;
    unsigned long zero_30;
    long command_value;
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
    unsigned long command_list;    /* 0 */
    unsigned long triplet_table;   /* 4 */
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
    long opcode_00;
    long triplet_index_04;
    long first_x_08;
    long first_y_0c;
    long second_x_10;
    long second_y_14;
    long resource_offset_18;
    long perspective_a_1c;
    long perspective_b_20;
} FtRendererOpcode7Command;

typedef struct FtRendererOpcode7Payload {
    long kind_00;
    long *first_pair_04;
    long *second_pair_08;
    long triplet_x_0c;
    long triplet_y_10;
    long half_delta_x_14;
    long half_delta_y_18;
    long first_x_1c;
    long first_y_20;
    long second_x_24;
    long second_y_28;
    long resource_offset_2c;
    unsigned char *render_data_30;
    long perspective_a_34;
    long zero_38;
    long zero_3c;
    long perspective_b_40;
} FtRendererOpcode7Payload;

typedef struct FtRendererBucketNodeOpcode8 {
    void *payload; /* 0 */
    struct FtRendererBucketNodeOpcode8 *next;   /* 4 */
} FtRendererBucketNodeOpcode8;

typedef struct FtRendererOpcode8Command {
    long opcode_00;          /* 0 */
    long triplet_index_04;   /* 4 */
    long first_x_08;         /* 8 */
    long first_y_0c;         /* 12 */
    long second_x_10;        /* 16 */
    long second_y_14;        /* 20 */
    long resource_offset_18; /* 24 */
    long scale_a_1c;         /* 28 */
    long scale_b_20;         /* 32 */
} FtRendererOpcode8Command;

typedef struct FtRendererOpcode8Payload {
    long kind_00;            /* 0 */
    long *first_pair_04;  /* 4 */
    long *second_pair_08; /* 8 */
    long triplet_x_0c;       /* 12 */
    long triplet_y_10;       /* 16 */
    long half_delta_x_14;    /* 20 */
    long half_delta_y_18;    /* 24 */
    long first_x_1c;         /* 28 */
    long first_y_20;         /* 32 */
    long second_x_24;        /* 36 */
    long second_y_28;        /* 40 */
    long resource_offset_2c; /* 44 */
    unsigned char *render_data_30; /* 48 */
    long converted_a_34;     /* 52 */
    long zero_38;            /* 56 */
    long zero_3c;            /* 60 */
    long converted_b_40;     /* 64 */
} FtRendererOpcode8Payload;

int __cdecl ft_scene_return_zero_before_rasterizer_dispatch_selection(void);
void __cdecl ft_scene_select_world_renderer_rasterizer_callbacks(void);
void ft_scene_stop_command_list(void);
long __cdecl ft_scene_collect_and_clear_renderer_bucket_payloads(void);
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
    unsigned long render_data, long bucket_offset);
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
