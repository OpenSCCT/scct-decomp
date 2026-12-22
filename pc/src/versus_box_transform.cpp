// versus_box_transform.cpp -- FBox::TransformBy, the box around a box moved by a matrix
#include "versus_build.h"
#include "unreal_types.h"

template <class T> inline T Min(const T A, const T B) { return A <= B ? A : B; }
template <class T> inline T Max(const T A, const T B) { return A >= B ? A : B; }

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
};

struct FPlane : public FVector {
    FLOAT W;

    FPlane() {}
    FPlane(const FVector &V, FLOAT InW) : FVector(V), W(InW) {}
    FPlane(FLOAT InX, FLOAT InY, FLOAT InZ, FLOAT InW) : FVector(InX, InY, InZ), W(InW) {}
};

struct FMatrix {
    FLOAT M[4][4];

    FPlane TransformFPlane(const FPlane &P) const;
    FVector TransformFVector(const FVector &V) const
    {
        return TransformFPlane(FPlane(V.X, V.Y, V.Z, 1.0f));
    }
};

extern const FVector &GMath_UnitX;
extern const FVector &GMath_Zero;

// A box between two corners. An empty box has the unit vector X for its lower corner and zero for
// its upper one, which no real box can have.
struct FBox {
    FVector Min;
    FVector Max;

    FBox() : Min(GMath_UnitX), Max(GMath_Zero) {}
    UBOOL IsValid() const { return Min.X - Max.X != 1.0f; }
    const FVector &GetExtrema(INT i) const { return (&Min)[i]; }
    FBox &operator+=(const FVector &Other);
    FBox TransformBy(const FMatrix &M) const;
};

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
    FBox NewBox;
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
