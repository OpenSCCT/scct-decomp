// versus_d3dx_x3d_vector_projection.cpp -- D3DX 3DNow! vector projection routines

#include "d3dx_matrix_identity.h"
#include "d3dx_math_cpu_implementations.h"
#include "versus_d3dx_x3d_constants.h"
#include "versus_d3dx_x3d_inline_helpers.h"

enum TransformBits {
    HasProjection = 1,
    HasView = 2,
    HasWorld = 4
};

static __forceinline unsigned TransformMask(
    const D3DXMATRIX *projection, const D3DXMATRIX *view, const D3DXMATRIX *world)
{
    return ((world != 0) << 2) | ((view != 0) << 1) | (projection != 0);
}

// x3d_D3DXVec3Project
D3DXVECTOR3 *__stdcall x3d_D3DXVec3Project(D3DXVECTOR3 *out, const D3DXVECTOR3 *vector,
    const D3DVIEWPORT8 *viewport, const D3DXMATRIX *projection, const D3DXMATRIX *view,
    const D3DXMATRIX *world)
{
    D3DXMATRIX combined;
    const D3DXMATRIX *matrix = &combined;

    switch (TransformMask(projection, view, world)) {
    case 0:
        MatrixIdentity(&combined);
        break;
    case HasProjection:
        matrix = projection;
        break;
    case HasView:
        matrix = view;
        break;
    case HasView | HasProjection:
        __asm femms
        x3d_D3DXMatrixMultiply_inline(&combined, view, projection);
        __asm femms
        break;
    case HasWorld:
        matrix = world;
        break;
    case HasWorld | HasProjection:
        __asm femms
        x3d_D3DXMatrixMultiply_inline(&combined, world, projection);
        __asm femms
        break;
    case HasWorld | HasView:
        __asm femms
        x3d_D3DXMatrixMultiply_inline(&combined, world, view);
        __asm femms
        break;
    case HasWorld | HasView | HasProjection:
        __asm femms
        x3d_D3DXMatrixMultiply_inline(&combined, world, view);
        x3d_D3DXMatrixMultiply_inline(&combined, &combined, projection);
        __asm femms
        break;
    }

    x3d_D3DXVec3TransformCoord_inline(out, vector, matrix);
    if (viewport) {
        // Maps the point to the viewport rectangle and depth range.
        __asm {
            femms
            mov eax, out
            mov ecx, viewport
            movq mm0, qword ptr [eax]
            movq mm1, qword ptr [eax + 8]
            movq mm2, qword ptr [ecx]
            pxor mm0, qword ptr [unk_10bec380]
            movq mm3, qword ptr [ecx + 8]
            movq mm4, qword ptr [ecx + 0x10]
            pi2fd mm2, mm2
            pi2fd mm3, mm3
            pfadd mm0, qword ptr [unk_10bec388]
            pfmul mm3, qword ptr [unk_10bec390]
            movq mm5, mm4
            punpckhdq mm5, mm5
            pfsub mm5, mm4
            pfmul mm0, mm3
            pfmul mm1, mm5
            pfadd mm1, mm4
            pfadd mm0, mm2
            movq qword ptr [eax], mm0
            movd dword ptr [eax + 8], mm1
            femms
        }
    }
    return out;
}

// x3d_D3DXVec3Unproject
D3DXVECTOR3 *__stdcall x3d_D3DXVec3Unproject(D3DXVECTOR3 *out, const D3DXVECTOR3 *vector,
    const D3DVIEWPORT8 *viewport, const D3DXMATRIX *projection, const D3DXMATRIX *view,
    const D3DXMATRIX *world)
{
    D3DXMATRIX combined;

    switch (TransformMask(projection, view, world)) {
    case 0:
        MatrixIdentity(&combined);
        break;
    case HasProjection:
        __asm femms
        x3d_D3DXMatrixInverse_inline(&combined, 0, projection);
        __asm femms
        break;
    case HasView:
        __asm femms
        x3d_D3DXMatrixInverse_inline(&combined, 0, view);
        __asm femms
        break;
    case HasView | HasProjection:
        __asm femms
        x3d_D3DXMatrixMultiply_inline(&combined, view, projection);
        x3d_D3DXMatrixInverse_inline(&combined, 0, &combined);
        __asm femms
        break;
    case HasWorld:
        __asm femms
        x3d_D3DXMatrixInverse_inline(&combined, 0, world);
        __asm femms
        break;
    case HasWorld | HasProjection:
        __asm femms
        x3d_D3DXMatrixMultiply_inline(&combined, world, projection);
        x3d_D3DXMatrixInverse_inline(&combined, 0, &combined);
        __asm femms
        break;
    case HasWorld | HasView:
        __asm femms
        x3d_D3DXMatrixMultiply_inline(&combined, world, view);
        x3d_D3DXMatrixInverse_inline(&combined, 0, &combined);
        __asm femms
        break;
    case HasWorld | HasView | HasProjection:
        __asm femms
        x3d_D3DXMatrixMultiply_inline(&combined, world, view);
        x3d_D3DXMatrixMultiply_inline(&combined, &combined, projection);
        x3d_D3DXMatrixInverse_inline(&combined, 0, &combined);
        __asm femms
        break;
    }

    if (viewport) {
        // Maps the point from the viewport rectangle and depth range back to clip space.
        __asm {
            femms
            mov eax, viewport
            mov ecx, vector
            mov edx, out
            movq mm1, qword ptr [eax]
            movq mm2, qword ptr [eax + 8]
            movq mm0, qword ptr [ecx]
            pi2fd mm1, mm1
            movq mm4, qword ptr [eax + 0x10]
            pi2fd mm2, mm2
            movq mm3, mm2
            punpckhdq mm3, mm3
            pfrcp mm5, mm2
            pfrcp mm3, mm3
            pfsub mm0, mm1
            punpckldq mm5, mm3
            pfrcpit1 mm2, mm5
            movd mm3, dword ptr [ecx + 8]
            pfrcpit2 mm2, mm5
            pfmul mm2, qword ptr [unk_10bec398]
            movq mm5, mm4
            pfmul mm0, mm2
            punpckhdq mm5, mm5
            pfsub mm0, qword ptr [unk_10bec388]
            pfsub mm5, mm4
            pfrcp mm6, mm5
            pxor mm0, qword ptr [unk_10bec380]
            pfrcpit1 mm5, mm6
            pfrcpit2 mm5, mm6
            pfsub mm3, mm4
            pfmul mm3, mm5
            movq qword ptr [edx], mm0
            movd dword ptr [edx + 8], mm3
            femms
        }
        x3d_D3DXVec3TransformCoord_inline(out, out, &combined);
    } else {
        x3d_D3DXVec3TransformCoord_inline(out, vector, &combined);
    }
    return out;
}

