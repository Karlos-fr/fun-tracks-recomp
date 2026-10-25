/* Audit 2026-10-17: reconstructed bodies 0x004682A0-0x00468C7C inclusive; 1 physical run(s).
 * Original object boundary remains unproven; see reconstruction/reports/UNIT_AUDIT.md. */
/**
 * @file l3d_resource_parser.c
 * @brief Lecture des fichiers .L3D : matériaux, maillages, lumières et instances.
 *
 * Origine : FUN_WIN.EXE 0x004682A0-0x00468D9F.
 */
#include "formats/l3d_resource_parser.h"
#include <stdlib.h>
#include <string.h>

/* Zones de travail du parseur ; leurs tailles d'origine dépassent l'enregistrement utile, le reste
 * n'a pas de lecteur connu. */
typedef struct FtL3dInstanceScratch {
    FtL3dInstanceRecord record;
    unsigned char unused_tail[100];
} FtL3dInstanceScratch;
typedef struct FtL3dResultArraysBlock {
    FtL3dResultArrays arrays;
    unsigned char unused_tail[2484];
} FtL3dResultArraysBlock;
typedef struct FtL3dResultCountsBlock {
    FtL3dResultCounts counts;
    unsigned char unused_tail[20];
} FtL3dResultCountsBlock;
typedef struct FtL3dLightScratch {
    FtL3dResourceRecord record;
    unsigned char unused_tail[24];
} FtL3dLightScratch;
typedef struct FtL3dMeshScratch {
    FtL3dResourceRecord record;
    unsigned char unused_tail[1272];
} FtL3dMeshScratch;

/** Plus grand float : bornes de portée d'une lumière avant le bloc 0x4230. */
#define FT_L3D_FLOAT_MAX 3.40282347e+38f
/** Composante de couleur : de 0..1 dans le fichier à 0..255. */
#define FT_L3D_COLOR_SCALE 255.0f

/* Origine : 0x004BAF0C g_FtNamedRecordListHead. */
/** Liste des matériaux lus (FtL3dMaterial), conservée d'un fichier à l'autre. */
FtAddress32 g_l3d_named_record_list_head = 0;

/* Origine : 0x004BAF10 g_FtObservedPointer_004BAF10. */
/** Adresse du dernier lien de la liste des matériaux, où accrocher le suivant. */
FtAddress32 g_l3d_material_list_tail =
    (FtAddress32)(uintptr_t)&g_l3d_named_record_list_head;

/* Origine : 0x00520450 g_FtObservedAbsoluteData_00520450. */
/** Instance en cours de lecture (bloc 0x5100). */
FtL3dInstanceScratch g_l3d_instance_scratch;

/* Origine : 0x005204E0 g_FtObservedAbsoluteData_005204E0. */
/** Les cinq tableaux de résultats (allocations), rendus à l'appelant. */
FtL3dResultArraysBlock g_l3d_result_arrays;

/* Origine : 0x0052556C g_FtObservedAbsoluteData_0052556C. */
/** Liste des maillages et lumières du fichier (FtL3dObjectNode). */
FtAddress32 g_l3d_object_list_head;

/* Origine : 0x005255A0 g_FtObservedAbsoluteData_005255A0. */
/** Nombre d'éléments de chacun des cinq tableaux de résultats. */
FtL3dResultCountsBlock g_l3d_result_counts;

/* Origine : 0x005255C8 g_FtObservedAbsoluteData_005255C8. */
/** Adresse du dernier lien de la liste des objets. */
FtAddress32 g_l3d_object_list_tail;

/* Origine : 0x0052560C g_FtResourceChunkCursor. */
FtAddress32 g_resource_chunk_cursor;

/* Origine : 0x00525640 g_FtObservedResourceRecord_00525640. */
/** Enregistrement de lumière en cours de lecture (bloc 0x4200). */
FtL3dLightScratch g_l3d_light_scratch;

/* Origine : 0x00525694 g_FtObservedAbsoluteData_00525694. */
/** Préfixe de chemin des fichiers de texture des matériaux. */
FtAddress32 g_l3d_texture_path_prefix;

