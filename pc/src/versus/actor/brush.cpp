// Work item 0090: two AVolume virtuals (vtable slots 40 and 41, shared by
// ABlockingVolume and ASDamageVolume) that build a coordinate system from the
// actor's Location (0x80), -PrePivot (0xbc) and Rotation (0xe0).
// LTCG unit. Names: the UE2 method names are not recovered, so the methods
// are named after their RVAs; field names follow UE2 AActor (Location,
// PrePivot, Rotation) by layout.

#include "../build.h"
#include "../../unreal_types.h"
#include "../math/core_math.h"

class AVolume
{
public:
    BYTE     unk_0[0x80];
    FVector  Location;                  // 0x80
    BYTE     unk_8c[0xbc - 0x8c];
    FVector  PrePivot;                  // 0xbc
    BYTE     unk_c8[0xe0 - 0xc8];
    FRotator Rotation;                  // 0xe0

    FCoords Coords_ac630() const;       // vtable slot 40
    FCoords Coords_ac6a0() const;       // vtable slot 41
};

// RVA 0xac630
FCoords AVolume::Coords_ac630() const
{
    return GMath.UnitCoords / -PrePivot * Rotation / Location;
}

// RVA 0xac6a0
FCoords AVolume::Coords_ac6a0() const
{
    return GMath.UnitCoords * Location / Rotation * -PrePivot;
}

// ---------------------------------------------------------------------------
// Scaffolding for the link, not part of the unit: stand-in bodies for the
// retail callees so the linker gives them retail's register conventions,
// and drivers calling the functions the way retail callers do.

struct FUnnamedSinCos { void SinCos(INT Angle, FLOAT *C, FLOAT *S); };
extern FUnnamedSinCos GUnnamedSinCos;
void UnnamedTransform(FCoords *C, FLOAT A, FLOAT B, INT Axis);

__declspec(noinline) FCoords &FCoords::operator/=(const FRotator &R)
{
    FLOAT S, C;
    GUnnamedSinCos.SinCos(R.Yaw, &C, &S);
    UnnamedTransform(this, C, S, 2);
    GUnnamedSinCos.SinCos(R.Pitch, &C, &S);
    UnnamedTransform(this, C, S, 1);
    GUnnamedSinCos.SinCos(R.Roll, &C, &S);
    UnnamedTransform(this, C, S, 0);
    return *this;
}
__declspec(noinline) FCoords FCoords::operator/(const FRotator &R) const { return FCoords(*this) /= R; }
inline FCoords FCoords::operator*(const FVector &Point) const { return FCoords(*this) *= Point; }
inline FCoords FCoords::operator/(const FVector &Point) const { return FCoords(*this) /= Point; }

void Escape(void *);
template <class T> void EscapeMember(T M) { Escape(*(void **)&M); }
void Driver_ac630()
{
    Escape(&GMath);
    EscapeMember((FCoords (FCoords::*)(const FRotator &) const)&FCoords::operator*);
    EscapeMember(&AVolume::Coords_ac630);
    EscapeMember(&AVolume::Coords_ac6a0);
}
