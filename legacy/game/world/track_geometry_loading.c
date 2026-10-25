/**
 * @file track_geometry_loading.c
 * @brief Données de piste des adversaires : chargement du fichier .TRI, nœuds de route de chaque
 * segment, état de conduite des adversaires ; puis recentrage des maillages et ordre des
 * segments de piste (ft_track_build_track_surface_geometry).
 *
 * Origine : FUN_WIN.EXE 0x00414D80-0x004171A0 ; frontière de l'objet d'origine non prouvée.
 * Profil du compilateur d'origine : MSVC 4.2 /O2 /G5.
 */
#include "world/track_geometry_loading.h"
#include "reconstruction/global_data_links.h"
#include "settings/game_settings.h"
#include "simulation/car.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>

/** Maillage du placement en cours de balayage. */
/* Origine : 0x005C28F0 g_FtObservedAbsoluteData_005C28F0. */
FtTrackMeshScan g_track_mesh_scan;

/* Origine : 0x005C2910 g_FtTrackRetainedTriangleIndices. */
int g_track_retained_triangle_indices[50];

/* Origine : 0x005C29D8 g_FtObservedAbsoluteData_005C29D8. */
FtTrackTriangleScan g_track_triangle_scan;

/** Écriture dans g_track_selected_vertex_indices. */
/* Origine : 0x005C2D10 g_FtObservedAbsoluteData_005C2D10. */
FtAddress32 g_track_edge_vertex_cursor;

/* Origine : 0x005C2D20 g_FtTrackSelectedVertexIndices. */
int g_track_selected_vertex_indices[50];

/* Origine : 0x005C2DE8 g_FtWorkAllocationByOffset5C2DE8. */
FtAddress32 g_track_opponent_states;

/* Origine : 0x005C2DEC g_FtWorkAllocationByOffset5C2DEC. */
FtAddress32 g_track_road_node_pool;

/** Faces de route retenues dans le maillage balayé (au plus 50). */
/* Origine : 0x005C2DF0 g_FtObservedAbsoluteData_005C2DF0. */
volatile long g_track_retained_triangle_count;

/* Origine : 0x005C2DF4 g_FtWorkAllocationByOffset5C2DF4. */
FtAddress32 g_track_segment_node_lists;

/** Taille lue du fichier .TRI : 500 octets par placement, plus 4. */
/* Origine : 0x005C2DF8 g_FtObservedAbsoluteData_005C2DF8. */
long g_track_triangle_file_size;

/** Centre en x du bord du dernier segment, calculé au chargement et jamais relu. */
/* Origine : 0x005C2E00 g_FtObservedAbsoluteData_005C2E00. */
long g_track_last_segment_edge_center_x;

/* Name of the level's .TRI file; 256 bytes up to the next datum (0x005C2F10). */
/* Origine : 0x005C2E10 g_FtTrackTriangleFileName. */
char g_track_triangle_file_name[256];

/** Prochain repère libre dans g_track_marker_pool. */
/* Origine : 0x005C2F10 g_FtObservedAbsoluteData_005C2F10. */
FtAddress32 g_track_marker_cursor;

/* Origine : 0x005C2F14 g_FtWorkAllocationByOffset5C2F14. */
FtAddress32 g_track_marker_pool;

/* Origine : 0x005C2F18 g_FtWorkAllocationByOffset5C2F18. */
FtAddress32 g_track_node_pointer_pool;

/* Origine : 0x005C2F20 g_FtObservedAbsoluteData_005C2F20. */
FtTrackNodeSearch g_track_node_search;

/** Prochain nœud libre dans g_track_road_node_pool. */
/* Origine : 0x005C2F30 g_FtObservedAbsoluteData_005C2F30. */
FtAddress32 g_track_road_node_cursor;

/** Faces du maillage balayé (11 mots chacune : genre, trois sommets...). */
/* Origine : 0x005C2F34 g_FtObservedAbsoluteData_005C2F34. */
FtAddress32 g_track_mesh_faces;
extern FtAddress32 g_car_state_base;
extern double g_sim_vehicle_tuning_table[];
extern long ft_file_read_exact_file_slice_at_offset(const char *name, void *buffer,
    unsigned long size, long offset);

/** Coefficients de conduite par modèle dans g_sim_vehicle_tuning_table. */
#define FT_TRACK_TUNING_VALUES_PER_VEHICLE 9
/** Taille d'une ligne du fichier .TRI (une par placement). */
#define FT_TRACK_TRIANGLE_ROW_SIZE 500
/** Décalage des coordonnées des placements vers celles du monde. */
#define FT_TRACK_WORLD_OFFSET 25600

#pragma pack(push, 1)
/** Début d'une ligne du fichier .TRI, telle que la lit le chargement des nœuds. */
typedef struct FtTrackTriangleRow {
    unsigned char surface_code;  /* +0 */
    short edge_a_vertex;         /* +1, sommet du bord A dans le maillage du placement. */
    unsigned char unread_3[20];  /* +3 */
    short edge_b_vertex;         /* +23, sommet du bord B. */
    unsigned char unread_25[84]; /* +25 */
    unsigned char split_mode;    /* +109 */
} FtTrackTriangleRow;
#pragma pack(pop)

/** Segments de piste du circuit (mot +0x20 du bloc g_track_region_name). */
static FtSimTrackSegment *track_segments(void)
{
    return (FtSimTrackSegment *)(uintptr_t)(*(FtAddress32 *)(g_track_region_name + 0x20));
}

static FtSimPlacementTable *level_placements(void)
{
    return (FtSimPlacementTable *)(uintptr_t)g_sim_level_placements;
}

static FtTrackRoadNode *current_road_node(void)
{
    return (FtTrackRoadNode *)(uintptr_t)g_track_road_node_cursor;
}

static FtAddress32 *node_pointer_pool(void)
{
    return (FtAddress32 *)(uintptr_t)g_track_node_pointer_pool;
}

static const FtTrackTriangleRow *triangle_row(long placement_index)
{
    return (const FtTrackTriangleRow *)(uintptr_t)
        ((FtAddress32 *)(uintptr_t)g_track_triangle_scan.row_table)[placement_index];
}

/** Choisit le maillage du placement à balayer puis cherche le centre de son bord. */
static void scan_placement_mesh(long placement_index)
{
    FtSimPlacement *placement = &level_placements()->records[placement_index];

    g_track_mesh_scan.placement_position = (FtAddress32)(uintptr_t)&placement->x;
    g_track_mesh_scan.mesh = g_level_mesh_data + placement->mesh_index * 4;
    g_track_mesh_scan.vertices = g_track_mesh_scan.mesh + 8;
    g_track_mesh_faces = g_track_mesh_scan.mesh +
        *(long *)(uintptr_t)g_track_mesh_scan.mesh * 12 + 8;
    ft_track_find_mesh_edge_center();
}

/** Remplit le nœud courant avec les deux bords donnés par la ligne .TRI du placement. */
static void fill_road_node(FtTrackRoadNode *node, const FtTrackTriangleRow *row)
{
    const long *vertices = (const long *)(uintptr_t)g_track_mesh_scan.vertices;
    const long *position = (const long *)(uintptr_t)g_track_mesh_scan.placement_position;
    long vertex_a = row->edge_a_vertex;
    long vertex_b = row->edge_b_vertex;

    node->node_kind = FT_TRACK_NODE_ROAD;
    node->surface_code = row->surface_code;
    node->edge_a_x = vertices[vertex_a * 3 + 0] + position[0] + FT_TRACK_WORLD_OFFSET;
    node->edge_a_y = vertices[vertex_a * 3 + 1] + position[1];
    node->edge_a_z = vertices[vertex_a * 3 + 2] + position[2] + FT_TRACK_WORLD_OFFSET;
    node->edge_b_x = vertices[vertex_b * 3 + 0] + position[0] + FT_TRACK_WORLD_OFFSET;
    node->edge_b_y = vertices[vertex_b * 3 + 1] + position[1];
    node->edge_b_z = vertices[vertex_b * 3 + 2] + position[2] + FT_TRACK_WORLD_OFFSET;
}

