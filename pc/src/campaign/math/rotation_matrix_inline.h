// rotation_matrix_inline.h -- the body of the constructor of FRotationMatrix
//
// The constructor is an inline function of the original header, too large to be expanded. A file
// that sees its body knows that the address of a local rotation goes no further. The mesh emitter
// needs that for the order of its stores.
#ifndef CAMPAIGN_MATH_ROTATION_MATRIX_INLINE_H
#define CAMPAIGN_MATH_ROTATION_MATRIX_INLINE_H

#include <math.h>
#include "core_math.h"

// FRotationMatrix::FRotationMatrix: turns about the roll, the pitch and the yaw axis, in this order
// (0x2c130). The original takes each sine and cosine with one fsincos instruction. This body does
// the same in plain C++ and is not what stands at that address.
inline FRotationMatrix::FRotationMatrix(const FRotator &Rot)
{
    const FLOAT RadiansPerUnit = (FLOAT)(PI / 32768.);
    FLOAT SR = sinf(Rot.Roll * RadiansPerUnit);
    FLOAT CR = cosf(Rot.Roll * RadiansPerUnit);
    FLOAT SP = sinf(Rot.Pitch * RadiansPerUnit);
    FLOAT CP = cosf(Rot.Pitch * RadiansPerUnit);
    FLOAT SY = sinf(Rot.Yaw * RadiansPerUnit);
    FLOAT CY = cosf(Rot.Yaw * RadiansPerUnit);

    M[0][0] = CP * CY;
    M[0][1] = CP * SY;
    M[0][2] = SP;
    M[0][3] = 0.f;
    M[1][0] = SR * SP * CY - CR * SY;
    M[1][1] = SR * SP * SY + CR * CY;
    M[1][2] = -SR * CP;
    M[1][3] = 0.f;
    M[2][0] = -(CR * SP * CY + SR * SY);
    M[2][1] = CY * SR - CR * SP * SY;
    M[2][2] = CR * CP;
    M[2][3] = 0.f;
    M[3][0] = 0.f;
    M[3][1] = 0.f;
    M[3][2] = 0.f;
    M[3][3] = 1.f;
}

#endif // CAMPAIGN_MATH_ROTATION_MATRIX_INLINE_H
