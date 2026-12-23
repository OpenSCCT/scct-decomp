// versus_actor_frames.cpp -- AActor::ToLocal and AActor::ToWorld
//
// The two functions sit in the actor's virtual table, so they keep the plain calling convention.
#include "versus_build.h"
#include "unreal_types.h"
#include "versus_core_math.h"

// Engine.Actor; only the members the two frames read are named.
class AActor {
public:
    BYTE unk_0[0x80];
    FVector Location;
    BYTE unk_8c[0xe0 - 0x8c];
    FRotator Rotation;

    FCoords ToLocal() const;
    FCoords ToWorld() const;
};

// AActor::ToLocal
FCoords AActor::ToLocal() const
{
    return GMath.UnitCoords / Rotation / Location;
}

// AActor::ToWorld
FCoords AActor::ToWorld() const
{
    return GMath.UnitCoords * Location * Rotation;
}

// Scaffolding for the link, not part of the unit: bodies that give the callees their conventions.
void TurnFrame(FCoords *Coords, FLOAT Sin, FLOAT Cos, INT Axis);
void SinCos(INT Angle, FLOAT *Sin, FLOAT *Cos);

__declspec(noinline) FCoords &FCoords::operator*=(const FRotator &Rot)
{
    FLOAT Sin, Cos;
    SinCos(Rot.Yaw, &Sin, &Cos);
    TurnFrame(this, Sin, Cos, 2);
    SinCos(Rot.Pitch, &Sin, &Cos);
    TurnFrame(this, Sin, Cos, 1);
    SinCos(Rot.Roll, &Sin, &Cos);
    TurnFrame(this, Sin, Cos, 0);
    return *this;
}

__declspec(noinline) FCoords FCoords::operator*(const FRotator &Rot) const
{
    return FCoords(*this) *= Rot;
}

inline FCoords FCoords::operator*(const FVector &Point) const
{
    return FCoords(*this) *= Point;
}

inline FCoords FCoords::operator/(const FVector &Point) const
{
    return FCoords(*this) /= Point;
}

void Escape(void *);
template<class T> void EscapeMember(T Member) { Escape(*(void **)&Member); }
void Driver_Frames()
{
    Escape(&GMath);
    EscapeMember((FCoords (FCoords::*)(const FRotator &) const)&FCoords::operator/);
    EscapeMember(&AActor::ToLocal);
    EscapeMember(&AActor::ToWorld);
}
