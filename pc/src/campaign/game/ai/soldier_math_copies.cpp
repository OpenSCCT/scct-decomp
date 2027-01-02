// soldier_math_copies.cpp -- small math functions whose only copies stand in the object of ABaseSoldier
#include "../../math/core_math.h"

// VIEW: part of FVector, to be joined with math/core_math.h
struct FVectorCopies : public FVector {
    explicit FVectorCopies(FLOAT InF);
    FVectorCopies &operator-=(const FVector &V);
    FVectorCopies &operator/=(FLOAT Scale);
};

// VIEW: part of FPlane, to be joined with math/core_math.h
struct FPlaneCopies : public FVector {
    FLOAT W;

    FPlaneCopies(FVector A, FVector B, FVector C);
    FPlaneCopies &operator=(const FPlaneCopies &P);
};

// FMatrix::TransformNormal (0x442c0): retail's own copy of the inline function of core_math.h, a direction turned by a
// matrix.
extern FPlane (FMatrix::*const GTransformNormal)(const FVector &) const = &FMatrix::TransformNormal;

// FVector::FVector (0x43230): the same number for all three axes. The name follows from what it does.
FVectorCopies::FVectorCopies(FLOAT InF)
{
    X = InF;
    Y = InF;
    Z = InF;
}

// FVector::operator-= (0x43250): takes another vector away. The name follows from what it does.
FVectorCopies &FVectorCopies::operator-=(const FVector &V)
{
    X -= V.X;
    Y -= V.Y;
    Z -= V.Z;
    return *this;
}

// FVector::operator/= (0x43280): divides the vector by a number. The name follows from what it does.
FVectorCopies &FVectorCopies::operator/=(FLOAT Scale)
{
    FLOAT RScale = 1.0f / Scale;
    X *= RScale;
    Y *= RScale;
    Z *= RScale;
    return *this;
}

// FPlane::operator= (0x432c0): copies the normal and the distance. The name follows from what it does.
FPlaneCopies &FPlaneCopies::operator=(const FPlaneCopies &P)
{
    (FVector &)*this = (const FVector &)P;
    W = P.W;
    return *this;
}

// FPlane::FPlane (0x43330): the plane through three points. The name follows from what it does.
FPlaneCopies::FPlaneCopies(FVector A, FVector B, FVector C)
    : FVector(((B - A) ^ (C - A)).SafeNormal()), W(A | ((B - A) ^ (C - A)).SafeNormal())
{
}
