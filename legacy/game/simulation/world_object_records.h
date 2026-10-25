/**
 * @file world_object_records.h
 * @brief Enregistrements des objets du monde créés au départ de la course.
 *
 * Tables allouées dans l'arène de course par ft_sim_create_world_objects
 * (race_world_initialization.c) d'après la table de placement du niveau, puis lues à chaque
 * image par la simulation ; état de vue du rendu du monde tel que la simulation le règle.
 */
#ifndef FUNTRACKS_WORLD_OBJECT_RECORDS_H
#define FUNTRACKS_WORLD_OBJECT_RECORDS_H

#include "base_types.h"

#pragma pack(push, 4)

/**
 * Objet de collision du circuit (genres de placement 150 à 199 : 150, 152, 153 et 154) :
 * table g_sim_collision_object_table, un enregistrement de
 * 152 octets par objet compté par ft_sim_create_world_objects, avancé par ft_sim_update_collision_object. Positions en unités du monde, angles en
 * dixièmes de degré.
 */
typedef struct FtSimCollisionObject {
    long kind;                    /**< +0x00, Genre de placement - 150 ; 4 : objet qui fume. */
    long placement_index;         /**< +0x04, Objet de la table de placement (et son objet spatial). */
    long is_moving;               /**< +0x08, 1 : poussé par une voiture, en mouvement libre. */
    double position_x;            /**< +0x0C */
    double position_y;            /**< +0x14 */
    double position_z;            /**< +0x1C */
    double velocity_x;            /**< +0x24 */
    double velocity_y;            /**< +0x2C */
    double velocity_z;            /**< +0x34 */
    double angle_x;               /**< +0x3C, 0 à 3600. */
    double angle_y;               /**< +0x44 */
    double angle_z;               /**< +0x4C */
    double angular_velocity_x;    /**< +0x54 */
    double angular_velocity_y;    /**< +0x5C */
    double angular_velocity_z;    /**< +0x64 */
    double contact_response_x;    /**< +0x6C, Réponse du dernier contact avec une voiture. */
    double contact_response_z;    /**< +0x74 */
    double contact_response;      /**< +0x7C */
    float contact_scale;          /**< +0x84, Coefficient du contact (0,3, 25 ou 2 selon le genre). */
    float contact_divisor;        /**< +0x88, Diviseur du contact (100, 8000 ou 1500 selon le genre). */
    float contact_magnitude;      /**< +0x8C, Intensité du dernier choc. */
    float smoke_frame;            /**< +0x90, Genre 4 : image de la période de fumée. */
    long smoke_period_frames;     /**< +0x94, Genre 4 : durée de la période de fumée (30). */
} FtSimCollisionObject;

/** Source sonore du décor (genres de placement 400 à 498, et l'objet 357 retenu) : 8 octets. */
typedef struct FtSimWorldObjectSound {
    long placement_index; /**< Objet de la table de placement qui porte le son. */
    long sound_handle;    /**< Son positionnel en boucle (ft_sound_start_positional_sound). */
} FtSimWorldObjectSound;

/**
 * Objet animé du décor (genres de placement 350 à 359, et 304 avec les obstacles) : table
 * g_race_world_object_kind_table, 12 octets, lue comme FtDynamicEmitterRecord par
 * ft_sim_update_dynamic_object_emitters.
 */
typedef struct FtSimWorldObjectKindRecord {
    long placement_index; /**< Objet de la table de placement. */
    long kind;            /**< Genre de placement - 350 (4 : reflet du soleil). */
    long counter;         /**< Compteur d'images de l'émetteur. */
} FtSimWorldObjectKindRecord;

/** Émetteur d'effets posé sur la piste (fumée, étincelles) : table de g_race_track_effect_emitters,
 * g_track_region_name + 0x38 entrées de 16 octets, lue par ft_sim_update_track_effect_emitters. */
typedef struct FtSimTrackEffectEmitter {
    long object_index;  /**< +0x00, Objet animé du décor qui porte l'émetteur (g_sim_level_object_transforms). */
    long object_type;   /**< +0x04, Genre de placement (300 à 349) : 0x12E et 0x131 émettent. */
    long frame_counter; /**< +0x08, Images depuis la dernière émission (décalé de 8 en 8 pour 0x131). */
    long burst_step;    /**< +0x0C, Étape de la rafale en cours (type 0x131, 0 à 15). */
} FtSimTrackEffectEmitter;