/* Origine : 0x005256B8 g_FtObservedResourceRecord_005256B8. */
/** Enregistrement de maillage en cours de lecture (bloc 0x4100), capacité 100 000 éléments. */
FtL3dMeshScratch g_l3d_mesh_scratch;

/* Origine : 0x00525BF0 g_FtObservedAbsoluteData_00525BF0. */
/** 1 si l'appelant n'a pas donné de décalages : la section des instances est sautée. */
long g_l3d_is_instance_section_skipped;

extern void ft_render_initialize_resource_record_by_variant(void *record, int variant);
extern void ft_render_release_resource_record_payload_allocations(void *record);
extern void ft_render_append_dword_to_growable_array(
    FtAddress32 *array_address,
    int32_t *count,
    uint32_t value);

/* Origine : 0x004682A0 ParseL3dResourceFile. */
/*
 * Prépare le parseur, lit le flux de blocs, libère les zones de travail, puis copie les cinq
 * tableaux de résultats (terminés par 0) chez l'appelant.
 *
 * arrays_out : destination des cinq adresses de tableaux (FtFiveAllocationRecord).
 * stream_cursor : début du fichier en mémoire.
 * texture_path_prefix : préfixe de chemin des textures.
 * position_offset, angle_offset : décalages appliqués ensuite aux instances ; si l'un manque,
 * la section des instances est sautée.
 * Renvoie arrays_out.
 */
unsigned long *ft_l3d_parse_l3d_resource_file(
    unsigned long *arrays_out,
    FtAddress32 stream_cursor,
    FtAddress32 texture_path_prefix,
    FtAddress32 position_offset,
    FtAddress32 angle_offset)
{
    FtL3dMaterial *material;
    FtL3dObjectNode *object;
    FtAddress32 next_material;

    g_l3d_is_instance_section_skipped = 0;
    g_l3d_result_arrays.arrays.arrays[0] = 0;
    g_l3d_result_arrays.arrays.arrays[1] = 0;
    g_l3d_result_arrays.arrays.arrays[2] = 0;
    g_l3d_result_arrays.arrays.arrays[3] = 0;
    g_l3d_result_arrays.arrays.arrays[4] = 0;
    g_l3d_result_counts.counts.counts[0] = 0;
    g_l3d_result_counts.counts.counts[1] = 0;
    g_l3d_result_counts.counts.counts[2] = 0;
    g_l3d_result_counts.counts.counts[3] = 0;
    g_l3d_result_counts.counts.counts[4] = 0;

    g_resource_chunk_cursor = stream_cursor;
    g_l3d_texture_path_prefix = texture_path_prefix;

    if (position_offset == 0 || angle_offset == 0) {
        g_l3d_is_instance_section_skipped = 1;
    }

    g_l3d_object_list_head = 0;
    g_l3d_object_list_tail = (FtAddress32)(uintptr_t)&g_l3d_object_list_head;

    /* Les identifiants de matériau ne valent que pour un fichier. */
    next_material = g_l3d_named_record_list_head;
    while (next_material != 0) {
        material = (FtL3dMaterial *)(uintptr_t)next_material;
        material->id = 0;
        next_material = material->next;
    }

    ft_render_initialize_resource_record_by_variant(&g_l3d_mesh_scratch.record, 7);
    ft_render_initialize_resource_record_by_variant(&g_l3d_light_scratch.record, 2);

    ft_l3d_parse_l3d_resource_chunk_stream();

    ft_render_release_resource_record_payload_allocations(&g_l3d_light_scratch.record);
    ft_render_release_resource_record_payload_allocations(&g_l3d_mesh_scratch.record);

    ft_render_append_dword_to_growable_array(
        &g_l3d_result_arrays.arrays.arrays[1], &g_l3d_result_counts.counts.counts[1], 0);
    ft_render_append_dword_to_growable_array(
        &g_l3d_result_arrays.arrays.arrays[4], &g_l3d_result_counts.counts.counts[4], 0);
    ft_render_append_dword_to_growable_array(
        &g_l3d_result_arrays.arrays.arrays[3], &g_l3d_result_counts.counts.counts[3], 0);
    ft_render_append_dword_to_growable_array(
        &g_l3d_result_arrays.arrays.arrays[2], &g_l3d_result_counts.counts.counts[2], 0);

    object = (FtL3dObjectNode *)(uintptr_t)g_l3d_object_list_head;
    while (object != 0) {
        FtL3dObjectNode *next;

        next = (FtL3dObjectNode *)(uintptr_t)object->next;
        free(object);
        object = next;
    }

    return (unsigned long *)memcpy(arrays_out, &g_l3d_result_arrays.arrays, sizeof(FtL3dResultArrays));
}



