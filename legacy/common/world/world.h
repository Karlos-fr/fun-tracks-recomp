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


/* Maillage d'un objet du monde, tel que le lisent les routines spatiales et de rendu : nombre de
 * sommets, nombre de commandes de rendu, sommets (x, y, z entiers), puis les commandes. */
typedef struct FtWorldMesh {
    int32_t vertex_count;
    int32_t command_count;
    int32_t vertices[1][3];
} FtWorldMesh;

/*
 * Objet de la grille spatiale du monde (42 octets en 32 bits ; 0x00446DD0 en alloue une réserve).
 * 0x00446EC0 le remplit et 0x00446FE0 le chaîne dans sa cellule de 256 unités.
 */
#pragma pack(push, 1)
typedef struct FtSpatialObject {
    struct FtSpatialObject *link_or_self_00; /* +0x00 lui-même */
    const FtWorldMesh *mesh_04;  /* +0x04 */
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
    struct FtSpatialObject *next_26; /* +0x26 suivant de la même cellule (non aligné) */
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

/* Objet placé dans le monde (32 octets) : son objet spatial, sa position et son orientation (dixièmes
 * de degré) ; movement_mode vaut 1 quand l'objet est chaîné dans la grille. */
typedef struct FtAnimatedObjectTransform {
    FtSpatialObject *spatial_object;
    int32_t position_x;
    int32_t position_y;
    int32_t position_z;
    int32_t angle_x;
    int32_t angle_y;
    int32_t angle_z;
    int32_t movement_mode;
} FtAnimatedObjectTransform;


#endif /* FUNTRACKS_WORLD_H */
