// vector_bounds.cpp -- keeping the speed of a body within bounds
#include "../math/core_math.h"

// VIEW: part of FVector, to be joined with math/core_math.h
struct FBoundedVector : public FVector {
    FVector ClampedToCube(FLOAT Limit) const;
};

// FVector::ClampedToCube: each coordinate between -Limit and Limit. The name is invented.
FVector FBoundedVector::ClampedToCube(FLOAT Limit) const
{
    return FVector(Clamp(X, -Limit, Limit), Clamp(Y, -Limit, Limit), Clamp(Z, -Limit, Limit));
}
