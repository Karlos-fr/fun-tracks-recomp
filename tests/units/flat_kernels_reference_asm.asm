; Banc d'essai (tests/units/flat_test.c) : noyaux d'origine des commandes de type 0 et 15,
; recopiés tels quels de legacy/raster/renderer/software_rasterizer_dispatch_entries_asm.asm
; (0x004507C3-0x004510B1 et la préparation qui le précède) et software_rasterizer_textured_span_block_asm.asm
; (0x00454678), avec leurs variables dans le même ordre en mémoire que dans l'original
; (le noyau du type 15 écrit des mots de 32 bits qui chevauchent les variables voisines).
; Le distributeur est remplacé par une entrée qui lance une seule commande.
.586
.387
OPTION CASEMAP:NONE
PUBLIC _ft_bench_run_flat_command
PUBLIC _ft_raster_initialize_dispatch_entries
PUBLIC _g_raster_framebuffer
PUBLIC _g_raster_shade_table
PUBLIC _g_raster_clip_min_x
PUBLIC _g_raster_clip_min_y
PUBLIC _g_raster_clip_max_x
PUBLIC _g_raster_clip_max_y
PUBLIC _g_raster_clip_min_x_fixed8
PUBLIC _g_raster_clip_min_y_fixed8
PUBLIC _g_raster_clip_max_x_fixed8
PUBLIC _g_raster_clip_max_y_fixed8
PUBLIC _g_raster_framebuffer_pitch
PUBLIC _g_raster_scanline_offsets
PUBLIC _g_raster_reciprocal_table
_TEXT SEGMENT DWORD PUBLIC FLAT 'CODE'
ASSUME CS:FLAT, DS:FLAT, ES:FLAT, SS:FLAT
; void ft_bench_run_flat_command(const void *command) : ESI = commande, comme le distributeur.
_ft_bench_run_flat_command:
    mov eax, dword ptr [esp + 4]
    pushad
    mov esi, eax
    cmp dword ptr [esi], 0
    je _ft_raster_command_0
    jmp _ft_raster_command_15
_ft_raster_dispatch_next_command:
    popad
    ret
_ft_raster_command_15:
    lea ecx, [esi + 10h]
    lea ebx, [esi + 4]
    mov eax, dword ptr [ecx + 4]
    lea edx, [esi + 1Ch]
    cmp eax, dword ptr [ebx + 4]
    jl L004507E7
    cmp eax, dword ptr [edx + 4]
    jl L004507FA
    mov eax, dword ptr [ebx + 4]
    DB 87h, 0CAh ; xchg edx, ecx
    cmp eax, dword ptr [ecx + 4]
    jl L004507FA
    DB 87h, 0D9h ; xchg ecx, ebx
    jmp L004507FA
L004507E7:
    mov eax, dword ptr [edx + 4]
    DB 87h, 0D9h ; xchg ecx, ebx
    cmp eax, dword ptr [ecx + 4]
    jg L004507FA
    DB 87h, 0CAh ; xchg edx, ecx
    cmp eax, dword ptr [ebx + 4]
    jg L004507FA
    DB 87h, 0D9h ; xchg ecx, ebx
L004507FA:
    push edi
    mov edi, offset _FtKernelAddress_004AFD8C
    mov eax, dword ptr [ebx]
    sar eax, 8
    mov dword ptr [edi], eax
    mov eax, dword ptr [ebx + 4]
    sar eax, 8
    mov dword ptr [edi + 4], eax
    mov ebx, edi
    mov eax, dword ptr [ecx]
    sar eax, 8
    mov dword ptr [edi + 8], eax
    mov eax, dword ptr [ecx + 4]
    sar eax, 8
    mov dword ptr [edi + 0Ch], eax
    lea ecx, [edi + 8]
    mov eax, dword ptr [edx]
    sar eax, 8
    mov dword ptr [edi + 10h], eax
    mov eax, dword ptr [edx + 4]
    sar eax, 8
    mov dword ptr [edi + 14h], eax
    lea edx, [edi + 10h]
    mov eax, dword ptr [edx + 4]
    sub eax, dword ptr [ebx + 4]
    cmp eax, 3A98h
    jg _FtKernelAddress_004510AB
    mov eax, dword ptr [ebx]
    cmp eax, 0FFFF8300h
    jl L0045087D
    cmp eax, 7D00h
    jg L00450885
L0045085B:
    mov eax, dword ptr [ecx]
    cmp eax, 0FFFF8300h
    jl L0045088D
    cmp eax, 7D00h
    jg L00450895
