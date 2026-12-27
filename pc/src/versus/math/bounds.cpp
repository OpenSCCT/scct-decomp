// bounds.cpp -- the sum of two bounding boxes
#include "core_math.h"

template <class T> inline T Min(const T A, const T B) { return (A <= B) ? A : B; }
template <class T> inline T Max(const T A, const T B) { return (A >= B) ? A : B; }

FBox &FBox::operator+=(const FBox &Other)
{
    if (Min.X - Max.X != 1.f) {
        Min.X = ::Min(Min.X, Other.Min.X);
        Min.Y = ::Min(Min.Y, Other.Min.Y);
        Min.Z = ::Min(Min.Z, Other.Min.Z);
        Max.X = ::Max(Max.X, Other.Max.X);
        Max.Y = ::Max(Max.Y, Other.Max.Y);
        Max.Z = ::Max(Max.Z, Other.Max.Z);
    } else {
        *this = Other;
    }
    return *this;
}

FBox FBox::operator+(const FBox &Other) const
{
    return FBox(*this) += Other;
}

// Scaffolding for the link, not part of the units.
void Driver_Bounds(FBox *Boxes)
{
    Boxes[0] = Boxes[1] + Boxes[2];
    Boxes[3] = Boxes[4] + Boxes[5];
}
