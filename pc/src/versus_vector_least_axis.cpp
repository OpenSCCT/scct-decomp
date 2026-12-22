// versus_vector_least_axis.cpp -- an axis that a direction is not close to
typedef float FLOAT;

extern "C" double __cdecl fabs(double);
#pragma intrinsic(fabs)
inline FLOAT Abs(FLOAT F) { return (FLOAT)fabs(F); }

struct FVector {
    const FVector &UnkFunc_109885b0() const;
    FLOAT X, Y, Z;
};
extern const FVector &GMath_UnitX;
extern const FVector &GMath_UnitY;
extern const FVector &GMath_UnitZ;

// FVector::UnkFunc_109885b0 -- the first unit axis after the one this unit vector leans to
const FVector &FVector::UnkFunc_109885b0() const
{
    if (Abs(X) > 0.57f)
        return GMath_UnitY;
    return Abs(Y) > 0.57f ? GMath_UnitZ : GMath_UnitX;
}
