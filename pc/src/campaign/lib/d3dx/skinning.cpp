// skinning.cpp -- D3DX 9: skinned vertices and curved triangles, in plain C++ (d3dxmath.obj)
//
// The names are invented. The c_ is that of the library's own scalar functions: c_SkinVertices stands
// in the last slot but one of the table of plain math functions.

#include <string.h>
#include "math_functions.h"
#include "math_inline.h"

// c_SkinVertices: moves vertices by the weighted matrices of their bones. A number in the list of
// weights is twice the index of a bone plus the weight; a negative one ends the vertex.
void __stdcall c_SkinVertices(
    const D3DXMATRIX *bones, const D3DXMATRIX *normalBones, const D3DXVECTOR3 *in, D3DXVECTOR3 *out,
    UINT count, UINT stride, const D3DXVECTOR3 **inNormals, D3DXVECTOR3 **outNormals,
    UINT normalCount, UINT headerSize, const FLOAT *weights, BOOL copyFirst)
{
    const BYTE *inRest = (const BYTE *)in + headerSize;
    BYTE *outRest = (BYTE *)out + headerSize;
    UINT restSize = stride - headerSize;

    if (!normalBones) {
        normalBones = bones;
    }

    D3DXVECTOR3 normals[65];

    if (normalCount == 1) {
        for (UINT i = 0; i < count; i++) {
            D3DXVECTOR3 point;

            point.x = 0.0f;
            point.y = 0.0f;
            point.z = 0.0f;

            normals[0].x = 0.0f;
            normals[0].y = 0.0f;
            normals[0].z = 0.0f;

            while (*weights >= 0.0f) {
                UINT bone = (UINT)*weights / 2;
                FLOAT weight = *weights - (FLOAT)(bone * 2);
                D3DXVECTOR3 movedPoint;
                D3DXVECTOR3 movedNormal;

                D3DXVec3TransformCoord(&movedPoint, in, &bones[bone]);
                D3DXVec3TransformNormal(&movedNormal, inNormals[0], &normalBones[bone]);
                movedPoint *= weight;
                movedNormal *= weight;
                point += movedPoint;
                normals[0] += movedNormal;
                weights++;
            }

            if (copyFirst) {
                memcpy(outRest, inRest, restSize);
                *out = point;
                *outNormals[0] = normals[0];
            } else {
                *out = point;
                *outNormals[0] = normals[0];
                memcpy(outRest, inRest, restSize);
            }

            outNormals[0] = (D3DXVECTOR3 *)((BYTE *)outNormals[0] + stride);
            outRest += stride;
            inRest += stride;
            out = (D3DXVECTOR3 *)((BYTE *)out + stride);
            in = (const D3DXVECTOR3 *)((const BYTE *)in + stride);
            inNormals[0] = (const D3DXVECTOR3 *)((const BYTE *)inNormals[0] + stride);
            weights++;
        }
    } else {
        for (UINT i = 0; i < count; i++) {
            D3DXVECTOR3 point;

            point.x = 0.0f;
            point.y = 0.0f;
            point.z = 0.0f;

            memset(normals, 0, normalCount * sizeof(D3DXVECTOR3));
            while (*weights >= 0.0f) {
                UINT bone = (UINT)*weights / 2;
                FLOAT weight = *weights - (FLOAT)(bone * 2);
                D3DXVECTOR3 movedPoint;

                D3DXVec3TransformCoord(&movedPoint, in, &bones[bone]);
                movedPoint *= weight;
                point += movedPoint;
                for (UINT j = 0; j < normalCount; j++) {
                    D3DXVECTOR3 movedNormal;

                    D3DXVec3TransformNormal(&movedNormal, inNormals[j], &normalBones[bone]);
                    movedNormal *= weight;
                    normals[j] += movedNormal;
                }
                weights++;
            }

            UINT j;

            if (copyFirst) {
                memcpy(outRest, inRest, restSize);
                *out = point;
                for (j = 0; j < normalCount; j++) {
                    *outNormals[j] = normals[j];
                    outNormals[j] = (D3DXVECTOR3 *)((BYTE *)outNormals[j] + stride);
                    inNormals[j] = (const D3DXVECTOR3 *)((const BYTE *)inNormals[j] + stride);
                }
            } else {
                *out = point;
                for (j = 0; j < normalCount; j++) {
                    *outNormals[j] = normals[j];
                    outNormals[j] = (D3DXVECTOR3 *)((BYTE *)outNormals[j] + stride);
                    inNormals[j] = (const D3DXVECTOR3 *)((const BYTE *)inNormals[j] + stride);
                }
                memcpy(outRest, inRest, restSize);
            }

            outRest += stride;
            inRest += stride;
            out = (D3DXVECTOR3 *)((BYTE *)out + stride);
            in = (const D3DXVECTOR3 *)((const BYTE *)in + stride);
            weights++;
        }
    }
}

// PlaceEdgePoint: a point a part of the way along an edge, pushed onto the tangent plane of the
// corner where the edge starts.
void __stdcall PlaceEdgePoint(
    const D3DXVECTOR3 *end, const D3DXVECTOR3 *start, const D3DXVECTOR3 *normal, FLOAT part,
    D3DXVECTOR3 *out)
{
    *out = *end;
    *out -= *start;

    FLOAT height = D3DXVec3Dot(out, normal);

    *out -= *normal * height;
    *out *= part;
    *out += *start;
}
