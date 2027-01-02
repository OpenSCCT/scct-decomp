// range_box.cpp -- a collision box of a soft body made from the three ranges that the script keeps
#include "../math/core_math.h"

// VIEW: part of FBox, to be joined with math/core_math.h
struct FRangeBox : public FBox {
    FRangeBox(const FRangeVector &R);
};

// FBox::FBox
//
// The box between the ends of three ranges. UESoftBody uses it where the editor moves a collision box (slot 60); the
// name of the view is invented.
FRangeBox::FRangeBox(const FRangeVector &R)
{
    *(FBox *)this = FBox(FVector(R.X.Min, R.Y.Min, R.Z.Min), FVector(R.X.Max, R.Y.Max, R.Z.Max));
}
