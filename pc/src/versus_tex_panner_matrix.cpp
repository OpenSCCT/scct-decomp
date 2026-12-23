// versus_tex_panner_matrix.cpp -- UTexPanner's texture matrix

#define VERSUS_MATRIX_PLANES_CALLED   // retail calls the copy out of line
#include "versus_build.h"
#include "unreal_types.h"
#include "versus_core_math.h"

extern "C" __declspec(dllimport) double floor(double);

inline INT appTrunc(FLOAT F) { return (INT)F; }
inline INT appFloor(FLOAT F) { return appTrunc((FLOAT)floor(F)); }

// The constructor at 0x4fbc0, copied so LTCG gives it its retail convention.
__declspec(noinline) FMatrix::FMatrix(const FPlane &InX, const FPlane &InY, const FPlane &InZ,
                                      const FPlane &InW)
{
    M[0][0] = InX.X;
    M[0][1] = InX.Y;
    M[0][2] = InX.Z;
    M[0][3] = InX.W;
    M[1][0] = InY.X;
    M[1][1] = InY.Y;
    M[1][2] = InY.Z;
    M[1][3] = InY.W;
    M[2][0] = InZ.X;
    M[2][1] = InZ.Y;
    M[2][2] = InZ.Z;
    M[2][3] = InZ.W;
    M[3][0] = InW.X;
    M[3][1] = InW.Y;
    M[3][2] = InW.Z;
    M[3][3] = InW.W;
}

// The coordinate system passed to FCoords::operator/ lives at 0x10ccac00,
// the start of GMath in this build.

class UMaterial
{
public:
    // Slots 0-25 are not needed here.
    virtual void VSlot00(); virtual void VSlot01(); virtual void VSlot02(); virtual void VSlot03();
    virtual void VSlot04(); virtual void VSlot05(); virtual void VSlot06(); virtual void VSlot07();
    virtual void VSlot08(); virtual void VSlot09(); virtual void VSlot10(); virtual void VSlot11();
    virtual void VSlot12(); virtual void VSlot13(); virtual void VSlot14(); virtual void VSlot15();
    virtual void VSlot16(); virtual void VSlot17(); virtual void VSlot18(); virtual void VSlot19();
    virtual void VSlot20(); virtual void VSlot21(); virtual void VSlot22(); virtual void VSlot23();
    virtual void VSlot24(); virtual void VSlot25();
    virtual INT MaterialUSize();   // slot 26 (+0x68)
    virtual INT MaterialVSize();   // slot 27 (+0x6c)
    BYTE unk_4[0x54];
};

class UTexModifier : public UMaterial
{
public:
    virtual FMatrix *GetMatrix(FLOAT TimeSeconds);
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
