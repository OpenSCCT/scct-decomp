// versus_view_frustum_link.cpp -- link context for versus_view_frustum.cpp: the math functions it
// calls, with bodies that give them the retail register conventions
#include "versus_view_frustum.h"

template <class T> inline T Min(const T A, const T B) { return (A <= B) ? A : B; }
template <class T> inline T Max(const T A, const T B) { return (A >= B) ? A : B; }

inline FLOAT FDistSquared(const FVector &A, const FVector &B) { return (A - B).SizeSquared(); }

#pragma auto_inline(off)
// FBox::operator+=
FBox &FBox::operator+=(const FVector &Other)
{
    if (Min.X - Max.X != 1.f)
    {
        Min.X = ::Min(Min.X, Other.X); Min.Y = ::Min(Min.Y, Other.Y); Min.Z = ::Min(Min.Z, Other.Z);
        Max.X = ::Max(Max.X, Other.X); Max.Y = ::Max(Max.Y, Other.Y); Max.Z = ::Max(Max.Z, Other.Z);
    }
    else
    {
        Max = Other;
        Min = Max;
    }
    return *this;
}

// FBox::FBox
FBox::FBox(const FVector *Points, INT Count)
    : Min(GMath_UnitX), Max(GMath_Zero)
{
    for (INT i = 0; i < Count; i++)
        *this += Points[i];
}

// FSphere::FSphere
FSphere::FSphere(const FVector *Pts, INT Count)
    : FPlane(0, 0, 0, 0)
{
    if (Count)
    {
        FBox Box(Pts, Count);
        *this = FSphere(Box.GetCenter(), 0);
        for (INT i = 0; i < Count; i++)
        {
            FLOAT Dist = FDistSquared(*this, Pts[i]);
            if (Dist > W)
                W = Dist;
        }
        W = (FLOAT)sqrt(W) * 1.001f;
    }
}

#pragma auto_inline(on)

#include "versus_matrix_determinant.inl"
#include "versus_matrix_inverse.inl"

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_FrustumLink(FBox *Box, const FVector *Points)
{
    Escape(&GIdentityMatrix);
    *Box += *Points;
}
