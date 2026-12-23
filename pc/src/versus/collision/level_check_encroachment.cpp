// level_check_encroachment.cpp -- ULevel::CheckEncroachment
#include "level_encroachment_layout.h"
#include "../core/array_free.h"

// What the query of the octree asks for. The name is invented.
enum { TRACE_Encroachment = 0x9f };

// ULevel::CheckEncroachment
//
// Returns whether an actor put at the place and rotation given would be stopped by another one.
// A mover pushes the actors in its way first; it is stopped by those it cannot push.
UBOOL ULevel::CheckEncroachment(AActor *Actor, FVector TestLocation, FRotator TestRotation,
                                UBOOL bTouchNotify)
{
    if (!Actor->bCollideActors && !Actor->bBlockActors && !Actor->bBlockPlayers
        && !Actor->IsMovingMesh())
        return 0;

    FMatrix WorldToLocal, LocalToWorld;
    if (Actor->IsMovingMeshInline()) {
        WorldToLocal = Actor->WorldToLocal();
        FVector OldLocation = Actor->Location;
        FRotator OldRotation = Actor->Rotation;
        Actor->Location = TestLocation;
        Actor->Rotation = TestRotation;
        Actor->LocalToWorld(LocalToWorld);
        Actor->Location = OldLocation;
        Actor->Rotation = OldRotation;
    }

    FMemMark Mark(GMem);
    FCheckResult *FirstHit = Hash ? Hash->ActorEncroachmentCheck(GMem, Actor, TestLocation,
                                                                 TestRotation,
                                                                 TRACE_Encroachment, 0) : 0;
    FCheckResult *Test;
    for (Test = FirstHit; Test; Test = Test->GetNext()) {
        if (Test->Actor != Actor && Test->Actor != GetLevelInfo()
            && !Test->Actor->IsJoinedTo(Actor) && Actor->IsBlockedBy(Test->Actor)) {
            if (Actor->bTryToMoveEncroachedActor && Actor->IsMovingMesh()
                && !Test->Actor->IsMovingMesh()) {
                FVector Delta = TestLocation - Actor->Location;
                if (TestRotation != Actor->Rotation) {
                    // The turn carries the actor along, half as far again as it needs.
                    FVector Local = WorldToLocal.TransformFVector(Test->Actor->Location);
                    Delta += 1.5f * (LocalToWorld.TransformFVector(Local) - Test->Actor->Location);
                }
                Test->Actor->moveSmooth(Delta);

                Exchange(TestLocation, Actor->Location);
                Exchange(TestRotation, Actor->Rotation);
                FCheckResult Hit(1.f);
                UBOOL bStillThere;
                if (Test->Actor->IsVolumeBrush())
                    bStillThere = !Test->Actor->GetPrimitive()->PointCheck(
                        Hit, Test->Actor, Actor->Location, Actor->GetCylinderExtent(), 0);
                else
                    bStillThere = !Actor->GetPrimitive()->PointCheck(
                        Hit, Actor, Test->Actor->Location, Test->Actor->GetCylinderExtent(), 0);
                Exchange(TestLocation, Actor->Location);
                Exchange(TestRotation, Actor->Rotation);

                if (!bStillThere) {
                    // The push made room: move the actor back as far as the mover lets it.
                    FVector OldLocation = Actor->Location;
                    Actor->Location = TestLocation;
                    MoveActor(Test->Actor, -1.f * Delta, Test->Actor->Rotation, Hit);
                    Actor->Location = OldLocation;
                    continue;
                }
            }
            if (Actor->eventEncroachingOn(Test->Actor)) {
                Mark.Pop();
                return 1;
            }
        }
    }

    if (bTouchNotify) {
        for (INT i = 0; i < Actor->Touching.Num();) {
            if (Actor->Touching(i) && !Actor->IsOverlapping(Actor->Touching(i), 0))
                Actor->EndTouch(Actor->Touching(i), 0);
            else
                i++;
        }
    }

    for (Test = FirstHit; Test; Test = Test->GetNext()) {
        if (Test->Actor != Actor && !Test->Actor->IsJoinedToInline(Actor)
            && Test->Actor != GetLevelInfo()) {
            if (Actor->IsBlockedBy(Test->Actor))
                Test->Actor->eventEncroachedBy(Actor);
            else if (bTouchNotify)
                Actor->BeginTouch(Test->Actor, Test->Location, Test->Normal);
        }
    }

    Mark.Pop();
    return 0;
}

// Scaffolding for the link, not part of the unit.
UBOOL Driver_CheckEncroachment(ULevel *Level, AActor *Actor, const FVector *Location,
                               const FRotator *Rotation, UBOOL bTouchNotify)
{
    return Level->CheckEncroachment(Actor, Location[0], Rotation[0], bTouchNotify)
        + Level->CheckEncroachment(Actor, Location[1], Rotation[1], 0);
}
