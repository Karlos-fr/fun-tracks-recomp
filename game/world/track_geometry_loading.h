/**
 * @file track_geometry_loading.h
 * @brief Données de piste des adversaires : nœuds de route tirés du fichier .TRI, listes de
 * nœuds par segment de piste, état de conduite de chaque adversaire.
 *
 * Origine : FUN_WIN.EXE 0x00414D80-0x004171A0 (track_geometry_loading.c du decomp).
 */
#ifndef FUNTRACKS_TRACK_GEOMETRY_LOADING_H
#define FUNTRACKS_TRACK_GEOMETRY_LOADING_H
#include "game/base_types.h"
#include "game/simulation/car.h"
#include "game/world/world.h"
#include "game/data/global_data_links.h"
#include "game/world/tri_file.h"

/** Genre d'un élément des listes de nœuds (premier octet de l'élément). */
enum FtTrackNodeKind {
    FT_TRACK_NODE_ROAD = 0,  /**< Nœud de route (FtTrackRoadNode). */
    FT_TRACK_NODE_MARKER = 1 /**< Repère d'un octet : segment sans route de ce côté (placement -2). */
};

#pragma pack(push, 1)
/**
 * Nœud de route d'un segment, pour un sens de parcours (75 octets, pool de 1 500) : la ligne
 * qui traverse la route entre ses deux bords A et B, et les directions vers le nœud suivant.
 * Coordonnées du monde (placement + 25600 en x et z). Rempli par
 * ft_track_load_opponent_track_data, lu par la conduite des adversaires.
 */
typedef struct FtTrackRoadNode {
    unsigned char node_kind;          /**< +0x00, FT_TRACK_NODE_ROAD. */
    signed char surface_code;         /**< +0x01, octet 0 de l'enregistrement .TRI ; index de g_car_motion_slot_weights. */
    int32_t edge_a_x;                    /**< +0x02, bord A (premier sommet nommé par le .TRI). */
    int32_t edge_a_y;                    /**< +0x06, hauteur du bord A. */
    int32_t edge_a_z;                    /**< +0x0A */
    int32_t edge_b_x;                    /**< +0x0E, bord B (second sommet). */
    int32_t edge_b_y;                    /**< +0x12 */
    int32_t edge_b_z;                    /**< +0x16 */
    int32_t inner_a_x;                   /**< +0x1A, point à 18 unités du bord A vers B. */
    int32_t inner_a_z;                   /**< +0x1E */
    int32_t inner_b_x;                   /**< +0x22, point à 18 unités du bord B vers A. */
    int32_t inner_b_z;                   /**< +0x26 */
    float edge_a_heading_rad;         /**< +0x2A, direction du bord A vers celui du nœud suivant. */
    float heading_rad;                /**< +0x2E, direction du milieu de la route vers le nœud suivant. */
    float edge_b_heading_rad;         /**< +0x32 */
    /** +0x36, pente du bord A vers le nœud suivant. Bizarrerie d'origine : atan2(dy, dx), la
     * distance horizontale ne compte que l'écart en x. */
    float edge_a_slope_rad;
    float slope_rad;                  /**< +0x3A, même calcul pour le milieu. */
    float edge_b_slope_rad;           /**< +0x3E */
    float across_heading_rad;         /**< +0x42, direction du bord A vers le bord B. */
    float across_reverse_heading_rad; /**< +0x46, direction du bord B vers le bord A. */
    /** +0x4A, octet 109 du .TRI : 1 ou 2, la route se partage en deux voies et le nœud est
     * dédoublé (moitié côté A puis moitié côté B, ou l'inverse) ; 0 sinon. */
    unsigned char split_mode;
} FtTrackRoadNode;
#pragma pack(pop)

FT_LAYOUT32_CHECK(FtTrackRoadNodeSizeCheck, (sizeof(FtTrackRoadNode) == 75));

/** Élément d'une liste de nœuds : un FtTrackRoadNode ou un repère d'un octet, distingués par leur
 *  premier octet (FtTrackNodeKind). */
typedef unsigned char *FtTrackNodeEntry;

/**
 * Liste de nœuds d'un segment (tableau de pointeurs terminé par 0, dans
 * g_track_node_pointer_pool) : nœud du sens normal, nœud du sens inverse, nœuds de partage.
 */
typedef struct FtTrackSegmentNodes {
    FtTrackNodeEntry forward_node; /**< +0x00, FtTrackRoadNode ou repère (FT_TRACK_NODE_MARKER). */
    FtTrackNodeEntry reverse_node; /**< +0x04, 0 si le segment n'a qu'un sens. */
} FtTrackSegmentNodes;