L0045086B:
    mov eax, dword ptr [edx]
    cmp eax, 0FFFF8300h
    jl L0045089D
    cmp eax, 7D00h
    jg L004508A5
    jmp L004508AD
L0045087D:
    mov dword ptr [ebx], 0FFFF8300h
    jmp L0045085B
L00450885:
    mov dword ptr [ebx], 7D00h
    jmp L0045085B
L0045088D:
    mov dword ptr [ecx], 0FFFF8300h
    jmp L0045086B
L00450895:
    mov dword ptr [ecx], 7D00h
    jmp L0045086B
L0045089D:
    mov dword ptr [edx], 0FFFF8300h
    jmp L004508AD
L004508A5:
    mov dword ptr [edx], 7D00h
    jmp L004508AD
L004508AD:
    mov eax, dword ptr [ebx + 4]
    cmp eax, dword ptr [edx + 4]
    je _FtKernelAddress_00450DDD
    cmp eax, dword ptr [ecx + 4]
    je _FtKernelAddress_00450E16
    mov eax, dword ptr [ecx + 4]
    cmp eax, dword ptr [edx + 4]
    je _FtKernelAddress_00450EBF
    mov eax, dword ptr [ebx + 4]
    mov dword ptr [_FtKernelAddress_004AFDC4], eax
    mov eax, dword ptr [ecx + 4]
    mov dword ptr [_FtKernelAddress_004AFDA4], eax
    mov eax, dword ptr [ecx + 4]
    sub eax, dword ptr [ebx + 4]
    mov dword ptr [_FtKernelAddress_004AFDD4], eax
    mov eax, dword ptr [edx + 4]
    sub eax, dword ptr [ecx + 4]
    mov dword ptr [_FtKernelAddress_004AFDA8], eax
    mov eax, dword ptr [ebx]
    mov dword ptr [_FtKernelAddress_004AFDDA], eax
    mov dword ptr [_FtKernelAddress_004AFDE0], eax
    mov edi, dword ptr [edx + 4]
    sub edi, dword ptr [ebx + 4]
    add edi, dword ptr [_FtKernelAddress_004AFDE4]
    mov eax, dword ptr [edx]
    sub eax, dword ptr [ebx]
    imul eax, dword ptr [edi*4]
    imul eax, dword ptr [_FtKernelAddress_004AFDD4]
    add eax, 8000h
    sar eax, 10h
    add eax, dword ptr [ebx]
    cmp eax, dword ptr [ecx]
    jge _FtKernelAddress_00450A25
    mov dword ptr [_FtKernelAddress_004AFDB6], eax
    mov eax, dword ptr [edx]
    sub eax, dword ptr [ebx]
    cmp eax, 0
    jle L0045095C
    inc eax
    mov word ptr [_FtKernelAddress_004AFDD8], 0
    imul eax, dword ptr [edi*4]
    mov word ptr [_FtKernelAddress_004AFDB4], 0
    jmp L00450983
L0045095C:
    mov word ptr [_FtKernelAddress_004AFDD8], 0FFFFh
    dec eax
    mov word ptr [_FtKernelAddress_004AFDB4], 0FFFFh
    imul eax, dword ptr [edi*4]
    add dword ptr [_FtKernelAddress_004AFDD8], eax
    add dword ptr [_FtKernelAddress_004AFDB4], eax
L00450983:
    mov dword ptr [_FtKernelAddress_004AFDC8], eax
    mov dword ptr [_FtKernelAddress_004AFDAC], eax
    mov edi, dword ptr [_FtKernelAddress_004AFDD4]
    add edi, dword ptr [_FtKernelAddress_004AFDE4]
    mov eax, dword ptr [ecx]
    sub eax, dword ptr [ebx]
    cmp eax, 0
    jge L004509B6
    dec eax
    imul eax, dword ptr [edi*4]
    mov word ptr [_FtKernelAddress_004AFDDE], 0FFFFh
    jmp L004509CE
L004509B6:
    inc eax
    imul eax, dword ptr [edi*4]
    mov word ptr [_FtKernelAddress_004AFDDE], 0
    add dword ptr [_FtKernelAddress_004AFDDE], eax
