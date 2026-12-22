/* versus_d3dx_box_filter_mmx.cpp -- halves a 32-bit image with MMX (D3DX8 texture filter) */

#include "d3dx_box_filter.h"

/* mmx_BoxFilter2D_A8R8G8B8: averages blocks of two by two pixels, two blocks at a time.
   ORIGINAL-ASM: the loops are hand-scheduled MMX code. They load mm4 before the first row without
   using it and compare addresses as signed numbers, so they stay a block of instructions. */
LONG mmx_BoxFilter2D_A8R8G8B8(UINT *dst, UINT *src, UINT width, UINT height, UINT srcPitch,
                              UINT dstPitch)
{
    if (width & 3)
        return c_BoxFilter2D_A8R8G8B8(dst, src, width, height, srcPitch, dstPitch);

    UINT *end = (UINT *)((BYTE *)src + height * srcPitch);
    __int64 zero = 0;
    __int64 round = 0x0002000200020002;
    UINT *rowSrc;
    UINT *rowDst;

    __asm {
        emms
        mov eax, width
        shl eax, 2
        mov width, eax
        mov eax, src
        mov edx, dst
        movq mm4, round
        pxor mm6, mm6
        cmp eax, end
        jge done

    nextRow:
        mov edi, eax
        mov esi, eax
        add esi, srcPitch
        mov ebx, edi
        add ebx, width
        mov rowSrc, eax
        mov rowDst, edx
        mov eax, edx
        cmp edi, ebx
        jge rowDone

    nextPixels:
        movq mm0, [edi]
        movq mm2, [esi]
        movq mm4, [edi + 8]
        movq mm6, [esi + 8]
        movq mm1, mm0
        movq mm3, mm2
        movq mm5, mm4
        movq mm7, mm6
        punpcklbw mm0, zero
        punpckhbw mm1, zero
        punpcklbw mm2, zero
        punpckhbw mm3, zero
        punpcklbw mm4, zero
        punpckhbw mm5, zero
        punpcklbw mm6, zero
        punpckhbw mm7, zero
        mov ecx, eax
        paddw mm0, mm1
        add edi, 16
        paddw mm4, mm5
        add esi, 16
        paddw mm0, mm2
        paddw mm4, mm6
        add eax, 8
        paddw mm0, mm3
        paddw mm4, mm7
        cmp edi, ebx
        paddw mm0, round
        paddw mm4, round
        psraw mm0, 2
        psraw mm4, 2
        packuswb mm0, mm4
        movq [ecx], mm0
        jl nextPixels

    rowDone:
        mov edx, rowDst
        mov eax, rowSrc
        add eax, srcPitch
        add eax, srcPitch
        add edx, dstPitch
        cmp eax, end
        jl nextRow

    done:
        emms
    }
    return 0;
}
