// collision_hash_order.cpp -- what the collision hash needs beside itself: a grown box and the order of the actors
#include "../actor/actor.h"
#include "../level/level.h"

// VIEW: part of FBox, to be joined with math/core_math.h
struct FGrownBox : public FBox {
    FGrownBox operator+(const FVector &Point) const;            // 0x1e2bd0
};

// FGrownBox::operator+: the box that holds a point as well. The name of the class is invented.
FGrownBox FGrownBox::operator+(const FVector &Point) const
{
    FGrownBox Result = *this;
    Result += Point;
    return Result;
}

// VIEW: part of ULevel, to be joined with level/level.h
class ULevelActorNumbers : public ULevel {
public:
    INT GetActorNumber(AActor *Actor);                          // 0x194a80
};

// CompareActors: orders actors by their places and then by their numbers in the level. The name is invented.
int CompareActors(const void *A, const void *B)
{
    AActor *First = *(AActor **)A;
    AActor *Second = *(AActor **)B;
    if (First->Location.X > Second->Location.X)
        return 1;
    if (First->Location.X < Second->Location.X)
        return -1;
    if (First->Location.Y > Second->Location.Y)
        return 1;
    if (First->Location.Y < Second->Location.Y)
        return -1;
    if (First->Location.Z > Second->Location.Z)
        return 1;
    if (First->Location.Z < Second->Location.Z)
        return -1;
    INT FirstNumber = ((ULevelActorNumbers *)First->XLevel)->GetActorNumber(First);
    INT SecondNumber = ((ULevelActorNumbers *)Second->XLevel)->GetActorNumber(Second);
    return FirstNumber > SecondNumber ? 1 : FirstNumber < SecondNumber ? -1 : 0;
}
