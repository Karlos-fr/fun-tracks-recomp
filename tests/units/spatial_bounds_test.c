/**
 * @file spatial_bounds_test.c
 * @brief Banc d'essai : recherche par bornes en C (game/simulation) contre l'assembleur d'origine.
 *
 * Origine de la référence : FUN_WIN.EXE 0x004466A8 et 0x00446711
 * (game/simulation/world_spatial_non_fpo_helpers_asm.asm, octets identiques à l'original
 * après relocation). Des cellules de bornes tirées au hasard sont parcourues par les deux pour des
 * points tirés au hasard ; les candidats écrits doivent être identiques.
 */
#include "game/simulation/spatial_bounds.h"
#include "tests/units/unit_test.h"

#include <stdio.h>
#include <string.h>

/** Parcours d'origine (ESI = liste, ECX = nombre, EBX = z, EDX = x, EDI = sortie ; rend EDI). */
extern void ft_sim_build_spatial_object_lower_bound(void);
extern void ft_sim_build_spatial_object_upper_bound(void);

/**
 * @brief Appelle un parcours d'origine avec ses registres.
 * @param is_upper Non nul pour le parcours des bornes hautes.
 * @param bounds Bornes.
 * @param count Nombre de bornes.
 * @param depth Profondeur du point.
 * @param position Position du point.
 * @param out Reçoit les candidats.
 * @return La fin des candidats.
 */
static FtSpatialHit *collect_with_kernel(int is_upper, const FtSpatialBound *const *bounds, int count,
                                         int32_t depth, int32_t position, FtSpatialHit *out)
{
    FtSpatialHit *end;

    if (is_upper) {
        __asm {
            push ebx
            push esi
            push edi
            mov esi, bounds
            mov ecx, count
            mov ebx, depth
            mov edx, position
            mov edi, out
            call ft_sim_build_spatial_object_upper_bound
            mov end, edi
            pop edi
            pop esi
            pop ebx
        }
    } else {
        __asm {
            push ebx
            push esi
            push edi
            mov esi, bounds
            mov ecx, count
            mov ebx, depth
            mov edx, position
            mov edi, out
            call ft_sim_build_spatial_object_lower_bound
            mov end, edi
            pop edi
            pop esi
            pop ebx
        }
    }
    return end;
}

/** Nombre de points essayés. */
#define TRIAL_COUNT 100000
/** Bornes d'une cellule, au plus. */
#define MAX_BOUNDS 64

/**
 * @brief Valeur signée tirée entre -range et range.
 * @param range Amplitude.
 * @return La valeur.
 */
static int32_t random_signed(int32_t range)
{
    return (int32_t)(ft_unit_random() % (uint32_t)(2 * range + 1)) - range;
}

/** @brief Banc des parcours de bornes (voir unit_test.h). */
int ft_unit_test_spatial_bounds(void)
{
    static int32_t mesh[8][256];
    static FtSpatialBoundOwner owners[8];
    static FtSpatialBound bounds[MAX_BOUNDS];
    /* Une place de plus : le parcours d'origine lit l'adresse qui suit la dernière borne. */
    static const FtSpatialBound *list[MAX_BOUNDS + 1];
    static FtSpatialHit hits_kernel[MAX_BOUNDS];
    static FtSpatialHit hits_c[MAX_BOUNDS];
    int trial;
    int failures = 0;
    int index;
    long hit_total = 0;

    for (index = 0; index < 8; ++index) {
        owners[index].record_id = index;
        owners[index].mesh_words = mesh[index];
    }
    for (trial = 0; trial < TRIAL_COUNT && failures < 5; ++trial) {
        int count = (int)(ft_unit_random() % (MAX_BOUNDS + 1));
        int is_upper = (int)(ft_unit_random() & 1u);
        int32_t center = random_signed(100000);
        int32_t depth = center + random_signed(3000);
        int32_t position = random_signed(100000);
        FtSpatialHit *end_kernel;
        FtSpatialHit *end_c;

        for (index = 0; index < count; ++index) {
            FtSpatialBound *bound = &bounds[index];

            bound->base_position = position + random_signed(4000);
            bound->start_depth = center + random_signed(3000);
            /* Pentes de -4 à 4 en virgule fixe 16 bits, parfois très grandes. */
            bound->first_slope = (ft_unit_random() % 10 == 0) ? (int32_t)ft_unit_random() : random_signed(4 * 65536);
            bound->second_slope = (ft_unit_random() % 10 == 0) ? (int32_t)ft_unit_random() : random_signed(4 * 65536);
            bound->span = (int16_t)(is_upper ? -(int32_t)(ft_unit_random() % 3000) : (int32_t)(ft_unit_random() % 3000));
            if (ft_unit_random() % 20 == 0) {
                bound->span = (int16_t)-bound->span; /* Borne à l'envers : jamais retenue, ou presque. */
            }
            bound->triplet_index = (uint16_t)(ft_unit_random() % 256);
            bound->owner = &owners[ft_unit_random() % 8];
            list[index] = bound;
        }
        list[count] = &bounds[0];
        memset(hits_kernel, 0xAB, sizeof(hits_kernel));
        memset(hits_c, 0xAB, sizeof(hits_c));
        end_kernel = collect_with_kernel(is_upper, list, count, depth, position, hits_kernel);
        end_c = is_upper ? ft_sim_collect_upper_bound_hits(list, count, depth, position, hits_c)
                         : ft_sim_collect_lower_bound_hits(list, count, depth, position, hits_c);
        hit_total += (long)(end_kernel - hits_kernel);
        if (end_kernel - hits_kernel != end_c - hits_c || memcmp(hits_kernel, hits_c, sizeof(hits_c)) != 0) {
            ft_unit_report("bornes spatiales", trial, "%s, %d bornes, %ld/%ld candidats", is_upper ? "hautes" : "basses",
                           count, (long)(end_kernel - hits_kernel), (long)(end_c - hits_c));
            ++failures;
        }
    }
    printf("  bornes spatiales : %ld candidats trouvés au total\n", hit_total);
    return ft_unit_summary("bornes spatiales", trial, failures);
}
