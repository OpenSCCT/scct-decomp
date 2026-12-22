// versus_vector_scale_link.cpp -- the ordinary copy of FLOAT * FVector (0x40570), linked in as context
//
// It matches in its own unit. Here the link sees that it keeps no address it is given.
// versus_vector_scale_users.cpp holds it to the ordinary convention.
#include "versus_actor_physics_layout.h"

__declspec(noinline) FVector operator*(FLOAT Scale, const FVector &V)
{
    return FVector(V.X * Scale, V.Y * Scale, V.Z * Scale);
}
