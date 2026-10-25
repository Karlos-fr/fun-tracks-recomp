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
#include "renderer/software_rasterizer_runtime_452180.h"
#include <stdlib.h>

// FUNCTION: FUNWIN 0x00452140
/* Initialize the same scratch buffers for the second rasterizer path.
 * Parameters: none.
 * Returns: nothing.
 */
void InitializeSoftwareRasterizerScratchBuffersByOffset452140(void)
{
    if (g_FtSoftwareRasterizerScratchInitialized == 0) {
        g_FtSoftwareRasterizerScratchBufferByOffset5C42EC = (FtAddress32)malloc(7208);
        g_FtSoftwareRasterizerScratchBufferByOffset5C42E8 = (FtAddress32)malloc(2408);
        g_FtSoftwareRasterizerScratchInitialized = 1;
    }
}

/* Top and bottom of the triangle, and the vertex chosen for each edge. */
#define TRIANGLE_TOP FtKernelAddress_005C4324
#define TRIANGLE_BOTTOM FtKernelAddress_005C42B0

// FUNCTION: FUNWIN 0x00452180
/* Rasterize one textured triangle.
 * Parameters: vertex: x,y pairs of the three vertices at [0..5], the texture
 *   coordinate table at [7] (14-bit u,v words) and the texture at [8].
 * Returns: nothing.
 * The vertices are sorted, the triangle is clipped against the renderer
 * rectangle in one of two orientations, then the setup kernel and the two
 * half-triangle edge and span kernels run. */