/**
 * Sprite d'un seul sommet posé au-dessus d'une voiture (nom, flèche du joueur) : maillage remis à
 * ft_scene_allocate_world_spatial_object, 56 octets. Coordonnées de texture en 1/256 de texel.
 */
typedef struct FtSimCarLabelMesh {
    long vertex_count;          /**< +0x00, 1. */
    long polygon_count;         /**< +0x04, 1. */
    long vertex_x;              /**< +0x08, Sommet relatif à l'objet. */
    long vertex_y;              /**< +0x0C, -100 : au-dessus de la voiture. */
    long vertex_z;              /**< +0x10 */
    long polygon_type;          /**< +0x14, 8 : sprite texturé. */
    long polygon_vertex_index;  /**< +0x18, 0. */
    long texture_coords[4];     /**< +0x1C, Rectangle de la texture. */
    long texture_extra;         /**< +0x2C, 0 dans les deux sprites créés ici. */
    long width;                 /**< +0x30, Taille à l'écran (16.16). */
    long height;                /**< +0x34 */
} FtSimCarLabelMesh;

/** Descripteurs des noms de voitures : un FtSimCarLabelMesh tous les 60 octets. */
typedef struct FtSimCarNameSprite {
    FtSimCarLabelMesh mesh;
    long unused_word; /**< Jamais écrit ni lu. */
} FtSimCarNameSprite;

/**
 * État de vue du rendu du monde (g_world_renderer_state, 168 octets) tel que la simulation le
 * règle : réglages de la course (ft_sim_create_world_objects) et vue plongeante au-dessus d'une
 * voiture pour collecter les objets proches (ft_sim_find_track_surface_near_car). Mêmes décalages
 * que FtWorldRendererViewTransformState et FtOrientationState (world/renderer/world_scene.h).
 */
typedef struct FtSimWorldViewState {
    double position_x;               /**< +0x00, Position de la vue. */
    double position_y;               /**< +0x08 */
    double position_z;               /**< +0x10 */
    double pitch_tenth_deg;          /**< +0x18 */
    double heading_tenth_deg;        /**< +0x20 */
    double roll_tenth_deg;           /**< +0x28 */
    double projection_scale;         /**< +0x30, 1, ou -1 pour les configurations d'adversaires 3 et plus. */
    long is_look_at_target;          /**< +0x38, Non nul : angles recalculés vers la cible (+0x70). */
    long is_view_transform_enabled;  /**< +0x3C, Étape ft_scene_build_world_renderer_view_transform. */
    long is_polygon_build_enabled;   /**< +0x40, Étape ft_scene_build_world_renderer_polygon_commands. */
    long unstudied_stage_flags[3];   /**< +0x44, Autres étapes du rendu ; non lues par la simulation. */
    long is_command_dispatch_enabled; /**< +0x50, Étape ft_scene_dispatch_world_renderer_command_lists. */
    long is_output_enabled;          /**< +0x54 */
    long has_perspective_polygons;   /**< +0x58, Réglage g_race_has_perspective_polygons. */
    long vertex_count;               /**< +0x5C */
    long nearby_count;               /**< +0x60, Objets proches collectés. */
    long nearby_count_mirror;        /**< +0x64 */
    long unstudied_words[2];         /**< +0x68, Non lus par la simulation. */
    long target_x;                   /**< +0x70, Point visé quand is_look_at_target est non nul. */
    long target_y;                   /**< +0x74 */
    long target_z;                   /**< +0x78 */
    long target_roll;                /**< +0x7C, Recopié dans roll_tenth_deg avec la visée. */
    long projection_scale_x;         /**< +0x80 */
    long projection_scale_y;         /**< +0x84 */
    long depth_bias;                 /**< +0x88 */
    long unstudied_projection_words[4]; /**< +0x8C, Non lus par la simulation. */
    long projection_center_x;        /**< +0x9C */
    long projection_center_y;        /**< +0xA0 */
    long view_cell_span;             /**< +0xA4, 25 sur le circuit 2, 0 ailleurs. */
} FtSimWorldViewState;

#pragma pack(pop)

typedef char FtSimCollisionObjectSizeCheck[(sizeof(FtSimCollisionObject) == 152) ? 1 : -1];
typedef char FtSimSpriteMeshSizeCheck[(sizeof(FtSimCarLabelMesh) == 56) ? 1 : -1];
typedef char FtSimCarNameSpriteSizeCheck[(sizeof(FtSimCarNameSprite) == 60) ? 1 : -1];
typedef char FtSimWorldViewStateSizeCheck[(sizeof(FtSimWorldViewState) == 168) ? 1 : -1];

#endif
