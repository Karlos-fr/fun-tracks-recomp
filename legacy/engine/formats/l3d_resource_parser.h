#ifndef FUNTRACKS_L3D_RESOURCE_PARSER_H
#define FUNTRACKS_L3D_RESOURCE_PARSER_H

#include "base_types.h"
#include "reconstruction/absolute_symbols.h"

/*
 * Fichier .L3D : une suite de blocs (identifiant 16 bits, taille 32 bits en octets, bloc compris).
 * Bloc racine 0x1000, puis sections 0x3000 (matériaux), 0x4000 (maillages 0x4100 et lumières
 * 0x4200) et 0x5000 (instances 0x5100 : objet, position, angles).
 */
#define FT_L3D_CHUNK_ROOT 0x1000
#define FT_L3D_CHUNK_MATERIALS 0x3000
#define FT_L3D_CHUNK_MATERIAL 0x3100
#define FT_L3D_CHUNK_MATERIAL_ID 0x3110
#define FT_L3D_CHUNK_MATERIAL_TEXTURE_FILE 0x3130
#define FT_L3D_CHUNK_MATERIAL_SCALAR 0x3140
#define FT_L3D_CHUNK_MATERIAL_VECTOR 0x3150
#define FT_L3D_CHUNK_OBJECTS 0x4000
#define FT_L3D_CHUNK_MESH 0x4100
#define FT_L3D_CHUNK_MESH_ID 0x4110
#define FT_L3D_CHUNK_MESH_VERTICES 0x4120
#define FT_L3D_CHUNK_MESH_FACES 0x4140
#define FT_L3D_CHUNK_MESH_FACE_UVS 0x4150
#define FT_L3D_CHUNK_LIGHT 0x4200
#define FT_L3D_CHUNK_LIGHT_ID 0x4210
#define FT_L3D_CHUNK_LIGHT_INTENSITY 0x4220
#define FT_L3D_CHUNK_LIGHT_RANGE 0x4230
#define FT_L3D_CHUNK_INSTANCES 0x5000
#define FT_L3D_CHUNK_INSTANCE 0x5100
#define FT_L3D_CHUNK_INSTANCE_OBJECT 0x5110
#define FT_L3D_CHUNK_INSTANCE_POSITION 0x5120
#define FT_L3D_CHUNK_INSTANCE_ANGLES 0x5130
#define FT_L3D_CHUNK_NAME 0x8001
#define FT_L3D_CHUNK_COLOR 0x8002

/** Indices des tableaux de résultats (FtL3dResultArrays) remplis par le parseur. */
#define FT_L3D_RESULT_INSTANCES 2       /**< Lookups des instances (bloc 0x5100). */
#define FT_L3D_RESULT_OBJECTS 3         /**< Ressources des maillages et lumières. */

#pragma pack(push, 4)
/**
 * Un matériau lu dans la section 0x3000, 36 octets ; la liste (g_l3d_named_record_list_head)
 * survit au parseur : elle relie un identifiant de matériau à sa texture.
 */
typedef struct FtL3dMaterial {
    FtAddress32 name;               /**< Nom (bloc 0x8001), alloué. */
    long id;                        /**< Identifiant (bloc 0x3110) ; remis à 0 au début de chaque fichier. */
    long texture_index;             /**< Ressource de texture chargée, 0 si aucune. */
    float scalar_3140;              /**< Valeur du bloc 0x3140 (1.0 par défaut), recopiée dans la texture. */
    float vector_3150[4];           /**< Valeurs du bloc 0x3150 (0 par défaut), recopiées dans la texture. */
    FtAddress32 next;               /**< +0x20 : matériau suivant. */
} FtL3dMaterial;

/** Un maillage ou une lumière lu dans la section 0x4000 : identifiant et ressource créée. */
typedef struct FtL3dObjectNode {
    long id;                        /**< Identifiant du fichier (blocs 0x4110 ou 0x4210). */
    FtAddress32 resource;           /**< Ressource du rendu créée pour cet objet. */
    FtAddress32 next;               /**< Objet suivant ; liste libérée en fin de fichier. */
} FtL3dObjectNode;

