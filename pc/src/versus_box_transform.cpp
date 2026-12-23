// versus_box_transform.cpp -- FBox::TransformBy, the box around a box moved by a matrix
#include "versus_build.h"
#include "unreal_types.h"
#include "versus_core_math.h"

template <class T> inline T Min(const T A, const T B) { return A <= B ? A : B; }
template <class T> inline T Max(const T A, const T B) { return A >= B ? A : B; }

// FBox::operator+= (0x4f820), defined here so that the link gives it the convention of the
// executable. It is compared on its own elsewhere.
__declspec(noinline) FBox &FBox::operator+=(const FVector &Other)
{
    if (IsValid()) {
        Min.X = ::Min(Min.X, Other.X);
        Min.Y = ::Min(Min.Y, Other.Y);
        Min.Z = ::Min(Min.Z, Other.Z);
        Max.X = ::Max(Max.X, Other.X);
        Max.Y = ::Max(Max.Y, Other.Y);
        Max.Z = ::Max(Max.Z, Other.Z);
    } else {
        Max = Other;
        Min = Max;
    }
    return *this;
}

// FBox::TransformBy
__declspec(noinline) FBox FBox::TransformBy(const FMatrix &M) const
{
    FBox NewBox(0);
    for (INT i = 0; i < 2; i++)
        for (INT j = 0; j < 2; j++)
            for (INT k = 0; k < 2; k++)
                NewBox += M.TransformFVector(
                    FVector(GetExtrema(i).X, GetExtrema(j).Y, GetExtrema(k).Z));
    return NewBox;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_TransformBy(const FBox *Box, const FMatrix *M)
{
    FBox Moved = Box->TransformBy(*M);
    Escape(&Moved);
    FBox Other = Moved.TransformBy(M[1]);
    Escape(&Other);
}