L004509CE:
    mov dword ptr [_FtKernelAddress_004AFDCC], eax
    mov eax, dword ptr [ecx]
    mov dword ptr [_FtKernelAddress_004AFDBC], eax
    mov edi, dword ptr [_FtKernelAddress_004AFDA8]
    add edi, dword ptr [_FtKernelAddress_004AFDE4]
    mov eax, dword ptr [edx]
    sub eax, dword ptr [ecx]
    cmp eax, 0
    jle L00450A09
    inc eax
    mov word ptr [_FtKernelAddress_004AFDBA], 0
    imul eax, dword ptr [edi*4]
    add dword ptr [_FtKernelAddress_004AFDBA], eax
    jmp L00450A1B
L00450A09:
    dec eax
    imul eax, dword ptr [edi*4]
    mov word ptr [_FtKernelAddress_004AFDBA], 0FFFFh
L00450A1B:
    mov dword ptr [_FtKernelAddress_004AFDB0], eax
    jmp _FtKernelAddress_00450B14
_FtKernelAddress_00450A25:
    mov dword ptr [_FtKernelAddress_004AFDBC], eax
    mov eax, dword ptr [edx]
    sub eax, dword ptr [ebx]
    cmp eax, 0
    jge L00450A50
    dec eax
    imul eax, dword ptr [edi*4]
    mov word ptr [_FtKernelAddress_004AFDDE], 0FFFFh
    mov word ptr [_FtKernelAddress_004AFDBA], 0FFFFh
    jmp L00450A77
L00450A50:
    inc eax
    mov word ptr [_FtKernelAddress_004AFDDE], 0
    imul eax, dword ptr [edi*4]
    mov word ptr [_FtKernelAddress_004AFDBA], 0
    add dword ptr [_FtKernelAddress_004AFDDE], eax
    add dword ptr [_FtKernelAddress_004AFDBA], eax
L00450A77:
    mov dword ptr [_FtKernelAddress_004AFDCC], eax
    mov dword ptr [_FtKernelAddress_004AFDB0], eax
    mov edi, dword ptr [_FtKernelAddress_004AFDD4]
    add edi, dword ptr [_FtKernelAddress_004AFDE4]
    mov eax, dword ptr [ecx]
    sub eax, dword ptr [ebx]
    cmp eax, 0
    jle L00450AAA
    inc eax
    imul eax, dword ptr [edi*4]
    mov word ptr [_FtKernelAddress_004AFDD8], 0
    jmp L00450AC2
L00450AAA:
    dec eax
    imul eax, dword ptr [edi*4]
    mov word ptr [_FtKernelAddress_004AFDD8], 0FFFFh
    add dword ptr [_FtKernelAddress_004AFDD8], eax
L00450AC2:
    mov dword ptr [_FtKernelAddress_004AFDC8], eax
    mov eax, dword ptr [ecx]
    mov dword ptr [_FtKernelAddress_004AFDB6], eax
    mov edi, dword ptr [_FtKernelAddress_004AFDA8]
    add edi, dword ptr [_FtKernelAddress_004AFDE4]
    mov eax, dword ptr [edx]
    sub eax, dword ptr [ecx]
    cmp eax, 0
    jge L00450AFD
    dec eax
    imul eax, dword ptr [edi*4]
    mov word ptr [_FtKernelAddress_004AFDB4], 0FFFFh
    add dword ptr [_FtKernelAddress_004AFDB4], eax
    jmp L00450B0F
L00450AFD:
    inc eax
    imul eax, dword ptr [edi*4]
    mov word ptr [_FtKernelAddress_004AFDB4], 0
L00450B0F:
    mov dword ptr [_FtKernelAddress_004AFDAC], eax
_FtKernelAddress_00450B14:
    xor edx, edx
    mov dl, byte ptr [esi + 2Dh]
    mov dh, byte ptr [esi + 28h]
    add edx, dword ptr [_g_raster_shade_table]
    mov dl, byte ptr [edx]
    mov ah, dl
    mov al, dl
    bswap eax
    mov ah, dl
    mov al, dl
    mov dword ptr [_FtKernelAddress_004AFDC0], eax
    mov word ptr [_FtKernelAddress_004AFDDC], 0
    mov word ptr [_FtKernelAddress_004AFDE2], 0
    mov ebx, dword ptr [_FtKernelAddress_004AFDCC]
    mov ecx, dword ptr [_FtKernelAddress_004AFDC8]
    mov edi, dword ptr [_FtKernelAddress_004AFDC4]
    cmp edi, dword ptr [_g_raster_clip_min_y]
    jl _FtKernelAddress_00450D01
_FtKernelAddress_00450B63:
    add edi, dword ptr [_FtKernelAddress_004AFDD4]
    cmp edi, dword ptr [_g_raster_clip_max_y]
    jg _FtKernelAddress_00450D3C
