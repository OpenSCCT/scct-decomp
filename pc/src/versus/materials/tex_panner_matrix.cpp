// tex_panner_matrix.cpp -- UTexPanner's texture matrix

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

// UTexPanner::GetMatrix: the panned distance, kept between 0 and 1 on each axis.
FMatrix *UTexPanner::GetMatrix(FLOAT TimeSeconds)
{
    FVector D = PanDirection.Vector();
    FLOAT Rate = TimeSeconds * PanRate;
    FLOAT du = D.X * Rate;
    FLOAT dv = D.Y * Rate;
    du -= appFloor(du);
    dv -= appFloor(dv);
    M = FMatrix(FPlane(1, 0, 0, 0), FPlane(0, 1, 0, 0), FPlane(du, dv, 1, 0), FPlane(0, 0, 0, 1));
    return &M;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_GetMatrix(UTexPanner *P, FLOAT T) { Escape(&GMath); P->UTexPanner::GetMatrix(T); }