// x3d_D3DXVec3Unproject_K7
D3DXVECTOR3 *__stdcall x3d_D3DXVec3Unproject_K7(D3DXVECTOR3 *out, const D3DXVECTOR3 *vector,
    const D3DVIEWPORT8 *viewport, const D3DXMATRIX *projection, const D3DXMATRIX *view,
    const D3DXMATRIX *world)
{
    D3DXMATRIX combined;

    switch (TransformMask(projection, view, world)) {
    case 0:
        x3d_D3DXMatrixIdentity(&combined);
        break;
    case HasProjection:
        x3d_D3DXMatrixInverse_K7(&combined, 0, projection);
        break;
    case HasView:
        x3d_D3DXMatrixInverse_K7(&combined, 0, view);
        break;
    case HasView | HasProjection:
        x3d_D3DXMatrixMultiply_inline(&combined, view, projection);
        x3d_D3DXMatrixInverse_K7(&combined, 0, &combined);
        break;
    case HasWorld:
        x3d_D3DXMatrixInverse_K7(&combined, 0, world);
        break;
    case HasWorld | HasProjection:
        x3d_D3DXMatrixMultiply_inline(&combined, world, projection);
        x3d_D3DXMatrixInverse_K7(&combined, 0, &combined);
        break;
    case HasWorld | HasView:
        x3d_D3DXMatrixMultiply_inline(&combined, world, view);
        x3d_D3DXMatrixInverse_K7(&combined, 0, &combined);
        break;
    case HasWorld | HasView | HasProjection:
        x3d_D3DXMatrixMultiply_inline(&combined, world, view);
        x3d_D3DXMatrixMultiply_inline(&combined, &combined, projection);
        x3d_D3DXMatrixInverse_K7(&combined, 0, &combined);
        break;
    }

    if (viewport) {
        // Maps the point from the viewport rectangle and depth range back to clip space.
        __asm {
            femms
            mov eax, viewport
            mov ecx, vector
            mov edx, out
            movq mm1, qword ptr [eax]
            movq mm2, qword ptr [eax + 8]
            movq mm0, qword ptr [ecx]
            pi2fd mm1, mm1
            movq mm4, qword ptr [eax + 0x10]
            pi2fd mm2, mm2
            movq mm3, mm2
            punpckhdq mm3, mm3
            pfrcp mm5, mm2
            pfrcp mm3, mm3
            pfsub mm0, mm1
            punpckldq mm5, mm3
            pfrcpit1 mm2, mm5
            movd mm3, dword ptr [ecx + 8]
            pfrcpit2 mm2, mm5
            pfmul mm2, qword ptr [unk_10bec398]
            movq mm5, mm4
            pfmul mm0, mm2
            punpckhdq mm5, mm5
            pfsub mm0, qword ptr [unk_10bec388]
            pfsub mm5, mm4
            pfrcp mm6, mm5
            pxor mm0, qword ptr [unk_10bec380]
            pfrcpit1 mm5, mm6
            pfrcpit2 mm5, mm6
            pfsub mm3, mm4
            pfmul mm3, mm5
            movq qword ptr [edx], mm0
            movd dword ptr [edx + 8], mm3
            femms
        }
        x3d_D3DXVec3TransformCoord_inline(out, out, &combined);
    } else {
        x3d_D3DXVec3TransformCoord_inline(out, vector, &combined);
    }
    return out;
}
