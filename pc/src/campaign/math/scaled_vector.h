// scaled_vector.h -- a scaled vector for the few functions where operator*(FLOAT, const FVector &) does not give the bytes
#ifndef CAMPAIGN_MATH_SCALED_VECTOR_H
#define CAMPAIGN_MATH_SCALED_VECTOR_H
#include "core_math.h"

// FAKEMATCH: Scale * V. The copy of the scale has no meaning: AEDetonatorInteraction::SetInteractLocation (0x366190)
// and its relatives keep the scale on the floating-point stack only with it. How the original wrote it is not known.
inline FVector ScaledVector(FLOAT Scale, const FVector &V)
{
    FLOAT S = Scale;
    return FVector(V.X * S, V.Y * S, V.Z * S);
}

#endif
