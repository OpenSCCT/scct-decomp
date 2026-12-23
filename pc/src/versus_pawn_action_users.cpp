// versus_pawn_action_users.cpp -- ordinary callers of the functions the pawn code calls
//
// Never a unit of its own. Compiled without /GL, so the link keeps these functions on the calling
// conventions their classes declare, as in retail.
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#include "versus_pawn_action_layout.h"

void UseLevel(ULevel *Level, AActor *Actor, const FVector &Delta, const FRotator &Rotation)
{
    FCheckResult Hit(1.f);
    Level->MoveActor(Actor, Delta, Rotation, Hit);
}

UBOOL UseObject(UObject *Object, UClass *Class)
{
    return Object->IsA(Class);
}

UBOOL UseClass(UObject *Object, UClass *Class)
{
    return Object->IsKindOf(Class);
}

INT UseInstance(USkeletalMeshInstance *Instance, FName Bone)
{
    return Instance->MatchRefBone(Bone);
}

FVector UseVector(FLOAT Scale, FVector &V, FRotator &R)
{
    return Scale * V + R.Vector() - V * Scale + -V;
}