_FtKernelAddress_00450B75:
    mov edi, dword ptr [_FtKernelAddress_004AFDC4]
    mov edi, dword ptr [edi*4 + _g_raster_scanline_offsets]
    add edi, dword ptr [_g_raster_framebuffer]
    mov eax, dword ptr [_FtKernelAddress_004AFDC0]
L00450B8D:
    mov esi, dword ptr [_FtKernelAddress_004AFDDA]
    mov edx, dword ptr [_FtKernelAddress_004AFDE0]
    cmp si, word ptr [_g_raster_clip_min_x]
    jl _FtKernelAddress_00450CC9
    cmp dx, word ptr [_g_raster_clip_max_x]
    jg _FtKernelAddress_00450CE9
_FtKernelAddress_00450BB3:
    sub edx, esi
    add esi, edi
    cmp dx, 0
    jl _FtKernelAddress_00450BDB
    sub edx, 3
    js L00450BCA
L00450BC2:
    mov dword ptr [esi + edx], eax
    sub edx, 4
    jns L00450BC2
L00450BCA:
    cmp edx, -2
    jl L00450BD2
    mov word ptr [esi], ax
L00450BD2:
    cmp edx, -4
    jle _FtKernelAddress_00450BDB
    mov byte ptr [esi + edx + 3], al
_FtKernelAddress_00450BDB:
    add dword ptr [_FtKernelAddress_004AFDDE], ebx
    add dword ptr [_FtKernelAddress_004AFDD8], ecx
    add edi, dword ptr [_g_raster_framebuffer_pitch]
    dec dword ptr [_FtKernelAddress_004AFDD4]
    jns L00450B8D
_FtKernelAddress_00450BF5:
    dec dword ptr [_FtKernelAddress_004AFDA8]
    inc dword ptr [_FtKernelAddress_004AFDA4]
    mov word ptr [_FtKernelAddress_004AFDB8], 0
    mov word ptr [_FtKernelAddress_004AFDBE], 0
    mov ebx, dword ptr [_FtKernelAddress_004AFDB0]
    mov ecx, dword ptr [_FtKernelAddress_004AFDAC]
    mov edi, dword ptr [_FtKernelAddress_004AFDA4]
    cmp edi, dword ptr [_g_raster_clip_min_y]
    jl _FtKernelAddress_00450D8B
_FtKernelAddress_00450C31:
    add edi, dword ptr [_FtKernelAddress_004AFDA8]
    cmp edi, dword ptr [_g_raster_clip_max_y]
    jg _FtKernelAddress_00450DC6
_FtKernelAddress_00450C43:
    mov edi, dword ptr [_FtKernelAddress_004AFDA4]
    mov edi, dword ptr [edi*4 + _g_raster_scanline_offsets]
    add edi, dword ptr [_g_raster_framebuffer]
    mov eax, dword ptr [_FtKernelAddress_004AFDC0]
L00450C5B:
    add dword ptr [_FtKernelAddress_004AFDBA], ebx
    add dword ptr [_FtKernelAddress_004AFDB4], ecx
    mov esi, dword ptr [_FtKernelAddress_004AFDB6]
    mov edx, dword ptr [_FtKernelAddress_004AFDBC]
    cmp si, word ptr [_g_raster_clip_min_x]
    jl _FtKernelAddress_00450D53
    cmp dx, word ptr [_g_raster_clip_max_x]
    jg _FtKernelAddress_00450D73
_FtKernelAddress_00450C8D:
    sub edx, esi
    add esi, edi
    cmp dx, 0
    jl _FtKernelAddress_00450CB5
    sub edx, 3
    js L00450CA4
L00450C9C:
    mov dword ptr [esi + edx], eax
    sub edx, 4
    jns L00450C9C
L00450CA4:
    cmp edx, -2
    jl L00450CAC
    mov word ptr [esi], ax
L00450CAC:
    cmp edx, -4
    jle _FtKernelAddress_00450CB5
    mov byte ptr [esi + edx + 3], al
_FtKernelAddress_00450CB5:
    add edi, dword ptr [_g_raster_framebuffer_pitch]
    dec dword ptr [_FtKernelAddress_004AFDA8]
    jns L00450C5B
_FtKernelAddress_00450CC3:
    pop edi
    jmp _ft_raster_dispatch_next_command
_FtKernelAddress_00450CC9:
    cmp dx, word ptr [_g_raster_clip_min_x]
    jl _FtKernelAddress_00450BDB
    mov esi, dword ptr [_g_raster_clip_min_x]
    cmp dx, word ptr [_g_raster_clip_max_x]
    jle _FtKernelAddress_00450BB3
