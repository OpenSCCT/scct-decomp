// actor_collision.cpp -- whether an actor takes part in collisions, and the size of its cylinder
#include "../core/mem_stack.h"
#include "../level/check_result.h"
#include "../level/level.h"
#include "../level/primitive.h"
#include "actor.h"

// AActor::IsJoinedTo: whether the actor stands on another one, with any number of actors between them. A player does not
// count as standing on a door. The name is that of the Versus function.
UBOOL AActor::IsJoinedTo(const AActor *Other) const
{
    if (bIsPlayerPawn && Other->bIsDoor) {
        return 0;
    }
    for (const AActor *Test = this; Test; Test = Test->Base) {
        if (Test == Other) {
            return 1;
        }
    }
    return 0;
}

// AActor::SetCollision: whether the actor takes part in collisions. The name is that of the native.
void AActor::SetCollision(UBOOL NewUseCollision)
{
    UBOOL bOldUseCollision = bUseCollision;
    if (bUseCollision && !bIsVolume && GetLevel()->Hash) {
        GetLevel()->Hash->RemoveActor(this);
    }
    if (bUseCollision && !NewUseCollision) {
        for (INT i = 0; i < Touching.Num();) {
            if (Touching(i)) {
                Touching(i)->EndTouch(this, 0);
            } else {
                i++;
            }
        }
    }
    bUseCollision = NewUseCollision;
    if (bUseCollision && !bIsVolume && GetLevel()->Hash) {
        GetLevel()->Hash->AddActor(this);
    }
    ClearRenderData();

    if (NewUseCollision && !bOldUseCollision) {
        FMemMark Mark(GMem);
        FCheckResult *FirstHit =
            GetLevel()->Hash ? GetLevel()->Hash->ActorEncroachmentCheck(GMem, this, Location, Rotation, 7) : 0;
        for (FCheckResult *Test = FirstHit; Test; Test = Test->Next) {
            if (Test->Actor != this && !Test->Actor->IsJoinedTo(this) && Test->Actor != Level) {
                BeginTouch(Test->Actor);
            }
        }
        Mark.Pop();
    }
}

// AActor::SetCollisionSize: gives the actor a collision cylinder of another size. The name is that of the native.
void AActor::SetCollisionSize(FLOAT NewRadius, FLOAT NewHeight, UBOOL Option)
{
    if (bUseCollision && GetLevel()->Hash) {
        GetLevel()->Hash->RemoveActor(this);
    }
    CollisionRadius = NewRadius;
    CollisionHeight = NewHeight;
    if (bUseCollision && GetLevel()->Hash) {
        GetLevel()->Hash->AddActor(this);
    }
    ClearRenderData();
    if (!Option) {
        GetLevel()->CheckEncroachment(this, Location, Rotation, 1);
    }
}
