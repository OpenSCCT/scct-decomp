// sbase_pawn_vector_scale_users.cpp -- an ordinary caller of the vector scaling, linked in
// as context
//
// Compiled without /GL. Retail has such callers too: one holds the function to the ordinary
// convention when everything else is generated at link time.
#define VERSUS_SCALE_VECTOR_CALLED   // retail calls the copy out of line
#include "../objects/ledge_types.h"

void UseVectorScale(FVector &Out, FLOAT Scale, const FVector &V)
{
    Out = Scale * V;
}
