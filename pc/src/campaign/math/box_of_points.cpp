// box_of_points.cpp -- the box around a set of points
#include "core_math.h"

// FBox::FBox: the box around a set of points.
FBox::FBox(const FVector *Points, INT Count) : Min(0.f, 0.f, 0.f), Max(0.f, 0.f, 0.f), IsValid(0)
{
    for (INT i = 0; i < Count; i++)
        *this += Points[i];
}
