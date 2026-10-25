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
#include "renderer/software_textured_triangle.h"
#include <stdlib.h>

/* Origine : 0x00452140 InitializeSoftwareRasterizerScratchBuffersByOffset452140. */
/* Initialize the same scratch buffers for the second rasterizer path.
 * Parameters: none.
 * Returns: nothing.
 */
void ft_raster_initialize_textured_triangle_edge_rows(void)
{
    if (g_raster_edge_rows_allocated == 0) {
        g_raster_textured_edge_rows = (FtAddress32)malloc(7208);
        g_raster_plain_edge_rows = (FtAddress32)malloc(2408);
        g_raster_edge_rows_allocated = 1;
    }
}

/* Top and bottom of the triangle, and the vertex chosen for each edge. */
#define TRIANGLE_TOP FtKernelAddress_005C4324
#define TRIANGLE_BOTTOM FtKernelAddress_005C42B0

/* Origine : 0x00452180 RasterizeTexturedTriangleByOffset452180. */
/* Rasterize one textured triangle.
 * Parameters: vertex: x,y pairs of the three vertices at [0..5], the texture
 *   coordinate table at [7] (14-bit u,v words) and the texture at [8].
 * Returns: nothing.
 * The vertices are sorted, the triangle is clipped against the renderer
 * rectangle in one of two orientations, then the setup kernel and the two
 * half-triangle edge and span kernels run. */
void ft_raster_rasterize_textured_triangle(long *vertex)
{
    long a = 1, b = 3, c = 5;
    long yc, ya;
    long *uv;

    if (vertex[1] > vertex[3]) {
        TRIANGLE_TOP = vertex[1];
        TRIANGLE_BOTTOM = vertex[3];
    } else {
        TRIANGLE_TOP = vertex[3];
        TRIANGLE_BOTTOM = vertex[1];
    }
    if (vertex[5] > TRIANGLE_TOP) {
        TRIANGLE_TOP = vertex[5];
    } else if (TRIANGLE_BOTTOM > vertex[5]) {
        TRIANGLE_BOTTOM = vertex[5];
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
    FtKernelAddress_005C4300 = a;
    FtKernelAddress_005C4320 = b;
    FtKernelAddress_005C42E4 = c;
    yc = vertex[c + 1];
    ya = vertex[a + 1];

    if (((g_FtRendererClipMaximumYFixed - yc) | (g_FtRendererClipMaximumXFixed - TRIANGLE_TOP)
         | (ya - g_FtRendererClipMinimumYFixed) | (TRIANGLE_BOTTOM - g_FtRendererClipMinimumXFixed)) >= 0) {
        g_raster_triangle_texture = vertex[8];
        g_raster_triangle_a_x = vertex[a];
        g_raster_triangle_a_y = vertex[a + 1];
        g_raster_triangle_b_x = vertex[b];
        g_raster_triangle_b_y = vertex[b + 1];
        g_raster_triangle_c_x = vertex[c];
        g_raster_triangle_c_y = vertex[c + 1];
        uv = (long *)vertex[7];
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
            call FtKernelAddress_005D7000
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
                mov esi, offset FtKernelAddress_005C42C0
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
                call FtKernelAddress_005D7240
                mov esi, offset FtKernelAddress_005C42C0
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
                call FtKernelAddress_005D7200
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
                mov FtKernelAddress_005C42E0, edi
                push esi
                mov esi, offset FtKernelAddress_005C42C0
                mov ebx, g_raster_plain_edge_rows
                mov eax, g_raster_triangle_b_x
                mov ecx, g_raster_triangle_b_y
                mov dword ptr [esi], eax
                mov dword ptr [esi + 4], ecx
                call FtKernelAddress_005D7240
                mov ebx, g_raster_plain_edge_rows
                pop esi
                mov edi, FtKernelAddress_005C42E0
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
            mov esi, offset FtKernelAddress_005C42C0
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
            call FtKernelAddress_005D7200
            mov esi, offset FtKernelAddress_005C42C0
            mov ebx, g_raster_plain_edge_rows
            mov eax, g_raster_triangle_c_x
            mov ecx, g_raster_triangle_c_y
            mov dword ptr [esi + 8], eax
            mov dword ptr [esi + 0Ch], ecx
            call FtKernelAddress_005D7240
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
            mov esi, offset FtKernelAddress_005C42C0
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
            call FtKernelAddress_005D7200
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
    if (((g_FtRendererClipMaximumXFixed - TRIANGLE_BOTTOM) | (g_FtRendererClipMaximumYFixed - ya)
         | (yc - g_FtRendererClipMinimumYFixed) | (TRIANGLE_TOP - g_FtRendererClipMinimumXFixed)) >= 0) {
        g_raster_triangle_texture = vertex[8];
        g_raster_triangle_a_x = vertex[a];
        g_raster_triangle_a_y = vertex[a + 1];
        g_raster_triangle_b_x = vertex[b];
        g_raster_triangle_b_y = vertex[b + 1];
        g_raster_triangle_c_x = vertex[c];
        g_raster_triangle_c_y = vertex[c + 1];
        uv = (long *)vertex[7];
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
            call FtKernelAddress_005D7000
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
                mov esi, offset FtKernelAddress_005C42C0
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
                call FtKernelAddress_005D7380
                mov esi, offset FtKernelAddress_005C42C0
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
                call FtKernelAddress_005D7270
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
                mov esi, offset FtKernelAddress_005C42C0
                mov ebx, g_raster_plain_edge_rows
                mov eax, g_raster_triangle_b_x
                mov ecx, g_raster_triangle_b_y
                mov dword ptr [esi], eax
                mov dword ptr [esi + 4], ecx
                mov eax, g_raster_triangle_c_x
                mov ecx, g_raster_triangle_c_y
                mov dword ptr [esi + 8], eax
                mov dword ptr [esi + 0Ch], ecx
                call FtKernelAddress_005D7380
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
            mov esi, offset FtKernelAddress_005C42C0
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
            call FtKernelAddress_005D7270
            mov esi, offset FtKernelAddress_005C42C0
            mov ebx, g_raster_plain_edge_rows
            mov eax, g_raster_triangle_a_x
            mov ecx, g_raster_triangle_a_y
            mov dword ptr [esi], eax
            mov dword ptr [esi + 4], ecx
            mov eax, g_raster_triangle_c_x
            mov ecx, g_raster_triangle_c_y
            mov dword ptr [esi + 8], eax
            mov dword ptr [esi + 0Ch], ecx
            call FtKernelAddress_005D7380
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
            mov esi, offset FtKernelAddress_005C42C0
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
            call FtKernelAddress_005D7270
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