#pragma pack(push, 4)
/**
 * État de conduite d'un adversaire (124 octets par voiture, la voiture 0 du joueur n'est pas
 * remplie). Les coefficients viennent de g_sim_vehicle_tuning_table (neuf doubles par modèle).
 */
typedef struct FtTrackOpponentState {
    double throttle_skill;            /**< +0x00, coefficient 0 ; x 1, 0,7 ou 0,4 selon la difficulté. */
    double unread_tuning;             /**< +0x08, coefficient 1, jamais relu. */
    double visibility_caution;        /**< +0x10, coefficient 2 : réduit l'accélération quand peu de segments sont en vue. */
    double top_speed_factor;          /**< +0x18, coefficient 3 : vitesse visée 120 + 60 x valeur km/h. */
    double boldness;                  /**< +0x20, coefficient 4 : choix de voie aux fourches, usage du turbo. */
    double avoidance_reach;           /**< +0x28, coefficient 5 : évitement des voitures à moins de 800 x valeur. */
    unsigned char unwritten_30[8];    /**< +0x30, jamais écrit. */
    double curve_caution;             /**< +0x38, coefficient 6 : poids des virages à venir. */
    double slope_caution;             /**< +0x40, coefficient 7 : poids de la pente à venir. */
    int32_t tuning_integer;              /**< +0x48, coefficient 8 converti en entier, jamais relu. */
    unsigned char unwritten_4c[8];    /**< +0x4C, jamais écrit. */
    int32_t throttle_command;            /**< +0x54, dernière commande d'accélération (0 à 100), barre de mise au point. */
    /** +0x58, rapport des distances aux deux bords, ramené hors de ]-1, 1[ : négatif quand la
     * voiture est plus près du bord A. */
    double edge_distance_ratio;
    int32_t stuck_timer;                 /**< +0x60, avance du nombre de voitures à chaque image de blocage ; manœuvre de dégagement de 43,2 à 108. */
    short preferred_side;             /**< +0x64, nœud choisi aux fourches (0 sens normal, 1 inverse). */
    short is_side_forced;             /**< +0x66, non nul : preferred_side s'impose, sinon le côté suit edge_distance_ratio. */
    int32_t last_segment;                /**< +0x68, dernier segment de piste suivi. */
    double fork_random;               /**< +0x6C, tirage 0 à 1 fait à l'entrée d'une fourche. */
    double steering_command;          /**< +0x74, commande de direction (-100 à 100). */
} FtTrackOpponentState;
#pragma pack(pop)

FT_LAYOUT32_CHECK(FtTrackOpponentStateSizeCheck, (sizeof(FtTrackOpponentState) == 0x7C));

/** Balayage du maillage du segment en cours (ft_track_find_mesh_edge_center). */
typedef struct FtTrackMeshScan {
    const int32_t *vertices;         /**< +0x00, sommets du maillage (x, y, z). */
    const int32_t *mesh;             /**< +0x04, maillage : nombre de sommets, nombre de faces. */
    int *retained_cursor;            /**< +0x08, écriture dans g_track_retained_triangle_indices. */
    const int32_t *placement_position; /**< +0x0C, position (x, y, z) du placement de l'objet. */
    int32_t edge_center_z;              /**< +0x10, copie de edge_center_z du dernier segment, jamais relue. */
} FtTrackMeshScan;

/** Fichier .TRI chargé et centre du bord du segment balayé. */
typedef struct FtTrackTriangleScan {
    FtTrackTriangleRow *rows;        /**< Lignes du fichier .TRI, une par placement (+0x00 et +0x04 :
                                          lignes et fichier chargé dans l'original). */
    int32_t edge_center_x;              /**< +0x08, moyenne en x des sommets de bord retenus. */
    int32_t edge_vertex_count;          /**< +0x0C, sommets de bord retenus (au plus 50). */
    int32_t edge_center_z;              /**< +0x10, moyenne en z. */
} FtTrackTriangleScan;

/** Résultat de ft_track_find_next_road_node. */
typedef struct FtTrackNodeSearch {
    short segment;                   /**< +0x00, segment trouvé. */
    short side;                      /**< +0x02, côté trouvé (0 sens normal, 1 inverse). */
    short placement;                 /**< +0x04, placement de l'objet de piste de ce côté. */
    short unused_6;                  /**< +0x06 */
    FtTrackNodeEntry **segment_node_lists; /**< +0x08, copie de g_track_segment_node_lists. */
} FtTrackNodeSearch;

#pragma pack(push, 4)
/** Un sens d'un segment de piste vu par ft_track_build_track_surface_geometry (FtSimTrackSegment). */
typedef struct FtSurfaceDirectionHalf {
    int32_t placement;
    double heading;
} FtSurfaceDirectionHalf;

