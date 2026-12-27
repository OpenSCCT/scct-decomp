// Work item 0090: two AVolume virtuals (vtable slots 40 and 41, shared by
// ABlockingVolume and ASDamageVolume) that build a coordinate system from the
// actor's Location (0x80), -PrePivot (0xbc) and Rotation (0xe0).
// LTCG unit. Names: the UE2 method names are not recovered, so the methods
// are named after their RVAs; field names follow UE2 AActor (Location,
// PrePivot, Rotation) by layout.

#include "../build.h"
#include "../../unreal_types.h"
#include "../math/core_math.h"
#include "volume.h"

// RVA 0xac630
FCoords ABrush::ToLocal() const
{
    return GMath.UnitCoords / -PrePivot * Rotation / Location;
}

// RVA 0xac6a0
FCoords ABrush::ToWorld() const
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
#pragma inline_depth(0)
void Keep_ToWorld(const ABrush *Object)
{
    Object->ABrush::ToWorld();
}
#pragma inline_depth()

#pragma inline_depth(0)
void Keep_ToLocal(const ABrush *Object)
{
    Object->ABrush::ToLocal();
}
#pragma inline_depth()

void Driver_ac630()
{
    Escape(&GMath);
    EscapeMember((FCoords (FCoords::*)(const FRotator &) const)&FCoords::operator*);
    Escape((void *)&Keep_ToLocal);
    EscapeMember(&ABrush::ToLocal);
    Escape((void *)&Keep_ToWorld);
    EscapeMember(&ABrush::ToWorld);
}
