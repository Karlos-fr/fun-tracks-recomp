/**
 * @file dynamic_world_object.h
 * @brief Objets dynamiques du monde (fumées, étincelles, débris, éclairs...).
 */
#ifndef FUNTRACKS_SIMULATION_DYNAMIC_WORLD_OBJECT_H
#define FUNTRACKS_SIMULATION_DYNAMIC_WORLD_OBJECT_H

/*
 * Objets dynamiques du monde (fumées, étincelles, débris, éclairs…) : 200 emplacements de 100 octets
 * en 32 bits, parcourus par ft_sim_update_dynamic_world_objects (0x00434190). Le premier mot donne
 * le type, qui choisit la routine de mise à jour et l'état ci-dessous.
 */

#include "game/base_types.h"

#pragma pack(push, 4)
/** Image d'une animation : rectangle de texture (x 256), quatre mots. */
typedef struct FtTransparentSpriteAnimationFrame {
    int32_t value_00;
    int32_t value_04;
    int32_t value_08;
    int32_t value_0c;
} FtTransparentSpriteAnimationFrame;

/**
 * Sprite transparent animé (objet dynamique de type 1, 100 octets), rempli par les émetteurs
 * d'effets puis donné à ft_sim_insert_dynamic_world_object ; avancé à chaque image par
 * ft_sim_update_transparent_sprite_object (0x0042E2E0). Positions et vitesses en 1/1024 d'unité
 * du monde.
 */
typedef struct FtSimSpriteParticle {
    int32_t type;                  /**< +0x00, 1 ; remis à 0 à la fin de la vie. */
    int32_t position_x;            /**< +0x04 */
    int32_t position_y;            /**< +0x08 */
    int32_t position_z;            /**< +0x0C */
    int32_t velocity_x;            /**< +0x10, ajoutée à chaque image. */
    int32_t velocity_y;            /**< +0x14 */
    int32_t velocity_z;            /**< +0x18 */
    int32_t horizontal_damping;    /**< +0x1C, facteur de velocity_x et velocity_z (1024 = 1,0). */
    int32_t vertical_acceleration; /**< +0x20, ajoutée à velocity_y. */
    int32_t resource_index;        /**< +0x24, ressource de rendu de l'objet spatial. */
    int32_t animation_position;    /**< +0x28, image courante x 1024. */
    int32_t animation_step;        /**< +0x2C, ajouté à animation_position. */
    int32_t size;                  /**< +0x30, taille du sprite, multipliée par l'échelle d'affichage. */
    int32_t size_step;             /**< +0x34, ajouté à size. */
    const FtTransparentSpriteAnimationFrame *animation_frames; /**< +0x38, rectangle de texture de chaque image. */
    int32_t vertex_x;              /**< +0x3C, sommet du sprite relatif à la position. */
    int32_t vertex_y;              /**< +0x40 */
    int32_t vertex_z;              /**< +0x44 */
    /** +0x48, angles recopiés dans l'emplacement spatial. Bizarrerie d'origine : la plupart des
     * émetteurs les donnent en dixièmes de degré (radians x 572,96), la gerbe de
     * ft_sim_emit_active_car_sound_and_particle_burst en radians x 1024. */
    int32_t angle_x;
    int32_t angle_y;               /**< +0x4C */
    int32_t angle_z;               /**< +0x50 */
    int32_t age;                   /**< +0x54, images vécues. */
    int32_t lifetime;              /**< +0x58, images avant disparition. */
    int32_t unused_tail[2];        /**< +0x5C, jamais lus pour ce type. */
} FtSimSpriteParticle;

typedef struct FtFlyingPartsMoveState {
    int32_t type_00;
    int32_t position_x_04;
    int32_t position_y_08;
    int32_t position_z_0c;
    int32_t velocity_x_10;
    int32_t velocity_y_14;
    int32_t velocity_z_18;
    int32_t horizontal_damping_1c;
    int32_t vertical_acceleration_20;
    int32_t orientation_x_24;
    int32_t orientation_y_28;
    int32_t orientation_z_2c;
    int32_t angular_velocity_x_30;
    int32_t angular_velocity_y_34;
    int32_t angular_velocity_z_38;
    int32_t material_3c;
    int32_t smoke_variant_40;
    int32_t trail_mode_44;
    int32_t age_48;
    int32_t lifetime_4c;
} FtFlyingPartsMoveState;

typedef struct FtTransparentSpriteMoveStateAlt {
    int32_t type_00;
    int32_t position_x_04;
    int32_t position_y_08;
    int32_t position_z_0c;
    int32_t velocity_x_10;
    int32_t velocity_y_14;
    int32_t velocity_z_18;
    int32_t horizontal_damping_1c;
    int32_t vertical_acceleration_20;
    int32_t mesh_field_24;
    int32_t animation_position_28;
    int32_t animation_step_2c;
    int32_t width_scale_30;
    int32_t height_scale_34;
    const FtTransparentSpriteAnimationFrame *animation_frames_38;
    int32_t age_3c;
    int32_t lifetime_40;
} FtTransparentSpriteMoveStateAlt;