/* Origine : 0x00468400 ReleaseNamedRecordList. */
/* Libère la liste des matériaux et leurs noms. */
void ft_l3d_release_named_record_list(void)
{
    FtL3dMaterial *material;

    material = (FtL3dMaterial *)(uintptr_t)g_l3d_named_record_list_head;
    while (material != 0) {
        FtL3dMaterial *next;

        if (material->name != 0u) {
            free((void *)(uintptr_t)material->name);
        }
        next = (FtL3dMaterial *)(uintptr_t)material->next;
        free(material);
        material = next;
    }
}

extern unsigned short ft_l3d_begin_next_resource_chunk(void);
extern void ft_l3d_end_current_resource_chunk(void);
extern long ft_l3d_current_resource_chunk_has_remaining_data(void);
extern unsigned long ft_l3d_read_next_resource_chunk_dword(void);
extern float ft_l3d_read_next_resource_chunk_float(void);
extern void ft_render_get_resource_lookup_record_by_index(
    FtL3dInstanceRecord *destination,
    int32_t index);
extern long ft_render_update_resource_lookup_record_slot(
    FtL3dInstanceRecord *record,
    long index);
extern FtAddress32 ft_render_store_renderer_resource_record(
    FtAddress32 source_address,
    int32_t slot);
extern void ft_render_copy_resource_record_deep_by_index(void *destination, long index);
extern long ft_render_store_or_remove_resource_record_by_index(void *source, long index);
extern int32_t ft_render_load_and_register_indexed_texture_resource(
    const char *file_name,
    const char *path_prefix,
    FtAddress32 *array_allocations,
    int32_t *array_counts);

/* Le curseur du bloc vu comme la chaîne courante. */
#define FT_CHUNK_STRING_CURSOR (*(char **)(void *)&g_resource_chunk_cursor)

/* Origine : 0x00468430 ParseL3dResourceChunkStream. */
/*
 * Lit le bloc racine 0x1000 et ses sections 0x3000 (matériaux), 0x4000 (maillages et lumières)
 * et 0x5000 (instances), et crée les ressources du rendu correspondantes.
 */
