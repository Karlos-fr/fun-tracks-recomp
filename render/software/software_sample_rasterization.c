/**
 * @file software_sample_rasterization.c
 * @brief Rastériseur échantillonné : zones de travail, triangles et lignes
 * (0x0045D910-0x0045E734).
 */
/* Canonical software sample rasterization routines.
 * Reconstructed grouping; original object boundary remains unproven.
 * Compiler profile: MSVC 4.2 /O2. */
#include "render/software/software_sample_rasterization.h"
#include "game/data/global_data_links.h"
#include "render/software/software_rasterizer_sample_triangle.h"


#undef FT_RASTERIZER_LOOKUP_CARRY
#undef FT_RASTERIZER_LOOKUP_STEP
#undef FT_RASTERIZER_LOOKUP_SOURCE
#undef FT_RASTERIZER_LOOKUP_TABLE
#undef FT_RASTERIZER_SAMPLE_CARRY
#undef FT_RASTERIZER_SAMPLE_STEP
#undef FT_RASTERIZER_SAMPLE_SOURCE



#define FT_RENDERER_SCRATCH_STATE_ALT g_render_sample_cleared_word
#define FT_RENDERER_SCRATCH_INITIALIZED_ALT g_render_sample_edges_allocated
#define FT_RENDERER_SCRATCH_BUFFER_ALT_A g_render_sample_upper_edge
#define FT_RENDERER_SCRATCH_BUFFER_ALT_B g_render_sample_long_edge
#define FT_RENDERER_SCRATCH_BUFFER_ALT_C g_render_sample_lower_edge

/* Origine : 0x0045D970 InitializeRendererScratchBuffersByOffset51AA5C. */
/** Prépare les zones d'arêtes du rastériseur échantillonné. */
void ft_render_initialize_sample_edge_buffers(void)
{
    FT_RENDERER_SCRATCH_STATE_ALT = 0;

    if (FT_RENDERER_SCRATCH_INITIALIZED_ALT == 0) {
        FT_RENDERER_SCRATCH_BUFFER_ALT_A = malloc(0x20D8u);
        FT_RENDERER_SCRATCH_BUFFER_ALT_B = malloc(0x20D8u);
        FT_RENDERER_SCRATCH_BUFFER_ALT_C = malloc(0x20D8u);
        FT_RENDERER_SCRATCH_INITIALIZED_ALT = 1;
    }
}
#undef FT_RENDERER_SCRATCH_STATE
#undef FT_RENDERER_SCRATCH_INITIALIZED
#undef FT_RENDERER_SCRATCH_BUFFER_A
#undef FT_RENDERER_SCRATCH_BUFFER_B
#undef FT_RENDERER_SCRATCH_BUFFER_C
#undef FT_RENDERER_SCRATCH_STATE_ALT
#undef FT_RENDERER_SCRATCH_INITIALIZED_ALT
#undef FT_RENDERER_SCRATCH_BUFFER_ALT_A
#undef FT_RENDERER_SCRATCH_BUFFER_ALT_B
#undef FT_RENDERER_SCRATCH_BUFFER_ALT_C

