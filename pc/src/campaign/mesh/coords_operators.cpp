// coords_operators.cpp -- coordinate systems that are moved, scaled and added up while bones are blended
#include "../math/core_math.h"

// VIEW: part of FVector, to be joined with math/core_math.h
struct FTurnedVector : public FVector {
    FVector TurnBy(const FCoords &Coords) const;
};

// VIEW: part of FCoords, to be joined with math/core_math.h
struct FBlendedCoords : public FCoords {
    FBlendedCoords &operator*=(FLOAT Scale);
    FBlendedCoords operator*(FLOAT Scale) const;
    FBlendedCoords &operator+=(const FBlendedCoords &Other);
};

// The copies of the inline operators of FCoords that stand on their own in retail.
extern FCoords &(FCoords::*const GCoordsMinusPoint)(const FVector &) = &FCoords::operator*=;
extern FCoords (FCoords::*const GCoordsLessPoint)(const FVector &) const = &FCoords::operator*;
extern FCoords (FCoords::*const GCoordsTimesScale)(const FScale &) const = &FCoords::operator*;

// FTurnedVector::TurnBy: the direction seen from a coordinate system. The name is invented.
FVector FTurnedVector::TurnBy(const FCoords &Coords) const
{
    return FVector(*this | Coords.XAxis, *this | Coords.YAxis, *this | Coords.ZAxis);
}

__forceinline FBlendedCoords &FBlendedCoords::operator*=(FLOAT Scale)
{
    XAxis *= Scale;
    YAxis *= Scale;
    ZAxis *= Scale;
    Origin *= Scale;
    return *this;
}

// FBlendedCoords::operator*: the axes and the origin, each times the weight of a bone. The name of the struct is invented.
FBlendedCoords FBlendedCoords::operator*(FLOAT Scale) const
{
    return FBlendedCoords(*this) *= Scale;
}

// FBlendedCoords::operator+=: adds the axes and the origin of another system. The name of the struct is invented.
FBlendedCoords &FBlendedCoords::operator+=(const FBlendedCoords &Other)
{
    XAxis.X += Other.XAxis.X;
    XAxis.Y += Other.XAxis.Y;
    XAxis.Z += Other.XAxis.Z;
    YAxis += Other.YAxis;
    ZAxis += Other.ZAxis;
    Origin.X += Other.Origin.X;
    Origin.Y += Other.Origin.Y;
    Origin.Z += Other.Origin.Z;
    return *this;
}