void ft_l3d_parse_l3d_resource_chunk_stream(void)
{
    FtL3dObjectNode *mesh_node;
    FtAddress32 resolved_texture;
    long face_index;
    FtL3dObjectNode *light_node;
    int token;
    FtL3dObjectNode *object_node;
    char *material_file_name;
    FtAddress32 *next_link;
    FtL3dMaterial *known_material;
    long *face_count;
    FtL3dLightPayload *light;
    FtAddress32 created_record;
    FtAddress32 current_string;
    char *cursor_string;
    long index;
    FtL3dMeshPayload *mesh;
    FtL3dFace *faces;
    FtL3dFaceUvs *face_uvs;
    float *vertices;
    float *range_start;
    long texture_record[20];
    FtL3dMaterial *material;

    token = (unsigned short)ft_l3d_begin_next_resource_chunk();
    if (token != FT_L3D_CHUNK_ROOT) {
        goto final_consume;
    }
    if (ft_l3d_current_resource_chunk_has_remaining_data() == 0) {
        goto final_consume;
    }

    do {
        token = (unsigned short)ft_l3d_begin_next_resource_chunk();
        switch (token) {
        case FT_L3D_CHUNK_INSTANCES:
            if (g_l3d_is_instance_section_skipped == 1) {
                break;
            }
            if (ft_l3d_current_resource_chunk_has_remaining_data() == 0) {
                break;
            }

            do {
                if (ft_l3d_begin_next_resource_chunk() != FT_L3D_CHUNK_INSTANCE) {
                    goto end_instance;
                }

                ft_render_get_resource_lookup_record_by_index(&g_l3d_instance_scratch.record, 0);
                g_l3d_instance_scratch.record.resource = 0;
                g_l3d_instance_scratch.record.position[0] = 0.0;
                g_l3d_instance_scratch.record.position[1] = 0.0;
                g_l3d_instance_scratch.record.position[2] = 0.0;
                g_l3d_instance_scratch.record.angles[0] = 0;
                g_l3d_instance_scratch.record.angles[1] = 0;
                g_l3d_instance_scratch.record.angles[2] = 0;

                while (ft_l3d_current_resource_chunk_has_remaining_data()) {
                    switch ((unsigned short)ft_l3d_begin_next_resource_chunk()) {
                    case FT_L3D_CHUNK_INSTANCE_OBJECT:
                        token = ft_l3d_read_next_resource_chunk_dword();
                        object_node = (FtL3dObjectNode *)(uintptr_t)g_l3d_object_list_head;
                        if (object_node != 0) {
                            while (object_node->id != (long)token) {
                                object_node = (FtL3dObjectNode *)(uintptr_t)object_node->next;
                                if (object_node == 0) {
                                    goto end_instance_field;
                                }
                            }
                            g_l3d_instance_scratch.record.resource = (long)object_node->resource;
                        }
                        break;
                    case FT_L3D_CHUNK_INSTANCE_POSITION:
                        g_l3d_instance_scratch.record.position[0] = (double)ft_l3d_read_next_resource_chunk_float();
                        g_l3d_instance_scratch.record.position[1] = (double)ft_l3d_read_next_resource_chunk_float();
                        g_l3d_instance_scratch.record.position[2] = (double)ft_l3d_read_next_resource_chunk_float();
                        break;
                    case FT_L3D_CHUNK_INSTANCE_ANGLES:
                        g_l3d_instance_scratch.record.angles[0] = (long)ft_l3d_read_next_resource_chunk_float();
                        g_l3d_instance_scratch.record.angles[1] = (long)ft_l3d_read_next_resource_chunk_float();
                        g_l3d_instance_scratch.record.angles[2] = (long)ft_l3d_read_next_resource_chunk_float();
                        break;
                    }
                end_instance_field:
                    ft_l3d_end_current_resource_chunk();
                }

                token = (unsigned long)ft_render_update_resource_lookup_record_slot(&g_l3d_instance_scratch.record, 0);
                if (token != 0) {
                    ft_render_append_dword_to_growable_array(
                        &g_l3d_result_arrays.arrays.arrays[FT_L3D_RESULT_INSTANCES],
                        &g_l3d_result_counts.counts.counts[FT_L3D_RESULT_INSTANCES],
                        token);
                }
            end_instance:
                ft_l3d_end_current_resource_chunk();
            } while (ft_l3d_current_resource_chunk_has_remaining_data());
            break;
        case FT_L3D_CHUNK_MATERIALS:
            if (ft_l3d_current_resource_chunk_has_remaining_data() == 0) {
                break;
            }
            do {
                if (ft_l3d_begin_next_resource_chunk() != FT_L3D_CHUNK_MATERIAL) {
                    goto end_material;
                }

                material = (FtL3dMaterial *)calloc(sizeof(FtL3dMaterial), 1u);
                material->name = 0;
                material->id = 0;
                material->texture_index = 0;
                material->next = 0;
                material->scalar_3140 = 1.0f;
                material->vector_3150[0] = 0.0f;
                material->vector_3150[1] = 0.0f;
                material->vector_3150[2] = 0.0f;
                material->vector_3150[3] = 0.0f;
                material_file_name = 0;

                while (ft_l3d_current_resource_chunk_has_remaining_data()) {
                    switch ((unsigned short)ft_l3d_begin_next_resource_chunk()) {
                    case FT_L3D_CHUNK_MATERIAL_ID:
                        material->id = (long)ft_l3d_read_next_resource_chunk_dword();
                        break;
                    case FT_L3D_CHUNK_MATERIAL_TEXTURE_FILE:
                        /* Le nom de fichier reste dans le flux ; son extension devient TGA. */
                        current_string = (FtAddress32)(uintptr_t)FT_CHUNK_STRING_CURSOR;
                        material_file_name = (char *)(uintptr_t)current_string;
                        cursor_string = (char *)(uintptr_t)current_string;
                        index = 0;
                        while (FT_CHUNK_STRING_CURSOR[index] != 0) {
                            ++index;
                        }
                        if (FT_CHUNK_STRING_CURSOR[index] != '.') {
                            while (index > 0) {
                                --index;
                                if (FT_CHUNK_STRING_CURSOR[index] == '.') {
                                    break;
                                }
                            }
                        }
                        if (index != 0) {
                            cursor_string = FT_CHUNK_STRING_CURSOR + index;
                            cursor_string[1] = 'T';
                            cursor_string[2] = 'G';
                            cursor_string[3] = 'A';
                        }
                        break;
                    case FT_L3D_CHUNK_MATERIAL_SCALAR:
                        material->scalar_3140 = ft_l3d_read_next_resource_chunk_float();
                        break;
                    case FT_L3D_CHUNK_MATERIAL_VECTOR:
                        material->vector_3150[0] = ft_l3d_read_next_resource_chunk_float();
                        material->vector_3150[1] = ft_l3d_read_next_resource_chunk_float();
                        material->vector_3150[2] = ft_l3d_read_next_resource_chunk_float();
                        material->vector_3150[3] = ft_l3d_read_next_resource_chunk_float();
                        break;
                    case FT_L3D_CHUNK_NAME:
                        index = 0;
                        if (FT_CHUNK_STRING_CURSOR[0] != 0) {
                            do {
                                ++index;
                            } while (FT_CHUNK_STRING_CURSOR[index] != 0);
                        }
                        material->name = (FtAddress32)(uintptr_t)calloc(
                            (unsigned long)(index + 1), 1u);
                        index = 0;
                        if (FT_CHUNK_STRING_CURSOR[0] != 0) {
                            do {
                                ((char *)(uintptr_t)material->name)[index] = FT_CHUNK_STRING_CURSOR[index];
                                ++index;
                            } while (FT_CHUNK_STRING_CURSOR[index] != 0);
                        }
                        ((char *)(uintptr_t)material->name)[index] = 0;
                        break;
                    }
                    ft_l3d_end_current_resource_chunk();
                }

                /* Un matériau déjà connu par son nom reçoit le nouvel identifiant ; le nouveau
                 * est alors abandonné. */
                known_material = (FtL3dMaterial *)(uintptr_t)g_l3d_named_record_list_head;
                if (known_material != 0) {
                    do {
                        if (strcmp((const char *)(uintptr_t)known_material->name,
                                   (const char *)(uintptr_t)material->name) == 0) {
                            known_material->id = material->id;
                            break;
                        }
                        known_material = (FtL3dMaterial *)(uintptr_t)known_material->next;
                    } while (known_material != 0);
                }
                if (known_material == 0 && material_file_name != 0) {
                    material->texture_index = ft_render_load_and_register_indexed_texture_resource(
                        material_file_name,
                        (const char *)(uintptr_t)g_l3d_texture_path_prefix,
                        g_l3d_result_arrays.arrays.arrays,
                        g_l3d_result_counts.counts.counts);
                    if (material->texture_index != 0) {
                        ft_render_copy_resource_record_deep_by_index(texture_record, material->texture_index);
                        texture_record[3] = *(long *)(void *)&material->scalar_3140;
                        texture_record[4] = *(long *)(void *)&material->vector_3150[0];
                        texture_record[5] = *(long *)(void *)&material->vector_3150[1];
                        texture_record[6] = *(long *)(void *)&material->vector_3150[2];
                        texture_record[7] = *(long *)(void *)&material->vector_3150[3];
                        ft_render_store_or_remove_resource_record_by_index(texture_record, material->texture_index);
                    }
                }
                if (material->texture_index != 0) {
                    *(FtAddress32 *)(uintptr_t)g_l3d_material_list_tail = (FtAddress32)(uintptr_t)material;
                    g_l3d_material_list_tail = (FtAddress32)(uintptr_t)&material->next;
                } else {
                    if (material->name != 0) {
                        free((void *)(uintptr_t)material->name);
                    }
                    free(material);
                }
            end_material:
                ft_l3d_end_current_resource_chunk();
            } while (ft_l3d_current_resource_chunk_has_remaining_data());
            break;
        case FT_L3D_CHUNK_OBJECTS:
            if (ft_l3d_current_resource_chunk_has_remaining_data() == 0) {
                break;
            }

            do {
                switch ((unsigned short)ft_l3d_begin_next_resource_chunk()) {
                case FT_L3D_CHUNK_MESH:
                    mesh_node = (FtL3dObjectNode *)calloc(sizeof(FtL3dObjectNode), 1u);
                    next_link = &mesh_node->next;
                    mesh_node->id = 0;
                    mesh_node->resource = 0;
                    mesh_node->next = 0;
                    mesh = (FtL3dMeshPayload *)(uintptr_t)g_l3d_mesh_scratch.record.payload;
                    face_count = &mesh->face_count;
                    g_l3d_mesh_scratch.record.fields_04_to_30[0] = 0;
                    g_l3d_mesh_scratch.record.fields_04_to_30[1] = 0;
                    *face_count = 0;
                    mesh->vertex_count = 0;

                    while (ft_l3d_current_resource_chunk_has_remaining_data()) {
                        switch ((unsigned short)ft_l3d_begin_next_resource_chunk()) {
                        case FT_L3D_CHUNK_MESH_ID:
                            token = ft_l3d_read_next_resource_chunk_dword();
                            mesh_node->id = token;
                            break;

                        case FT_L3D_CHUNK_MESH_VERTICES:
                            index = 0;
                            mesh->vertex_count = (long)ft_l3d_read_next_resource_chunk_dword();
                            if (mesh->vertex_count > 0) {
                                vertices = (float *)(uintptr_t)mesh->vertices;
                                do {
                                    vertices[index * 3 + 0] = ft_l3d_read_next_resource_chunk_float();
                                    vertices[index * 3 + 1] = ft_l3d_read_next_resource_chunk_float();
                                    vertices[index * 3 + 2] = ft_l3d_read_next_resource_chunk_float();
                                    ++index;
                                } while (mesh->vertex_count > index);
                            }
                            break;

                        case FT_L3D_CHUNK_MESH_FACES:
                            *face_count = (long)ft_l3d_read_next_resource_chunk_dword();
                            /* Un identifiant de matériau inconnu garde la texture de la face précédente. */
                            resolved_texture = 0;
                            face_index = 0;
                            if (*face_count > 0) {
                                faces = (FtL3dFace *)(uintptr_t)mesh->faces;
                                do {
                                    token = ft_l3d_read_next_resource_chunk_dword();
                                    if (token != 0) {
                                        known_material = (FtL3dMaterial *)(uintptr_t)g_l3d_named_record_list_head;
                                        if (known_material != 0) {
                                            while (known_material->id != (long)token) {
                                                known_material = (FtL3dMaterial *)(uintptr_t)known_material->next;
                                                if (known_material == 0) {
                                                    goto store_face;
                                                }
                                            }
                                            resolved_texture = (FtAddress32)known_material->texture_index;
                                        }
                                    }
                                store_face:
                                    ((FtAddress32 *)(uintptr_t)mesh->face_textures)[face_index] = resolved_texture;
                                    faces[face_index].vertex_count = 3;
                                    faces[face_index].vertices[0] = (long)ft_l3d_read_next_resource_chunk_dword();
                                    faces[face_index].vertices[1] = (long)ft_l3d_read_next_resource_chunk_dword();
                                    faces[face_index].vertices[2] = (long)ft_l3d_read_next_resource_chunk_dword();
                                    ++face_index;
                                } while (*face_count > face_index);
                            }
                            break;

                        case FT_L3D_CHUNK_MESH_FACE_UVS:
                            face_index = 0;
                            if (*face_count > 0) {
                                face_uvs = (FtL3dFaceUvs *)(uintptr_t)mesh->face_uvs;
                                do {
                                    face_uvs[face_index].uv[0][0] = ft_l3d_read_next_resource_chunk_float();
                                    face_uvs[face_index].uv[0][1] = ft_l3d_read_next_resource_chunk_float();
                                    face_uvs[face_index].uv[1][0] = ft_l3d_read_next_resource_chunk_float();
                                    face_uvs[face_index].uv[1][1] = ft_l3d_read_next_resource_chunk_float();
                                    face_uvs[face_index].uv[2][0] = ft_l3d_read_next_resource_chunk_float();
                                    face_uvs[face_index].uv[2][1] = ft_l3d_read_next_resource_chunk_float();
                                    ++face_index;
                                } while (*face_count > face_index);
                            }
                            break;
                        }

                        ft_l3d_end_current_resource_chunk();
                    }

                    created_record = ft_render_store_renderer_resource_record(
                        (FtAddress32)(uintptr_t)&g_l3d_mesh_scratch.record, 0);
                    mesh_node->resource = created_record;
                    if (mesh_node->resource != 0) {
                        ft_render_append_dword_to_growable_array(
                            &g_l3d_result_arrays.arrays.arrays[FT_L3D_RESULT_OBJECTS],
                            &g_l3d_result_counts.counts.counts[FT_L3D_RESULT_OBJECTS],
                            mesh_node->resource);
                        *(FtAddress32 *)(uintptr_t)g_l3d_object_list_tail = (FtAddress32)(uintptr_t)mesh_node;
                        g_l3d_object_list_tail = (FtAddress32)(uintptr_t)next_link;
                        break;
                    }
                    free(mesh_node);
                    break;

                case FT_L3D_CHUNK_LIGHT:
                    light_node = (FtL3dObjectNode *)calloc(sizeof(FtL3dObjectNode), 1u);
                    light_node->id = 0;
                    light_node->resource = 0;
                    light_node->next = 0;
                    light = (FtL3dLightPayload *)(uintptr_t)g_l3d_light_scratch.record.payload;
                    range_start = &light->range_start;
                    *range_start = FT_L3D_FLOAT_MAX;
                    light->range_end = FT_L3D_FLOAT_MAX;

                    while (ft_l3d_current_resource_chunk_has_remaining_data()) {
                        switch ((unsigned short)ft_l3d_begin_next_resource_chunk()) {
                        case FT_L3D_CHUNK_LIGHT_ID:
                            light_node->id = (long)ft_l3d_read_next_resource_chunk_dword();
                            break;
                        case FT_L3D_CHUNK_LIGHT_INTENSITY:
                            light->intensity = ft_l3d_read_next_resource_chunk_float();
                            break;
                        case FT_L3D_CHUNK_LIGHT_RANGE:
                            *range_start = ft_l3d_read_next_resource_chunk_float();
                            light->range_end = ft_l3d_read_next_resource_chunk_float();
                            break;
                        case FT_L3D_CHUNK_COLOR:
                            light->color[0] = (long)(ft_l3d_read_next_resource_chunk_float() * FT_L3D_COLOR_SCALE);
                            light->color[1] = (long)(ft_l3d_read_next_resource_chunk_float() * FT_L3D_COLOR_SCALE);
                            light->color[2] = (long)(ft_l3d_read_next_resource_chunk_float() * FT_L3D_COLOR_SCALE);
                            break;
                        }
                        ft_l3d_end_current_resource_chunk();
                    }

                    light_node->resource = ft_render_store_renderer_resource_record(
                        (FtAddress32)(uintptr_t)&g_l3d_light_scratch.record, 0);
                    if (light_node->resource != 0) {
                        ft_render_append_dword_to_growable_array(
                            &g_l3d_result_arrays.arrays.arrays[FT_L3D_RESULT_OBJECTS],
                            &g_l3d_result_counts.counts.counts[FT_L3D_RESULT_OBJECTS],
                            light_node->resource);
                        *(FtAddress32 *)(uintptr_t)g_l3d_object_list_tail = (FtAddress32)(uintptr_t)light_node;
                        g_l3d_object_list_tail = (FtAddress32)(uintptr_t)&light_node->next;
                        goto end_object;
                    }
                    free(light_node);
                    break;
                }
            end_object:
                ft_l3d_end_current_resource_chunk();
            } while (ft_l3d_current_resource_chunk_has_remaining_data());
            break;
        default:
            break;
        }
        ft_l3d_end_current_resource_chunk();
    } while (ft_l3d_current_resource_chunk_has_remaining_data());
final_consume:
    ft_l3d_end_current_resource_chunk();
}

