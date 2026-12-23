// UPrimitive::PointCheck (retail 0x10f150): cylinder point check against the
// owner's collision cylinder. Slot 22 of the UPrimitive vtable.
#define VERSUS_SCALE_VECTOR_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_SUBTRACT_CALLED   // retail calls the copy out of line
#include "versus_build.h"
#include "unreal_types.h"
#include "versus_core_math.h"


template <class T> inline T Square(const T A) { return A * A; }

class AActor
{
public:
    char unk_0[0x80];
    FVector Location;               // 0x80
    char unk_8c[0x268 - 0x8C];
    FLOAT CollisionRadius;          // 0x268
    FLOAT CollisionHeight;          // 0x26c
};

struct FCheckResult
{
    FCheckResult *Next;             // 0x00
    AActor *Actor;                  // 0x04
    FVector Location;               // 0x08
    FVector Normal;                 // 0x14
};

class UPrimitive
{
public:
    virtual UBOOL PointCheck(FCheckResult &Result, AActor *Owner, const FVector &Point, const FVector &Extent, DWORD ExtraNodeFlags);
};

UBOOL UPrimitive::PointCheck(FCheckResult &Result, AActor *Owner, const FVector &Point, const FVector &Extent, DWORD ExtraNodeFlags)
{
    if (Owner
        && Square(Owner->Location.Z - Point.Z) < Square(Owner->CollisionHeight + Extent.Z)
        && Square(Owner->Location.X - Point.X) + Square(Owner->Location.Y - Point.Y) < Square(Owner->CollisionRadius + Extent.X))
    {
        Result.Actor = Owner;
        const FVector &Location = Owner->Location;
        Result.Normal = FVector(Point.X - Location.X, Point.Y - Location.Y, Point.Z - Location.Z).SafeNormal();
        if (Result.Normal.Z < -0.5)
            Result.Location = FVector(Point.X, Point.Y, Owner->Location.Z - Extent.Z);
        else if (Result.Normal.Z > 0.5)
            Result.Location = FVector(Point.X, Point.Y, Owner->Location.Z - Extent.Z);
        else
            Result.Location = (Location - Extent.X * (Result.Normal * FVector(1, 1, 0)).SafeNormal()) + FVector(0, 0, Point.Z);
        return 0;
    }
    return 1;
}

// Scaffolding for the link, not part of the unit: retail reaches PointCheck
// through the vtable, so call it virtually.
inline void *operator new(unsigned int, void *Mem) { return Mem; }
void Escape(void *);
void Driver_10f150(void *Mem, FCheckResult *R, AActor *A, FVector *L, FVector *E)
{
    UPrimitive *P = new (Mem) UPrimitive;
    Escape(P);
    P->PointCheck(*R, A, *L, *E, 0);
}

// FVector::SafeNormal (retail 0x50d30), reproduced here only so the link
// sees its definition and gives it the same register convention as retail.
extern "C" double sqrt(double);
#pragma intrinsic(sqrt)
__declspec(noinline) FVector FVector::SafeNormal() const
{
    FLOAT SquareSum = X * X + Y * Y + Z * Z;
    if (SquareSum < 1.e-8f)
        return FVector(0.f, 0.f, 0.f);
    FLOAT Scale = 1.f / (FLOAT)sqrt(SquareSum);
    return FVector(X * Scale, Y * Scale, Z * Scale);
}