/** Une face triangulaire d'un maillage : nombre de sommets (toujours 3) et leurs indices. */
typedef struct FtL3dFace {
    long vertex_count;
    long vertices[3];
} FtL3dFace;

/** Coordonnées de texture des trois sommets d'une face. */
typedef struct FtL3dFaceUvs {
    float uv[3][2];
} FtL3dFaceUvs;

/**
 * Charge utile d'un maillage telle que le parseur la remplit : vue de
 * FtResourceRecordVariant1SizedPayload (renderer/resource_memory.h).
 */
typedef struct FtL3dMeshPayload {
    long vertex_count;
    FtAddress32 vertices;           /**< float[3] par sommet. */
    unsigned char transient_08[4];
    long face_count;
    FtAddress32 faces;              /**< FtL3dFace par face. */
    FtAddress32 face_uvs;           /**< FtL3dFaceUvs par face. */
    unsigned char transient_18[4];
    FtAddress32 face_textures;      /**< Index de texture par face. */
} FtL3dMeshPayload;

/**
 * Charge utile d'une lumière telle que le parseur la remplit : vue de
 * FtResourceRecordVariant3Payload (renderer/resource_memory.h).
 */
typedef struct FtL3dLightPayload {
    long header_word;               /**< Non écrit par le parseur. */
    long color[3];                  /**< Rouge, vert, bleu : bloc 0x8002 (0 à 1) multiplié par 255. */
    unsigned char unused_10[4];
    float range_start;              /**< Bloc 0x4230 ; FLT_MAX par défaut. */
    float range_end;
    float intensity;                /**< Bloc 0x4220. */
} FtL3dLightPayload;

/** Enregistrement de ressource du rendu (60 octets, voir resource_memory.h). */
typedef struct FtL3dResourceRecord {
    FtAddress32 name;
    unsigned long fields_04_to_30[12];
    long kind;                      /**< +0x34 : 1 maillage, 3 lumière. */
    FtAddress32 payload;            /**< +0x38 */
} FtL3dResourceRecord;

/** Un enregistrement d'instance du rendu (FtResourceLookupRecord, 44 octets). */
typedef struct FtL3dInstanceRecord {
    double position[3];             /**< Bloc 0x5120. */
    long angles[3];                 /**< Bloc 0x5130 : angles convertis en entiers. */
    long resource;                  /**< +0x24 : ressource de l'objet du bloc 0x5110. */
    unsigned long copied_word;      /**< Recopié par la lecture du lookup, non écrit par le parseur. */
} FtL3dInstanceRecord;
#pragma pack(pop)

/** Les cinq tableaux extensibles produits (FtFiveAllocationRecord) et leurs tailles. */
typedef struct FtL3dResultArrays {
    FtAddress32 arrays[5];
} FtL3dResultArrays;
typedef struct FtL3dResultCounts {
    long counts[5];
} FtL3dResultCounts;

unsigned long *ft_l3d_parse_l3d_resource_file(
    unsigned long *arrays_out,
    FtAddress32 stream_cursor,
    FtAddress32 texture_path_prefix,
    FtAddress32 position_offset,
    FtAddress32 angle_offset);
void ft_l3d_release_named_record_list(void);
void ft_l3d_parse_l3d_resource_chunk_stream(void);

/** Un bloc ouvert : début, taille et bloc englobé (pile des blocs en cours de lecture). */
typedef struct FtResourceChunkScope {
    FtAddress32 start;
    unsigned long size;
    FtAddress32 next;
} FtResourceChunkScope;

/** Pile des blocs ouverts (le plus profond en dernier). Origine : 0x00525BEC. */
extern FtAddress32 g_l3d_chunk_scope_head;
extern FtAddress32 g_resource_chunk_cursor;

unsigned short ft_l3d_begin_next_resource_chunk(void);
void ft_l3d_end_current_resource_chunk(void);
long ft_l3d_current_resource_chunk_has_remaining_data(void);
unsigned short ft_l3d_read_next_resource_chunk_word(void);
unsigned long ft_l3d_read_next_resource_chunk_dword(void);
float ft_l3d_read_next_resource_chunk_float(void);

#endif
