// level_check_encroachment_users.cpp -- ordinary callers, linked in as context
#include "level_encroachment_layout.h"

extern FVector (FVector::*GVectorDifference)(const FVector &) const;
extern FVector (*GVectorScale)(FLOAT, const FVector &);

// UseEncroachmentFunctions
void UseEncroachmentFunctions(ULevel *Level, AActor *Actor, const FVector &Location,
                              const FRotator &Rotation)
{
    GVectorDifference = &FVector::operator-;
    GVectorScale = &operator*;
    Level->CheckEncroachment(Actor, Location, Rotation, 1);
}
