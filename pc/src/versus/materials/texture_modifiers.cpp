// Work item 0347: Versus RVA 0x97eb0-0x981e6.
// UTexPanner::GetMatrix, UTexFriendlyPanner::GetMatrix and
// UTexScaler::GetMatrix (vtable slot 35 of each class). The unit was compiled
// with /GL and linked with /LTCG: the FMatrix constructor uses the LTCG
// register convention (this in EAX, InZ in EDX, InW in ECX, InX/InY pushed).
#include "../build.h"
#include "../../unreal_types.h"
#include "../math/core_math.h"
#include "material.h"


extern "C" __declspec(dllimport) double floor(double);

inline INT appTrunc(FLOAT F) { return (INT)F; }
inline INT appFloor(FLOAT F) { return appTrunc((FLOAT)floor(F)); }


// The coordinate system passed to FCoords::operator/ lives at 0x10ccac00,
// the start of GMath in this build.

class UTexModifier : public UMaterial
{
public:
    virtual FMatrix *GetMatrix(FLOAT TimeSeconds);
    BYTE unk_4c[0x58 - 0x4c];
};

// UTexPanner: PanDirection +0x58, PanRate +0x64, M +0x68.
class UTexPanner : public UTexModifier
{
public:
    FRotator PanDirection;
    FLOAT PanRate;
    FMatrix M;
    virtual FMatrix *GetMatrix(FLOAT TimeSeconds);
};

// RVA 0x97eb0. Near miss: the instruction stream matches, but VC7.0 gives the
// FCoords temporary its own 0x30-byte slot (frame 0xbc) where retail shares it
// with the plane and matrix temporaries (frame 0x8c), so stack offsets differ.
FMatrix *UTexPanner::GetMatrix(FLOAT TimeSeconds)
{
    FVector D = PanDirection.Vector();
    FLOAT Rate = TimeSeconds * PanRate;
    FLOAT du = D.X * Rate;
    FLOAT dv = D.Y * Rate;
    du -= appFloor(du);
    dv -= appFloor(dv);
    M = FMatrix(
        FPlane(1, 0, 0, 0),
        FPlane(0, 1, 0, 0),
        FPlane(du, dv, 1, 0),
        FPlane(0, 0, 0, 1));
    return &M;
}

// UTexFriendlyPanner (SCCT class): field names are neutral guesses.
// Scale U +0x58, scale V +0x5c, pan U +0x60, pan V +0x64, rate +0x68, M +0x6c.
class UTexFriendlyPanner : public UTexModifier
{
public:
    FLOAT UScale, VScale;
    FLOAT UPan, VPan;
    FLOAT PanRate;
    FMatrix M;
    virtual FMatrix *GetMatrix(FLOAT TimeSeconds);
};

// RVA 0x97fe0
FMatrix *UTexFriendlyPanner::GetMatrix(FLOAT TimeSeconds)
{
    FLOAT T = TimeSeconds * PanRate;
    FLOAT du = T * UPan;
    FLOAT dv = T * VPan;
    du -= appFloor(du);
    dv -= appFloor(dv);
    M = FMatrix(
        FPlane(UScale, 0, 0, 0),
        FPlane(0, VScale, 0, 0),
        FPlane(du, dv, 1, 0),
        FPlane(0, 0, 0, 1));
    return &M;
}

// UTexScaler: M +0x58, UScale +0x98, VScale +0x9c, UOffset +0xa0, VOffset +0xa4.
class UTexScaler : public UTexModifier
{
public:
    FMatrix M;
    FLOAT UScale, VScale, UOffset, VOffset;
    virtual FMatrix *GetMatrix(FLOAT TimeSeconds);
};

// RVA 0x980f0
FMatrix *UTexScaler::GetMatrix(FLOAT TimeSeconds)
{
    M = FMatrix(
        FPlane(1.f / UScale, 0, 0, 0),
        FPlane(0, 1.f / VScale, 0, 0),
        FPlane(UOffset / MaterialUSize(), VOffset / MaterialVSize(), 1, 0),
        FPlane(0, 0, 0, 1));
    return &M;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_97eb0(UTexPanner *P, FLOAT T) { Escape(&GMath); P->UTexPanner::GetMatrix(T); }
void Driver_97fe0(UTexFriendlyPanner *P, FLOAT T) { P->UTexFriendlyPanner::GetMatrix(T); }
void Driver_980f0(UTexScaler *P, FLOAT T) { P->UTexScaler::GetMatrix(T); }