_FtKernelAddress_00450CE9:
    cmp si, word ptr [_g_raster_clip_max_x]
    jg _FtKernelAddress_00450BDB
    mov edx, dword ptr [_g_raster_clip_max_x]
    jmp _FtKernelAddress_00450BB3
_FtKernelAddress_00450D01:
    sub edi, dword ptr [_g_raster_clip_min_y]
    neg edi
    sub dword ptr [_FtKernelAddress_004AFDD4], edi
    js _FtKernelAddress_00450BF5
    mov eax, ebx
    imul eax, edi
    add dword ptr [_FtKernelAddress_004AFDDE], eax
    mov eax, ecx
    imul eax, edi
    add dword ptr [_FtKernelAddress_004AFDD8], eax
    mov edi, dword ptr [_g_raster_clip_min_y]
    mov dword ptr [_FtKernelAddress_004AFDC4], edi
    jmp _FtKernelAddress_00450B63
_FtKernelAddress_00450D3C:
    sub edi, dword ptr [_g_raster_clip_max_y]
    sub dword ptr [_FtKernelAddress_004AFDD4], edi
    js _FtKernelAddress_00450BF5
    jmp _FtKernelAddress_00450B75
_FtKernelAddress_00450D53:
    cmp dx, word ptr [_g_raster_clip_min_x]
    jl _FtKernelAddress_00450CB5
    mov esi, dword ptr [_g_raster_clip_min_x]
    cmp dx, word ptr [_g_raster_clip_max_x]
    jle _FtKernelAddress_00450C8D
_FtKernelAddress_00450D73:
    cmp si, word ptr [_g_raster_clip_max_x]
    jg _FtKernelAddress_00450CB5
    mov edx, dword ptr [_g_raster_clip_max_x]
    jmp _FtKernelAddress_00450C8D
_FtKernelAddress_00450D8B:
    sub edi, dword ptr [_g_raster_clip_min_y]
    neg edi
    sub dword ptr [_FtKernelAddress_004AFDA8], edi
    js _FtKernelAddress_00450CC3
    mov eax, ebx
    imul eax, edi
    add dword ptr [_FtKernelAddress_004AFDBA], eax
    mov eax, ecx
    imul eax, edi
    add dword ptr [_FtKernelAddress_004AFDB4], eax
    mov edi, dword ptr [_g_raster_clip_min_y]
    mov dword ptr [_FtKernelAddress_004AFDA4], edi
    jmp _FtKernelAddress_00450C31
_FtKernelAddress_00450DC6:
    sub edi, dword ptr [_g_raster_clip_max_y]
    sub dword ptr [_FtKernelAddress_004AFDA8], edi
    js _FtKernelAddress_00450CC3
    jmp _FtKernelAddress_00450C43
_FtKernelAddress_00450DDD:
    mov eax, dword ptr [ebx]
    cmp eax, dword ptr [ecx]
    jle L00450DE5
    DB 87h, 0D9h ; xchg ecx, ebx
L00450DE5:
    mov eax, dword ptr [edx]
    cmp eax, dword ptr [ecx]
    jg L00450DF3
    cmp eax, dword ptr [ebx]
    jg L00450DF1
    DB 87h, 0DAh ; xchg edx, ebx
L00450DF1:
    mov eax, dword ptr [ecx]
L00450DF3:
    mov dword ptr [_FtKernelAddress_004AFDE0], eax
    mov eax, dword ptr [ebx]
    mov dword ptr [_FtKernelAddress_004AFDDA], eax
    mov eax, dword ptr [ebx + 4]
    mov dword ptr [_FtKernelAddress_004AFDC4], eax
    mov dword ptr [_FtKernelAddress_004AFDD4], 0
    jmp _FtKernelAddress_00450F63
_FtKernelAddress_00450E16:
    mov eax, dword ptr [ebx]
    cmp eax, dword ptr [ecx]
    jle L00450E1E
    DB 87h, 0D9h ; xchg ecx, ebx