/* Pile des blocs ouverts et lecteurs du flux (0x00468C80-0x00468D9F), du même fichier d'origine :
 * seul le parseur les appelle. */

/* Origine : 0x00468C80 BeginNextResourceChunk. */
/* Ouvre le bloc suivant (empilé au fond de la pile) et renvoie son identifiant. */
unsigned short ft_l3d_begin_next_resource_chunk(void)
{
    FtAddress32 *slot;
    FtResourceChunkScope *scope;
    unsigned long chunk_size;
    unsigned short chunk_id;

    slot = &g_l3d_chunk_scope_head;
    if (*slot != 0) {
        do {
            scope = (FtResourceChunkScope *)(uintptr_t)*slot;
            slot = &scope->next;
        } while (*slot != 0);
    }

    *slot = (FtAddress32)(uintptr_t)calloc(sizeof(FtResourceChunkScope), 1);
    scope = (FtResourceChunkScope *)(uintptr_t)*slot;
    scope->start = g_resource_chunk_cursor;
    scope = (FtResourceChunkScope *)(uintptr_t)*slot;
    scope->next = 0;
    chunk_id = ft_l3d_read_next_resource_chunk_word();
    chunk_size = ft_l3d_read_next_resource_chunk_dword();
    scope = (FtResourceChunkScope *)(uintptr_t)*slot;
    scope->size = chunk_size;
    return chunk_id;
}

