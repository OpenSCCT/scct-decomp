// triangle_tessellation.cpp -- D3DX: curved triangles cut into small ones (scalar path)
//
// The names of the functions are invented.
#include "math_inline.h"

extern "C" void *__cdecl memcpy(void *to, const void *from, unsigned int size);
#pragma intrinsic(memcpy)

void __stdcall PlaceEdgePoint(
    const D3DXVECTOR3 *end, const D3DXVECTOR3 *start, const D3DXVECTOR3 *normal, FLOAT part,
    D3DXVECTOR3 *out);

__forceinline D3DXVECTOR3 operator*(FLOAT scale, const D3DXVECTOR3 &v)
{
    return D3DXVECTOR3(scale * v.x, scale * v.y, scale * v.z);
}

// The most numbers that a vertex has.
#define MAX_VERTEX_SIZE 68

// c_TessellateTriangle: points on the cubic patch that three corners and their normals span. The
// first three numbers of a vertex are its place; the others run evenly between the corners.
void __stdcall c_TessellateTriangle(
    const D3DXVECTOR3 *normals, const D3DXVECTOR2 *places, UINT count, FLOAT *out,
    const FLOAT *corner0, const FLOAT *corner1, const FLOAT *corner2, UINT size)
{
    D3DXVECTOR3 points[10];

    points[0] = *(const D3DXVECTOR3 *)corner0;
    points[6] = *(const D3DXVECTOR3 *)corner1;
    points[9] = *(const D3DXVECTOR3 *)corner2;
    PlaceEdgePoint(&points[6], &points[0], &normals[0], 1.0f / 3.0f, &points[1]);
    PlaceEdgePoint(&points[9], &points[0], &normals[0], 1.0f / 3.0f, &points[2]);
    PlaceEdgePoint(&points[0], &points[6], &normals[1], 1.0f / 3.0f, &points[3]);
    PlaceEdgePoint(&points[0], &points[9], &normals[2], 1.0f / 3.0f, &points[5]);
    PlaceEdgePoint(&points[9], &points[6], &normals[1], 1.0f / 3.0f, &points[7]);
    PlaceEdgePoint(&points[6], &points[9], &normals[2], 1.0f / 3.0f, &points[8]);

    points[4] = points[1];
    points[4] += points[2];
    points[4] += points[3];
    points[4] += points[5];
    points[4] += points[7];
    points[4] += points[8];
    points[4] *= 0.25f;
    points[4] -= 0.166666f * (points[0] + points[6] + points[9]);

    for (UINT i = 0; i < count; i++) {
        FLOAT fx = places[i].x;
        FLOAT fy = places[i].y;
        FLOAT fz = 1.0f - fx - fy;
        FLOAT weights[10];

        weights[0] = fy * fy * fy;
        weights[1] = fz * fy * fy * 3.0f;
        weights[2] = fy * fy * fx * 3.0f;
        weights[3] = fz * fz * fy * 3.0f;
        weights[4] = fz * fy * fx * 6.0f;
        weights[5] = fy * fx * fx * 3.0f;
        weights[6] = fz * fz * fz;
        weights[7] = fz * fz * fx * 3.0f;
        weights[8] = fz * fx * fx * 3.0f;
        weights[9] = fx * fx * fx;

        FLOAT vertex[MAX_VERTEX_SIZE];
        vertex[0] = 0.0f;
        vertex[1] = 0.0f;
        vertex[2] = 0.0f;
        UINT j;
        for (j = 0; j < 10; j++) {
            vertex[0] += weights[j] * points[j].x;
            vertex[1] += weights[j] * points[j].y;
            vertex[2] += weights[j] * points[j].z;
        }
        for (j = 3; j < size; j++) {
            vertex[j] = fx * corner2[j] + fy * corner0[j] + fz * corner1[j];
        }
        memcpy(out, vertex, size * sizeof(FLOAT));
        out += size;
    }
}
