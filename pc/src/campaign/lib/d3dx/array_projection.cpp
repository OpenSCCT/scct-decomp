// array_projection.cpp -- D3DX 9: many points between the world and the viewport (d3dxmath.obj)

#include "../directx/d3d9_viewport.h"
#include "math_functions.h"
#include "math_api.h"
#include "matrix_identity.h"

// The matrices that a caller has given. The names are invented.
enum TransformBits {
    HasProjection = 1,
    HasView = 2,
    HasWorld = 4
};

// TransformMask: which of the three matrices are there. The name is invented.
static inline unsigned TransformMask(
    const D3DXMATRIX *projection, const D3DXMATRIX *view, const D3DXMATRIX *world)
{
    return ((world != 0) << 2) | ((view != 0) << 1) | (projection != 0);
}

// c_D3DXVec3ProjectArray: points through world, view and projection onto the viewport.
D3DXVECTOR3 *__stdcall c_D3DXVec3ProjectArray(
    D3DXVECTOR3 *out, UINT outStride, const D3DXVECTOR3 *in, UINT inStride,
    const D3DVIEWPORT9 *viewport, const D3DXMATRIX *projection, const D3DXMATRIX *view,
    const D3DXMATRIX *world, UINT count)
{
    D3DXMATRIXA16 combined;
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
        D3DXMatrixMultiply(&combined, view, projection);
        break;
    case HasWorld:
        matrix = world;
        break;
    case HasWorld | HasProjection:
        D3DXMatrixMultiply(&combined, world, projection);
        break;
    case HasWorld | HasView:
        D3DXMatrixMultiply(&combined, world, view);
        break;
    case HasWorld | HasView | HasProjection:
        D3DXMatrixMultiply(&combined, world, view);
        D3DXMatrixMultiply(&combined, &combined, projection);
        break;
    }

    if (viewport) {
        D3DXMATRIXA16 toViewport;

        toViewport.m[0][0] = viewport->Width * 0.5f;
        toViewport.m[0][1] = 0.0f;
        toViewport.m[0][2] = 0.0f;
        toViewport.m[0][3] = 0.0f;
        toViewport.m[1][0] = 0.0f;
        toViewport.m[1][1] = viewport->Height * -0.5f;
        toViewport.m[1][2] = 0.0f;
        toViewport.m[1][3] = 0.0f;
        toViewport.m[2][0] = 0.0f;
        toViewport.m[2][1] = 0.0f;
        toViewport.m[2][2] = viewport->MaxZ - viewport->MinZ;
        toViewport.m[2][3] = 0.0f;
        toViewport.m[3][0] = viewport->Width * 0.5f + viewport->X;
        toViewport.m[3][1] = viewport->Height * 0.5f + viewport->Y;
        toViewport.m[3][2] = viewport->MinZ;
        toViewport.m[3][3] = 1.0f;
        D3DXMatrixMultiply(&combined, matrix, &toViewport);
        matrix = &combined;
    }

    return D3DXVec3TransformCoordArray(out, outStride, in, inStride, matrix, count);
}

// c_D3DXVec3UnprojectArray: points of the viewport back into the world.
D3DXVECTOR3 *__stdcall c_D3DXVec3UnprojectArray(
    D3DXVECTOR3 *out, UINT outStride, const D3DXVECTOR3 *in, UINT inStride,
    const D3DVIEWPORT9 *viewport, const D3DXMATRIX *projection, const D3DXMATRIX *view,
    const D3DXMATRIX *world, UINT count)
{
    D3DXMATRIXA16 combined;

    switch (TransformMask(projection, view, world)) {
    case 0:
        MatrixIdentity(&combined);
        break;
    case HasProjection:
        D3DXMatrixInverse(&combined, 0, projection);
        break;
    case HasView:
        D3DXMatrixInverse(&combined, 0, view);
        break;
    case HasView | HasProjection:
        D3DXMatrixMultiply(&combined, view, projection);
        D3DXMatrixInverse(&combined, 0, &combined);
        break;
    case HasWorld:
        D3DXMatrixInverse(&combined, 0, world);
        break;
    case HasWorld | HasProjection:
        D3DXMatrixMultiply(&combined, world, projection);
        D3DXMatrixInverse(&combined, 0, &combined);
        break;
    case HasWorld | HasView:
        D3DXMatrixMultiply(&combined, world, view);
        D3DXMatrixInverse(&combined, 0, &combined);
        break;
    case HasWorld | HasView | HasProjection:
        D3DXMatrixMultiply(&combined, world, view);
        D3DXMatrixMultiply(&combined, &combined, projection);
        D3DXMatrixInverse(&combined, 0, &combined);
        break;
    }

    if (viewport) {
        D3DXMATRIXA16 fromViewport;
        FLOAT width = viewport->Width;
        FLOAT height = viewport->Height;
        FLOAT x = viewport->X;
        FLOAT xScale = 2.0f / width;
        FLOAT yScale = 2.0f / height;
        FLOAT depth = 1.0f / (viewport->MaxZ - viewport->MinZ);

        fromViewport.m[0][0] = xScale;
        fromViewport.m[0][1] = 0.0f;
        fromViewport.m[0][2] = 0.0f;
        fromViewport.m[0][3] = 0.0f;
        fromViewport.m[1][0] = 0.0f;
        fromViewport.m[1][1] = -yScale;
        fromViewport.m[1][2] = 0.0f;
        fromViewport.m[1][3] = 0.0f;
        fromViewport.m[2][0] = 0.0f;
        fromViewport.m[2][1] = 0.0f;
        fromViewport.m[2][2] = depth;
        fromViewport.m[2][3] = 0.0f;
        fromViewport.m[3][0] = -x * xScale - 1.0f;
        fromViewport.m[3][1] = viewport->Y * yScale - 1.0f;
        fromViewport.m[3][2] = -viewport->MinZ * depth;
        fromViewport.m[3][3] = 1.0f;
        D3DXMatrixMultiply(&combined, &combined, &fromViewport);
    }

    return D3DXVec3TransformCoordArray(out, outStride, in, inStride, &combined, count);
}
