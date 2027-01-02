// vector_add.h -- adds to a vector in place, for the functions where FVector::operator+= of core_math.h leaves a value on
// the floating point stack
#ifndef CAMPAIGN_MATH_VECTOR_ADD_H
#define CAMPAIGN_MATH_VECTOR_ADD_H

#include "core_math.h"

// FAKEMATCH: V += Step, with an operator that returns a reference. The one of core_math.h returns a copy.
inline void AddVector(FVector &V, const FVector &Step)
{
    V.X += Step.X;
    V.Y += Step.Y;
    V.Z += Step.Z;
}

#endif // CAMPAIGN_MATH_VECTOR_ADD_H
