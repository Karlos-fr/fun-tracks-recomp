/**
 * @file level_mesh_processing.c
 * @brief Enregistrements tirés des maillages du circuit : création, choix, mise à jour et
 * libération (0x00401850-0x004022A2).
 */
#include <stdlib.h>
#include "render/world/world_scene.h"

#include "game/base_types.h"
#include "game/application/level_mesh_processing.h"
#include "render/ft_render_scene.h"

/** Face d'un maillage du décor (commande de 44 octets, genre 17 et plus) : coordonnées de texture
 *  des trois sommets et mot de page de texture. */
typedef struct FtLevelMeshEntry {
    unsigned int type_and_flags;
    unsigned int words_after_type[3];      /* non lus ici */
    int first_x;
    int first_y;
    int second_x;
    int second_y;
    int third_x;
    int third_y;
    unsigned int tag_and_flags;
} FtLevelMeshEntry;

/**
 * Animation de texture d'un maillage : une suite de positions (coordonnées et mot de page), et
 * pour chacune la liste des faces du décor qui la montrent (liste terminée par 0). À chaque
 * image, chaque liste passe à la position suivante.
 */
typedef struct FtNestedAllocationRecord {
    int allocation_count;                  /**< Nombre de positions. */
    unsigned int frame_slots[2];           /**< Position courante, puis précédente. */
    int *coordinate_pairs;                 /**< Coordonnées (x, y) de chaque position. */
    unsigned int *frame_values;            /**< Mot de page de chaque position. */
    FtLevelMeshEntry ***object_lists;      /**< Faces de chaque position. */
} FtNestedAllocationRecord;

/** Fin de la liste des objets du monde parcourue (g_world_spatial_free_list). */
#define FT_SPATIAL_LIST_END ((FtSpatialObject *)(intptr_t)-1)

#define FT_NESTED_RECORD_COUNT g_app_nested_allocation_record_count
#define FT_NESTED_RECORDS g_app_nested_allocation_record_table
#define FT_CURRENT_NESTED_RECORD FT_NESTED_RECORDS[FT_NESTED_RECORD_COUNT]

/* Origine : 0x0047C044 g_FtNestedAllocationRecordTable. */
FtNestedAllocationRecord **g_app_nested_allocation_record_table = 0;
/* Origine : 0x0047C048 g_FtNestedAllocationRecordCount. */
int g_app_nested_allocation_record_count = 0;

/* Libère toutes les animations et leurs listes. */
static void release_nested_allocation_records(void)
{
    int record_index;
    int allocation_index;
    FtNestedAllocationRecord *record;

    if (g_app_nested_allocation_record_count != 0 && g_app_nested_allocation_record_table != 0) {
        for (record_index = 0; record_index < g_app_nested_allocation_record_count; record_index++) {
            record = g_app_nested_allocation_record_table[record_index];
            for (allocation_index = 0; allocation_index < record->allocation_count; allocation_index++) {
                if (record->object_lists[allocation_index] != NULL) {
                    free(record->object_lists[allocation_index]);
                }
            }
            if (record->coordinate_pairs != 0) {
                free(record->coordinate_pairs);
            }
            if (record->frame_values != 0) {
                free(record->frame_values);
            }
            free(record);
        }
        free(g_app_nested_allocation_record_table);
        g_app_nested_allocation_record_table = NULL;
    }
    g_app_nested_allocation_record_count = 0;
}

/* Origine : 0x00401850 ReleaseNestedAllocationRecordTable. */
/** Libère la table des enregistrements des maillages du circuit. */
void ft_app_release_nested_allocation_record_table(void)
{
    release_nested_allocation_records();
}


/* Origine : 0x00401950 ReleaseSessionResourceCollection. */
/* Second passage de libération sur la table des enregistrements (même corps). */
void ft_app_release_session_resource_collection(void)
{
    release_nested_allocation_records();
}


/* Aides définies après les routines qui les appellent. */
int ft_app_initialize_nested_allocation_record_and_count_mesh_entries(
    unsigned int *mesh_record);
FtLevelMeshEntry **ft_app_collect_accepted_mesh_entries(
    FtLevelMeshEntry **output_cursor,
    unsigned int *mesh_record,
    unsigned int required_tag,
    unsigned int minimum_x,
    unsigned int minimum_y,
    unsigned int maximum_x,
    unsigned int maximum_y);