/** Directions et points intérieurs d'un nœud de route d'après le nœud suivant. */
static void compute_road_node_directions(FtTrackRoadNode *current, const FtTrackRoadNode *next)
{
    /* Les demi-différences signées sont gardées : une coordonnée impaire tronque. */
    long delta_z, delta_x;

    current->edge_a_heading_rad = (float)atan2((double)(next->edge_a_z - current->edge_a_z),
        (double)(next->edge_a_x - current->edge_a_x));
    delta_z = (next->edge_b_z - next->edge_a_z) / 2 + (current->edge_a_z - current->edge_b_z) / 2;
    delta_z = delta_z - current->edge_a_z + next->edge_a_z;
    delta_x = (current->edge_a_x - current->edge_b_x) / 2 + (next->edge_b_x - next->edge_a_x) / 2;
    delta_x = delta_x - current->edge_a_x + next->edge_a_x;
    current->heading_rad = (float)atan2((double)delta_z, (double)delta_x);
    current->edge_b_heading_rad = (float)atan2((double)(next->edge_b_z - current->edge_b_z),
        (double)(next->edge_b_x - current->edge_b_x));
    current->edge_a_slope_rad = (float)atan2((double)(next->edge_a_y - current->edge_a_y),
        (double)(next->edge_a_x - current->edge_a_x));
    delta_z = (current->edge_a_y - current->edge_b_y) / 2 + (next->edge_b_y - next->edge_a_y) / 2;
    delta_z = delta_z - current->edge_a_y + next->edge_a_y;
    delta_x = (current->edge_a_x - current->edge_b_x) / 2 + (next->edge_b_x - next->edge_a_x) / 2;
    delta_x = delta_x - current->edge_a_x + next->edge_a_x;
    current->slope_rad = (float)atan2((double)delta_z, (double)delta_x);
    current->edge_b_slope_rad = (float)atan2((double)(next->edge_b_y - current->edge_b_y),
        (double)(next->edge_b_x - current->edge_b_x));
    current->across_heading_rad = (float)atan2((double)(current->edge_b_z - current->edge_a_z),
        (double)(current->edge_b_x - current->edge_a_x));
    current->across_reverse_heading_rad = (float)atan2(
        (double)(current->edge_a_z - current->edge_b_z),
        (double)(current->edge_a_x - current->edge_b_x));
    current->inner_a_x = (long)((double)current->edge_a_x +
        cos((double)current->across_heading_rad) * 18.0);
    current->inner_a_z = (long)((double)current->edge_a_z +
        sin((double)current->across_heading_rad) * 18.0);
    current->inner_b_x = (long)((double)current->edge_b_x +
        cos((double)current->across_reverse_heading_rad) * 18.0);
    current->inner_b_z = (long)((double)current->edge_b_z +
        sin((double)current->across_reverse_heading_rad) * 18.0);
}

/** Nœud trouvé par la dernière ft_track_find_next_road_node. */
static const FtTrackRoadNode *found_road_node(void)
{
    FtAddress32 *lists = (FtAddress32 *)(uintptr_t)g_track_segment_node_lists;
    return (const FtTrackRoadNode *)(uintptr_t)
        ((FtAddress32 *)(uintptr_t)lists[g_track_node_search.segment])[g_track_node_search.side];
}

/* Origine : 0x00414D80 LoadTrackTriangleData. */
/*
 * Prépare les données de piste des adversaires : état de conduite de chaque adversaire,
 * lecture du fichier .TRI, un nœud de route par segment et par sens, puis leurs directions.
 * Retour : 1 ; le code du lecteur de fichier est ignoré, comme dans l'original.
 */