#define FT_V0_X g_raster_sample_vertex0_x
#define FT_V0_Y g_raster_sample_vertex0_y
#define FT_V1_X g_raster_sample_vertex1_x
#define FT_V1_Y g_raster_sample_vertex1_y
#define FT_V2_X g_raster_sample_vertex2_x
#define FT_V2_Y g_raster_sample_vertex2_y
#define FT_V0_A g_raster_sample_vertex0_a
#define FT_V0_B g_raster_sample_vertex0_b
#define FT_V1_A g_raster_sample_vertex1_a
#define FT_V1_B g_raster_sample_vertex1_b
#define FT_V2_A g_raster_sample_vertex2_a
#define FT_V2_B g_raster_sample_vertex2_b
#define FT_SAMPLE_DELTA_A g_raster_sample_delta_a
#define FT_SAMPLE_DELTA_B g_raster_sample_delta_b
#define FT_EDGE_X0 (g_render_raster_sample_edge_x0[0])
#define FT_EDGE_Y0 (g_render_raster_sample_edge_x0[1])
#define FT_EDGE_X1 (g_render_raster_sample_edge_x0[2])
#define FT_EDGE_Y1 (g_render_raster_sample_edge_x0[3])
#define FT_EDGE_A0 (g_render_raster_sample_edge_x0[4])
#define FT_EDGE_B0 (g_render_raster_sample_edge_x0[5])
#define FT_EDGE_A1 (g_render_raster_sample_edge_x0[6])
#define FT_EDGE_B1 (g_render_raster_sample_edge_x0[7])
#define FT_SAMPLE_SOURCE g_render_raster_sample_triangle_source
#define FT_FRAMEBUFFER_CURSOR g_render_raster_sample_framebuffer_cursor
#define FT_MIN_X g_render_raster_sample_minimum_x
#define FT_MAX_X g_render_raster_sample_maximum_x
#define FT_BUFFER_A g_render_sample_upper_edge
#define FT_BUFFER_B g_render_sample_long_edge
#define FT_BUFFER_C g_render_sample_lower_edge
#define FT_VIEW_TOP g_render_mirror_viewport_top_fixed8
#define FT_VIEW_BOTTOM g_render_mirror_viewport_bottom_fixed8
#define FT_VIEW_LEFT g_render_mirror_viewport_left_fixed8
#define FT_VIEW_RIGHT g_render_mirror_viewport_right_fixed8
#define FT_PITCH g_render_mirror_pitch
#define FT_FRAMEBUFFER g_render_mirror_buffer
/** Parcourt l'arête haute avec le noyau d'arête échantillonnée. */
static __inline void run_sample_sampled_edge_upper(void)
{

    /* Recomp (étape 3) : le noyau appelé peut écraser EBX, ESI et EDI sans les rendre. Les
     * nommer dans le bloc (instructions sans effet) dit au compilateur qu'ils changent : il n'y
     * garde plus de variable pendant l'appel. Les valeurs ne changent pas (des noyaux se passent
     * des registres d'un bloc au suivant). */
    __asm {
        mov ebx, g_render_sample_upper_edge
        mov esi, offset g_render_raster_sample_edge_x0
        call ft_raster_walk_sampled_edge_kernel
        mov edi, edi
    }

}

/** Parcourt l'arête haute avec le noyau d'arête mélangée. */
static __inline void run_sample_blend_edge_upper(void)
{

    /* Recomp (étape 3) : le noyau appelé peut écraser EBX, ESI et EDI sans les rendre. Les
     * nommer dans le bloc (instructions sans effet) dit au compilateur qu'ils changent : il n'y
     * garde plus de variable pendant l'appel. Les valeurs ne changent pas (des noyaux se passent
     * des registres d'un bloc au suivant). */
    __asm {
        mov ebx, g_render_sample_upper_edge
        mov esi, offset g_render_raster_sample_edge_x0
        call ft_raster_walk_blend_edge_kernel
        mov edi, edi
    }

}

/** Parcourt l'arête longue avec le noyau d'arête échantillonnée. */
static __inline void run_sample_sampled_edge_long(void)
{
    /* Recomp (étape 3) : le noyau appelé peut écraser EBX, ESI et EDI sans les rendre. Les
     * nommer dans le bloc (instructions sans effet) dit au compilateur qu'ils changent : il n'y
     * garde plus de variable pendant l'appel. Les valeurs ne changent pas (des noyaux se passent
     * des registres d'un bloc au suivant). */
    __asm {
        mov ebx, g_render_sample_long_edge
        mov esi, offset g_render_raster_sample_edge_x0
        call ft_raster_walk_sampled_edge_kernel
        mov edi, edi
    }
}

/** Parcourt l'arête longue avec le noyau d'arête mélangée. */
static __inline void run_sample_blend_edge_long(void)
{
    /* Recomp (étape 3) : le noyau appelé peut écraser EBX, ESI et EDI sans les rendre. Les
     * nommer dans le bloc (instructions sans effet) dit au compilateur qu'ils changent : il n'y
     * garde plus de variable pendant l'appel. Les valeurs ne changent pas (des noyaux se passent
     * des registres d'un bloc au suivant). */
    __asm {
        mov ebx, g_render_sample_long_edge
        mov esi, offset g_render_raster_sample_edge_x0
        call ft_raster_walk_blend_edge_kernel
        mov edi, edi
    }
}

