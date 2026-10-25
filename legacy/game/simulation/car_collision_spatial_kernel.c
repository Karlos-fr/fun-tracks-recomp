/*
 * Builds the car collision spatial result from the world geometry collection.
 *
 * 0x00412F00 is a C function with an __asm block, not assembler: its
 * prologue and body are cl code, and it has no FPO record because the
 * block moves the stack (EBP frame). Its file of origin is not proven; it
 * stays an object of its own between world_geometry_pipeline and
 * update_car_track_interaction.
 * Compiler profile: MSVC 4.2 /O2 /G5
 */
#include "car_collision_spatial_kernel.h"

#define FT_COLLISION_DISTANCE_SENTINEL 1000000000L

#define FT_WORLD_GEOMETRY_CELL_WIDTH ((long)g_world_geometry_collection_state[0x14 / 4])
#define FT_WORLD_GEOMETRY_ROW_DEPTH ((long)g_world_geometry_collection_state[0x24 / 4])
#define FT_WORLD_GEOMETRY_ROW_CELL_COUNT ((long)g_world_geometry_collection_state[0x28 / 4])
#define FT_WORLD_GEOMETRY_CELL_TABLE ((FtSpatialCell *)g_world_geometry_collection_state[0x30 / 4])
#define FT_WORLD_GEOMETRY_CANDIDATE_END ((FtSpatialCandidate *)g_world_geometry_collection_state[0x34 / 4])
#define FT_WORLD_GEOMETRY_RESULT ((unsigned long *)&g_world_geometry_collection_state[0x3C / 4])
#define FT_WORLD_GEOMETRY_SELECTED_CELL ((FtSpatialCell *)g_world_geometry_collection_state[0xDC / 4])
#define FT_WORLD_GEOMETRY_BEST_CANDIDATE_SLOT (*(FtSpatialCandidate * volatile *)&g_world_geometry_collection_state[0x88 / 4])
#define FT_WORLD_GEOMETRY_CANDIDATE_DISTANCE_SLOT (*(volatile long *)&g_world_geometry_collection_state[0xCC / 4])
#define FT_WORLD_GEOMETRY_SCAN_CANDIDATE_SLOT (*(FtSpatialCandidate **)&g_world_geometry_collection_state[0xD8 / 4])

extern unsigned long g_world_geometry_collection_state[];
/* Bizarrerie d'origine : huit octets nuls qu'aucune routine ne lit. Ils suivent les 4 octets de
 * .data de world_geometry_pipeline (0x0049379C), alignés sur 8, et ouvrent le .data de ce fichier. */
/* Origine : 0x004937A0 g_FtObservedAbsoluteData_004937A0. */
unsigned char g_sim_collision_unread_bytes[8] = { 0 };
/* Candidate scratch of 0x00412F00 (.bss). The program references only
 * 0x005C2F40 and 0x005C2F48 before the next referenced address 0x005C30D0,
 * so the extent is at most 0x190 bytes: 50 candidates. */
/* Origine : 0x005C2F40 g_FtCollisionSpatialScratch. */
FtSpatialCandidate g_collision_spatial_scratch[50];
extern long ft_sim_average_indexed_triplet_value_with_bias(void *context, long fixed_position, long fixed_depth);
extern void FtBuildSpatialObjectLowerBoundHelper466A8(void);
extern void FtBuildSpatialObjectUpperBoundHelper46711(void);


/* Work area of the kernel, 0x004C53D8..0x004C5483 (.bss, the assembler
 * storage module car_collision_spatial_kernel_bss_asm.asm). The result
 * block returned to the callers starts at 0x004C53E0. */
typedef struct FtCarCollisionSpatialWork {
    FtSpatialCandidate *candidate_end; /* 0x004C53D8 */
    long unused_04;                    /* 0x004C53DC */
    long result_kind;                  /* 0x004C53E0: -1 when no candidate */
    long result_normal[3];             /* 0x004C53E4 */
    long result_vertices[9];           /* 0x004C53F0: three vertices, origin added */
    long result_record_id;             /* 0x004C5414 */
    long result_response_y;            /* 0x004C5418 */
    long result_response_z;            /* 0x004C541C */
    long unused_44[3];                 /* 0x004C5420 */
    FtSpatialCandidate *best;          /* 0x004C542C */
    long kind;                         /* 0x004C5430 */
    long origin[3];                    /* 0x004C5434 */
    long vertex0[3];                   /* 0x004C5440 */
    long vertex1[3];                   /* 0x004C544C */
    long vertex2[3];                   /* 0x004C5458 */
    long record_id;                    /* 0x004C5464 */
    long response_y;                   /* 0x004C5468 */
    long response_z;                   /* 0x004C546C */
    long distance;                     /* 0x004C5470 */
    long depth;                        /* 0x004C5474 */
    long position;                     /* 0x004C5478 */
    FtSpatialCandidate *scan;          /* 0x004C547C */
    FtSpatialCell *cell;               /* 0x004C5480 */
} FtCarCollisionSpatialWork;