typedef struct FtPlotMoveState {
    int32_t type_00;
    int32_t position_x_04;
    int32_t position_y_08;
    int32_t position_z_0c;
    int32_t velocity_x_10;
    int32_t velocity_y_14;
    int32_t velocity_z_18;
    int32_t horizontal_damping_1c;
    int32_t vertical_acceleration_20;
    int32_t angle_24;
    int32_t angular_velocity_28;
    int32_t shape_variant_2c;
    int32_t age_30;
    int32_t lifetime_34;
} FtPlotMoveState;

typedef struct FtSuperPlotMoveState {
    int32_t type_00;
    int32_t position_x_04;
    int32_t position_y_08;
    int32_t position_z_0c;
    int32_t velocity_x_10;
    int32_t velocity_y_14;
    int32_t velocity_z_18;
    int32_t horizontal_damping_1c;
    int32_t vertical_acceleration_20;
    int32_t angle_24;
    int32_t angular_velocity_28;
    int32_t shape_variant_2c;
    int32_t orientation_x_30;
    int32_t orientation_y_34;
    int32_t orientation_z_38;
    int32_t orientation_velocity_x_3c;
    int32_t orientation_velocity_y_40;
    int32_t orientation_velocity_z_44;
    int32_t age_48;
    int32_t lifetime_4c;
} FtSuperPlotMoveState;

typedef struct FtType3WorldObjectPartial {
    int32_t type, x, y, z, car_index, phase, lifetime, flag;
} FtType3WorldObjectPartial;

typedef struct FtLightningObjectPartial {
    int32_t unread_00;            /* Jamais lu par la mise à jour de l'éclair. */
    int32_t position_x_04;
    int32_t position_y_08;
    int32_t position_z_0c;
    int32_t unread_10;            /* Jamais lu par la mise à jour de l'éclair. */
    int32_t current_step_14;
    int32_t step_limit_18;
} FtLightningObjectPartial;

typedef struct FtType7WorldObjectPartial {
    int32_t type, x, y, z, car_index, phase, lifetime;
} FtType7WorldObjectPartial;

typedef struct FtDynamicMeshMoveState {
    int32_t type_00;
    int32_t vertex_0_x_04;
    int32_t vertex_0_y_08;
    int32_t vertex_0_z_0c;
    int32_t vertex_1_x_10;
    int32_t vertex_1_y_14;
    int32_t vertex_1_z_18;
    int32_t vertex_2_x_1c;
    int32_t vertex_2_y_20;
    int32_t vertex_2_z_24;
    int32_t vertex_3_x_28;
    int32_t vertex_3_y_2c;
    int32_t vertex_3_z_30;
    const FtTransparentSpriteAnimationFrame *animation_frames_34;
    int32_t mesh_field_38;
    int32_t position_x_3c;
    int32_t position_y_40;
    int32_t position_z_44;
    int32_t animation_position_48;
    int32_t animation_step_4c;
    int32_t age_50;
    int32_t lifetime_54;
} FtDynamicMeshMoveState;

typedef struct FtType10WorldObjectPartial {
    int32_t type, x, y, z, car_index, phase, lifetime;
} FtType10WorldObjectPartial;

/** Objet temporaire d'une voiture (type 11) : sprite qui tourne sur ses trois axes
 *  (angles en 1/1024 de degré) pendant frame_count images. */
typedef struct FtTransientCarSpatialObject {
    int32_t type;
    int32_t car_index;
    int32_t angle_x, angle_y, angle_z;
    int32_t angle_step_x, angle_step_y, angle_step_z;
    int32_t frame;
    int32_t frame_count;
} FtTransientCarSpatialObject;

/** Objet dynamique : le type (0 : emplacement libre), puis l'état de ce type. */
typedef union FtDynamicWorldObject {
    int32_t type;
    FtSimSpriteParticle sprite;                 /* 1 : sprite (fumée, poussière, étincelle) */
    FtPlotMoveState plot;                       /* 2 */
    FtType3WorldObjectPartial type3;            /* 3 */
    FtTransparentSpriteMoveStateAlt sprite_alt; /* 4 */
    FtFlyingPartsMoveState flying_parts;        /* 5 : débris */
    FtLightningObjectPartial lightning;         /* 6 : éclair */
    FtType7WorldObjectPartial type7;            /* 7 */
    FtSuperPlotMoveState super_plot;            /* 8 */
    FtDynamicMeshMoveState mesh;                /* 9 : maillage animé (éclaboussure) */
    FtType10WorldObjectPartial type10;          /* 10 */
    FtTransientCarSpatialObject transient_car;  /* 11 */
    int32_t words[25];                          /* types sans adresse : mots de l'état */
} FtDynamicWorldObject;
#pragma pack(pop)

#if UINTPTR_MAX == 0xFFFFFFFFu
FT_LAYOUT32_CHECK(FtDynamicWorldObject_size_must_be_100, (sizeof(FtDynamicWorldObject) == 100));
#endif

#endif /* FUNTRACKS_SIMULATION_DYNAMIC_WORLD_OBJECT_H */