long ft_track_load_opponent_track_data(void)
{
    FtTrackOpponentState *states;
    FtSimRaceParticipant *participants;
    const double *tuning;
    long pointer_count;
    int car_index;
    long converted_seed;
    long mode;
    long direction_index;
    long placement_index, row_offset;
    long saved_x, saved_y, saved_z;
    const FtTrackTriangleRow *row;
    FtTrackRoadNode *node;
    FtAddress32 *lists;
    FtTrackRoadNode *current;

    g_track_geometry_table_by_track[5] = 0;
    g_track_geometry_table_by_track[1] = 2;
    car_index = 1;
    g_track_geometry_table_by_track[2] = 3;
    g_track_geometry_table_by_track[0] = (short)car_index;
    g_track_geometry_table_by_track[4] = 4;
    g_track_geometry_table_by_track[6] = 5;
    g_track_geometry_table_by_track[3] = 6;

    g_track_opponent_states =
        (FtAddress32)(uintptr_t)calloc((unsigned long)g_sim_active_car_count, sizeof(FtTrackOpponentState));
    states = (FtTrackOpponentState *)(uintptr_t)g_track_opponent_states;
    participants = (FtSimRaceParticipant *)(uintptr_t)g_race_participant_base;

    /* La voiture 0 (joueur) n'a pas d'état de conduite. */
    while (g_sim_active_car_count > car_index) {
        tuning = &g_sim_vehicle_tuning_table[participants[car_index].vehicle_model *
            FT_TRACK_TUNING_VALUES_PER_VEHICLE];
        mode = g_settings_race.difficulty;
        switch ((unsigned long)mode) {
        case 0:
            states[car_index].throttle_skill = tuning[0];
            break;
        case 1:
            states[car_index].throttle_skill = tuning[0] * 0.7;
            break;
        case 2:
        case 3:
            states[car_index].throttle_skill = tuning[0] * 0.4;
            break;
        }
        states[car_index].unread_tuning = tuning[1];
        states[car_index].visibility_caution = tuning[2];
        states[car_index].top_speed_factor = tuning[3];
        states[car_index].boldness = tuning[4];
        states[car_index].avoidance_reach = tuning[5];
        states[car_index].curve_caution = tuning[6];
        states[car_index].slope_caution = tuning[7];
        states[car_index].tuning_integer = (long)tuning[8];
        states[car_index].stuck_timer = 0;
        states[car_index].preferred_side = 0;
        states[car_index].last_segment = 0;
        states[car_index].fork_random = 0.0;
        states[car_index].steering_command = 0.0;
        ++car_index;
    }

    converted_seed = (long)((FtSimCar *)(uintptr_t)g_car_state_base)->position_x;
    srand((short)converted_seed);

    g_track_road_node_pool = (FtAddress32)(uintptr_t)calloc(1500, sizeof(FtTrackRoadNode));
    g_track_marker_pool = (FtAddress32)(uintptr_t)calloc(50, 1);
    g_track_node_pointer_pool = (FtAddress32)(uintptr_t)calloc(3000, 4);
    g_track_segment_node_lists =
        (FtAddress32)(uintptr_t)calloc((unsigned long)g_sim_track_segment_count, 4);
    lists = (FtAddress32 *)(uintptr_t)g_track_segment_node_lists;

    pointer_count = 0;
    g_track_marker_cursor = g_track_marker_pool;
    g_track_road_node_cursor = g_track_road_node_pool;
    g_track_node_search.segment_node_lists = g_track_segment_node_lists;

    /* Centre du bord du dernier segment (calculé, jamais relu). */
    scan_placement_mesh(track_segments()[g_sim_track_segment_count - 1].forward_placement);
    g_track_last_segment_edge_center_x = g_track_triangle_scan.edge_center_x;
    g_track_mesh_scan.edge_center_z = g_track_triangle_scan.edge_center_z;

    sprintf(g_track_triangle_file_name, "LEVELS\\%s%s.TRI",
        g_track_directory_prefix, g_track_region_name);
    g_track_triangle_file_size = level_placements()->count * FT_TRACK_TRIANGLE_ROW_SIZE + 4;
    g_track_triangle_scan.file_buffer = (FtAddress32)(uintptr_t)malloc(g_track_triangle_file_size);
    g_track_triangle_scan.row_table =
        (FtAddress32)(uintptr_t)malloc(level_placements()->count * 4);
    for (placement_index = 0, row_offset = 0; level_placements()->count > placement_index;
         ++placement_index, row_offset += FT_TRACK_TRIANGLE_ROW_SIZE) {
        ((FtAddress32 *)(uintptr_t)g_track_triangle_scan.row_table)[placement_index] =
            g_track_triangle_scan.file_buffer + row_offset + 4;
    }
    ft_file_read_exact_file_slice_at_offset(g_track_triangle_file_name,
        (void *)(uintptr_t)g_track_triangle_scan.file_buffer, g_track_triangle_file_size, 0);

    for (direction_index = 0; g_sim_track_segment_count > direction_index; ++direction_index) {
        lists[direction_index] = g_track_node_pointer_pool + pointer_count * 4;

        /* Sens normal : un nœud, ou deux quand la route se partage. */
        placement_index = track_segments()[direction_index].forward_placement;
        if (placement_index >= 0) {
            scan_placement_mesh(placement_index);
            if (direction_index != 0)
                ft_track_find_next_road_node((short)(direction_index - 1), 0, -1);
            row = triangle_row(track_segments()[direction_index].forward_placement);
            node = current_road_node();
            fill_road_node(node, row);
            ++pointer_count;
            node->split_mode = row->split_mode;
            ++pointer_count;
            node_pointer_pool()[pointer_count - 2] = g_track_road_node_cursor;
            node_pointer_pool()[pointer_count - 1] = 0;
            g_track_road_node_cursor += sizeof(FtTrackRoadNode);
            mode = row->split_mode;
            if (mode == 1) {
                /* Premier nœud : du milieu au bord B ; second : du bord A au milieu. */
                saved_x = node->edge_a_x;
                saved_y = node->edge_a_y;
                saved_z = node->edge_a_z;
                node->edge_a_x = saved_x + (node->edge_b_x - saved_x) / 2;
                node->edge_a_y = saved_y + (node->edge_b_y - saved_y) / 2;
                node->edge_a_z = saved_z + (node->edge_b_z - saved_z) / 2;
                current = current_road_node();
                current->node_kind = FT_TRACK_NODE_ROAD;
                current->surface_code = row->surface_code;
                current->edge_a_x = saved_x;
                current->edge_a_y = saved_y;
                current->edge_a_z = saved_z;
                ++pointer_count;
                current->edge_b_x = saved_x + (node->edge_b_x - saved_x) / 2;
                current->edge_b_y = saved_y + (node->edge_b_y - saved_y) / 2;
                current->edge_b_z = saved_z + (node->edge_b_z - saved_z) / 2;
                current->split_mode = row->split_mode;
                node_pointer_pool()[pointer_count - 2] = g_track_road_node_cursor;
                node_pointer_pool()[pointer_count - 1] = 0;
                g_track_road_node_cursor += sizeof(FtTrackRoadNode);
                continue;
            }
            if (mode == 2) {
                /* Premier nœud : du bord A au milieu ; second : du milieu au bord B. */
                saved_x = node->edge_b_x;
                saved_y = node->edge_b_y;
                saved_z = node->edge_b_z;
                node->edge_b_x = node->edge_a_x + (saved_x - node->edge_a_x) / 2;
                node->edge_b_y = node->edge_a_y + (saved_y - node->edge_a_y) / 2;
                node->edge_b_z = node->edge_a_z + (saved_z - node->edge_a_z) / 2;
                current = current_road_node();
                current->node_kind = FT_TRACK_NODE_ROAD;
                current->surface_code = row->surface_code;
                current->edge_a_x = node->edge_a_x + (saved_x - node->edge_a_x) / 2;
                ++pointer_count;
                current->edge_a_y = node->edge_a_y + (saved_y - node->edge_a_y) / 2;
                current->edge_a_z = node->edge_a_z + (saved_z - node->edge_a_z) / 2;
                current->edge_b_x = saved_x;
                current->edge_b_y = saved_y;
                current->edge_b_z = saved_z;
                current->split_mode = row->split_mode;
                node_pointer_pool()[pointer_count - 2] = g_track_road_node_cursor;
                node_pointer_pool()[pointer_count - 1] = 0;
                g_track_road_node_cursor += sizeof(FtTrackRoadNode);
                continue;
            }
        } else if (placement_index == -2) {
            /* Pas de route de ce côté : un repère d'un octet. */
            *(unsigned char *)(uintptr_t)g_track_marker_cursor = FT_TRACK_NODE_MARKER;
            node_pointer_pool()[pointer_count] = g_track_marker_cursor;
            node_pointer_pool()[pointer_count + 1] = 0;
            pointer_count += 2;
            ++g_track_marker_cursor;
        }

        /* Sens inverse : il remplace le 0 qui terminait la liste.
         * Bizarrerie d'origine : sans nœud du sens normal, il écrit juste avant le début de la
         * liste du segment. */
        placement_index = track_segments()[direction_index].reverse_placement;
        if (placement_index >= 0) {
            scan_placement_mesh(placement_index);
            if (direction_index != 0)
                ft_track_find_next_road_node((short)(direction_index - 1), 1, -1);
            row = triangle_row(track_segments()[direction_index].reverse_placement);
            node = current_road_node();
            fill_road_node(node, row);
            ++pointer_count;
            node->split_mode = row->split_mode;
            node_pointer_pool()[pointer_count - 2] = g_track_road_node_cursor;
            node_pointer_pool()[pointer_count - 1] = 0;
            g_track_road_node_cursor += sizeof(FtTrackRoadNode);
        } else if (placement_index == -2) {
            ++pointer_count;
            *(unsigned char *)(uintptr_t)g_track_marker_cursor = FT_TRACK_NODE_MARKER;
            node_pointer_pool()[pointer_count - 2] = g_track_marker_cursor;
            node_pointer_pool()[pointer_count - 1] = 0;
            ++g_track_marker_cursor;
        }
    }

    for (direction_index = 0; g_sim_track_segment_count > direction_index; ++direction_index) {
        current = (FtTrackRoadNode *)(uintptr_t)((FtAddress32 *)(uintptr_t)lists[direction_index])[0];
        if (current->node_kind == FT_TRACK_NODE_ROAD) {
            ft_track_find_next_road_node((short)(direction_index + 1), 0, 1);
            compute_road_node_directions(current, found_road_node());
        }
        current = (FtTrackRoadNode *)(uintptr_t)((FtAddress32 *)(uintptr_t)lists[direction_index])[1];
        if (current != 0 && current->node_kind == FT_TRACK_NODE_ROAD) {
            ft_track_find_next_road_node((short)(direction_index + 1), 1, 1);
            compute_road_node_directions(current, found_road_node());
        }
    }
    free((void *)(uintptr_t)g_track_triangle_scan.file_buffer);
    free((void *)(uintptr_t)g_track_triangle_scan.row_table);
    return 1;
}