/* Zone de travail du noyau, définie en assembleur (car_collision_spatial_kernel_bss_asm.asm). */
extern unsigned char g_sim_collision_spatial_work[0xAC];
#define FT_WORK (*(FtCarCollisionSpatialWork *)g_sim_collision_spatial_work)

/* Origine : 0x00412F00 BuildCarCollisionSpatialObject412F00. */
/*
 * Cherche le triangle du décor sous un point et rend le contact avec la piste (type, normale,
 * trois sommets dans le monde, étiquettes de l'objet) aux routines de mise à jour des voitures.
 *
 * fixed_position, fixed_depth : coordonnées X et Z du point ; choisissent la cellule de la grille.
 * fixed_height : hauteur comparée à la moyenne de chaque triangle candidat.
 * Retour : le bloc résultat (0x004C53E0), type -1 si aucun triangle.
 *
 * Les deux parcours de bornes prennent leurs arguments en registres, d'où le bloc __asm ; le
 * reste est du C compilé (cadre EBP, sans enregistrement FPO, comme l'original).
 */
long *ft_sim_probe_track_contact(
    long fixed_position,
    long fixed_height,
    long fixed_depth)
{
    long best_distance;
    long best_kind;
    long kind;
    FtSpatialOwner *owner;
    FtTripletRecord *triplet;
    long *vertices;
    long ax, ay, az;
    long bx, by, bz;

    FT_WORK.cell = (FtSpatialCell *)FT_WORLD_GEOMETRY_CELL_TABLE
        + (fixed_depth / FT_WORLD_GEOMETRY_ROW_DEPTH) * FT_WORLD_GEOMETRY_ROW_CELL_COUNT
        + fixed_position / FT_WORLD_GEOMETRY_CELL_WIDTH;
    FT_WORK.position = fixed_position;
    FT_WORK.depth = fixed_depth;

    __asm {
        push eax
        push ebx
        push ecx
        push edx
        push esi
        push edi
        mov eax, dword ptr [g_sim_collision_spatial_work + 0A8h]
        mov esi, dword ptr [eax]
        xor ecx, ecx
        mov cx, word ptr [eax + 0Ah]
        mov ebx, dword ptr [g_sim_collision_spatial_work + 9Ch]
        mov edx, dword ptr [g_sim_collision_spatial_work + 0A0h]
        mov edi, offset g_collision_spatial_scratch
        call FtBuildSpatialObjectLowerBoundHelper466A8
        mov eax, dword ptr [g_sim_collision_spatial_work + 0A8h]
        mov esi, dword ptr [eax + 4]
        xor ecx, ecx
        mov cx, word ptr [eax + 8]
        mov ebx, dword ptr [g_sim_collision_spatial_work + 9Ch]
        mov edx, dword ptr [g_sim_collision_spatial_work + 0A0h]
        call FtBuildSpatialObjectUpperBoundHelper46711
        mov dword ptr [g_sim_collision_spatial_work], edi
        pop edi
        pop esi
        pop edx
        pop ecx
        pop ebx
        pop eax
    }

    if (FT_WORK.candidate_end == g_collision_spatial_scratch) {
        FT_WORK.result_kind = -1;
        return &FT_WORK.result_kind;
    }

    best_kind = 79;
    FT_WORK.best = g_collision_spatial_scratch;
    if (FT_WORK.candidate_end > g_collision_spatial_scratch + 1) {
        best_distance = FT_COLLISION_DISTANCE_SENTINEL;
        for (FT_WORK.scan = g_collision_spatial_scratch;
             FT_WORK.candidate_end > FT_WORK.scan;
             FT_WORK.scan++) {
            FT_WORK.distance = ft_sim_average_indexed_triplet_value_with_bias(
                FT_WORK.scan, fixed_position, fixed_depth);
            FT_WORK.distance -= fixed_height;
            if (FT_WORK.distance < 0) {
                FT_WORK.distance = -FT_WORK.distance;
            } else {
                FT_WORK.distance *= FT_WORK.distance;
            }
            kind = ((FtTripletRecord *)FT_WORK.scan->triplet)->normal_or_sort >> 16;
            /* Prefer the nearest triangle, but keep one whose kind is 40..79
             * against a nearer one of another kind. */
            if ((best_distance > FT_WORK.distance && (kind < 40 || kind > 79))
                    || ((best_distance > FT_WORK.distance || kind < 40 || kind > 79)
                        && best_kind >= 40 && best_kind <= 79)) {
                best_kind = kind;
                best_distance = FT_WORK.distance;
                FT_WORK.best = FT_WORK.scan;
            }
        }
    }

    owner = (FtSpatialOwner *)FT_WORK.best->owner;
    triplet = (FtTripletRecord *)FT_WORK.best->triplet;
    FT_WORK.kind = triplet->normal_or_sort >> 16;
    FT_WORK.origin[0] = owner->origin_x;
    FT_WORK.origin[1] = owner->origin_y;
    FT_WORK.origin[2] = owner->origin_z;
    vertices = owner->vertex_records + 2 + triplet->first_index * 3;
    FT_WORK.vertex0[0] = vertices[0];
    FT_WORK.vertex0[1] = vertices[1];
    FT_WORK.vertex0[2] = vertices[2];
    vertices = owner->vertex_records + 2 + triplet->second_index * 3;
    FT_WORK.vertex1[0] = vertices[0];
    FT_WORK.vertex1[1] = vertices[1];
    FT_WORK.vertex1[2] = vertices[2];
    vertices = owner->vertex_records + 2 + triplet->third_index * 3;
    FT_WORK.vertex2[0] = vertices[0];
    FT_WORK.vertex2[1] = vertices[1];
    FT_WORK.vertex2[2] = vertices[2];
    FT_WORK.record_id = owner->record_id;
    FT_WORK.response_y = owner->response_y;
    FT_WORK.response_z = owner->response_z;

    /* Normal: (vertex0 - vertex1) x (vertex2 - vertex1). */
    ax = FT_WORK.vertex0[0] - FT_WORK.vertex1[0];
    ay = FT_WORK.vertex0[1] - FT_WORK.vertex1[1];
    az = FT_WORK.vertex0[2] - FT_WORK.vertex1[2];
    bx = FT_WORK.vertex2[0] - FT_WORK.vertex1[0];
    by = FT_WORK.vertex2[1] - FT_WORK.vertex1[1];
    bz = FT_WORK.vertex2[2] - FT_WORK.vertex1[2];
    FT_WORK.result_kind = FT_WORK.kind;
    FT_WORK.result_normal[0] = ay * bz - az * by;
    FT_WORK.result_normal[1] = az * bx - ax * bz;
    FT_WORK.result_normal[2] = ax * by - ay * bx;

    /* Vertices in world space: x and z offset by the origin, y measured down. */
    FT_WORK.result_vertices[0] = FT_WORK.origin[0] + FT_WORK.vertex0[0];
    FT_WORK.result_vertices[1] = FT_WORK.vertex0[1] - FT_WORK.origin[1];
    FT_WORK.result_vertices[2] = FT_WORK.vertex0[2] + FT_WORK.origin[2];
    FT_WORK.result_vertices[3] = FT_WORK.origin[0] + FT_WORK.vertex1[0];
    FT_WORK.result_vertices[4] = FT_WORK.vertex1[1] - FT_WORK.origin[1];
    FT_WORK.result_vertices[5] = FT_WORK.vertex1[2] + FT_WORK.origin[2];
    FT_WORK.result_vertices[6] = FT_WORK.origin[0] + FT_WORK.vertex2[0];
    FT_WORK.result_vertices[7] = FT_WORK.vertex2[1] - FT_WORK.origin[1];
    FT_WORK.result_vertices[8] = FT_WORK.origin[2] + FT_WORK.vertex2[2];
    FT_WORK.result_record_id = FT_WORK.record_id;
    FT_WORK.result_response_y = FT_WORK.response_y;
    FT_WORK.result_response_z = FT_WORK.response_z;
    return &FT_WORK.result_kind;
}
