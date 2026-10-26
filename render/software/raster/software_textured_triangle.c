/*
 * Scratch-buffer initializer 0x00452140 and textured triangle 0x00452180:
 * one file. 0x00452180 is a C function with __asm blocks (no FPO record; see
 * reconstruction/ASM_ROUTINES_INVENTORY.md): the compiler's EBP frame, its
 * scheduled prologue, its register choices in the vertex and texture copies
 * are cl's; the blocks only save the registers around the register-ABI
 * kernels of the assembler modules. One object for both: LINK then pulls
 * 0x00452140 right before 0x00452180, as in the original; as two objects it
 * pulls 0x00452140 after 0x004528A0.
 * Compiler profile: MSVC 4.2 /O2 /G5
 */
#include "render/software/raster/software_textured_triangle.h"
#include <stdlib.h>
#include "game/data/absolute_symbols.h"
#include "game/data/kernel_workspaces.h"
#include "render/world/world_scene.h"

/* Origine : 0x00452140 InitializeSoftwareRasterizerScratchBuffersByOffset452140. */
/* Initialize the same scratch buffers for the second rasterizer path.
 * Parameters: none.
 * Returns: nothing.
 */
void ft_raster_initialize_textured_triangle_edge_rows(void)
{
    if (g_raster_edge_rows_allocated == 0) {
        g_raster_textured_edge_rows = (uint8_t *)malloc(7208);
        g_raster_plain_edge_rows = (uint8_t *)malloc(2408);
        g_raster_edge_rows_allocated = 1;
    }
}

/* Origine : 0x00452180 RasterizeTexturedTriangleByOffset452180. */
/* Rasterize one textured triangle.
 * Parameters: vertex: x,y pairs of the three vertices at [0..5], the texture
 *   coordinate table at [7] (14-bit u,v words) and the texture at [8].
 * Returns: nothing.
 * The vertices are sorted, the triangle is clipped against the renderer
 * rectangle in one of two orientations, then the setup kernel and the two
 * half-triangle edge and span kernels run. */