L00450E1E:
    mov eax, dword ptr [ebx + 4]
    mov dword ptr [_FtKernelAddress_004AFDC4], eax
    mov edi, dword ptr [edx + 4]
    sub edi, dword ptr [ebx + 4]
    mov dword ptr [_FtKernelAddress_004AFDD4], edi
    mov eax, dword ptr [ebx]
    mov dword ptr [_FtKernelAddress_004AFDDA], eax
    mov eax, dword ptr [ecx]
    mov dword ptr [_FtKernelAddress_004AFDE0], eax
    sub eax, dword ptr [edx]
    neg eax
    add edi, dword ptr [_FtKernelAddress_004AFDE4]
    cmp eax, 0
    jle L00450E69
    inc eax
    mov word ptr [_FtKernelAddress_004AFDDE], 0
    imul eax, dword ptr [edi*4]
    add dword ptr [_FtKernelAddress_004AFDDE], eax
    jmp L00450E7B
L00450E69:
    dec eax
    mov word ptr [_FtKernelAddress_004AFDDE], 0FFFFh
    imul eax, dword ptr [edi*4]
L00450E7B:
    mov dword ptr [_FtKernelAddress_004AFDCC], eax
    mov eax, dword ptr [edx]
    sub eax, dword ptr [ebx]
    cmp eax, 0
    jge L00450EA3
    dec eax
    mov word ptr [_FtKernelAddress_004AFDD8], 0FFFFh
    imul eax, dword ptr [edi*4]
    add dword ptr [_FtKernelAddress_004AFDD8], eax
    jmp L00450EB5
L00450EA3:
    inc eax
    mov word ptr [_FtKernelAddress_004AFDD8], 0
    imul eax, dword ptr [edi*4]
L00450EB5:
    mov dword ptr [_FtKernelAddress_004AFDC8], eax
    jmp _FtKernelAddress_00450F63
_FtKernelAddress_00450EBF:
    mov eax, dword ptr [ecx]
    cmp eax, dword ptr [edx]
    jle L00450EC7
    DB 87h, 0CAh ; xchg edx, ecx
L00450EC7:
    mov eax, dword ptr [ebx + 4]
    mov dword ptr [_FtKernelAddress_004AFDC4], eax
    mov edi, dword ptr [edx + 4]
    sub edi, dword ptr [ebx + 4]
    mov dword ptr [_FtKernelAddress_004AFDD4], edi
    mov eax, dword ptr [ebx]
    mov dword ptr [_FtKernelAddress_004AFDDA], eax
    mov dword ptr [_FtKernelAddress_004AFDE0], eax
    sub eax, dword ptr [edx]
    neg eax
    add edi, dword ptr [_FtKernelAddress_004AFDE4]
    cmp eax, 0
    jle L00450F10
    inc eax
    mov word ptr [_FtKernelAddress_004AFDDE], 0
    imul eax, dword ptr [edi*4]
    add dword ptr [_FtKernelAddress_004AFDDE], eax
    jmp L00450F22
L00450F10:
    dec eax
    mov word ptr [_FtKernelAddress_004AFDDE], 0FFFFh
    imul eax, dword ptr [edi*4]
L00450F22:
    mov dword ptr [_FtKernelAddress_004AFDCC], eax
    mov eax, dword ptr [ecx]
    sub eax, dword ptr [ebx]
    cmp eax, 0
    jge L00450F4A
    dec eax
    mov word ptr [_FtKernelAddress_004AFDD8], 0FFFFh
    imul eax, dword ptr [edi*4]
    add dword ptr [_FtKernelAddress_004AFDD8], eax
    jmp L00450F5C
L00450F4A:
    inc eax
    mov word ptr [_FtKernelAddress_004AFDD8], 0
    imul eax, dword ptr [edi*4]
L00450F5C:
    mov dword ptr [_FtKernelAddress_004AFDC8], eax
    jmp _FtKernelAddress_00450F63
_FtKernelAddress_00450F63:
    mov word ptr [_FtKernelAddress_004AFDDC], 0
    mov word ptr [_FtKernelAddress_004AFDE2], 0
    mov ebx, dword ptr [_FtKernelAddress_004AFDCC]
    mov ecx, dword ptr [_FtKernelAddress_004AFDC8]
    mov edi, dword ptr [_FtKernelAddress_004AFDC4]
    cmp edi, dword ptr [_g_raster_clip_min_y]
    jl _FtKernelAddress_00451061
_FtKernelAddress_00450F93:
    add edi, dword ptr [_FtKernelAddress_004AFDD4]
    cmp edi, dword ptr [_g_raster_clip_max_y]
    jg _FtKernelAddress_00451098
_FtKernelAddress_00450FA5:
    mov edi, dword ptr [_FtKernelAddress_004AFDC4]
    mov edi, dword ptr [edi*4 + _g_raster_scanline_offsets]
    add edi, dword ptr [_g_raster_framebuffer]
    xor edx, edx
    mov dl, byte ptr [esi + 2Dh]
    mov dh, byte ptr [esi + 28h]
    add edx, dword ptr [_g_raster_shade_table]
    mov dl, byte ptr [edx]
    mov ah, dl
    mov al, dl
    bswap eax
    mov ah, dl
    mov al, dl
