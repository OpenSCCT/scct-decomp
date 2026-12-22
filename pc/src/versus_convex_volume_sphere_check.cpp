// versus_convex_volume_sphere_check.cpp -- FConvexVolume::SphereCheck: where a sphere lies against
// the planes (Versus)
//
// Takes four planes at a time when the processor has SSE. Otherwise it tests one plane at a time.
#include "versus_convex_volume_checks.h"

// Reads four planes and turns them into one register for each component.
// FAKEMATCH: the original is another spelling of these loads. Retail keeps separate copies of the
// X and Y halves until the Z and W halves are read; the four named copies here reproduce that.
inline void LoadPlanes(const FPlane *Plane, __m128 &Xs, __m128 &Ys, __m128 &Zs, __m128 &Ws)
{
    __m128 Low, High;
    Low = _mm_loadl_pi(Low, (__m64 *)&Plane[0].X);
    Low = _mm_loadh_pi(Low, (__m64 *)&Plane[1].X);
    High = _mm_loadl_pi(High, (__m64 *)&Plane[2].X);
    High = _mm_loadh_pi(High, (__m64 *)&Plane[3].X);
    __m128 LowX = Low, HighX = High;
    __m128 LowY = Low, HighY = High;
    Low = _mm_loadl_pi(Low, (__m64 *)&Plane[0].Z);
    Low = _mm_loadh_pi(Low, (__m64 *)&Plane[1].Z);
    High = _mm_loadl_pi(High, (__m64 *)&Plane[2].Z);
    High = _mm_loadh_pi(High, (__m64 *)&Plane[3].Z);
    Xs = _mm_shuffle_ps(LowX, HighX, _MM_SHUFFLE(2, 0, 2, 0));
    Ys = _mm_shuffle_ps(LowY, HighY, _MM_SHUFFLE(3, 1, 3, 1));
    Zs = _mm_shuffle_ps(Low, High, _MM_SHUFFLE(2, 0, 2, 0));
    Ws = _mm_shuffle_ps(Low, High, _MM_SHUFFLE(3, 1, 3, 1));
}

// 0x110e00: FConvexVolume::SphereCheck
__declspec(noinline) BYTE FConvexVolume::SphereCheck(const FSphere &Sphere) const
{
    BYTE Result = CF_Inside;
    INT i;
    if (GIsSSE && NumPlanes >= 4) {
        INT Remainder = NumPlanes % 4;
        INT Count = NumPlanes - Remainder;
        __m128 X = _mm_load_ps1(&Sphere.X);
        __m128 Y = _mm_load_ps1(&Sphere.Y);
        __m128 Z = _mm_load_ps1(&Sphere.Z);
        __m128 Radius = _mm_load_ps1(&Sphere.W);
        __m128 Xs, Ys, Zs, Ws;
        for (i = 0; i < Count; i += 4) {
            LoadPlanes(&BoundingPlanes[i], Xs, Ys, Zs, Ws);
            __m128 Distance = _mm_sub_ps(
                _mm_add_ps(_mm_add_ps(_mm_mul_ps(Xs, X), _mm_mul_ps(Ys, Y)), _mm_mul_ps(Zs, Z)),
                Ws);
            if (_mm_movemask_ps(_mm_cmplt_ps(_mm_sub_ps(_mm_setzero_ps(), Radius), Distance))) {
                Result |= CF_Outside;
                if (_mm_movemask_ps(_mm_cmplt_ps(Radius, Distance))) {
                    Result &= ~CF_Inside;
                    break;
                }
            }
        }
        if (Remainder && (Result & CF_Inside)) {
            for (; i < NumPlanes; i++) {
                FLOAT Distance = BoundingPlanes[i].PlaneDot(Sphere);
                if (Distance > -Sphere.W) {
                    Result |= CF_Outside;
                    if (Distance > Sphere.W) {
                        Result &= ~CF_Inside;
                        break;
                    }
                }
            }
        }
    } else {
        for (i = 0; i < NumPlanes; i++) {
            FLOAT Distance = BoundingPlanes[i].PlaneDot(Sphere);
            if (Distance > -Sphere.W) {
                Result |= CF_Outside;
                if (Distance > Sphere.W) {
                    Result &= ~CF_Inside;
                    break;
                }
            }
        }
    }
    return Result;
}

// Scaffolding for the link, not part of the unit.
INT Driver_convex_volume_sphere_check(const FConvexVolume *Volume, const FSphere *Sphere)
{
    return Volume->SphereCheck(Sphere[0]) + Volume[1].SphereCheck(Sphere[2]);
}
