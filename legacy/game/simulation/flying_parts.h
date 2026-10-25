/**
 * @file flying_parts.h
 * @brief Enregistrements de 100 octets des objets dynamiques du monde : débris et sprites
 * transparents (fumée, poussière, éclaboussures).
 */
#ifndef FUNTRACKS_FLYING_PARTS_H
#define FUNTRACKS_FLYING_PARTS_H

#include "base_types.h"

#pragma pack(push, 4)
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
    FtAddress32 animation_frames;  /**< +0x38, rectangles de texture, quatre mots par image. */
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

typedef char FtSimSpriteParticleSizeCheck[(sizeof(FtSimSpriteParticle) == 100) ? 1 : -1];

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

/* Maillage d'un débris : trois sommets et deux faces écrits dans un emplacement de maillage de
 * 800 octets (0x320) des objets dynamiques. */
typedef struct FtFlyingPartsMesh {
    int32_t words[21];                       /* nombres de sommets et de faces, sommets, faces */
    uint8_t unused_slot_tail[0x320 - 0x54];  /* reste de l'emplacement, jamais écrit pour un débris */
} FtFlyingPartsMesh;

/* Emplacement de propriétaire spatial (32 octets) d'un débris, même disposition que
 * FtAnimatedObjectTransform. */
typedef struct FtFlyingPartsOwner {
    FtAddress32 spatial_object; /* +0x00, enregistrement spatial */
    int32_t position_x;         /* +0x04 */
    int32_t position_y;         /* +0x08 */
    int32_t position_z;         /* +0x0C */
    int32_t angle_x;            /* +0x10 */
    int32_t angle_y;            /* +0x14 */
    int32_t angle_z;            /* +0x18 */
    int32_t linked_1c;          /* +0x1C, non nul quand l'objet est inséré dans la grille */
} FtFlyingPartsOwner;
#pragma pack(pop)


#endif