void RasterizeTexturedTriangleByOffset452180(long *vertex)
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
        FtKernelAddress_004BA5B4 = vertex[8];
        FtKernelAddress_004BA57C = vertex[a];
        FtKernelAddress_004BA580 = vertex[a + 1];
        FtKernelAddress_004BA584 = vertex[b];
        FtKernelAddress_004BA588 = vertex[b + 1];
        FtKernelAddress_004BA58C = vertex[c];
        FtKernelAddress_004BA590 = vertex[c + 1];
        uv = (long *)vertex[7];
        FtKernelAddress_004BA594 = (uv[a - 1] & 0x3FFF) << 2;
        FtKernelAddress_004BA598 = (uv[a] & 0x3FFF) << 2;
        FtKernelAddress_004BA59C = (uv[b - 1] & 0x3FFF) << 2;
        FtKernelAddress_004BA5A0 = (uv[b] & 0x3FFF) << 2;
        FtKernelAddress_004BA5A4 = (uv[c - 1] & 0x3FFF) << 2;
        FtKernelAddress_004BA5A8 = (uv[c] & 0x3FFF) << 2;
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
        if (FtKernelAddress_004BA5C8 > 0) {
            __asm {
                push edi
                push esi
                mov esi, offset FtKernelAddress_005C42C0
                push eax
                push ebx
                push ecx
                push edx
                mov eax, FtKernelAddress_004BA57C
                mov ebx, FtKernelAddress_004BA580
                mov dword ptr [esi], eax
                mov dword ptr [esi + 4], ebx
                mov eax, FtKernelAddress_004BA584
                mov ebx, FtKernelAddress_004BA588
                mov dword ptr [esi + 8], eax
                mov dword ptr [esi + 0Ch], ebx
                mov ebx, g_FtSoftwareRasterizerScratchBufferByOffset5C42E8
                call FtKernelAddress_005D7240
                mov esi, offset FtKernelAddress_005C42C0
                mov ebx, g_FtSoftwareRasterizerScratchBufferByOffset5C42EC
                mov eax, FtKernelAddress_004BA58C
                mov ecx, FtKernelAddress_004BA590
                mov dword ptr [esi + 8], eax
                mov dword ptr [esi + 0Ch], ecx
                mov eax, FtKernelAddress_004BA594
                mov ecx, FtKernelAddress_004BA598
                mov dword ptr [esi + 10h], eax
                mov dword ptr [esi + 14h], ecx
                mov eax, FtKernelAddress_004BA5A4
                mov ecx, FtKernelAddress_004BA5A8
                mov dword ptr [esi + 18h], eax
                mov dword ptr [esi + 1Ch], ecx
                call FtKernelAddress_005D7200
                mov ebx, g_FtSoftwareRasterizerScratchBufferByOffset5C42E8
                mov esi, g_FtSoftwareRasterizerScratchBufferByOffset5C42EC
                mov edi, FtKernelAddress_0049C9E8
                mov ecx, g_FtKernelScalar_0049CA34
                mov eax, dword ptr [ebx]
                mov edx, dword ptr [ebx + 4]
                imul eax, ecx
                add edi, eax
                lea eax, [ebx + 8]
                lea esi, [esi + 8]
                call FtKernelAddress_00455AD8
                mov FtKernelAddress_005C42E0, edi
                push esi
                mov esi, offset FtKernelAddress_005C42C0
                mov ebx, g_FtSoftwareRasterizerScratchBufferByOffset5C42E8
                mov eax, FtKernelAddress_004BA584
                mov ecx, FtKernelAddress_004BA588
                mov dword ptr [esi], eax
                mov dword ptr [esi + 4], ecx
                call FtKernelAddress_005D7240
                mov ebx, g_FtSoftwareRasterizerScratchBufferByOffset5C42E8
                pop esi
                mov edi, FtKernelAddress_005C42E0
                mov edx, dword ptr [ebx + 4]
                lea eax, [ebx + 8]
                call FtKernelAddress_00455AD8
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
            mov eax, FtKernelAddress_004BA57C
            mov ebx, FtKernelAddress_004BA580
            mov dword ptr [esi], eax
            mov dword ptr [esi + 4], ebx
            mov eax, FtKernelAddress_004BA584
            mov ebx, FtKernelAddress_004BA588
            mov dword ptr [esi + 8], eax
            mov dword ptr [esi + 0Ch], ebx
            mov eax, FtKernelAddress_004BA594
            mov ebx, FtKernelAddress_004BA598
            mov dword ptr [esi + 10h], eax
            mov dword ptr [esi + 14h], ebx
            mov eax, FtKernelAddress_004BA59C
            mov ebx, FtKernelAddress_004BA5A0
            mov dword ptr [esi + 18h], eax
            mov dword ptr [esi + 1Ch], ebx
            mov ebx, g_FtSoftwareRasterizerScratchBufferByOffset5C42EC
            call FtKernelAddress_005D7200
            mov esi, offset FtKernelAddress_005C42C0
            mov ebx, g_FtSoftwareRasterizerScratchBufferByOffset5C42E8
            mov eax, FtKernelAddress_004BA58C
            mov ecx, FtKernelAddress_004BA590
            mov dword ptr [esi + 8], eax
            mov dword ptr [esi + 0Ch], ecx
            call FtKernelAddress_005D7240
            mov ebx, g_FtSoftwareRasterizerScratchBufferByOffset5C42E8
            mov esi, g_FtSoftwareRasterizerScratchBufferByOffset5C42EC
            mov edi, FtKernelAddress_0049C9E8
            mov ecx, g_FtKernelScalar_0049CA34
            mov eax, dword ptr [ebx]
            mov edx, dword ptr [esi + 4]
            imul eax, ecx
            add edi, eax
            lea eax, [ebx + 8]
            lea esi, [esi + 8]
            call FtKernelAddress_00455AD8
            push edi
            push eax
            mov esi, offset FtKernelAddress_005C42C0
            mov ebx, g_FtSoftwareRasterizerScratchBufferByOffset5C42EC
            mov eax, FtKernelAddress_004BA584
            mov ecx, FtKernelAddress_004BA588
            mov dword ptr [esi], eax
            mov dword ptr [esi + 4], ecx
            mov eax, FtKernelAddress_004BA59C
            mov ecx, FtKernelAddress_004BA5A0
            mov dword ptr [esi + 10h], eax
            mov dword ptr [esi + 14h], ecx
            mov eax, FtKernelAddress_004BA5A4
            mov ecx, FtKernelAddress_004BA5A8
            mov dword ptr [esi + 18h], eax
            mov dword ptr [esi + 1Ch], ecx
            call FtKernelAddress_005D7200
            mov ebx, g_FtSoftwareRasterizerScratchBufferByOffset5C42EC
            pop eax
            pop edi
            mov edx, dword ptr [ebx + 4]
            lea esi, [ebx + 8]
            call FtKernelAddress_00455AD8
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
        FtKernelAddress_004BA5B4 = vertex[8];
        FtKernelAddress_004BA57C = vertex[a];
        FtKernelAddress_004BA580 = vertex[a + 1];
        FtKernelAddress_004BA584 = vertex[b];
        FtKernelAddress_004BA588 = vertex[b + 1];
        FtKernelAddress_004BA58C = vertex[c];
        FtKernelAddress_004BA590 = vertex[c + 1];
        uv = (long *)vertex[7];
        FtKernelAddress_004BA594 = (uv[a - 1] & 0x3FFF) << 2;
        FtKernelAddress_004BA598 = (uv[a] & 0x3FFF) << 2;
        FtKernelAddress_004BA59C = (uv[b - 1] & 0x3FFF) << 2;
        FtKernelAddress_004BA5A0 = (uv[b] & 0x3FFF) << 2;
        FtKernelAddress_004BA5A4 = (uv[c - 1] & 0x3FFF) << 2;
        FtKernelAddress_004BA5A8 = (uv[c] & 0x3FFF) << 2;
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
        if (FtKernelAddress_004BA5C8 > 0) {
            __asm {
                push edi
                push esi
                mov esi, offset FtKernelAddress_005C42C0
                push eax
                push ebx
                push ecx
                push edx
                mov eax, FtKernelAddress_004BA57C
                mov ebx, FtKernelAddress_004BA580
                mov dword ptr [esi], eax
                mov dword ptr [esi + 4], ebx
                mov eax, FtKernelAddress_004BA584
                mov ebx, FtKernelAddress_004BA588
                mov dword ptr [esi + 8], eax
                mov dword ptr [esi + 0Ch], ebx
                mov ebx, g_FtSoftwareRasterizerScratchBufferByOffset5C42E8
                call FtKernelAddress_005D7380
                mov esi, offset FtKernelAddress_005C42C0
                mov ebx, g_FtSoftwareRasterizerScratchBufferByOffset5C42EC
                mov eax, FtKernelAddress_004BA57C
                mov ecx, FtKernelAddress_004BA580
                mov dword ptr [esi], eax
                mov dword ptr [esi + 4], ecx
                mov eax, FtKernelAddress_004BA58C
                mov ecx, FtKernelAddress_004BA590
                mov dword ptr [esi + 8], eax
                mov dword ptr [esi + 0Ch], ecx
                mov eax, FtKernelAddress_004BA594
                mov ecx, FtKernelAddress_004BA598
                mov dword ptr [esi + 10h], eax
                mov dword ptr [esi + 14h], ecx
                mov eax, FtKernelAddress_004BA5A4
                mov ecx, FtKernelAddress_004BA5A8
                mov dword ptr [esi + 18h], eax
                mov dword ptr [esi + 1Ch], ecx
                call FtKernelAddress_005D7270
                mov ebx, g_FtSoftwareRasterizerScratchBufferByOffset5C42E8
                mov esi, g_FtSoftwareRasterizerScratchBufferByOffset5C42EC
                mov edi, FtKernelAddress_0049C9E8
                mov ecx, g_FtKernelScalar_0049CA34
                mov eax, dword ptr [ebx]
                mov edx, dword ptr [ebx + 4]
                imul eax, ecx
                add edi, eax
                lea eax, [ebx + 8]
                lea esi, [esi + 8]
                call FtKernelAddress_00455AD8
                push edi
                push esi
                mov esi, offset FtKernelAddress_005C42C0
                mov ebx, g_FtSoftwareRasterizerScratchBufferByOffset5C42E8
                mov eax, FtKernelAddress_004BA584
                mov ecx, FtKernelAddress_004BA588
                mov dword ptr [esi], eax
                mov dword ptr [esi + 4], ecx
                mov eax, FtKernelAddress_004BA58C
                mov ecx, FtKernelAddress_004BA590
                mov dword ptr [esi + 8], eax
                mov dword ptr [esi + 0Ch], ecx
                call FtKernelAddress_005D7380
                mov ebx, g_FtSoftwareRasterizerScratchBufferByOffset5C42E8
                pop esi
                pop edi
                mov edx, dword ptr [ebx + 4]
                lea eax, [ebx + 8]
                call FtKernelAddress_00455AD8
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
            mov eax, FtKernelAddress_004BA57C
            mov ebx, FtKernelAddress_004BA580
            mov dword ptr [esi], eax
            mov dword ptr [esi + 4], ebx
            mov eax, FtKernelAddress_004BA584
            mov ebx, FtKernelAddress_004BA588
            mov dword ptr [esi + 8], eax
            mov dword ptr [esi + 0Ch], ebx
            mov eax, FtKernelAddress_004BA594
            mov ebx, FtKernelAddress_004BA598
            mov dword ptr [esi + 10h], eax
            mov dword ptr [esi + 14h], ebx
            mov eax, FtKernelAddress_004BA59C
            mov ebx, FtKernelAddress_004BA5A0
            mov dword ptr [esi + 18h], eax
            mov dword ptr [esi + 1Ch], ebx
            mov ebx, g_FtSoftwareRasterizerScratchBufferByOffset5C42EC
            call FtKernelAddress_005D7270
            mov esi, offset FtKernelAddress_005C42C0
            mov ebx, g_FtSoftwareRasterizerScratchBufferByOffset5C42E8
            mov eax, FtKernelAddress_004BA57C
            mov ecx, FtKernelAddress_004BA580
            mov dword ptr [esi], eax
            mov dword ptr [esi + 4], ecx
            mov eax, FtKernelAddress_004BA58C
            mov ecx, FtKernelAddress_004BA590
            mov dword ptr [esi + 8], eax
            mov dword ptr [esi + 0Ch], ecx
            call FtKernelAddress_005D7380
            mov ebx, g_FtSoftwareRasterizerScratchBufferByOffset5C42E8
            mov esi, g_FtSoftwareRasterizerScratchBufferByOffset5C42EC
            mov edi, FtKernelAddress_0049C9E8
            mov ecx, g_FtKernelScalar_0049CA34
            mov eax, dword ptr [ebx]
            mov edx, dword ptr [esi + 4]
            imul eax, ecx
            add edi, eax
            lea eax, [ebx + 8]
            lea esi, [esi + 8]
            call FtKernelAddress_00455AD8
            push edi
            push eax
            mov esi, offset FtKernelAddress_005C42C0
            mov ebx, g_FtSoftwareRasterizerScratchBufferByOffset5C42EC
            mov eax, FtKernelAddress_004BA584
            mov ecx, FtKernelAddress_004BA588
            mov dword ptr [esi], eax
            mov dword ptr [esi + 4], ecx
            mov eax, FtKernelAddress_004BA58C
            mov ecx, FtKernelAddress_004BA590
            mov dword ptr [esi + 8], eax
            mov dword ptr [esi + 0Ch], ecx
            mov eax, FtKernelAddress_004BA59C
            mov ecx, FtKernelAddress_004BA5A0
            mov dword ptr [esi + 10h], eax
            mov dword ptr [esi + 14h], ecx
            mov eax, FtKernelAddress_004BA5A4
            mov ecx, FtKernelAddress_004BA5A8
            mov dword ptr [esi + 18h], eax
            mov dword ptr [esi + 1Ch], ecx
            call FtKernelAddress_005D7270
            mov ebx, g_FtSoftwareRasterizerScratchBufferByOffset5C42EC
            pop eax
            pop edi
            mov edx, dword ptr [ebx + 4]
            lea esi, [ebx + 8]
            call FtKernelAddress_00455AD8
            pop edx
            pop ecx
            pop ebx
            pop eax
            pop esi
            pop edi
        }
    }
}