int32_t ft_app_advance_output_cursor_for_accepted_mesh_entries(
    int32_t accepted_count,
    unsigned int *mesh_record,
    unsigned int required_tag,
    unsigned int minimum_x,
    unsigned int minimum_y,
    unsigned int maximum_x,
    unsigned int maximum_y);
int ft_app_is_mesh_entry_accepted_by_bounds(
    unsigned int *mesh_entry, int required_tag,
    int minimum_x, int minimum_y, int maximum_x, int maximum_y);
int ft_app_is_tagged_point_within_bounds(
    int tag,
    int x,
    int y,
    int required_tag,
    int minimum_x,
    int minimum_y,
    int maximum_x,
    int maximum_y);

/**
 * @brief Dit si une position antérieure de l'enregistrement a le même mot de page et les mêmes coordonnées.
 * @param record Enregistrement du maillage.
 * @param entry_index Position examinée.
 * @return 1 si une position antérieure est identique, 0 sinon.
 */
static int is_duplicate_position(const FtNestedAllocationRecord *record, int entry_index)
{
    int previous_index;
    int duplicate = 0;

    for (previous_index = 0; previous_index < entry_index; previous_index++) {
        if (record->frame_values[previous_index] == record->frame_values[entry_index]
            && record->coordinate_pairs[previous_index * 2] == record->coordinate_pairs[entry_index * 2]
            && record->coordinate_pairs[previous_index * 2 + 1] == record->coordinate_pairs[entry_index * 2 + 1])
            duplicate = 1;
    }
    return duplicate;
}

/* Origine : 0x00401A50 BuildNestedAllocationRecordFromLevelMesh. */
/**
 * @brief Construit l'enregistrement d'un maillage du circuit : pour chaque position, la liste des faces
 *        des objets du mode demandé qui tombent dans sa case de 16384 unités, avec ses coordonnées et ses
 *        images (voir level_mesh_processing.h).
 */
