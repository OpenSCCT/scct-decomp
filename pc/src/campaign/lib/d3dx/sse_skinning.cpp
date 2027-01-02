// sse_skinning.cpp -- D3DX 9: skinned vertices for processors with SSE
//
// The plain C++ version is c_SkinVertices in skinning.cpp.

#include <fvec.h>
#include <string.h>
#include "math_types.h"

// One row of an aligned matrix
#define ROW(matrix, i) F32vec4(*(const __m128 *)(matrix).m[i])

// One number in all four places
#define SPREAD(number) F32vec4(_mm_set_ps1(number))

// Stores the first three places of a vector.
__forceinline void StoreVector(D3DXVECTOR3 *out, const F32vec4 &v)
{
    _mm_storel_pi((__m64 *)out, v);
    _mm_store_ss(&out->z, _mm_movehl_ps(v, v));
}

// sse_SkinVertices: moves vertices by the weighted matrices of their bones. A number in the list of
// weights is twice the index of a bone plus the weight; a negative one ends the vertex.
void __stdcall sse_SkinVertices(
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

    F32vec4 normals[65];

    if (normalCount == 1) {
        for (UINT i = 0; i < count; i++) {
            F32vec4 point = _mm_setzero_ps();
            F32vec4 x = SPREAD(in->x);
            F32vec4 y = SPREAD(in->y);
            F32vec4 z = SPREAD(in->z);
            const D3DXVECTOR3 *inNormal = inNormals[0];
            F32vec4 normalX = SPREAD(inNormal->x);
            F32vec4 normalY = SPREAD(inNormal->y);
            F32vec4 normalZ = SPREAD(inNormal->z);

            normals[0] = point;
            // The sign of a float is that of the integer with the same bits.
            while (*(const int *)weights >= 0) {
                F32vec1 number = _mm_set_ss(*weights);
                int bone = F32vec1ToInt(number) >> 1;
                number = number - F32vec1(bone * 2);
                F32vec4 weight = _mm_shuffle_ps(number, number, 0);
                const D3DXMATRIX &matrix = bones[bone];
                F32vec4 moved = (ROW(matrix, 0) * x + ROW(matrix, 1) * y)
                    + (ROW(matrix, 2) * z + ROW(matrix, 3));
                F32vec4 scale = _mm_rcp_ps(moved);
                scale = (scale + scale) - (scale * moved * scale);
                point += moved * weight * F32vec4(_mm_shuffle_ps(scale, scale, 0xff));

                const D3DXMATRIX &normalMatrix = normalBones[bone];
                normals[0] += (normalX * ROW(normalMatrix, 0) + normalY * ROW(normalMatrix, 1)
                    + normalZ * ROW(normalMatrix, 2)) * weight;
                weights++;
            }

            if (copyFirst) {
                memcpy(outRest, inRest, restSize);
                StoreVector(out, point);
                StoreVector(outNormals[0], normals[0]);
            } else {
                StoreVector(out, point);
                StoreVector(outNormals[0], normals[0]);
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
            F32vec4 point = _mm_setzero_ps();
            F32vec4 x = SPREAD(in->x);
            F32vec4 y = SPREAD(in->y);
            F32vec4 z = SPREAD(in->z);
            UINT j;

            for (j = 0; j < normalCount; j++) {
                normals[j] = point;
            }
            while (*(const int *)weights >= 0) {
                F32vec1 number = _mm_set_ss(*weights);
                int bone = F32vec1ToInt(number) >> 1;
                number = number - F32vec1(bone * 2);
                F32vec4 weight = _mm_shuffle_ps(number, number, 0);
                const D3DXMATRIX &matrix = bones[bone];
                F32vec4 moved = (ROW(matrix, 0) * x + ROW(matrix, 1) * y)
                    + (ROW(matrix, 2) * z + ROW(matrix, 3));
                F32vec4 scale = _mm_rcp_ps(moved);
                scale = (scale + scale) - (scale * moved * scale);
                point += moved * weight * F32vec4(_mm_shuffle_ps(scale, scale, 0xff));

                const D3DXMATRIX &normalMatrix = normalBones[bone];
                for (j = 0; j < normalCount; j++) {
                    const D3DXVECTOR3 *inNormal = inNormals[j];
                    normals[j] += (SPREAD(inNormal->x) * ROW(normalMatrix, 0)
                        + SPREAD(inNormal->y) * ROW(normalMatrix, 1)
                        + SPREAD(inNormal->z) * ROW(normalMatrix, 2)) * weight;
                }
                weights++;
            }

            if (copyFirst) {
                memcpy(outRest, inRest, restSize);
                StoreVector(out, point);
                for (j = 0; j < normalCount; j++) {
                    StoreVector(outNormals[j], normals[j]);
                    outNormals[j] = (D3DXVECTOR3 *)((BYTE *)outNormals[j] + stride);
                    inNormals[j] = (const D3DXVECTOR3 *)((const BYTE *)inNormals[j] + stride);
                }
            } else {
                StoreVector(out, point);
                for (j = 0; j < normalCount; j++) {
                    StoreVector(outNormals[j], normals[j]);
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