/* Origine : 0x00415DD0 ReleaseFiveGlobalWorkAllocations. */
/* Libère les cinq zones allouées par ft_track_load_opponent_track_data. Retour : 1. */
int32_t ft_track_release_opponent_track_data(void)
{
    free((void *)(uintptr_t)g_track_opponent_states);
    free((void *)(uintptr_t)g_track_road_node_pool);
    free((void *)(uintptr_t)g_track_marker_pool);
    free((void *)(uintptr_t)g_track_node_pointer_pool);
    free((void *)(uintptr_t)g_track_segment_node_lists);
    return 1;
}

/* Origine : 0x00415E20 BuildTrackTriangleConnectivityIndex. */
/*
 * Centre du bord de la route dans le maillage balayé : retient les faces de route (genre de
 * surface inférieur à 40, hors unités 5, 6 et 7), puis les sommets que touchent une ou deux de
 * ces faces (le bord), et range la moyenne de leurs x et z dans g_track_triangle_scan.
 * Au plus 50 faces et 50 sommets.
 */
void ft_track_find_mesh_edge_center(void)
{
    int index, offset;
    int *cursor;
    int tag, vertex;
    int *record;
    int references;
    int *next_vertex;
    int *placement_z;
    int remaining;
    int *mesh = (int *)(uintptr_t)g_track_mesh_scan.mesh;

    g_track_mesh_scan.retained_cursor = (FtAddress32)(uintptr_t)g_track_retained_triangle_indices;
    index = 0;
    g_track_retained_triangle_count = 0;
    if (mesh[1] > index) {
        offset = 0;
        do {
            tag = (unsigned int)*(int *)(uintptr_t)(g_track_mesh_faces + offset) >> 16;
            if (tag < 40 && tag % 10 != 5 && tag % 10 != 6 && tag % 10 != 7) {
                *(int *)(uintptr_t)g_track_mesh_scan.retained_cursor = index;
                g_track_mesh_scan.retained_cursor += sizeof(int);
                if (++g_track_retained_triangle_count == 50)
                    break;
            }
            offset += 44;
            ++index;
        } while (mesh[1] > index);
    }
    g_track_triangle_scan.edge_vertex_count = 0;
    g_track_edge_vertex_cursor = (FtAddress32)(uintptr_t)g_track_selected_vertex_indices;
    vertex = 0;
    if (mesh[0] > vertex) {
        do {
            references = 0;
            offset = g_track_retained_triangle_count;
            if (offset > 0) {
                cursor = g_track_retained_triangle_indices;
                do {
                    record = (int *)(uintptr_t)(g_track_mesh_faces + *cursor * 44);
                    if (record[1] == vertex) ++references;
                    if (record[2] == vertex) ++references;
                    if (record[3] == vertex) ++references;
                    ++cursor;
                } while (--offset);
            }
            if (references == 1 || references == 2) {
                *(int *)(uintptr_t)g_track_edge_vertex_cursor = vertex;
                g_track_edge_vertex_cursor += sizeof(int);
                if (++g_track_triangle_scan.edge_vertex_count == 50)
                    break;
            }
            ++vertex;
        } while (mesh[0] > vertex);
    }
    g_track_triangle_scan.edge_center_x = 0;
    g_track_triangle_scan.edge_center_z = 0;
    if (g_track_triangle_scan.edge_vertex_count > 0) {
        next_vertex = g_track_selected_vertex_indices;
        placement_z = (int *)(uintptr_t)g_track_mesh_scan.placement_position + 2;
        remaining = g_track_triangle_scan.edge_vertex_count;
        do {
            record = (int *)(uintptr_t)g_track_mesh_scan.vertices + *next_vertex * 3;
            g_track_triangle_scan.edge_center_x +=
                *(int *)(uintptr_t)g_track_mesh_scan.placement_position + record[0] + FT_TRACK_WORLD_OFFSET;
            g_track_triangle_scan.edge_center_z += record[2] + *placement_z + FT_TRACK_WORLD_OFFSET;
            ++next_vertex;
        } while (--remaining);
    }
    if (g_track_triangle_scan.edge_vertex_count > 0) {
        g_track_triangle_scan.edge_center_x /= g_track_triangle_scan.edge_vertex_count;
        g_track_triangle_scan.edge_center_z /= g_track_triangle_scan.edge_vertex_count;
    }
}

/* Origine : 0x00415FE0 DrawDebugPixelNoOp. */
void ft_track_draw_debug_pixel_no_op(
    int32_t x,
    int32_t y,
    int8_t color)
{
    (void)x;
    (void)y;
    (void)color;
}

/* Origine : 0x00415FF0 FindNextValidTrackGridEntry. */
/*
 * Cherche, à partir d'un segment (ramené dans 0..g_sim_track_segment_count-1) et en avançant
 * du pas signé donné, le premier segment qui a un nœud de route du côté demandé (ou de l'autre
 * côté si celui-ci est vide) ; range le résultat dans g_track_node_search.
 * Bizarrerie d'origine : sur le circuit 0, les segments 171 à 173 sont toujours sautés.
 */
void ft_track_find_next_road_node(short entry_index, short side,
    short step)
{
    long *entry_row;
    FtAddress32 *lists = (FtAddress32 *)(uintptr_t)g_track_segment_node_lists;
    FtAddress32 *search_lists = (FtAddress32 *)(uintptr_t)g_track_node_search.segment_node_lists;
    /* L'index précédent et son test de signe portent sur 16 bits. */
    short previous_entry;

    if (entry_index >= g_sim_track_segment_count) {
        entry_index -= (short)g_sim_track_segment_count;
    } else if (entry_index < 0) {
        entry_index += (short)g_sim_track_segment_count;
    }

    for (;;) {
        previous_entry = entry_index - 1;
        if (previous_entry < 0) {
            previous_entry = 0;
        }
        entry_row = (long *)(uintptr_t)lists[entry_index];
        if (entry_row[side] == 0) {
            side = 1 - side;
        }
        if (*(unsigned char *)(uintptr_t)((FtAddress32 *)(uintptr_t)search_lists[entry_index])[side] ==
                FT_TRACK_NODE_ROAD &&
            (entry_row[1] != 0 || ((FtAddress32 *)(uintptr_t)lists[previous_entry])[1] == 0) &&
            (g_app_selected_track_index != 0 || entry_index < 171 || entry_index > 173)) {
            break;
        }
        entry_index += step;
        if (entry_index >= g_sim_track_segment_count) {
            entry_index -= (short)g_sim_track_segment_count;
        } else if (entry_index < 0) {
            entry_index += (short)g_sim_track_segment_count;
        }
    }

    g_track_node_search.segment = entry_index;
    g_track_node_search.side = side;
    if (side == 0) {
        g_track_node_search.placement = (short)track_segments()[entry_index].forward_placement;
    } else {
        g_track_node_search.placement = (short)track_segments()[entry_index].reverse_placement;
    }
}

#define FT_AI_LIST_NULL_TEXT "  NULL\n"
#define FT_AI_LIST_ENTRY_FORMAT "  0x%.8x(type%3d)"
#define FT_AI_ENVIRONMENT_HEADER_FORMAT "appsEnv[%d]:\0110x%.8x points to:"
#define FT_AI_LISTS_DUMP_FILE_NAME "ailists.txt"
#define FT_TEXT_WRITE_MODE "w"