L00450FD2:
    mov esi, dword ptr [_FtKernelAddress_004AFDDA]
    mov edx, dword ptr [_FtKernelAddress_004AFDE0]
    cmp si, word ptr [_g_raster_clip_min_x]
    jl L00451038
    cmp dx, word ptr [_g_raster_clip_max_x]
    jg L00451050
L00450FF0:
    sub edx, esi
    add esi, edi
    cmp dx, 0
    jl L00451018
    sub edx, 3
    js L00451007
L00450FFF:
    mov dword ptr [esi + edx], eax
    sub edx, 4
    jns L00450FFF
L00451007:
    cmp edx, -2
    jl L0045100F
    mov word ptr [esi], ax
L0045100F:
    cmp edx, -4
    jle L00451018
    mov byte ptr [esi + edx + 3], al
L00451018:
    add dword ptr [_FtKernelAddress_004AFDDE], ebx
    add dword ptr [_FtKernelAddress_004AFDD8], ecx
    add edi, dword ptr [_g_raster_framebuffer_pitch]
    dec dword ptr [_FtKernelAddress_004AFDD4]
    jns L00450FD2
    pop edi
    jmp _ft_raster_dispatch_next_command
L00451038:
    cmp dx, word ptr [_g_raster_clip_min_x]
    jl L00451018
    mov esi, dword ptr [_g_raster_clip_min_x]
    cmp dx, word ptr [_g_raster_clip_max_x]
    jle L00450FF0
L00451050:
    cmp si, word ptr [_g_raster_clip_max_x]
    jg L00451018
    mov edx, dword ptr [_g_raster_clip_max_x]
    jmp L00450FF0
_FtKernelAddress_00451061:
    sub edi, dword ptr [_g_raster_clip_min_y]
    neg edi
    sub dword ptr [_FtKernelAddress_004AFDD4], edi
    js _FtKernelAddress_004510AB
    mov eax, ebx
    imul eax, edi
    add dword ptr [_FtKernelAddress_004AFDDE], eax
    mov eax, ecx
    imul eax, edi
    add dword ptr [_FtKernelAddress_004AFDD8], eax
    mov edi, dword ptr [_g_raster_clip_min_y]
    mov dword ptr [_FtKernelAddress_004AFDC4], edi
    jmp _FtKernelAddress_00450F93
_FtKernelAddress_00451098:
    sub edi, dword ptr [_g_raster_clip_max_y]
    sub dword ptr [_FtKernelAddress_004AFDD4], edi
    js _FtKernelAddress_004510AB
    jmp _FtKernelAddress_00450FA5
_FtKernelAddress_004510AB:
    pop edi
    jmp _ft_raster_dispatch_next_command
_ft_raster_initialize_dispatch_entries:
    mov ecx, offset _g_raster_reciprocal_table
    shr ecx, 2
    mov dword ptr [_FtKernelAddress_004AFDE4], ecx
    ret
_ft_raster_command_0:
    mov eax, dword ptr [_g_raster_clip_max_y]
    sub eax, dword ptr [_g_raster_clip_min_y]
    inc eax
    mov dword ptr [_FtKernelAddress_004B64E8], eax
    mov eax, dword ptr [_g_raster_clip_max_x]
    sub eax, dword ptr [_g_raster_clip_min_x]
    inc eax
    mov ebx, dword ptr [_g_raster_framebuffer_pitch]
    sub ebx, eax
    mov dword ptr [_FtKernelAddress_004B64EC], ebx
    mov ebx, eax
    shr eax, 4
    mov dword ptr [_FtKernelAddress_004B64E0], eax
    and ebx, 0Fh
    mov dword ptr [_FtKernelAddress_004B64E4], ebx
    mov eax, dword ptr [_g_raster_clip_min_y]
    imul eax, dword ptr [_g_raster_framebuffer_pitch]
    add eax, dword ptr [_g_raster_clip_min_x]
    add eax, dword ptr [_g_raster_framebuffer]
    mov ecx, dword ptr [esi + 8]
    shr ecx, 8
    mov ch, byte ptr [esi + 4]
    add ecx, dword ptr [_g_raster_shade_table]
    mov bl, byte ptr [ecx]
    mov bh, byte ptr [ecx]
    shl ebx, 10h
    mov bl, byte ptr [ecx]
    mov bh, byte ptr [ecx]
