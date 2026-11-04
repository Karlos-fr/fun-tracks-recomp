/**
 * @file ft_render_smooth_normals.c
 * @brief Normales lissées des maillages du jeu (voir ft_render_smooth_normals.h).
 *
 * Origine : aucune ; ajout de la recomp.
 */
#include "render/ft_render_smooth_normals.h"

#include <SDL3/SDL.h>

/** Deux faces vont ensemble si leurs normales font moins de 45° (cosinus). */
#define SMOOTH_COSINE 0.7071

/** Normale d'une face, de la longueur du double de son aire (les grandes faces pèsent plus). */
typedef struct FaceNormal {
    double vector[3];
    double unit[3];
} FaceNormal;

/**
 * @brief Normale d'une face, pondérée et unitaire.
 * @param face Face.
 * @param out Reçoit la normale.
 */
static void face_normal(const FtSmoothFace *face, FaceNormal *out)
{
    double a[3];
    double b[3];
    double length;
    int axis;

    for (axis = 0; axis < 3; ++axis) {
        a[axis] = (double)face->corners[1][axis] - face->corners[0][axis];
        b[axis] = (double)face->corners[2][axis] - face->corners[0][axis];
    }
    out->vector[0] = a[1] * b[2] - a[2] * b[1];
    out->vector[1] = a[2] * b[0] - a[0] * b[2];
    out->vector[2] = a[0] * b[1] - a[1] * b[0];
    length = SDL_sqrt(out->vector[0] * out->vector[0] + out->vector[1] * out->vector[1] +
                      out->vector[2] * out->vector[2]);
    for (axis = 0; axis < 3; ++axis) {
        out->unit[axis] = length > 0.0 ? out->vector[axis] / length : 0.0;
    }
}

/**
 * @brief Empreinte d'une position (table des sommets).
 * @param position Position.
 * @return L'empreinte.
 */
static uint32_t hash_position(const int32_t position[3])
{
    uint32_t hash = 2166136261u;
    int axis;

    for (axis = 0; axis < 3; ++axis) {
        hash = (hash ^ (uint32_t)position[axis]) * 16777619u;
        hash ^= hash >> 15;
    }
    return hash;
}