/** Parcourt l'arête basse avec le noyau d'arête échantillonnée. */
static __inline void run_sample_sampled_edge_lower(void)
{
    /* Recomp (étape 3) : le noyau appelé peut écraser EBX, ESI et EDI sans les rendre. Les
     * nommer dans le bloc (instructions sans effet) dit au compilateur qu'ils changent : il n'y
     * garde plus de variable pendant l'appel. Les valeurs ne changent pas (des noyaux se passent
     * des registres d'un bloc au suivant). */
    __asm {
        mov ebx, g_render_sample_lower_edge
        mov esi, offset g_render_raster_sample_edge_x0
        call ft_raster_walk_sampled_edge_kernel
        mov edi, edi
    }
}

/** Parcourt l'arête basse avec le noyau d'arête mélangée. */
static __inline void run_sample_blend_edge_lower(void)
{
    /* Recomp (étape 3) : le noyau appelé peut écraser EBX, ESI et EDI sans les rendre. Les
     * nommer dans le bloc (instructions sans effet) dit au compilateur qu'ils changent : il n'y
     * garde plus de variable pendant l'appel. Les valeurs ne changent pas (des noyaux se passent
     * des registres d'un bloc au suivant). */
    __asm {
        mov ebx, g_render_sample_lower_edge
        mov esi, offset g_render_raster_sample_edge_x0
        call ft_raster_walk_blend_edge_kernel
        mov edi, edi
    }
}

/** Appelle le noyau de début de triangle. */
static __inline void begin_sample_triangle(void)
{

    /* Recomp (étape 3) : le noyau appelé peut écraser EBX, ESI et EDI sans les rendre. Les
     * nommer dans le bloc (instructions sans effet) dit au compilateur qu'ils changent : il n'y
     * garde plus de variable pendant l'appel. Les valeurs ne changent pas (des noyaux se passent
     * des registres d'un bloc au suivant). */
    __asm {
        call ft_raster_begin_sample_triangle_kernel
        mov ebx, ebx
        mov esi, esi
        mov edi, edi
    }

}

#undef FT_V0_X
#undef FT_V0_Y
#undef FT_V1_X
#undef FT_V1_Y
#undef FT_V2_X
#undef FT_V2_Y
#undef FT_V0_A
#undef FT_V0_B
#undef FT_V1_A
#undef FT_V1_B
#undef FT_V2_A
#undef FT_V2_B
#undef FT_SAMPLE_DELTA_A
#undef FT_SAMPLE_DELTA_B
#undef FT_EDGE_X0
#undef FT_EDGE_Y0
#undef FT_EDGE_X1
#undef FT_EDGE_Y1
#undef FT_EDGE_A0
#undef FT_EDGE_B0
#undef FT_EDGE_A1
#undef FT_EDGE_B1
#undef FT_SAMPLE_SOURCE
#undef FT_FRAMEBUFFER_CURSOR
#undef FT_MIN_X
#undef FT_MAX_X
#undef FT_BUFFER_A
#undef FT_BUFFER_B
#undef FT_BUFFER_C
#undef FT_VIEW_TOP
#undef FT_VIEW_BOTTOM
#undef FT_VIEW_LEFT
#undef FT_VIEW_RIGHT
#undef FT_PITCH
#undef FT_FRAMEBUFFER