L004546E8:
    mov edx, dword ptr [_FtKernelAddress_004B64E0]
L004546EE:
    mov dword ptr [eax], ebx
    mov dword ptr [eax + 4], ebx
    mov dword ptr [eax + 8], ebx
    mov dword ptr [eax + 0Ch], ebx
    add eax, 10h
    dec edx
    jne L004546EE
    cmp dword ptr [_FtKernelAddress_004B64E4], 0
    je L00454714
    mov edx, dword ptr [_FtKernelAddress_004B64E4]
L0045470E:
    mov byte ptr [eax], bl
    inc eax
    dec edx
    jne L0045470E
L00454714:
    add eax, dword ptr [_FtKernelAddress_004B64EC]
    add esi, dword ptr [_FtKernelAddress_004B64EC]
    add esi, dword ptr [_FtKernelAddress_004B64EC]
    dec dword ptr [_FtKernelAddress_004B64E8]
    jne L004546E8
    jmp _ft_raster_dispatch_next_command
_TEXT ENDS
_DATA SEGMENT DWORD PUBLIC FLAT 'DATA'
_g_raster_framebuffer DD 0
_g_raster_shade_table DD 0
_g_raster_clip_min_x DD 0
_g_raster_clip_min_y DD 0
_g_raster_clip_max_x DD 0
_g_raster_clip_max_y DD 0
_g_raster_clip_min_x_fixed8 DD 0
_g_raster_clip_min_y_fixed8 DD 0
_g_raster_clip_max_x_fixed8 DD 0
_g_raster_clip_max_y_fixed8 DD 0
_g_raster_framebuffer_pitch DD 0
_g_raster_scanline_offsets DD 600 DUP (0)
_g_raster_reciprocal_table DD 3A9Ah DUP (0)
; 0x004AFD8C-0x004AFDE7
_FtKernelAddress_004AFD8C LABEL BYTE
    DW 0
    DW 0
    DW 0
    DW 0
    DW 0
    DW 0
    DW 0
    DW 0
    DW 0
    DW 0
    DW 0
    DW 0
_FtKernelAddress_004AFDA4 LABEL BYTE
    DW 0
    DW 0
_FtKernelAddress_004AFDA8 LABEL BYTE
    DW 0
    DW 0
_FtKernelAddress_004AFDAC LABEL BYTE
    DW 0
    DW 0
_FtKernelAddress_004AFDB0 LABEL BYTE
    DW 0
    DW 0
_FtKernelAddress_004AFDB4 LABEL BYTE
    DW 0
_FtKernelAddress_004AFDB6 LABEL BYTE
    DW 0
_FtKernelAddress_004AFDB8 LABEL BYTE
    DW 0
_FtKernelAddress_004AFDBA LABEL BYTE
    DW 0
_FtKernelAddress_004AFDBC LABEL BYTE
    DW 0
_FtKernelAddress_004AFDBE LABEL BYTE
    DW 0
_FtKernelAddress_004AFDC0 LABEL BYTE
    DW 0
    DW 0
_FtKernelAddress_004AFDC4 LABEL BYTE
    DW 0
    DW 0
_FtKernelAddress_004AFDC8 LABEL BYTE
    DW 0
    DW 0
_FtKernelAddress_004AFDCC LABEL BYTE
    DW 0
    DW 0
    DW 0
    DW 0
_FtKernelAddress_004AFDD4 LABEL BYTE
    DW 0
    DW 0
_FtKernelAddress_004AFDD8 LABEL BYTE
    DW 0
_FtKernelAddress_004AFDDA LABEL BYTE
    DW 0
_FtKernelAddress_004AFDDC LABEL BYTE
    DW 0
_FtKernelAddress_004AFDDE LABEL BYTE
    DW 0
_FtKernelAddress_004AFDE0 LABEL BYTE
    DW 0
_FtKernelAddress_004AFDE2 LABEL BYTE
    DW 0
_FtKernelAddress_004AFDE4 LABEL BYTE
    DW 0
    DW 0
; 0x004B64E0-0x004B64EF
_FtKernelAddress_004B64E0 LABEL BYTE
    DW 0
    DW 0
_FtKernelAddress_004B64E4 LABEL BYTE
    DW 0
    DW 0
_FtKernelAddress_004B64E8 LABEL BYTE
    DW 0
    DW 0
_FtKernelAddress_004B64EC LABEL BYTE
    DW 0
    DW 0
_DATA ENDS
END