void ft_app_build_nested_allocation_record_from_level_mesh(unsigned int *mesh_record,int mode)
{
    int32_t record_index;
    int entry_index;
    int previous_index;
    int entry_count;
    int entry_type;
    unsigned int mesh_word_index;
    FtNestedAllocationRecord **old_table;
    FtNestedAllocationRecord *record;
    FtLevelMeshEntry **output_cursor;
    FtSpatialObject *object;
    const FtLevelMeshEntry *entry;
    int32_t accepted_count;
    int x;
    int y;

    /* Agrandit la table des enregistrements d'une place et recopie les pointeurs précédents. */
    old_table = g_app_nested_allocation_record_table;
    g_app_nested_allocation_record_table = (FtNestedAllocationRecord **)malloc(
        ((unsigned int)g_app_nested_allocation_record_count + 1) * sizeof(FtNestedAllocationRecord *));
    for (record_index = 0; record_index < g_app_nested_allocation_record_count; ++record_index) {
        g_app_nested_allocation_record_table[record_index] = old_table[record_index];
    }

    FT_CURRENT_NESTED_RECORD = (FtNestedAllocationRecord *)malloc(sizeof(FtNestedAllocationRecord));
    if (old_table != NULL) free(old_table);

    entry_count = ft_app_initialize_nested_allocation_record_and_count_mesh_entries(mesh_record);
    record = FT_CURRENT_NESTED_RECORD;
    record->object_lists = (FtLevelMeshEntry ***)malloc((unsigned int)entry_count * sizeof(FtLevelMeshEntry **));
    record->coordinate_pairs = (int *)malloc((unsigned int)entry_count * 2 * sizeof(int));
    record->frame_values = (unsigned int *)malloc((unsigned int)entry_count * sizeof(unsigned int));
    record->allocation_count = 0;
    record->frame_slots[0] = 1;
    record->frame_slots[1] = 0;

    /* Recopie les coordonnées masquées et les repères des entrées retenues. */
    entry_count = (int)mesh_record[1];
    mesh_word_index = mesh_record[0] * 3 + 2;
    entry = (const FtLevelMeshEntry *)(mesh_record + mesh_word_index);
    for (entry_index = 0; entry_index < entry_count; ++entry_index, ++entry) {
        entry_type = entry->type_and_flags & 255;
        if (entry_type < 17 || entry_type == 20) break;
        record->coordinate_pairs[entry_index * 2] = entry->first_x & (int)0xFFFFC000u;
        record->coordinate_pairs[entry_index * 2 + 1] = entry->first_y & (int)0xFFFFC000u;
        record->frame_values[entry_index] = entry->tag_and_flags & 0xFFFF0000u;
        ++record->allocation_count;
    }

    if (record->allocation_count > 0) {
        for (entry_index = 0; entry_index < record->allocation_count; entry_index++) {
            x = record->coordinate_pairs[entry_index * 2];
            y = record->coordinate_pairs[entry_index * 2 + 1];
            /* Premier passage : compte les faces retenues, en sautant une position déjà vue. La liste
             * d'objets tient au plus 100 000 pointeurs et finit par -1. */
            accepted_count = 0;
            if (!is_duplicate_position(record, entry_index)) {
                for (previous_index = 0; previous_index < 100000; previous_index++) {
                    object = g_world_spatial_free_list[previous_index];
                    if (object == FT_SPATIAL_LIST_END) break;
                    if (object->mesh_04 && object->user_08 == mode)
                        accepted_count = ft_app_advance_output_cursor_for_accepted_mesh_entries(accepted_count,
                            (unsigned int *)object->mesh_04, record->frame_values[entry_index],
                            x, y, x + 16384, y + 16384);
                }
            }
            /* Place pour le zéro final, plus une place inutilisée, comme dans l'original. */
            record->object_lists[entry_index] =
                (FtLevelMeshEntry **)malloc(((unsigned int)accepted_count + 2) * sizeof(FtLevelMeshEntry *));
            /* Second pass: fill the list. */
            output_cursor = record->object_lists[entry_index];
            if (!is_duplicate_position(record, entry_index)) {
                for (previous_index = 0; previous_index < 100000; previous_index++) {
                    object = g_world_spatial_free_list[previous_index];
                    if (object == FT_SPATIAL_LIST_END) break;
                    if (object->mesh_04 && object->user_08 == mode)
                        output_cursor = ft_app_collect_accepted_mesh_entries(output_cursor,
                            (unsigned int *)object->mesh_04, record->frame_values[entry_index],
                            x, y, x + 16384, y + 16384);
                }
            }
            *output_cursor = 0;
        }
        /* L'enregistrement ne compte que s'il contient au moins une entrée. */
        ++g_app_nested_allocation_record_count;
    }
}


/* Origine : 0x00401E90 InitializeNestedAllocationRecordAndCountMeshEntries. */
/**
 * @brief Prépare l'enregistrement courant et compte ses entrées de maillage admissibles.
 * @param mesh_record Maillage du circuit.
 * @return Nombre d'entrées vues avant une entrée de fin.
 */
int ft_app_initialize_nested_allocation_record_and_count_mesh_entries(
    unsigned int *mesh_record)
{
    int entry_index;
    int entry_count;
    unsigned int mesh_word_index;
    const FtLevelMeshEntry *mesh_entry;
    int entry_type;
    FtNestedAllocationRecord *record = FT_CURRENT_NESTED_RECORD;

    record->allocation_count = 0;
    record->frame_slots[0] = 1;
    record->frame_slots[1] = 0;

    entry_index = 0;
    entry_count = (int)mesh_record[1];
    mesh_word_index = mesh_record[0] * 3 + 2;
    mesh_entry = (const FtLevelMeshEntry *)(mesh_record + mesh_word_index);
    for (entry_index = 0; entry_index < entry_count; ++entry_index, ++mesh_entry) {
        entry_type = (int)(mesh_entry->type_and_flags & 255);
        if (entry_type < 17 || entry_type == 20) {
            break;
        }
    }

    return entry_index;
}


/** @brief Déclare au rendu les faces d'eau (voir level_mesh_processing.h). */
void ft_app_declare_water_faces(void)
{
    static const void *s_faces[FT_RENDER_SCENE_MAX_WATER_FACES];
    int count = 0;
    int record_index;
    int allocation_index;
    FtLevelMeshEntry **object_cursor;

    for (record_index = 0; record_index < FT_NESTED_RECORD_COUNT; ++record_index) {
        const FtNestedAllocationRecord *record = FT_NESTED_RECORDS[record_index];

        for (allocation_index = 0; allocation_index < record->allocation_count; ++allocation_index) {
            for (object_cursor = record->object_lists[allocation_index];
                 *object_cursor != 0 && count < FT_RENDER_SCENE_MAX_WATER_FACES; ++object_cursor) {
                s_faces[count++] = *object_cursor;
            }
        }
    }
    ft_render_scene_set_water_faces(s_faces, count);
}