/** Segment de piste (24 octets), même disposition que FtSimTrackSegment. */
typedef struct FtSurfaceDirection {
    FtSurfaceDirectionHalf forward;
    FtSurfaceDirectionHalf reverse;
} FtSurfaceDirection;
#pragma pack(pop)

/**
 * @brief Prépare les données de piste des adversaires : état de conduite de chaque adversaire, lecture du
 *        fichier .TRI, un nœud de route par segment et par sens, puis leurs directions.
 * @return 1 ; le code du lecteur de fichier est ignoré, comme dans l'original.
 */
int32_t ft_track_load_opponent_track_data(void);
/**
 * @brief Libère les cinq zones allouées par ft_track_load_opponent_track_data.
 * @return 1.
 */
int32_t ft_track_release_opponent_track_data(void);
/**
 * Centre du bord de la route dans le maillage balayé : retient les faces de route (genre de
 * surface inférieur à 40, hors unités 5, 6 et 7), puis les sommets que touchent une ou deux de
 * ces faces (le bord), et range la moyenne de leurs x et z dans g_track_triangle_scan.
 * Au plus 50 faces et 50 sommets.
 */
void ft_track_find_mesh_edge_center(void);
/**
 * @brief Cherche, à partir d'un segment et en avançant du pas signé donné, le premier segment qui a un nœud
 *        de route du côté demandé (ou de l'autre côté si celui-ci est vide) ; range le résultat dans
 *        g_track_node_search. Bizarrerie d'origine : sur le circuit 0, les segments 171 à 173 sont toujours
 *        sautés.
 * @param entry_index Segment de départ (ramené dans 0..g_sim_track_segment_count-1).
 * @param side Côté demandé.
 * @param step Pas signé, en segments.
 */
void ft_track_find_next_road_node(short entry_index, short side,
    short step);
/**
 * @brief Prépare la géométrie des segments de piste : centre le maillage de chaque placement sur la moyenne
 *        de ses faces de route, puis enchaîne les placements, du départ au plus proche suivant, pour remplir
 *        le cap de chaque sens de segment (embranchements compris).
 * @return 0.
 */
int32_t ft_track_build_track_surface_geometry(void);

/** États de conduite des adversaires (FtTrackOpponentState[g_sim_active_car_count]). */
extern FtTrackOpponentState *g_track_opponent_states;
/** Pool des nœuds de route (1 500 x FtTrackRoadNode). */
extern FtTrackRoadNode *g_track_road_node_pool;
/** Liste de nœuds de chaque segment (g_sim_track_segment_count listes dans g_track_node_pointer_pool,
 *  commençant par FtTrackSegmentNodes). */
extern FtTrackNodeEntry **g_track_segment_node_lists;
/** Pool des repères d'un octet (50). */
extern unsigned char *g_track_marker_pool;
/** Pool des pointeurs des listes de nœuds (3 000). */
extern FtTrackNodeEntry *g_track_node_pointer_pool;
/** Résultat de la dernière recherche de ft_track_find_next_road_node. */
extern FtTrackNodeSearch g_track_node_search;
/** Prochain nœud libre dans g_track_road_node_pool. */
extern FtTrackRoadNode *g_track_road_node_cursor;
/** Faces du maillage balayé : 11 mots chacune (genre dans le mot haut du premier, trois sommets...). */
extern const int32_t *g_track_mesh_faces;
/** Maillage du placement en cours de balayage. */
extern FtTrackMeshScan g_track_mesh_scan;
/** Lignes du fichier .TRI et centre du bord retenu par le dernier balayage. */
extern FtTrackTriangleScan g_track_triangle_scan;
/** Taille lue du fichier .TRI : 500 octets par placement, plus 4. */
extern int32_t g_track_triangle_file_size;
/** Centre en x du bord du dernier segment, calculé au chargement et jamais relu. */
extern int32_t g_track_last_segment_edge_center_x;
/** Prochain repère libre dans g_track_marker_pool. */
extern unsigned char *g_track_marker_cursor;
/** Faces de route retenues pendant le balayage d'un maillage. */
extern int g_track_retained_triangle_indices[50];
/** Sommets de bord retenus pendant le balayage d'un maillage. */
extern int g_track_selected_vertex_indices[50];
/** Écriture dans g_track_selected_vertex_indices. */
extern int *g_track_edge_vertex_cursor;
/** Faces de route retenues dans le maillage balayé (au plus 50). */
extern volatile int32_t g_track_retained_triangle_count;
#endif /* FUNTRACKS_TRACK_GEOMETRY_LOADING_H */