/** @brief Calcule les normales lissées et les sommets libres (voir ft_render_smooth_normals.h). */
int ft_render_smooth_normals(const FtSmoothFace *faces, int count, FtSmoothCorners *corners)
{
    FaceNormal *normals = (FaceNormal *)SDL_calloc((size_t)(count > 0 ? count : 1), sizeof(FaceNormal));
    uint32_t capacity = 1;
    int32_t *slots;            /* Table des positions : rang du premier coin qui l'a, ou -1. */
    int *vertex_of_corner;     /* Sommet (rang dans la table) de chaque coin. */
    int *first;                /* Par sommet : début de sa liste de coins dans members. */
    int *members;              /* Coins de chaque sommet, rangés sommet par sommet. */
    int *fill;
    unsigned char *vertex_free;
    int vertex_count = 0;
    int face;
    int corner;
    int vertex;

    while (capacity < (uint32_t)(count > 0 ? count : 1) * 6u) {
        capacity <<= 1;
    }
    slots = (int32_t *)SDL_malloc(capacity * sizeof(int32_t));
    vertex_of_corner = (int *)SDL_malloc((size_t)(count > 0 ? count : 1) * 3 * sizeof(int));
    first = (int *)SDL_calloc((size_t)(count > 0 ? count : 1) * 3 + 1, sizeof(int));
    members = (int *)SDL_malloc((size_t)(count > 0 ? count : 1) * 3 * sizeof(int));
    fill = (int *)SDL_calloc((size_t)(count > 0 ? count : 1) * 3 + 1, sizeof(int));
    vertex_free = (unsigned char *)SDL_malloc((size_t)(count > 0 ? count : 1) * 3);
    SDL_memset(corners, 0, (size_t)count * sizeof(FtSmoothCorners));
    if (normals == NULL || slots == NULL || vertex_of_corner == NULL || first == NULL || members == NULL ||
        fill == NULL || vertex_free == NULL) {
        /* Sans mémoire : la normale de chaque face, aucun sommet libre. */
        for (face = 0; face < count && normals != NULL; ++face) {
            face_normal(&faces[face], &normals[face]);
            for (corner = 0; corner < 3; ++corner) {
                corners[face].normals[corner][0] = (float)normals[face].unit[0];
                corners[face].normals[corner][1] = (float)normals[face].unit[1];
                corners[face].normals[corner][2] = (float)normals[face].unit[2];
            }
        }
        SDL_free(normals);
        SDL_free(slots);
        SDL_free(vertex_of_corner);
        SDL_free(first);
        SDL_free(members);
        SDL_free(fill);
        SDL_free(vertex_free);
        return 0;
    }
    SDL_memset(slots, 0xff, capacity * sizeof(int32_t));
    /* Sommets : un rang par position distincte. */
    for (face = 0; face < count; ++face) {
        face_normal(&faces[face], &normals[face]);
        for (corner = 0; corner < 3; ++corner) {
            const int32_t *position = faces[face].corners[corner];
            uint32_t slot = hash_position(position) & (capacity - 1u);

            vertex_of_corner[face * 3 + corner] = -1;
            if (!faces[face].is_used) {
                continue;
            }
            while (slots[slot] >= 0) {
                const int32_t *other = faces[slots[slot] / 3].corners[slots[slot] % 3];

                if (other[0] == position[0] && other[1] == position[1] && other[2] == position[2]) {
                    break;
                }
                slot = (slot + 1u) & (capacity - 1u);
            }
            if (slots[slot] < 0) {
                slots[slot] = face * 3 + corner;
                fill[slots[slot]] = vertex_count++;
            }
            vertex_of_corner[face * 3 + corner] = fill[slots[slot]];
        }
    }
    /* Coins de chaque sommet, rangés sommet par sommet (comptage). */
    SDL_memset(fill, 0, ((size_t)count * 3 + 1) * sizeof(int));
    for (face = 0; face < count * 3; ++face) {
        if (vertex_of_corner[face] >= 0) {
            ++first[vertex_of_corner[face] + 1];
        }
    }
    for (vertex = 0; vertex < vertex_count; ++vertex) {
        first[vertex + 1] += first[vertex];
    }
    for (face = 0; face < count * 3; ++face) {
        vertex = vertex_of_corner[face];
        if (vertex >= 0) {
            members[first[vertex] + fill[vertex]++] = face;
        }
    }
    /* Sommet libre : toutes ses faces sont bombables, vont deux à deux ensemble (même sens), et il n'est
     * pas au bord du maillage. Au bord (arête d'une seule face), le maillage voisin, qui ne le voit pas,
     * garde l'arête droite : elle doit le rester ici aussi, sinon une fente s'ouvre. */
    for (vertex = 0; vertex < vertex_count; ++vertex) {
        int is_free = 1;
        int i;
        int j;

        for (i = first[vertex]; i < first[vertex + 1] && is_free; ++i) {
            const FaceNormal *a = &normals[members[i] / 3];
            int face_of = members[i] / 3;
            int side;

            is_free = faces[face_of].is_roundable;
            for (j = i + 1; j < first[vertex + 1] && is_free; ++j) {
                const FaceNormal *b = &normals[members[j] / 3];

                is_free = a->unit[0] * b->unit[0] + a->unit[1] * b->unit[1] + a->unit[2] * b->unit[2] >= SMOOTH_COSINE;
            }
            /* Arêtes de cette face partant du sommet : chacune doit être partagée par une autre face. */
            for (side = 1; side < 3 && is_free; ++side) {
                int other = vertex_of_corner[face_of * 3 + (members[i] % 3 + side) % 3];
                int shared = 0;

                for (j = first[vertex]; j < first[vertex + 1] && !shared; ++j) {
                    int face_j = members[j] / 3;

                    shared = face_j != face_of && (vertex_of_corner[face_j * 3] == other ||
                                                   vertex_of_corner[face_j * 3 + 1] == other ||
                                                   vertex_of_corner[face_j * 3 + 2] == other);
                }
                is_free = shared;
            }
        }
        vertex_free[vertex] = (unsigned char)is_free;
    }
    /* Normale de chaque coin : somme des faces du sommet qui vont avec la sienne. */
    for (face = 0; face < count; ++face) {
        const FaceNormal *own = &normals[face];

        for (corner = 0; corner < 3; ++corner) {
            double sum[3] = { own->vector[0], own->vector[1], own->vector[2] };
            double length;
            int i;

            vertex = vertex_of_corner[face * 3 + corner];
            if (vertex < 0) {
                continue;
            }
            for (i = first[vertex]; i < first[vertex + 1]; ++i) {
                const FaceNormal *other = &normals[members[i] / 3];

                if (members[i] / 3 == face ||
                    own->unit[0] * other->unit[0] + own->unit[1] * other->unit[1] + own->unit[2] * other->unit[2] < SMOOTH_COSINE) {
                    continue;
                }
                sum[0] += other->vector[0];
                sum[1] += other->vector[1];
                sum[2] += other->vector[2];
            }
            length = SDL_sqrt(sum[0] * sum[0] + sum[1] * sum[1] + sum[2] * sum[2]);
            if (length > 0.0) {
                corners[face].normals[corner][0] = (float)(sum[0] / length);
                corners[face].normals[corner][1] = (float)(sum[1] / length);
                corners[face].normals[corner][2] = (float)(sum[2] / length);
            }
            corners[face].is_free[corner] = vertex_free[vertex];
        }
    }
    SDL_free(normals);
    SDL_free(slots);
    SDL_free(vertex_of_corner);
    SDL_free(first);
    SDL_free(members);
    SDL_free(fill);
    SDL_free(vertex_free);
    return 1;
}