/* Origine : 0x00468CE0 EndCurrentResourceChunk. */
/* Ferme le bloc le plus profond : le curseur passe à sa fin. */
void ft_l3d_end_current_resource_chunk(void)
{
    FtAddress32 *slot;
    FtResourceChunkScope *scope;

    slot = &g_l3d_chunk_scope_head;
    if (*slot != 0) {
        scope = (FtResourceChunkScope *)(uintptr_t)*slot;
        if (scope->next != 0) {
            do {
                scope = (FtResourceChunkScope *)(uintptr_t)*slot;
                slot = &scope->next;
                scope = (FtResourceChunkScope *)(uintptr_t)*slot;
            } while (scope->next != 0);
        }

        scope = (FtResourceChunkScope *)(uintptr_t)*slot;
        g_resource_chunk_cursor = scope->start + scope->size;
        free((void *)(uintptr_t)*slot);
        *slot = 0;
    }
}

/* Origine : 0x00468D30 CurrentResourceChunkHasRemainingData. */
/* 1 si le curseur n'a pas atteint la fin du bloc le plus profond. */
long ft_l3d_current_resource_chunk_has_remaining_data(void)
{
    FtAddress32 *slot;
    FtResourceChunkScope *scope;

    slot = &g_l3d_chunk_scope_head;
    if (*slot == 0) {
        return 0;
    }

    while (((FtResourceChunkScope *)(uintptr_t)*slot)->next != 0) {
        scope = (FtResourceChunkScope *)(uintptr_t)*slot;
        slot = &scope->next;
    }

    scope = (FtResourceChunkScope *)(uintptr_t)*slot;
    return (unsigned char *)(uintptr_t)scope->start + scope->size >
        (unsigned char *)(uintptr_t)g_resource_chunk_cursor;
}

/* Origine : 0x00468D70 ReadNextResourceChunkWord. */
unsigned short ft_l3d_read_next_resource_chunk_word(void)
{
    unsigned short value;

    value = *(unsigned short *)(uintptr_t)g_resource_chunk_cursor;
    g_resource_chunk_cursor += 2;
    return value;
}

/* Origine : 0x00468D80 ReadNextResourceChunkDword. */
unsigned long ft_l3d_read_next_resource_chunk_dword(void)
{
    unsigned long value;

    value = *(unsigned long *)(uintptr_t)g_resource_chunk_cursor;
    g_resource_chunk_cursor += 4;
    return value;
}

/* Origine : 0x00468D90 ReadNextResourceChunkFloat. */
float ft_l3d_read_next_resource_chunk_float(void)
{
    float value;

    value = *(float *)(uintptr_t)g_resource_chunk_cursor;
    g_resource_chunk_cursor += 4;
    return value;
}

/* Origine : 0x00525BEC g_FtResourceChunkScopeHead525BEC. */
FtAddress32 g_l3d_chunk_scope_head;
