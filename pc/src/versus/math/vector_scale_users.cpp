// vector_scale_users.cpp -- an ordinary caller of FLOAT * FVector, linked in as context
//
// Compiled without /GL, so the link keeps the operator on the ordinary convention as retail does.
#include "../actor/actor_physics_layout.h"

void UseVectorScale(FVector &Result, const FVector &A, FLOAT Scale)
{
    Result = Scale * A;
}
