// projector_matrix.h -- types for the projector's frustum and texture matrix (Versus)
//
// Member names of the script classes come from the retail packages. Members the unit does not touch
// are named by offset.
#ifndef VERSUS_RENDER_PROJECTOR_MATRIX_H
#define VERSUS_RENDER_PROJECTOR_MATRIX_H

#include "../build.h"
#include "../../unreal_types.h"

extern "C" DOUBLE __cdecl sqrt(DOUBLE X);
extern "C" DOUBLE __cdecl cos(DOUBLE X);
extern "C" DOUBLE __cdecl fabs(DOUBLE X);
#pragma intrinsic(sqrt, cos, fabs)

#include "../core/app_memzero.h"
#include "../math/core_math.h"
#include "../materials/material.h"
#include "../actor/projectors.h"
#include "../math/identity_matrix.h"

#define PI (3.1415926535897932f)

inline FLOAT appCos(FLOAT X) { return (FLOAT)cos(X); }
inline FLOAT Abs(FLOAT X) { return (FLOAT)fabs(X); }
__forceinline FLOAT Sgn(FLOAT X) { return X < 0.f ? -1.f : (X > 0.f ? 1.f : 0.f); }

class UTexture : public UMaterial {
public:
    BYTE unk_4c[0x50 - 0x4c];
    INT VSize; // 0x50
};

class FProjectorRenderInfo {
public:
    BYTE unk_00[0x24];
    FMatrix Matrix;    // 0x24
    FMatrix InvMatrix; // 0x64
};

enum { PHYS_Rotating = 3 };

#endif