/* Origine : 0x00401F00 ApplyNestedAllocationRecordFrameDeltas. */
/** Applique à chaque objet lié l'écart entre deux images
 *  enregistrées (animation des maillages du circuit). */
void ft_app_apply_nested_allocation_record_frame_deltas(void)
{
    int record_index;
    int allocation_index;
    int allocation_count;
    int previous_slot;
    int current_slot;
    int value_delta;
    int x_delta;
    int y_delta;
    FtNestedAllocationRecord *record;
    FtLevelMeshEntry **object_cursor;
    FtLevelMeshEntry *face;

    for (record_index = 0; record_index < FT_NESTED_RECORD_COUNT; ++record_index) {
        record = FT_NESTED_RECORDS[record_index];
        for (allocation_index = 0; allocation_index < record->allocation_count; ++allocation_index) {
            allocation_count = record->allocation_count;
            previous_slot = ((int)record->frame_slots[1] + allocation_index) % allocation_count;
            current_slot = ((int)record->frame_slots[0] + allocation_index) % allocation_count;
            value_delta = (int)record->frame_values[current_slot] - (int)record->frame_values[previous_slot];
            x_delta = record->coordinate_pairs[current_slot * 2] - record->coordinate_pairs[previous_slot * 2];
            y_delta = record->coordinate_pairs[current_slot * 2 + 1] - record->coordinate_pairs[previous_slot * 2 + 1];
            for (object_cursor = record->object_lists[allocation_index]; *object_cursor != 0; ++object_cursor) {
                face = *object_cursor;
                face->tag_and_flags += value_delta;
                face->first_x += x_delta;
                face->second_x += x_delta;
                face->third_x += x_delta;
                face->first_y += y_delta;
                face->second_y += y_delta;
                face->third_y += y_delta;
            }
        }
        record->frame_slots[1] = record->frame_slots[0];
        ++record->frame_slots[0];
    }
}

/* Origine : 0x00402050 CollectAcceptedMeshEntries. */
/**
 * @brief Range les entrées de maillage dont les trois points marqués sont dans les bornes (incluses).
 * @param output_cursor Place du prochain pointeur écrit.
 * @param mesh_record Maillage parcouru.
 * @param required_tag Repère demandé aux points.
 * @param minimum_x Plus petite abscisse admise.
 * @param minimum_y Plus petite ordonnée admise.
 * @param maximum_x Plus grande abscisse admise.
 * @param maximum_y Plus grande ordonnée admise.
 * @return La place qui suit le dernier pointeur écrit.
 */
FtLevelMeshEntry **ft_app_collect_accepted_mesh_entries(
    FtLevelMeshEntry **output_cursor,
    unsigned int *mesh_record,
    unsigned int required_tag,
    unsigned int minimum_x,
    unsigned int minimum_y,
    unsigned int maximum_x,
    unsigned int maximum_y)
{
    int entry_index;
    FtLevelMeshEntry *mesh_entry;
    int entry_count;
    unsigned int mesh_word_index;
    int entry_type;

    entry_count = (int)mesh_record[1];
    mesh_word_index = mesh_record[0] * 3 + 2;
    mesh_entry = (FtLevelMeshEntry *)(mesh_record + mesh_word_index);
    for (entry_index = 0; entry_index < entry_count; ++entry_index, ++mesh_entry) {
        entry_type = (int)(mesh_entry->type_and_flags & 255);
        if (entry_type < 17 || entry_type == 20) {
            break;
        }
        if (ft_app_is_mesh_entry_accepted_by_bounds(
                (unsigned int *)mesh_entry,
                required_tag, minimum_x, minimum_y,
                maximum_x, maximum_y)) {
            *output_cursor++ = mesh_entry;
        }
    }

    return output_cursor;
}