#define FT_AI_ENVIRONMENT_LISTS \
    ((FtAiEnvironmentEntry **)(uintptr_t)g_track_segment_node_lists)

/* Origine : 0x00416100 DumpAiEnvironmentLists. */
/*
 * Écrit dans ailists.txt les listes de nœuds des premiers segments et le genre de chaque
 * élément. Paramètre : nombre de listes. Rien n'est écrit si le fichier ne s'ouvre pas.
 */
void ft_track_dump_segment_node_lists(long environment_count)
{
    FILE *stream;
    FtAiEnvironmentEntry *entry_cursor;
    FtAiEnvironmentEntry entry;
    long environment_index;

    stream = fopen(FT_AI_LISTS_DUMP_FILE_NAME, FT_TEXT_WRITE_MODE);
    if (stream != 0) {
        for (environment_index = 0; environment_index < environment_count; ++environment_index) {
            fprintf(stream, FT_AI_ENVIRONMENT_HEADER_FORMAT,
                environment_index, FT_AI_ENVIRONMENT_LISTS[environment_index]);
            entry_cursor = FT_AI_ENVIRONMENT_LISTS[environment_index];
            while (*entry_cursor != 0) {
                entry = *entry_cursor++;
                fprintf(stream, FT_AI_LIST_ENTRY_FORMAT, entry, (long)*entry);
            }
            fprintf(stream, FT_AI_LIST_NULL_TEXT);
        }
        fclose(stream);
    }
}
#undef FT_AI_LIST_NULL_TEXT
#undef FT_AI_LIST_ENTRY_FORMAT
#undef FT_AI_ENVIRONMENT_HEADER_FORMAT
#undef FT_AI_LISTS_DUMP_FILE_NAME
#undef FT_TEXT_WRITE_MODE
#undef FT_AI_ENVIRONMENT_LISTS

#include <math.h>
#include <string.h>
#include "base_types.h"

/* Recenter level mesh placements and order the forward/reverse track geometry.
 * Compiler profile: MSVC 4.2 /O2 /G5. Original CU boundary unproven.
 */
extern FtAddress32 g_sim_level_placements;
extern FtAddress32 g_level_mesh_data;
extern FtAddress32 g_race_memory_arena;
extern long g_sim_track_segment_count;
extern FtAddress32 ft_platform_allocate_from_memory_arena(FtAddress32 arena,unsigned long size);

#define FT_BYTE_PTR(address) ((unsigned char *)(uintptr_t)(address))
#define FT_PLACEMENT_BASE (*(unsigned char **)&g_sim_level_placements)
#define FT_PLACEMENT_COUNT (*(long *)(void *)FT_PLACEMENT_BASE)
#define FT_PLACEMENT_LONG(offset,field) (*(long *)(void *)(FT_PLACEMENT_BASE+(offset)+(field)))
/* Native pointer lvalue views preserve the repeated pointer reads observed in
 * this phase. The x86 address words stay in their existing storage owners. */
