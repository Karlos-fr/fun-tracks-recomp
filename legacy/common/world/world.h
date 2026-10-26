#ifndef FUNTRACKS_WORLD_H
#define FUNTRACKS_WORLD_H

#include "base_types.h"

/**
 * Objet dynamique du monde (100 octets), parcouru par 0x00434190 avec un pas de 0x64.
 * Seul le type est établi ; la suite dépend du type et n'est lue que par décalage.
 */
typedef struct FtDynamicWorldObject {
    int32_t type;                /**< +0x00, choisit la routine de mise à jour. */
    uint8_t type_state[0x60];    /**< +0x04..+0x63, état propre au type. */
} FtDynamicWorldObject;


/*
 * 0x00446DD0 allocates these records as count * 0x2A bytes.  0x00446EC0
 * fills the fields and 0x00446FE0 links them into a 256-unit spatial grid.
 * Several field meanings are still unknown, so names remain offset-oriented.
 */
#pragma pack(push, 1)
typedef struct FtSpatialObject {
    FtAddress32 link_or_self_00; /* +0x00 */
    FtAddress32 mesh_04;         /* +0x04 */
    int32_t user_08;             /* +0x08 : ressource de l'objet (indice dans la table des ressources du décor) */
    int32_t coord_0c;            /* +0x0C */
    int32_t coord_10;            /* +0x10 */
    int32_t coord_14;            /* +0x14 */
    int16_t angle_x;             /* +0x18, copié de l'angle X du propriétaire */
    int16_t angle_y;             /* +0x1A */
    int16_t angle_z;             /* +0x1C */
    int16_t object_tag;          /* +0x1E, moins de 100 : décor fixe (type du placement), dont la
                                    géométrie est reprise pour la piste ; 100 + rang d'une
                                    voiture, 200 et 210 : objets mobiles */
    int16_t placement_component; /* +0x20, donné par l'appelant (composant du placement, sinon
                                    0) ; aucun lecteur trouvé */
    int16_t radius_22;           /* +0x22, derived from bounds if -1 */
    int16_t visibility_group;    /* +0x24, 0 toujours dessiné, sinon seulement quand il vaut le
                                    groupe visible courant */
    FtAddress32 next_26;         /* +0x26, intentionally unaligned */
} FtSpatialObject;
#pragma pack(pop)


/* Grid dimensions are computed by ceil(world_dimension / 256). */
enum FtWorldSpatialGrid { FT_WORLD_SPATIAL_CELL_UNITS = 256 };

typedef struct FtAnimationFrame {
    int32_t translation_x;
    int32_t translation_y;
    int32_t translation_z;
    int32_t angle_x;
    int32_t angle_y;
    int32_t angle_z;
} FtAnimationFrame;

typedef struct FtAnimationSequencePartial {
    int32_t frame_count;
    int32_t current_frame;
    FtAnimationFrame frames[1];
} FtAnimationSequencePartial;

typedef struct FtAnimatedObjectTransform {
    FtAddress32 spatial_object;
    int32_t position_x;
    int32_t position_y;
    int32_t position_z;
    int32_t angle_x;
    int32_t angle_y;
    int32_t angle_z;
    int32_t movement_mode;
} FtAnimatedObjectTransform;


#endif /* FUNTRACKS_WORLD_H */