/* Origine : 0x004020E0 AdvanceOutputCursorForAcceptedMeshEntries. */
/**
 * @brief Compte les entrées de maillage dont les trois points marqués sont dans les bornes (incluses).
 * @param accepted_count Entrées déjà comptées.
 * @param mesh_record Maillage parcouru.
 * @param required_tag Repère demandé aux points.
 * @param minimum_x Plus petite abscisse admise.
 * @param minimum_y Plus petite ordonnée admise.
 * @param maximum_x Plus grande abscisse admise.
 * @param maximum_y Plus grande ordonnée admise.
 * @return accepted_count plus les entrées retenues de ce maillage.
 */
int32_t ft_app_advance_output_cursor_for_accepted_mesh_entries(
    int32_t accepted_count,
    unsigned int *mesh_record,
    unsigned int required_tag,
    unsigned int minimum_x,
    unsigned int minimum_y,
    unsigned int maximum_x,
    unsigned int maximum_y)
{
    FtLevelMeshEntry *mesh_entry;
    int entry_count;
    int entry_index;
    unsigned int mesh_word_index;
    int entry_type;

    entry_count = (int)mesh_record[1];
    mesh_word_index = mesh_record[0] * 3 + 2;
    mesh_entry = (FtLevelMeshEntry *)(mesh_record + mesh_word_index);
    for (entry_index = 0; entry_index < entry_count; ++entry_index, ++mesh_entry) {
        entry_type = (int)(mesh_entry->type_and_flags & 255);
        if (entry_type < 17 || entry_type == 20) {
            break;
        }
        if (ft_app_is_mesh_entry_accepted_by_bounds(
                (unsigned int *)mesh_entry,
                required_tag, minimum_x, minimum_y,
                maximum_x, maximum_y)) {
            ++accepted_count;
        }
    }

    return accepted_count;
}

/* Origine : 0x00402170 IsMeshEntryAcceptedByBounds. */
/**
 * @brief Dit si les trois points marqués d'une entrée de maillage sont dans les bornes (incluses).
 * @param mesh_entry Entrée de maillage.
 * @param required_tag Repère demandé aux points.
 * @param minimum_x Plus petite abscisse admise.
 * @param minimum_y Plus petite ordonnée admise.
 * @param maximum_x Plus grande abscisse admise.
 * @param maximum_y Plus grande ordonnée admise.
 * @return 1 si l'entrée est retenue, 0 sinon.
 */
int ft_app_is_mesh_entry_accepted_by_bounds(
    unsigned int *mesh_entry,
    int required_tag,
    int minimum_x,
    int minimum_y,
    int maximum_x,
    int maximum_y)
{
    if (!ft_app_is_tagged_point_within_bounds(
            (int)mesh_entry[10], (int)mesh_entry[4], (int)mesh_entry[5],
            required_tag, minimum_x, minimum_y, maximum_x, maximum_y)) {
        goto rejected;
    }
    if (!ft_app_is_tagged_point_within_bounds(
            (int)mesh_entry[10], (int)mesh_entry[6], (int)mesh_entry[7],
            required_tag, minimum_x, minimum_y, maximum_x, maximum_y)) {
        goto rejected;
    }
    if (!ft_app_is_tagged_point_within_bounds(
            (int)mesh_entry[10], (int)mesh_entry[8], (int)mesh_entry[9],
            required_tag, minimum_x, minimum_y, maximum_x, maximum_y)) {
        goto rejected;
    }
    return 1;

rejected:
    return 0;
}


/* Origine : 0x00402210 IsTaggedPointWithinBounds. */
/**
 * @brief Dit si un point porte le repère demandé et se trouve dans le rectangle (bornes incluses).
 * @param tag Repère du point.
 * @param x Abscisse du point.
 * @param y Ordonnée du point.
 * @param required_tag Repère demandé.
 * @param minimum_x Plus petite abscisse admise.
 * @param minimum_y Plus petite ordonnée admise.
 * @param maximum_x Plus grande abscisse admise.
 * @param maximum_y Plus grande ordonnée admise.
 * @return 1 si le point est retenu, 0 sinon.
 */
int ft_app_is_tagged_point_within_bounds(
    int tag,
    int x,
    int y,
    int required_tag,
    int minimum_x,
    int minimum_y,
    int maximum_x,
    int maximum_y)
{


    if (required_tag != tag) {
        return 0;
    }
    if (x >= minimum_x && x <= maximum_x) {
        if (y >= minimum_y && y <= maximum_y) {
            return 1;
        }
    }
    return 0;
}