#define FT_MESH_LONG(offset) ((*(long **)&g_level_mesh_data)[offset])
#define FT_ZERO 0.0
#define FT_TWO_PI 6.2831853071796
#define FT_SURFACE_INDICES ((FtSurfaceDirectionHalf *)(uintptr_t)(g_race_track_section_table))
#define FT_DIRECTIONS ((FtSurfaceDirection *)(uintptr_t)(*(FtAddress32 *)(g_track_region_name + 0x20)))
#define FT_RELEVANT_COUNT (*(long *)(void *)&(*(FtAddress32 *)&g_track_relevant_section_count))
/* Origine : 0x00416190 BuildTrackSurfaceGeometry. */
/* Parameters: none. The sole original return leaves EAX zero. */
long ft_track_build_track_surface_geometry(void)
{
    /* Keep the work values and the staged distance sums: their lifetimes
     * control the measured MSVC 4.2 stack and x87 allocation. */
    double heading, distance, best_distance;
    long dx, dy, dz;
    long branch_cursor;
    long current, nearest, scan, start_placement;
    int direction_count;
    long *scan_record;
    long classification, kind;
    long facet_offset;
    long *facet, *coordinates, *model;
    /* Measured order of the three live mesh sums. */
    long sum_x, sum_z, sum_y;
    long vertex_index, vertex_offset;
    long placement_offset;
    /* Measured local stack groups, not game object types: keep the two
     * loop-counter homes adjacent and the traversal controls together. */
    struct FtTrackSurfaceLoopCounts { long sample_count, placement_index; } loop_counts;
    struct FtTrackSurfaceTraversal { long relevant_count, branch_byte_origin, loop_limit; } traversal;
    /* These two real header values share the mesh-processing lifetime.
     * Keeping them together improves allocation; this is a local work group,
     * not a recovered game record. Their finished slots also serve the fork. */
    struct FtTrackSurfaceMeshWork { long facet_count, mesh_index; } mesh_work;
    unsigned char visited[1500];

    placement_offset = 0;
    traversal.relevant_count = 0;
    loop_counts.placement_index = 0;
    if (FT_PLACEMENT_COUNT > loop_counts.placement_index) {
        do {
            if (FT_PLACEMENT_LONG(placement_offset,8) == 300) {
                mesh_work.mesh_index = FT_PLACEMENT_LONG(placement_offset,4);
                vertex_index = 0;
                if (FT_MESH_LONG(mesh_work.mesh_index) > vertex_index) {
                    vertex_offset = 0;
                    do {
                        FT_MESH_LONG(FT_PLACEMENT_LONG(placement_offset,4)+vertex_offset+2) += FT_PLACEMENT_LONG(placement_offset,12);
                        FT_MESH_LONG(FT_PLACEMENT_LONG(placement_offset,4)+vertex_offset+3) -= FT_PLACEMENT_LONG(placement_offset,16);
                        FT_MESH_LONG(FT_PLACEMENT_LONG(placement_offset,4)+vertex_offset+4) += FT_PLACEMENT_LONG(placement_offset,20);
                        ++vertex_index;
                        vertex_offset += 3;
                    } while (FT_MESH_LONG(FT_PLACEMENT_LONG(placement_offset,4)) > vertex_index);
                }
                sum_x = 0;
                sum_y = 0;
                sum_z = 0;
                mesh_work.mesh_index = FT_PLACEMENT_LONG(placement_offset,4);
                {
                    long *vertex_coordinates;
                    model = &FT_MESH_LONG(mesh_work.mesh_index);
                    vertex_index = 0;
                    if (model[0] > vertex_index) {
                        int vertex_remaining;
                        vertex_coordinates = model+2;
                        /* Keep this vertex countdown separate from the later
                         * facet counter; MSVC 4.2 assigns different registers. */
                        vertex_remaining = model[0];
                        do {
                            sum_x += vertex_coordinates[0];
                            sum_y -= vertex_coordinates[1];
                            sum_z += vertex_coordinates[2];
                            vertex_coordinates += 3;
                        } while (--vertex_remaining);
                    }
                }
                /* These transient sums have no durable store in the original. */
                mesh_work.mesh_index = FT_PLACEMENT_LONG(placement_offset,4);
                vertex_index = 0;
                if (FT_MESH_LONG(mesh_work.mesh_index) > vertex_index) {
                    vertex_offset = 0;
                    do {
                        FT_MESH_LONG(FT_PLACEMENT_LONG(placement_offset,4)+vertex_offset+2) -= FT_PLACEMENT_LONG(placement_offset,12);
                        FT_MESH_LONG(FT_PLACEMENT_LONG(placement_offset,4)+vertex_offset+3) += FT_PLACEMENT_LONG(placement_offset,16);
                        FT_MESH_LONG(FT_PLACEMENT_LONG(placement_offset,4)+vertex_offset+4) -= FT_PLACEMENT_LONG(placement_offset,20);
                        ++vertex_index;
                        vertex_offset += 3;
                    } while (FT_MESH_LONG(FT_PLACEMENT_LONG(placement_offset,4)) > vertex_index);
                }
            }
            placement_offset += 20;
            ++loop_counts.placement_index;
        } while (FT_PLACEMENT_COUNT > loop_counts.placement_index);
    }
    g_race_track_section_table =
        ft_platform_allocate_from_memory_arena(g_race_memory_arena,18000);
    (*(FtAddress32 *)(g_track_region_name + 0x20)) =
        ft_platform_allocate_from_memory_arena(g_race_memory_arena,36000);
    placement_offset = 0;
    loop_counts.placement_index = 0;
    if (FT_PLACEMENT_COUNT > loop_counts.placement_index) {
        do {
            if (FT_PLACEMENT_LONG(placement_offset,8) <= 50) {
                mesh_work.mesh_index = FT_PLACEMENT_LONG(placement_offset,4);
                vertex_index = 0;
                if (FT_MESH_LONG(mesh_work.mesh_index) > vertex_index) {
                    vertex_offset = 0;
                    do {
                        FT_MESH_LONG(FT_PLACEMENT_LONG(placement_offset,4)+vertex_offset+2) += FT_PLACEMENT_LONG(placement_offset,12);
                        FT_MESH_LONG(FT_PLACEMENT_LONG(placement_offset,4)+vertex_offset+3) -= FT_PLACEMENT_LONG(placement_offset,16);
                        FT_MESH_LONG(FT_PLACEMENT_LONG(placement_offset,4)+vertex_offset+4) += FT_PLACEMENT_LONG(placement_offset,20);
                        ++vertex_index;
                        vertex_offset += 3;
                    } while (FT_MESH_LONG(FT_PLACEMENT_LONG(placement_offset,4)) > vertex_index);
                }
                mesh_work.mesh_index = FT_PLACEMENT_LONG(placement_offset,4);
                model = &FT_MESH_LONG(mesh_work.mesh_index);
                facet_offset = mesh_work.mesh_index + model[0]*3 + 2;
                sum_x = 0;
                sum_y = 0;
                sum_z = 0;
                /* The original reads the facet count after clearing the sums. */
                mesh_work.facet_count = model[1];
                loop_counts.sample_count = 0;
                if (mesh_work.facet_count > 0) {
                    facet = &FT_MESH_LONG(facet_offset+1);
                    /* The previous vertex counter is free for this facet walk;
                     * the next vertex traversal initializes it again. */
                    vertex_index = mesh_work.facet_count;
                    do {
                        classification = (unsigned long)facet[-1] >> 16;
                        if (classification < 40)
                            classification %= 10;
                        if (classification < 5 || classification == 6) {
                            coordinates = &FT_MESH_LONG(mesh_work.mesh_index+facet[0]*3);
                            sum_x += coordinates[2];
                            sum_y += coordinates[3];
                            sum_z += coordinates[4];
                            coordinates = &FT_MESH_LONG(mesh_work.mesh_index+facet[1]*3);
                            sum_x += coordinates[2];
                            sum_y += coordinates[3];
                            sum_z += coordinates[4];
                            coordinates = &FT_MESH_LONG(mesh_work.mesh_index+facet[2]*3);
                            sum_x += coordinates[2];
                            sum_y += coordinates[3];
                            sum_z += coordinates[4];
                            loop_counts.sample_count += 3;
                        }
                        facet += 11;

                    } while (--vertex_index);
                }
                if (loop_counts.sample_count == 0) {
                    sum_x = 0;
                    sum_y = 0;
                    sum_z = 0;
                    loop_counts.sample_count = 0;
                    facet_offset = mesh_work.mesh_index + FT_MESH_LONG(mesh_work.mesh_index)*3 + 2;
                    if (mesh_work.facet_count > 0) {
                        facet = &FT_MESH_LONG(facet_offset+1);
                        vertex_index = mesh_work.facet_count;
                        do {
                            classification = (unsigned long)facet[-1] >> 16;
                            if (classification < 40) {
                                coordinates = &FT_MESH_LONG(mesh_work.mesh_index+facet[0]*3);
                                sum_x += coordinates[2];
                                sum_y += coordinates[3];
                                sum_z += coordinates[4];
                                coordinates = &FT_MESH_LONG(mesh_work.mesh_index+facet[1]*3);
                                sum_x += coordinates[2];
                                sum_y += coordinates[3];
                                sum_z += coordinates[4];
                                coordinates = &FT_MESH_LONG(mesh_work.mesh_index+facet[2]*3);
                                sum_x += coordinates[2];
                                sum_y += coordinates[3];
                                sum_z += coordinates[4];
                                loop_counts.sample_count += 3;
                            }
                            facet += 11;

                        } while (--vertex_index);
                    }
                }
                if (loop_counts.sample_count != 0) {
                    FT_PLACEMENT_LONG(placement_offset,12) = sum_x/loop_counts.sample_count;
                    FT_PLACEMENT_LONG(placement_offset,16) = sum_y/loop_counts.sample_count;
                    FT_PLACEMENT_LONG(placement_offset,20) = sum_z/loop_counts.sample_count;
                } else {
                    sum_x = 0;
                    sum_y = 0;
                    sum_z = 0;
                    loop_counts.sample_count = 0;
                    facet_offset = mesh_work.mesh_index + FT_MESH_LONG(mesh_work.mesh_index)*3 + 2;
                    if (mesh_work.facet_count > 0) {
                        facet = &FT_MESH_LONG(facet_offset+1);
                        /* This last narrow read retains the measured fallback
                         * allocation; an ordinary read adds spills with MSVC 4.2. */
                        vertex_index = *(long *)&mesh_work.facet_count;
                        /* All facets contribute three vertex indices here. */
                        loop_counts.sample_count = vertex_index*3;
                        do {
                            coordinates = &FT_MESH_LONG(mesh_work.mesh_index+facet[0]*3);
                            sum_x += coordinates[2];
                            sum_y += coordinates[3];
                            sum_z += coordinates[4];
                            coordinates = &FT_MESH_LONG(mesh_work.mesh_index+facet[1]*3);
                            sum_x += coordinates[2];
                            sum_y += coordinates[3];
                            sum_z += coordinates[4];
                            coordinates = &FT_MESH_LONG(mesh_work.mesh_index+facet[2]*3);
                            sum_x += coordinates[2];
                            sum_y += coordinates[3];
                            sum_z += coordinates[4];
                            facet += 11;

                        } while (--vertex_index);
                    }
                    /* No zero-divisor guard is present in the original fallback. */
                    FT_PLACEMENT_LONG(placement_offset,12) = sum_x/loop_counts.sample_count;
                    FT_PLACEMENT_LONG(placement_offset,16) = sum_y/loop_counts.sample_count;
                    FT_PLACEMENT_LONG(placement_offset,20) = sum_z/loop_counts.sample_count;
                }
                /* Undo with the newly stored means, rather than the old translation. */
                mesh_work.mesh_index = FT_PLACEMENT_LONG(placement_offset,4);
                vertex_index = 0;
                vertex_offset = 0; /* cleared before the test, as in the original */
                if (FT_MESH_LONG(mesh_work.mesh_index) > vertex_index) {
                    do {
                        FT_MESH_LONG(FT_PLACEMENT_LONG(placement_offset,4)+vertex_offset+2) -= FT_PLACEMENT_LONG(placement_offset,12);
                        FT_MESH_LONG(FT_PLACEMENT_LONG(placement_offset,4)+vertex_offset+3) += FT_PLACEMENT_LONG(placement_offset,16);
                        vertex_index++;
                        FT_MESH_LONG(FT_PLACEMENT_LONG(placement_offset,4)+vertex_offset+4) -= FT_PLACEMENT_LONG(placement_offset,20);
                        vertex_offset += 3;
                    } while (FT_MESH_LONG(FT_PLACEMENT_LONG(placement_offset,4)) > vertex_index);
                }
                kind = FT_PLACEMENT_LONG(placement_offset,8);
                if (kind < 50 && kind != 8)
                    ++traversal.relevant_count;
            }
            placement_offset += 20;
            ++loop_counts.placement_index;
        } while (FT_PLACEMENT_COUNT > loop_counts.placement_index);
    }
    memset(visited,0,sizeof(visited));
    vertex_offset = 0;
    do {
        *(long *)((unsigned char *)FT_SURFACE_INDICES+vertex_offset) = 10000; /* Byte cursor; no quotient. */
        vertex_offset += 12;
    } while (vertex_offset < 18000);
    /* Both searches start from zero, cleared together in the original. */
    start_placement = 0;
    current = 0;
    while (FT_PLACEMENT_LONG(start_placement*20,8) != 0)
        ++start_placement;
    while (FT_PLACEMENT_LONG(current*20,8) != 1)
        ++current;
    dx = FT_PLACEMENT_LONG(start_placement*20,12)-FT_PLACEMENT_LONG(current*20,12);
    dz = FT_PLACEMENT_LONG(start_placement*20,20)-FT_PLACEMENT_LONG(current*20,20);
    /* The observed FPU operand order is -atan2(X difference,Z difference). */
    heading = -atan2((double)dx,(double)dz);
    if (heading < FT_ZERO)
        heading += FT_TWO_PI;
    if (heading >= FT_TWO_PI)
        heading -= FT_TWO_PI;
    visited[start_placement] = 1;
    FT_SURFACE_INDICES[start_placement].placement = 0;
    FT_SURFACE_INDICES[start_placement].heading = heading;
    FT_DIRECTIONS[0].forward.placement = start_placement;
    FT_DIRECTIONS[0].forward.heading = heading;
    FT_DIRECTIONS[0].reverse.placement = -1;
    FT_DIRECTIONS[0].reverse.heading = -1.0;
    direction_count = 1;
    loop_counts.placement_index = 0;
    traversal.loop_limit = traversal.relevant_count-3;
    if (traversal.loop_limit > 0) {
        do {
            scan = 0;
            best_distance = 99999999.0;
            loop_counts.sample_count = FT_PLACEMENT_COUNT;
            if (loop_counts.sample_count > scan) {
                scan_record = (long *)(FT_PLACEMENT_BASE+8);
                do {
                    if (scan != current && visited[scan] == 0) {
                        kind = scan_record[0];
                        if (kind == 2 || kind == 3 || kind == 7 || kind == 9) {
                            dx = FT_PLACEMENT_LONG(current*20,12)-scan_record[1];
                            dy = FT_PLACEMENT_LONG(current*20,16)-scan_record[2];
                            dy += dy;
                            dz = FT_PLACEMENT_LONG(current*20,20)-scan_record[3];
                            /* Complete X/Y before Z, as in the original x87 sum. */
                            distance = (double)dx*dx + (double)dy*dy;
                            distance = sqrt(distance + (double)dz*dz);
                            if (distance < best_distance) {
                                best_distance = distance;
                                nearest = scan;
                            }
                        }
                    }
                    scan_record = (long *)((unsigned char *)scan_record+20);
                    ++scan;
                } while (loop_counts.sample_count > scan);
            }
            dx = FT_PLACEMENT_LONG(current*20,12)-FT_PLACEMENT_LONG(nearest*20,12);
            dz = FT_PLACEMENT_LONG(current*20,20)-FT_PLACEMENT_LONG(nearest*20,20);
            /* The observed FPU operand order is -atan2(X difference,Z difference). */
            heading = -atan2((double)dx,(double)dz);
            if (heading < FT_ZERO)
                heading += FT_TWO_PI;
            if (heading >= FT_TWO_PI)
                heading -= FT_TWO_PI;
            visited[current] = 1;
            FT_SURFACE_INDICES[current].placement = direction_count;
            FT_SURFACE_INDICES[current].heading = heading;
            FT_DIRECTIONS[direction_count].forward.placement = current;
            FT_DIRECTIONS[direction_count].forward.heading = heading;
            FT_DIRECTIONS[direction_count].reverse.placement = -1;
            FT_DIRECTIONS[direction_count].reverse.heading = -1.0;
            ++direction_count;
            current = nearest;
            if (FT_PLACEMENT_LONG(current*20,8) == 3) {
                /* Reuse finished mesh locals for the branch origin and saved
                 * direction count, matching the measured MSVC 4.2 slot sharing. */
                mesh_work.facet_count = current;
                traversal.branch_byte_origin = direction_count*24;
                mesh_work.mesh_index = direction_count;
                branch_cursor = traversal.branch_byte_origin;
                do {
                    scan = 0;
                    best_distance = 99999999.0;
                    loop_counts.sample_count = FT_PLACEMENT_COUNT;
                    if (loop_counts.sample_count > scan) {
                        scan_record = (long *)(FT_PLACEMENT_BASE+8);
                        do {
                            if (scan != current) {
                                kind = scan_record[0];
                                if ((kind == 4 || kind == 6) && visited[scan] == 0) {
                                    dx = FT_PLACEMENT_LONG(current*20,12)-scan_record[1];
                                    dy = FT_PLACEMENT_LONG(current*20,16)-scan_record[2];
                                    dy += dy;
                                    dz = FT_PLACEMENT_LONG(current*20,20)-scan_record[3];
                                    distance = (double)dx*dx + (double)dy*dy;
                                    distance = sqrt(distance + (double)dz*dz);
                                    if (distance < best_distance) {
                                        best_distance = distance;
                                        nearest = scan;
                                    }
                                }
                            }
                            scan_record = (long *)((unsigned char *)scan_record+20);
                            ++scan;
                        } while (loop_counts.sample_count > scan);
                    }
                    dx = FT_PLACEMENT_LONG(current*20,12)-FT_PLACEMENT_LONG(nearest*20,12);
                    dz = FT_PLACEMENT_LONG(current*20,20)-FT_PLACEMENT_LONG(nearest*20,20);
                    /* The observed FPU operand order is -atan2(X difference,Z difference). */
                    heading = -atan2((double)dx,(double)dz);
                    if (heading < FT_ZERO)
                        heading += FT_TWO_PI;
                    if (heading >= FT_TWO_PI)
                        heading -= FT_TWO_PI;
                    visited[current] = 1;
                    FT_SURFACE_INDICES[current].placement = direction_count;
                    FT_SURFACE_INDICES[current].heading = heading;
                    ((FtSurfaceDirection *)((unsigned char *)FT_DIRECTIONS+branch_cursor))->forward.placement = current;
                    ((FtSurfaceDirection *)((unsigned char *)FT_DIRECTIONS+branch_cursor))->forward.heading = heading;
                    ((FtSurfaceDirection *)((unsigned char *)FT_DIRECTIONS+branch_cursor))->reverse.placement = -2;
                    ((FtSurfaceDirection *)((unsigned char *)FT_DIRECTIONS+branch_cursor))->reverse.heading = -2.0;
                    branch_cursor += 24;
                    current = nearest;
                    ++direction_count;
                    if (FT_PLACEMENT_LONG(current*20,8) == 6)
                        break;
                    ++loop_counts.placement_index;
                } while (1);
                current = mesh_work.facet_count;
                /* Preserve the forward end count while the reverse pass reuses
                 * mesh_work.facet_count as its byte cursor. The previous cursor is finished. */
                branch_cursor = direction_count;
                mesh_work.facet_count = traversal.branch_byte_origin;
                direction_count = mesh_work.mesh_index;
                do {
                    scan = 0;
                    best_distance = 99999999.0;
                    loop_counts.sample_count = FT_PLACEMENT_COUNT;
                    if (loop_counts.sample_count > scan) {
                        scan_record = (long *)(FT_PLACEMENT_BASE+8);
                        do {
                            if (scan != current) {
                                kind = scan_record[0];
                                if ((kind == 5 || kind == 6) && visited[scan] == 0) {
                                    dx = FT_PLACEMENT_LONG(current*20,12)-scan_record[1];
                                    dy = FT_PLACEMENT_LONG(current*20,16)-scan_record[2];
                                    dy += dy;
                                    dz = FT_PLACEMENT_LONG(current*20,20)-scan_record[3];
                                    distance = (double)dx*dx + (double)dy*dy;
                                    distance = sqrt(distance + (double)dz*dz);
                                    if (distance < best_distance) {
                                        best_distance = distance;
                                        nearest = scan;
                                    }
                                }
                            }
                            scan_record = (long *)((unsigned char *)scan_record+20);
                            ++scan;
                        } while (loop_counts.sample_count > scan);
                    }
                    dx = FT_PLACEMENT_LONG(current*20,12)-FT_PLACEMENT_LONG(nearest*20,12);
                    dz = FT_PLACEMENT_LONG(current*20,20)-FT_PLACEMENT_LONG(nearest*20,20);
                    /* The observed FPU operand order is -atan2(X difference,Z difference). */
                    heading = -atan2((double)dx,(double)dz);
                    if (heading < FT_ZERO)
                        heading += FT_TWO_PI;
                    if (heading >= FT_TWO_PI)
                        heading -= FT_TWO_PI;
                    FT_SURFACE_INDICES[current].placement = -direction_count;
                    visited[current] = 1;
                    FT_SURFACE_INDICES[current].heading = heading;
                    mesh_work.facet_count += 24;
                    ((FtSurfaceDirection *)((unsigned char *)FT_DIRECTIONS+mesh_work.facet_count-24))->reverse.placement = current;
                    ((FtSurfaceDirection *)((unsigned char *)FT_DIRECTIONS+mesh_work.facet_count-24))->reverse.heading = heading;
                    ++direction_count;
                    current = nearest;
                    if (FT_PLACEMENT_LONG(current*20,8) == 6)
                        break;
                    ++loop_counts.placement_index;
                } while (1);
                direction_count = branch_cursor;
            }
            if (FT_PLACEMENT_LONG(current*20,8) == 7) {
                best_distance = 99999999.0;
                scan = 0;
                loop_counts.sample_count = FT_PLACEMENT_COUNT;
                if (loop_counts.sample_count > scan) {
                    scan_record = (long *)(FT_PLACEMENT_BASE+8);
                    do {
                        if (scan != current) {
                            kind = scan_record[0];
                            if ((kind == 7) && visited[scan] == 0) {
                                dx = FT_PLACEMENT_LONG(current*20,12)-scan_record[1];
                                dy = FT_PLACEMENT_LONG(current*20,16)-scan_record[2];
                                dy += dy;
                                dz = FT_PLACEMENT_LONG(current*20,20)-scan_record[3];
                                distance = (double)dx*dx + (double)dy*dy;
                                distance = sqrt(distance + (double)dz*dz);
                                if (distance < best_distance) {
                                    best_distance = distance;
                                    nearest = scan;
                                }
                            }
                        }
                        scan_record = (long *)((unsigned char *)scan_record+20);
                        ++scan;
                    } while (loop_counts.sample_count > scan);
                }
                dx = FT_PLACEMENT_LONG(current*20,12)-FT_PLACEMENT_LONG(20 * nearest,12);
                dz = FT_PLACEMENT_LONG(current*20,20)-FT_PLACEMENT_LONG(nearest*20,20);
                /* The observed FPU operand order is -atan2(X difference,Z difference). */
                heading = -atan2((double)dx,(double)dz);
                if (heading < FT_ZERO)
                    heading += FT_TWO_PI;
                if (heading >= FT_TWO_PI)
                    heading -= FT_TWO_PI;
                visited[current] = 1;
                FT_SURFACE_INDICES[current].placement = direction_count;
                FT_SURFACE_INDICES[current].heading = heading;
                FT_DIRECTIONS[direction_count].forward.placement = current;
                FT_DIRECTIONS[direction_count].forward.heading = heading;
                FT_DIRECTIONS[direction_count].reverse.placement = -1;
                FT_DIRECTIONS[direction_count].reverse.heading = -1.0;
                ++direction_count;
                current = nearest;
            }
            ++loop_counts.placement_index;
        } while (traversal.loop_limit > loop_counts.placement_index);
    }
    scan = 0;
    if (FT_PLACEMENT_COUNT > scan) {
        do {
            if (FT_PLACEMENT_LONG(scan*20,8) == 0) {
                nearest = scan;
                break;
            }
            ++scan;
        } while (FT_PLACEMENT_COUNT > scan);
    }
    dx = FT_PLACEMENT_LONG(current*20,12)-FT_PLACEMENT_LONG(nearest*20,12);
    dz = FT_PLACEMENT_LONG(current*20,20)-FT_PLACEMENT_LONG(nearest*20,20);
    /* The observed FPU operand order is -atan2(X difference,Z difference). */
    heading = -atan2((double)dx,(double)dz);
    if (heading < FT_ZERO)
        heading += FT_TWO_PI;
    if (heading >= FT_TWO_PI)
        heading -= FT_TWO_PI;
    visited[current] = 1;
    FT_SURFACE_INDICES[current].placement = direction_count;
    FT_SURFACE_INDICES[current].heading = heading;
    FT_DIRECTIONS[direction_count].forward.placement = current;
    FT_DIRECTIONS[direction_count].forward.heading = heading;
    FT_DIRECTIONS[direction_count].reverse.placement = -1;
    FT_DIRECTIONS[direction_count].reverse.heading = -1.0;
    FT_RELEVANT_COUNT = traversal.relevant_count;
    g_sim_track_segment_count = direction_count+1;
    return 0;
}
#undef FT_BYTE_PTR
#undef FT_PLACEMENT_BASE
#undef FT_PLACEMENT_COUNT
#undef FT_PLACEMENT_LONG
#undef FT_MESH_LONG
#undef FT_ZERO
#undef FT_TWO_PI
#undef FT_SURFACE_INDICES
#undef FT_DIRECTIONS
#undef FT_RELEVANT_COUNT