#define FT_V0_X g_raster_sample_vertex0_x
#define FT_V0_Y g_raster_sample_vertex0_y
#define FT_V1_X g_raster_sample_vertex1_x
#define FT_V1_Y g_raster_sample_vertex1_y
#define FT_V2_X g_raster_sample_vertex2_x
#define FT_V2_Y g_raster_sample_vertex2_y
#define FT_V0_A g_raster_sample_vertex0_a
#define FT_V0_B g_raster_sample_vertex0_b
#define FT_V1_A g_raster_sample_vertex1_a
#define FT_V1_B g_raster_sample_vertex1_b
#define FT_V2_A g_raster_sample_vertex2_a
#define FT_V2_B g_raster_sample_vertex2_b
#define FT_SAMPLE_DELTA_A g_raster_sample_delta_a
#define FT_SAMPLE_DELTA_B g_raster_sample_delta_b
#define FT_SAMPLE_SOURCE g_render_raster_sample_triangle_source
#define FT_FRAMEBUFFER_CURSOR g_render_raster_sample_framebuffer_cursor
#define FT_MIN_X g_render_raster_sample_minimum_x
#define FT_MAX_X g_render_raster_sample_maximum_x
#define FT_BUFFER_B g_render_sample_long_edge
#define FT_BUFFER_C g_render_sample_lower_edge
#define FT_VIEW_TOP g_render_mirror_viewport_top_fixed8
#define FT_VIEW_BOTTOM g_render_mirror_viewport_bottom_fixed8
#define FT_VIEW_LEFT g_render_mirror_viewport_left_fixed8
#define FT_VIEW_RIGHT g_render_mirror_viewport_right_fixed8
#define FT_PITCH g_render_mirror_pitch
#define FT_CLIP_LEFT ((int32_t)g_render_mirror_viewport_left)
/** Parcourt l'arête haute découpée (arête échantillonnée). */
static __inline void run_clipped_sample_sampled_edge_upper(void)
{
    /* Recomp (étape 3) : le noyau appelé peut écraser EBX, ESI et EDI sans les rendre. Les
     * nommer dans le bloc (instructions sans effet) dit au compilateur qu'ils changent : il n'y
     * garde plus de variable pendant l'appel. Les valeurs ne changent pas (des noyaux se passent
     * des registres d'un bloc au suivant). */
    __asm {
        mov ebx, g_render_sample_upper_edge
        mov esi, offset g_render_sample_edge_state
        call ft_raster_walk_clipped_sampled_edge_kernel
        mov edi, edi
    }
}

/** Parcourt l'arête longue découpée (arête échantillonnée). */
static __inline void run_clipped_sample_sampled_edge_long(void)
{
    /* Recomp (étape 3) : le noyau appelé peut écraser EBX, ESI et EDI sans les rendre. Les
     * nommer dans le bloc (instructions sans effet) dit au compilateur qu'ils changent : il n'y
     * garde plus de variable pendant l'appel. Les valeurs ne changent pas (des noyaux se passent
     * des registres d'un bloc au suivant). */
    __asm {
        mov ebx, g_render_sample_long_edge
        mov esi, offset g_render_sample_edge_state
        call ft_raster_walk_clipped_sampled_edge_kernel
        mov edi, edi
    }
}

/** Parcourt l'arête basse découpée (arête échantillonnée). */
static __inline void run_clipped_sample_sampled_edge_lower(void)
{
    /* Recomp (étape 3) : le noyau appelé peut écraser EBX, ESI et EDI sans les rendre. Les
     * nommer dans le bloc (instructions sans effet) dit au compilateur qu'ils changent : il n'y
     * garde plus de variable pendant l'appel. Les valeurs ne changent pas (des noyaux se passent
     * des registres d'un bloc au suivant). */
    __asm {
        mov ebx, g_render_sample_lower_edge
        mov esi, offset g_render_sample_edge_state
        call ft_raster_walk_clipped_sampled_edge_kernel
        mov edi, edi
    }
}

/** Parcourt l'arête haute découpée (arête mélangée). */
static __inline void run_clipped_sample_blend_edge_upper(void)
{
    /* Recomp (étape 3) : le noyau appelé peut écraser EBX, ESI et EDI sans les rendre. Les
     * nommer dans le bloc (instructions sans effet) dit au compilateur qu'ils changent : il n'y
     * garde plus de variable pendant l'appel. Les valeurs ne changent pas (des noyaux se passent
     * des registres d'un bloc au suivant). */
    __asm {
        mov ebx, g_render_sample_upper_edge
        mov esi, offset g_render_sample_edge_state
        call ft_raster_walk_clipped_blend_edge_kernel
        mov edi, edi
    }
}

/** Parcourt l'arête longue découpée (arête mélangée). */
static __inline void run_clipped_sample_blend_edge_long(void)
{
    /* Recomp (étape 3) : le noyau appelé peut écraser EBX, ESI et EDI sans les rendre. Les
     * nommer dans le bloc (instructions sans effet) dit au compilateur qu'ils changent : il n'y
     * garde plus de variable pendant l'appel. Les valeurs ne changent pas (des noyaux se passent
     * des registres d'un bloc au suivant). */
    __asm {
        mov ebx, g_render_sample_long_edge
        mov esi, offset g_render_sample_edge_state
        call ft_raster_walk_clipped_blend_edge_kernel
        mov edi, edi
    }
}

