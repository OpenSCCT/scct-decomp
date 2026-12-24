// level_check_encroachment.cpp -- ULevel::CheckEncroachment
#include "../core/mem_stack.h"
#include "../level/check_result.h"
#include "../level/level.h"
#include "../level/primitive.h"

// ULevel::CheckEncroachment
//
// Whether an actor would push into something at a place. A mover first tries to push what stands in its way along with
// itself. bTouchNotify also ends the touches that the move leaves behind and begins the new ones. The name is that of
// the Versus executable's function.
UBOOL ULevel::CheckEncroachment(AActor *Actor, FVector TestLocation, FRotator TestRotation, UBOOL bTouchNotify)
{
    if (!Actor->bUseCollision && Actor->ColFlagNPC < ECF_Block && Actor->ColFlagPlayer < ECF_Block
        && !Actor->IsEncroacher()) {
        return 0;
    }

    FMatrix WorldToLocal, LocalToWorld;
    DWORD TraceFlags = 0x10000;
    if (Actor->IsMovingBrush()) {
        WorldToLocal = Actor->WorldToLocal();
        FVector OldLocation = Actor->Location;
        FRotator OldRotation = Actor->Rotation;
        Actor->Location = TestLocation;
        Actor->Rotation = TestRotation;
        LocalToWorld = Actor->LocalToWorld();
        Actor->Location = OldLocation;
        Actor->Rotation = OldRotation;
        TraceFlags = 0x8000;
    }

    FMemMark Mark(GMem);
    FCheckResult *FirstHit = Hash ? Hash->ActorEncroachmentCheck(GMem, Actor, TestLocation, TestRotation, 0) : 0;
    FCheckResult *Test = FirstHit;
    if (Test) {
        for (; Test; Test = Test->Next) {
            if (Test->Actor != Actor && Test->Actor != GetLevelInfo() && !Test->Actor->IsJoinedTo(Actor)
                && Actor->IsBlockedBy(Test->Actor, TraceFlags)) {
                UBOOL bEncroaches = Actor->eventEncroachingOn(Test->Actor);
                if (Actor->IsMovingBrush() && !Test->Actor->IsMovingBrush() && !bEncroaches) {
                    if (!Actor->bIgnoreEncroach) {
                        FVector Delta = TestLocation - Actor->Location;
                        if (TestRotation != Actor->Rotation) {
                            // The turn carries the actor along, half as far again as it needs.
                            FVector Local = WorldToLocal.TransformFVector(Test->Actor->Location);
                            FVector World = LocalToWorld.TransformFVector(Local);
                            Delta += (World - Test->Actor->Location) * 1.5f;
                        }
                        Test->Actor->MoveSmooth(Delta);

                        Exchange(TestLocation, Actor->Location);
                        Exchange(TestRotation, Actor->Rotation);
                        FCheckResult Hit(1.0f);
                        UBOOL bStillThere;
                        if (Test->Actor->IsVolumeBrush()) {
                            bStillThere = Test->Actor->GetPrimitive()->PointCheck(Hit, Test->Actor, Actor->Location,
                                                                                  Actor->GetCylinderExtent(), 0) == 0;
                        } else {
                            bStillThere = Actor->GetPrimitive()->PointCheck(Hit, Actor, Test->Actor->Location,
                                                                            Test->Actor->GetCylinderExtent(), 0) == 0;
                        }
                        Exchange(TestLocation, Actor->Location);
                        Exchange(TestRotation, Actor->Rotation);

                        if (!bStillThere) {
                            // The push made room: move the actor back as far as the mover lets it.
                            FVector OldLocation = Actor->Location;
                            Actor->Location = TestLocation;
                            MoveActor(Test->Actor, Delta * -1.0f, Test->Actor->Rotation, Hit);
                            Actor->Location = OldLocation;
                        }
                    }
                } else if (bEncroaches) {
                    if (Actor->bIsTrapMover && Test->Actor->bIsPlayerPawn) {
                        FarMoveActor(Test->Actor, Test->Actor->Location + FVector(0.0f, 0.0f, 10.0f), 0, 1);
                    }
                    // FAKEMATCH: a plain block. The condition only makes the compiler call Mark.Pop here.
                    if (1) {
                        Mark.Pop();
                        return 1;
                    }
                }
            }
        }
    }

    if (bTouchNotify) {
        for (INT i = 0; i < Actor->Touching.Num();) {
            if (Actor->Touching(i) && !Actor->IsOverlapping(Actor->Touching(i), 0)) {
                Actor->EndTouch(Actor->Touching(i), 0);
            } else {
                i++;
            }
        }
    }

    Test = FirstHit;
    if (Test) {
        for (; Test; Test = Test->Next) {
            if (Test->Actor != Actor && !Test->Actor->IsJoinedTo(Actor) && Test->Actor != GetLevelInfo()) {
                if (Actor->IsBlockedBy(Test->Actor, TraceFlags)) {
                    Test->Actor->eventEncroachedBy(Actor);
                }
                if (bTouchNotify) {
                    Actor->BeginTouch(Test->Actor);
                }
            }
        }
    }

    Mark.Pop();
    return 0;
}
