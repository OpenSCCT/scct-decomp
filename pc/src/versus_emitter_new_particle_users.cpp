// versus_emitter_new_particle_users.cpp -- ordinary callers of the vector and frame functions
//
// Link context, compiled without /GL: retail keeps these functions in their ordinary convention,
// as they also have callers the link could not see through.
#include "versus_emitter_new_particle_types.h"

void UseVectorSums(FVector *Out, const FVector &A, const FVector &B, FLOAT Scale)
{
    Out[0] = A + B;
    Out[1] = A - B;
    Out[2] = Scale * A;
    Out[3] = A * Scale;
}

void UseVectorTransform(FVector *Out, const FVector &V, const FCoords &Coords)
{
    *Out = V.TransformVectorBy(Coords);
}

void UseFrameProduct(FCoords &A, const FCoords &B)
{
    A *= B;
}