void ft_raster_rasterize_textured_triangle(int32_t *vertex)
{
    int32_t a = 1, b = 3, c = 5;
    int32_t yc, ya;
    int32_t *uv;

    if (vertex[1] > vertex[3]) {
        g_raster_triangle_max_x = vertex[1];
        g_raster_triangle_min_x = vertex[3];
    } else {
        g_raster_triangle_max_x = vertex[3];
        g_raster_triangle_min_x = vertex[1];
    }
    if (vertex[5] > g_raster_triangle_max_x) {
        g_raster_triangle_max_x = vertex[5];
    } else if (g_raster_triangle_min_x > vertex[5]) {
        g_raster_triangle_min_x = vertex[5];
    }

    if (vertex[6] < vertex[2]) {
        a = 5;
        c = 1;
    }
    if (vertex[a + 1] > vertex[4]) {
        b = a;
        a = 3;
    } else if (vertex[c + 1] < vertex[4]) {
        b = c;
        c = 3;
    }
    g_raster_triangle_a_index = a;
    g_raster_triangle_b_index = b;
    g_raster_triangle_c_index = c;
    yc = vertex[c + 1];
    ya = vertex[a + 1];

    if (((g_raster_clip_max_y_fixed - yc) | (g_raster_clip_max_x_fixed - g_raster_triangle_max_x)
         | (ya - g_raster_clip_min_y_fixed) | (g_raster_triangle_min_x - g_raster_clip_min_x_fixed)) >= 0) {
        g_raster_triangle_texture = vertex[8];
        g_raster_triangle_a_x = vertex[a];
        g_raster_triangle_a_y = vertex[a + 1];
        g_raster_triangle_b_x = vertex[b];
        g_raster_triangle_b_y = vertex[b + 1];
        g_raster_triangle_c_x = vertex[c];
        g_raster_triangle_c_y = vertex[c + 1];
        uv = (int32_t *)vertex[7];
        g_raster_triangle_a_u = (uv[a - 1] & 0x3FFF) << 2;
        g_raster_triangle_a_v = (uv[a] & 0x3FFF) << 2;
        g_raster_triangle_b_u = (uv[b - 1] & 0x3FFF) << 2;
        g_raster_triangle_b_v = (uv[b] & 0x3FFF) << 2;
        g_raster_triangle_c_u = (uv[c - 1] & 0x3FFF) << 2;
        g_raster_triangle_c_v = (uv[c] & 0x3FFF) << 2;
        __asm {
            push edi
            push esi
            push eax
            push ebx
            push ecx
            push edx
            call ft_raster_prepare_textured_triangle
            pop edx
            pop ecx
            pop ebx
            pop eax
            pop esi
            pop edi
        }
        if (g_raster_triangle_middle_span > 0) {
            __asm {
                push edi
                push esi
                mov esi, offset g_raster_edge_input
                push eax
                push ebx
                push ecx
                push edx
                mov eax, g_raster_triangle_a_x
                mov ebx, g_raster_triangle_a_y
                mov dword ptr [esi], eax
                mov dword ptr [esi + 4], ebx
                mov eax, g_raster_triangle_b_x
                mov ebx, g_raster_triangle_b_y
                mov dword ptr [esi + 8], eax
                mov dword ptr [esi + 0Ch], ebx
                mov ebx, g_raster_plain_edge_rows
                call ft_raster_walk_plain_edge
                mov esi, offset g_raster_edge_input
                mov ebx, g_raster_textured_edge_rows
                mov eax, g_raster_triangle_c_x
                mov ecx, g_raster_triangle_c_y
                mov dword ptr [esi + 8], eax
                mov dword ptr [esi + 0Ch], ecx
                mov eax, g_raster_triangle_a_u
                mov ecx, g_raster_triangle_a_v
                mov dword ptr [esi + 10h], eax
                mov dword ptr [esi + 14h], ecx
                mov eax, g_raster_triangle_c_u
                mov ecx, g_raster_triangle_c_v
                mov dword ptr [esi + 18h], eax
                mov dword ptr [esi + 1Ch], ecx
                call ft_raster_walk_textured_edge
                mov ebx, g_raster_plain_edge_rows
                mov esi, g_raster_textured_edge_rows
                mov edi, g_raster_framebuffer
                mov ecx, g_raster_framebuffer_pitch
                mov eax, dword ptr [ebx]
                mov edx, dword ptr [ebx + 4]
                imul eax, ecx
                add edi, eax
                lea eax, [ebx + 8]
                lea esi, [esi + 8]
                call ft_raster_draw_textured_spans
                mov g_raster_span_saved_destination, edi
                push esi
                mov esi, offset g_raster_edge_input
                mov ebx, g_raster_plain_edge_rows
                mov eax, g_raster_triangle_b_x
                mov ecx, g_raster_triangle_b_y
                mov dword ptr [esi], eax
                mov dword ptr [esi + 4], ecx
                call ft_raster_walk_plain_edge
                mov ebx, g_raster_plain_edge_rows
                pop esi
                mov edi, g_raster_span_saved_destination
                mov edx, dword ptr [ebx + 4]
                lea eax, [ebx + 8]
                call ft_raster_draw_textured_spans
                pop edx
                pop ecx
                pop ebx
                pop eax
                pop esi
                pop edi
            }
            return;
        }
        __asm {
            push edi
            push esi
            mov esi, offset g_raster_edge_input
            push eax
            push ebx
            push ecx
            push edx
            mov eax, g_raster_triangle_a_x
            mov ebx, g_raster_triangle_a_y
            mov dword ptr [esi], eax
            mov dword ptr [esi + 4], ebx
            mov eax, g_raster_triangle_b_x
            mov ebx, g_raster_triangle_b_y
            mov dword ptr [esi + 8], eax
            mov dword ptr [esi + 0Ch], ebx
            mov eax, g_raster_triangle_a_u
            mov ebx, g_raster_triangle_a_v
            mov dword ptr [esi + 10h], eax
            mov dword ptr [esi + 14h], ebx
            mov eax, g_raster_triangle_b_u
            mov ebx, g_raster_triangle_b_v
            mov dword ptr [esi + 18h], eax
            mov dword ptr [esi + 1Ch], ebx
            mov ebx, g_raster_textured_edge_rows
            call ft_raster_walk_textured_edge
            mov esi, offset g_raster_edge_input
            mov ebx, g_raster_plain_edge_rows
            mov eax, g_raster_triangle_c_x
            mov ecx, g_raster_triangle_c_y
            mov dword ptr [esi + 8], eax
            mov dword ptr [esi + 0Ch], ecx
            call ft_raster_walk_plain_edge
            mov ebx, g_raster_plain_edge_rows
            mov esi, g_raster_textured_edge_rows
            mov edi, g_raster_framebuffer
            mov ecx, g_raster_framebuffer_pitch
            mov eax, dword ptr [ebx]
            mov edx, dword ptr [esi + 4]
            imul eax, ecx
            add edi, eax
            lea eax, [ebx + 8]
            lea esi, [esi + 8]
            call ft_raster_draw_textured_spans
            push edi
            push eax
            mov esi, offset g_raster_edge_input
            mov ebx, g_raster_textured_edge_rows
            mov eax, g_raster_triangle_b_x
            mov ecx, g_raster_triangle_b_y
            mov dword ptr [esi], eax
            mov dword ptr [esi + 4], ecx
            mov eax, g_raster_triangle_b_u
            mov ecx, g_raster_triangle_b_v
            mov dword ptr [esi + 10h], eax
            mov dword ptr [esi + 14h], ecx
            mov eax, g_raster_triangle_c_u
            mov ecx, g_raster_triangle_c_v
            mov dword ptr [esi + 18h], eax
            mov dword ptr [esi + 1Ch], ecx
            call ft_raster_walk_textured_edge
            mov ebx, g_raster_textured_edge_rows
            pop eax
            pop edi
            mov edx, dword ptr [ebx + 4]
            lea esi, [ebx + 8]
            call ft_raster_draw_textured_spans
            pop edx
            pop ecx
            pop ebx
            pop eax
            pop esi
            pop edi
        }
        return;
    }

    /* The other orientation of the triangle against the clip rectangle. */
    if (((g_raster_clip_max_x_fixed - g_raster_triangle_min_x) | (g_raster_clip_max_y_fixed - ya)
         | (yc - g_raster_clip_min_y_fixed) | (g_raster_triangle_max_x - g_raster_clip_min_x_fixed)) >= 0) {
        g_raster_triangle_texture = vertex[8];
        g_raster_triangle_a_x = vertex[a];
        g_raster_triangle_a_y = vertex[a + 1];
        g_raster_triangle_b_x = vertex[b];
        g_raster_triangle_b_y = vertex[b + 1];
        g_raster_triangle_c_x = vertex[c];
        g_raster_triangle_c_y = vertex[c + 1];
        uv = (int32_t *)vertex[7];
        g_raster_triangle_a_u = (uv[a - 1] & 0x3FFF) << 2;
        g_raster_triangle_a_v = (uv[a] & 0x3FFF) << 2;
        g_raster_triangle_b_u = (uv[b - 1] & 0x3FFF) << 2;
        g_raster_triangle_b_v = (uv[b] & 0x3FFF) << 2;
        g_raster_triangle_c_u = (uv[c - 1] & 0x3FFF) << 2;
        g_raster_triangle_c_v = (uv[c] & 0x3FFF) << 2;
        __asm {
            push edi
            push esi
            push eax
            push ebx
            push ecx
            push edx
            call ft_raster_prepare_textured_triangle
            pop edx
            pop ecx
            pop ebx
            pop eax
            pop esi
            pop edi
        }
        if (g_raster_triangle_middle_span > 0) {
            __asm {
                push edi
                push esi
                mov esi, offset g_raster_edge_input
                push eax
                push ebx
                push ecx
                push edx
                mov eax, g_raster_triangle_a_x
                mov ebx, g_raster_triangle_a_y
                mov dword ptr [esi], eax
                mov dword ptr [esi + 4], ebx
                mov eax, g_raster_triangle_b_x
                mov ebx, g_raster_triangle_b_y
                mov dword ptr [esi + 8], eax
                mov dword ptr [esi + 0Ch], ebx
                mov ebx, g_raster_plain_edge_rows
                call ft_raster_walk_plain_edge_clipped
                mov esi, offset g_raster_edge_input
                mov ebx, g_raster_textured_edge_rows
                mov eax, g_raster_triangle_a_x
                mov ecx, g_raster_triangle_a_y
                mov dword ptr [esi], eax
                mov dword ptr [esi + 4], ecx
                mov eax, g_raster_triangle_c_x
                mov ecx, g_raster_triangle_c_y
                mov dword ptr [esi + 8], eax
                mov dword ptr [esi + 0Ch], ecx
                mov eax, g_raster_triangle_a_u
                mov ecx, g_raster_triangle_a_v
                mov dword ptr [esi + 10h], eax
                mov dword ptr [esi + 14h], ecx
                mov eax, g_raster_triangle_c_u
                mov ecx, g_raster_triangle_c_v
                mov dword ptr [esi + 18h], eax
                mov dword ptr [esi + 1Ch], ecx
                call ft_raster_walk_textured_edge_clipped
                mov ebx, g_raster_plain_edge_rows
                mov esi, g_raster_textured_edge_rows
                mov edi, g_raster_framebuffer
                mov ecx, g_raster_framebuffer_pitch
                mov eax, dword ptr [ebx]
                mov edx, dword ptr [ebx + 4]
                imul eax, ecx
                add edi, eax
                lea eax, [ebx + 8]
                lea esi, [esi + 8]
                call ft_raster_draw_textured_spans
                push edi
                push esi
                mov esi, offset g_raster_edge_input
                mov ebx, g_raster_plain_edge_rows
                mov eax, g_raster_triangle_b_x
                mov ecx, g_raster_triangle_b_y
                mov dword ptr [esi], eax
                mov dword ptr [esi + 4], ecx
                mov eax, g_raster_triangle_c_x
                mov ecx, g_raster_triangle_c_y
                mov dword ptr [esi + 8], eax
                mov dword ptr [esi + 0Ch], ecx
                call ft_raster_walk_plain_edge_clipped
                mov ebx, g_raster_plain_edge_rows
                pop esi
                pop edi
                mov edx, dword ptr [ebx + 4]
                lea eax, [ebx + 8]
                call ft_raster_draw_textured_spans
                pop edx
                pop ecx
                pop ebx
                pop eax
                pop esi
                pop edi
            }
            return;
        }
        __asm {
            push edi
            push esi
            mov esi, offset g_raster_edge_input
            push eax
            push ebx
            push ecx
            push edx
            mov eax, g_raster_triangle_a_x
            mov ebx, g_raster_triangle_a_y
            mov dword ptr [esi], eax
            mov dword ptr [esi + 4], ebx
            mov eax, g_raster_triangle_b_x
            mov ebx, g_raster_triangle_b_y
            mov dword ptr [esi + 8], eax
            mov dword ptr [esi + 0Ch], ebx
            mov eax, g_raster_triangle_a_u
            mov ebx, g_raster_triangle_a_v
            mov dword ptr [esi + 10h], eax
            mov dword ptr [esi + 14h], ebx
            mov eax, g_raster_triangle_b_u
            mov ebx, g_raster_triangle_b_v
            mov dword ptr [esi + 18h], eax
            mov dword ptr [esi + 1Ch], ebx
            mov ebx, g_raster_textured_edge_rows
            call ft_raster_walk_textured_edge_clipped
            mov esi, offset g_raster_edge_input
            mov ebx, g_raster_plain_edge_rows
            mov eax, g_raster_triangle_a_x
            mov ecx, g_raster_triangle_a_y
            mov dword ptr [esi], eax
            mov dword ptr [esi + 4], ecx
            mov eax, g_raster_triangle_c_x
            mov ecx, g_raster_triangle_c_y
            mov dword ptr [esi + 8], eax
            mov dword ptr [esi + 0Ch], ecx
            call ft_raster_walk_plain_edge_clipped
            mov ebx, g_raster_plain_edge_rows
            mov esi, g_raster_textured_edge_rows
            mov edi, g_raster_framebuffer
            mov ecx, g_raster_framebuffer_pitch
            mov eax, dword ptr [ebx]
            mov edx, dword ptr [esi + 4]
            imul eax, ecx
            add edi, eax
            lea eax, [ebx + 8]
            lea esi, [esi + 8]
            call ft_raster_draw_textured_spans
            push edi
            push eax
            mov esi, offset g_raster_edge_input
            mov ebx, g_raster_textured_edge_rows
            mov eax, g_raster_triangle_b_x
            mov ecx, g_raster_triangle_b_y
            mov dword ptr [esi], eax
            mov dword ptr [esi + 4], ecx
            mov eax, g_raster_triangle_c_x
            mov ecx, g_raster_triangle_c_y
            mov dword ptr [esi + 8], eax
            mov dword ptr [esi + 0Ch], ecx
            mov eax, g_raster_triangle_b_u
            mov ecx, g_raster_triangle_b_v
            mov dword ptr [esi + 10h], eax
            mov dword ptr [esi + 14h], ecx
            mov eax, g_raster_triangle_c_u
            mov ecx, g_raster_triangle_c_v
            mov dword ptr [esi + 18h], eax
            mov dword ptr [esi + 1Ch], ecx
            call ft_raster_walk_textured_edge_clipped
            mov ebx, g_raster_textured_edge_rows
            pop eax
            pop edi
            mov edx, dword ptr [ebx + 4]
            lea esi, [ebx + 8]
            call ft_raster_draw_textured_spans
            pop edx
            pop ecx
            pop ebx
            pop eax
            pop esi
            pop edi
        }
    }
}