/** Parcourt l'arête basse découpée (arête mélangée). */
static __inline void run_clipped_sample_blend_edge_lower(void)
{
    /* Recomp (étape 3) : le noyau appelé peut écraser EBX, ESI et EDI sans les rendre. Les
     * nommer dans le bloc (instructions sans effet) dit au compilateur qu'ils changent : il n'y
     * garde plus de variable pendant l'appel. Les valeurs ne changent pas (des noyaux se passent
     * des registres d'un bloc au suivant). */
    __asm {
        mov ebx, g_render_sample_lower_edge
        mov esi, offset g_render_sample_edge_state
        call ft_raster_walk_clipped_blend_edge_kernel
        mov edi, edi
    }
}

/** Appelle le noyau de début de triangle (tracé découpé). */
static __inline void begin_clipped_sample_triangle(void)
{
    /* Recomp (étape 3) : le noyau appelé peut écraser EBX, ESI et EDI sans les rendre. Les
     * nommer dans le bloc (instructions sans effet) dit au compilateur qu'ils changent : il n'y
     * garde plus de variable pendant l'appel. Les valeurs ne changent pas (des noyaux se passent
     * des registres d'un bloc au suivant). */
    __asm {
        call ft_raster_begin_sample_triangle_kernel
        mov ebx, ebx
        mov esi, esi
        mov edi, edi
    }
}
/* Origine : 0x0045E0E0 RasterizeClippedSoftwareSampleTriangle. */
#undef FT_BUFFER_A
#define FT_BUFFER_A g_render_sample_upper_edge
#undef FT_EDGE_X0
#define FT_EDGE_X0 (*(int32_t *)(g_render_sample_edge_state + 0))
#undef FT_EDGE_Y0
#define FT_EDGE_Y0 (*(int32_t *)(g_render_sample_edge_state + 4))
#undef FT_EDGE_X1
#define FT_EDGE_X1 (*(int32_t *)(g_render_sample_edge_state + 8))
#undef FT_EDGE_Y1
#define FT_EDGE_Y1 (*(int32_t *)(g_render_sample_edge_state + 12))
#undef FT_EDGE_A0
#define FT_EDGE_A0 (*(int32_t *)(g_render_sample_edge_state + 16))
#undef FT_EDGE_B0
#define FT_EDGE_B0 (*(int32_t *)(g_render_sample_edge_state + 20))
#undef FT_EDGE_A1
#define FT_EDGE_A1 (*(int32_t *)(g_render_sample_edge_state + 24))
#undef FT_EDGE_B1
#define FT_EDGE_B1 (*(int32_t *)(g_render_sample_edge_state + 28))
#undef FT_V0_X
#undef FT_V0_Y
#undef FT_V1_X
#undef FT_V1_Y
#undef FT_V2_X
#undef FT_V2_Y
#undef FT_V0_A
#undef FT_V0_B
#undef FT_V1_A
#undef FT_V1_B
#undef FT_V2_A
#undef FT_V2_B
#undef FT_SAMPLE_DELTA_A
#undef FT_SAMPLE_DELTA_B
#undef FT_SAMPLE_SOURCE
#undef FT_FRAMEBUFFER_CURSOR
#undef FT_MIN_X
#undef FT_MAX_X
#undef FT_BUFFER_A
#undef FT_BUFFER_B
#undef FT_BUFFER_C
#undef FT_VIEW_TOP
#undef FT_VIEW_BOTTOM
#undef FT_VIEW_LEFT
#undef FT_VIEW_RIGHT
#undef FT_PITCH
#undef FT_FRAMEBUFFER
#undef FT_EDGE_X0
#undef FT_EDGE_Y0
#undef FT_EDGE_X1
#undef FT_EDGE_Y1
#undef FT_EDGE_A0
#undef FT_EDGE_B0
#undef FT_EDGE_A1
#undef FT_EDGE_B1
#undef FT_CLIP_LEFT

/* Origine : 0x004BACE0 g_FtRendererScratchInitializedByOffset4BACE0. */
int32_t g_render_sample_edges_allocated = 0;
