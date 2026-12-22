// versus_actor_frames.cpp -- AActor::ToLocal and AActor::ToWorld
//
// The two functions sit in the actor's virtual table, so they keep the plain calling convention.
#include "versus_build.h"
#include "unreal_types.h"

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector &operator+=(const FVector &V)
    {
        X += V.X;
        Y += V.Y;
        Z += V.Z;
        return *this;
    }
    FVector &operator-=(const FVector &V)
    {
        X -= V.X;
        Y -= V.Y;
        Z -= V.Z;
        return *this;
    }
};

struct FRotator {
    INT Pitch, Yaw, Roll;
};

struct FCoords {
    FVector Origin;
    FVector XAxis;
    FVector YAxis;
    FVector ZAxis;

    FCoords() {}
    FCoords(const FCoords &C) : Origin(C.Origin), XAxis(C.XAxis), YAxis(C.YAxis), ZAxis(C.ZAxis) {}
    FCoords &operator*=(const FVector &Point)
    {
        Origin -= Point;
        return *this;
    }
    FCoords &operator/=(const FVector &Point)
    {
        Origin += Point;
        return *this;
    }
    FCoords &operator*=(const FRotator &Rot);
    FCoords operator*(const FVector &Point) const;
    FCoords operator/(const FVector &Point) const;
    FCoords operator*(const FRotator &Rot) const;
    FCoords operator/(const FRotator &Rot) const;
};

struct FGlobalMath {
    FCoords UnitCoords;
};
extern FGlobalMath GMath;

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
