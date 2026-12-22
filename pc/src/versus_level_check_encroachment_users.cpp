// versus_level_check_encroachment_users.cpp -- ordinary callers, linked in as context
//
// Compiled without /GL, so the link keeps these functions on the ordinary conventions as retail
// does.
#include "versus_level_encroachment_layout.h"

extern FVector (FVector::*GVectorDifference)(const FVector &) const;
extern FVector (*GVectorScale)(FLOAT, const FVector &);

void UseEncroachmentFunctions(ULevel *Level, AActor *Actor, const FVector &Location,
                              const FRotator &Rotation)
{
    GVectorDifference = &FVector::operator-;
    GVectorScale = &operator*;
    Level->CheckEncroachment(Actor, Location, Rotation, 1);
}
