// convex_volume_checks.cpp -- where a box lies against the planes of a convex volume
//
// BoxCheck takes four planes at a time when the processor has SSE. Otherwise it tests one plane at
// a time.

#include "../build.h"
#include "convex_volume_checks.h"
#include "../core/core_globals.h"
#include "../../unreal_types.h"
#include "core_math.h"

class UConvexVolume {
public:
    virtual FBox GetRenderBoundingBox(const class AActor *Owner);

    BYTE unk_4[0x68 - 0x4];
    FBox VolumeBox;
};

// UConvexVolume::GetRenderBoundingBox
FBox UConvexVolume::GetRenderBoundingBox(const AActor *Owner)
{
    return VolumeBox;
}

extern "C" double __cdecl fabs(double);
#pragma intrinsic(fabs)

inline FLOAT Abs(FLOAT Value) { return (FLOAT)fabs(Value); }

// Reads four planes and turns them into one register for each component.
inline void LoadPlanes(const FPlane *Plane, __m128 &Xs, __m128 &Ys, __m128 &Zs, __m128 &Ws)
{
    __m128 Low, High;
    Low = _mm_loadl_pi(Low, (__m64 *)&Plane[0].X);
    Low = _mm_loadh_pi(Low, (__m64 *)&Plane[1].X);
    High = _mm_loadl_pi(High, (__m64 *)&Plane[2].X);
    High = _mm_loadh_pi(High, (__m64 *)&Plane[3].X);
    Xs = _mm_shuffle_ps(Low, High, _MM_SHUFFLE(2, 0, 2, 0));
    Ys = _mm_shuffle_ps(Low, High, _MM_SHUFFLE(3, 1, 3, 1));
    Low = _mm_loadl_pi(Low, (__m64 *)&Plane[0].Z);
    Low = _mm_loadh_pi(Low, (__m64 *)&Plane[1].Z);
    High = _mm_loadl_pi(High, (__m64 *)&Plane[2].Z);
    High = _mm_loadh_pi(High, (__m64 *)&Plane[3].Z);
    Zs = _mm_shuffle_ps(Low, High, _MM_SHUFFLE(2, 0, 2, 0));
    Ws = _mm_shuffle_ps(Low, High, _MM_SHUFFLE(3, 1, 3, 1));
}

// FConvexVolume::BoxCheck
__declspec(noinline) BYTE FConvexVolume::BoxCheck(const FVector &Origin, const FVector &Extent) const
{
    BYTE Result = CF_Inside;
    INT i;
    if (GIsSSE && NumPlanes >= 4) {
        __m128 Mask = _mm_load_ps((const FLOAT *)GAbsMask);
        __m128 OX = _mm_load_ps1(&Origin.X);
        __m128 OY = _mm_load_ps1(&Origin.Y);
        __m128 OZ = _mm_load_ps1(&Origin.Z);
        __m128 EX = _mm_load_ps1(&Extent.X);
        __m128 EY = _mm_load_ps1(&Extent.Y);
        __m128 EZ = _mm_load_ps1(&Extent.Z);
        __m128 Xs, Ys, Zs, Ws;
        INT Remainder = NumPlanes % 4;
        INT Count = NumPlanes - Remainder;
        for (i = 0; i < Count; i += 4) {
            LoadPlanes(&BoundingPlanes[i], Xs, Ys, Zs, Ws);
            __m128 Distance = _mm_sub_ps(
                _mm_add_ps(_mm_add_ps(_mm_mul_ps(Xs, OX), _mm_mul_ps(Ys, OY)), _mm_mul_ps(Zs, OZ)),
                Ws);
            __m128 PushOut = _mm_add_ps(_mm_add_ps(_mm_and_ps(Mask, _mm_mul_ps(Xs, EX)),
                                                   _mm_and_ps(Mask, _mm_mul_ps(Ys, EY))),
                                        _mm_and_ps(Mask, _mm_mul_ps(Zs, EZ)));
            if (_mm_movemask_ps(_mm_cmplt_ps(_mm_sub_ps(_mm_setzero_ps(), PushOut), Distance))) {
                Result |= CF_Outside;
                if (_mm_movemask_ps(_mm_cmplt_ps(PushOut, Distance))) {
                    Result &= ~CF_Inside;
                    break;
                }
            }
        }
        if (Remainder && (Result & CF_Inside)) {
            for (; i < NumPlanes; i++) {
                FLOAT Distance = BoundingPlanes[i].PlaneDot(Origin);
                FLOAT PushOut = fabs(Extent.X * BoundingPlanes[i].X) +
                                fabs(Extent.Y * BoundingPlanes[i].Y) +
                                fabs(Extent.Z * BoundingPlanes[i].Z);
                if (Distance > -PushOut) {
                    Result |= CF_Outside;
                    if (Distance > PushOut) {
                        Result &= ~CF_Inside;
                        break;
                    }
                }
            }
        }
    } else {
        for (i = 0; i < NumPlanes; i++) {
            FLOAT Distance = BoundingPlanes[i].PlaneDot(Origin);
            FLOAT PushOut = Abs(Extent.X * BoundingPlanes[i].X) +
                            Abs(Extent.Y * BoundingPlanes[i].Y) +
                            Abs(Extent.Z * BoundingPlanes[i].Z);
            if (Distance > -PushOut) {
                Result |= CF_Outside;
                if (Distance > PushOut) {
                    Result &= ~CF_Inside;
                    break;
                }
            }
        }
    }
    return Result;
}

// Scaffolding for the link, not part of the units.
INT Driver_convex_volume_box_check(const FConvexVolume *Volume, const FVector *Boxes)
{
    return Volume->BoxCheck(Boxes[0], Boxes[1]) + Volume[1].BoxCheck(Boxes[2], Boxes[3]);
}
