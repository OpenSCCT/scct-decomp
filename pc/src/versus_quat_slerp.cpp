// versus_quat_slerp.cpp -- spherical interpolation between two rotations
#include "versus_build.h"
#include "unreal_types.h"

extern "C" double __cdecl acos(double);
extern "C" double __cdecl sin(double);
extern "C" double __cdecl sqrt(double);
#pragma intrinsic(acos, sin, sqrt)

inline FLOAT appAcos(FLOAT Value) { return (FLOAT)acos(Value); }
inline FLOAT appSin(FLOAT Value) { return (FLOAT)sin(Value); }
inline FLOAT appSqrt(FLOAT Value) { return (FLOAT)sqrt(Value); }

struct FQuat {
    FLOAT X;
    FLOAT Y;
    FLOAT Z;
    FLOAT W;

    // Scales the rotation to unit length. One too short becomes a fixed value.
    __forceinline UBOOL Normalize()
    {
        FLOAT SquareSum = X * X + Y * Y + Z * Z + W * W;
        if (SquareSum >= 0.00001f) {
            FLOAT Scale = 1.0f / appSqrt(SquareSum);
            X *= Scale;
            Y *= Scale;
            Z *= Scale;
            W *= Scale;
            return 1;
        } else {
            X = 0.0f;
            Y = 0.0f;
            Z = 0.1f;
            W = 0.0f;
            return 0;
        }
    }
};

// SlerpQuat
void SlerpQuat(const FQuat &Quat1, const FQuat &Quat2, FQuat &Result, FLOAT Slerp)
{
    FLOAT Cosom = Quat1.X * Quat2.X + Quat1.Y * Quat2.Y + Quat1.Z * Quat2.Z + Quat1.W * Quat2.W;
    if (Cosom > 0.9999999f) {
        Result = Quat1;
        return;
    }
    if (Cosom > 0.55f) {
        FLOAT Scale0 = 1.0f - Slerp;
        Result.X = Scale0 * Quat1.X + Slerp * Quat2.X;
        Result.Y = Scale0 * Quat1.Y + Slerp * Quat2.Y;
        Result.Z = Scale0 * Quat1.Z + Slerp * Quat2.Z;
        Result.W = Scale0 * Quat1.W + Slerp * Quat2.W;
    } else {
        FLOAT Omega = appAcos(Cosom);
        FLOAT SinInv = 1.0f / appSin(Omega);
        FLOAT Scale0 = appSin((1.0f - Slerp) * Omega) * SinInv;
        FLOAT Scale1 = appSin(Slerp * Omega) * SinInv;
        Result.X = Scale0 * Quat1.X + Scale1 * Quat2.X;
        Result.Y = Scale0 * Quat1.Y + Scale1 * Quat2.Y;
        Result.Z = Scale0 * Quat1.Z + Scale1 * Quat2.Z;
        Result.W = Scale0 * Quat1.W + Scale1 * Quat2.W;
    }
    Result.Normalize();
}

// Scaffolding for the link, not part of the unit.
void Driver_SlerpQuat(FQuat *Quats, FLOAT *Slerp)
{
    SlerpQuat(Quats[0], Quats[1], Quats[2], Slerp[0]);
    SlerpQuat(Quats[1], Quats[3], Quats[4], Slerp[1]);
}
