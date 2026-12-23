// model_line_check_clip.cpp -- UModel: clipping a line to the nodes of the BSP

#include "../build.h"
#include "../../unreal_types.h"
#include "../math/core_math.h"

// FBoxPushOut
inline FLOAT FBoxPushOut(const FVector &Normal, const FVector &Size)
{
    FLOAT X = Normal.X * Size.X;
    FLOAT Y = Normal.Y * Size.Y;
    FLOAT Z = Normal.Z * Size.Z;
    *(DWORD *)&X &= 0x7FFFFFFF;
    *(DWORD *)&Y &= 0x7FFFFFFF;
    *(DWORD *)&Z &= 0x7FFFFFFF;
    return X + Y + Z;
}

struct FModelLineHullCheck {
    BYTE unk_0[0x4c];
    FVector Extent;         // 0x4c
    BYTE unk_58[0x8];
    FVector HitNormal;      // 0x60
    BYTE unk_6c[0x18];
    FLOAT T0;               // 0x84
    FLOAT T1;               // 0x88
    BYTE unk_8c[0x544];
    FVector End;            // 0x5d0
    FVector Start;          // 0x5dc
    BYTE unk_5e8[0x8];
    INT HitItem;            // 0x5f0

    UBOOL ClipPlane(const FPlane &Plane, INT Item);
};

// FModelLineHullCheck::ClipPlane
UBOOL FModelLineHullCheck::ClipPlane(const FPlane &Plane, INT Item)
{
    FLOAT PushOut = FBoxPushOut(Plane, Extent);
    FLOAT StartDist = Plane.PlaneDot(Start);
    FLOAT EndDist = Plane.PlaneDot(End);
    FLOAT Diff = StartDist - EndDist;

    INT Side = 0;
    if (Diff < -0.001f) {
        Side = -1;
    } else if (Diff > 0.001f) {
        Side = 1;
    } else {
        if (StartDist > PushOut && EndDist > PushOut)
            return 0;
    }

    if (Side != 0) {
        FLOAT Num = StartDist - PushOut;
        if (StartDist > EndDist && Num >= -PushOut && Num < 0.0f) {
            Num = 0.0f;
        }

        FLOAT Time = Num / Diff;
        if (Side == -1) {
            if (Time < T1) {
                T1 = Time;
            }
        } else {
            if (Time > T0) {
                T0 = Time;
                HitNormal = Plane;
                HitItem = Item;
            }
        }
    }

    if (T0 < T1)
        return 1;
    return 0;
}

// Scaffolding for the link, not part of the unit.
UBOOL Driver_142480(FModelLineHullCheck *Check, const FPlane *Planes, INT Count, INT Item)
{
    for (INT i = 0; i < Count; i++) {
        if (!Check->ClipPlane(Planes[i], Item))
            return 0;
    }
    if (!Check->ClipPlane(Planes[0], -1))
        return 0;
    return 1;
}
