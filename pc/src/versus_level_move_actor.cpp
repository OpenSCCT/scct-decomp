// versus_level_move_actor.cpp -- ULevel::MoveActor
#define VERSUS_ROTATOR_ADD_TO_CALLED   // retail calls the copy out of line
#define VERSUS_ROTATOR_EQUAL_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_SUBTRACT_FROM_CALLED   // retail calls the copy out of line
#include "versus_level_collision_layout.h"

extern UClass Unnamed_10cc1568;

// The cast is a function of its own, 0xc20f0.
template<> APawn *Cast<APawn>(UObject *Object);

// Whether A is held by B or by an actor B is joined with (0x91680, name invented)
UBOOL ActorsRelated_91680(AActor *A, AActor *B);

// FAKEMATCH: FMemMark::Pop with the body of FMemStack::FreeChunks (0x57830). The link expands both at
// some of a function's exits and only Pop at the others.
static __forceinline void PopExpanded(FMemMark &Mark)
{
    if (Mark.SavedChunk != Mark.Mem->TopChunk) {
        while (Mark.Mem->TopChunk != Mark.SavedChunk) {
            FMemStack::FTaggedMemory *RemoveChunk = Mark.Mem->TopChunk;
            Mark.Mem->TopChunk = Mark.Mem->TopChunk->Next;
            RemoveChunk->Next = FMemStack::UnusedChunks;
            FMemStack::UnusedChunks = RemoveChunk;
        }
        if (Mark.Mem->TopChunk) {
            Mark.Mem->Top = Mark.Mem->TopChunk->Data;
            Mark.Mem->End = Mark.Mem->Top + Mark.Mem->TopChunk->DataSize;
        } else {
            Mark.Mem->Top = 0;
            Mark.Mem->End = 0;
        }
    }
    Mark.Mem->Top = Mark.Top;
}

// ULevel::MoveActor: moves an actor by Delta and turns it to NewRotation, up to the first thing
// that blocks it, and takes the actors attached to it along
UBOOL ULevel::MoveActor(AActor *Actor, const FVector &Delta, const FRotator &NewRotation,
                        FCheckResult &Hit, UBOOL bTest, UBOOL bIgnorePawns, UBOOL bIgnoreBases,
                        UBOOL bNoFail, FVector *Refused)
{
    if (Actor->bStatic || !Actor->bMovable)
        return 0;

    UBOOL bCarries = Actor->Attached.Num() != 0;
    if (bCarries) {
        bCarries = 0;
        for (INT i = 0; i < Actor->Attached.Num(); i++) {
            if (Actor->Attached(i) && Actor->Attached(i)->AttachmentBone == NAME_None) {
                bCarries = 1;
                break;
            }
        }
    }
    if (Refused)
        *Refused = GMath_Zero;

    if (Delta.IsZero()) {
        if (!(NewRotation != Actor->Rotation))
            return 1;
        if (!bCarries && Actor->GetPrimitive()->UseCylinderCollision(Actor)) {
            Actor->Rotation = NewRotation;
            if (!bTest) {
                Actor->UpdateRelativeRotation();
                Actor->ClearRenderData();
            }
            return 1;
        }
    }
    if (!bCarries && !Actor->bCollideActors && !Actor->bCollideWorld) {
        Actor->Location += Delta;
        if (!bTest)
            Actor->ClearRenderData();
        if (!(NewRotation == Actor->Rotation)) {
            Actor->Rotation = NewRotation;
            if (!bTest)
                Actor->UpdateRelativeRotation();
        }
        return 1;
    }

    FMemMark Mark(GMem);
    Hit = FCheckResult(1.f, FCheckResult::Expanded);
    FLOAT DeltaSize = Delta.IsNearlyZero() ? 0.f : Delta.Size();
    FVector TraceDelta = Delta;
    UBOOL bBlocked = 0;
    FCheckResult *FirstHit = 0;
    UBOOL bTouch = 1;

    if ((Actor->bCollideActors || Actor->bCollideWorld) && !Actor->IsMovingMesh()
        && DeltaSize != 0.f) {
        bTouch = 0;
        BYTE TraceFlags = 0;
        if (Actor->bCollideActors) {
            if (!bIgnorePawns)
                TraceFlags |= 1;
            TraceFlags |= 0x18;
        }
        if (Actor->bCollideWorld)
            TraceFlags |= 0x86;
        FirstHit = MultiLineCheck(GMem, Actor->Location + TraceDelta, Actor->Location,
                                  Actor->GetCylinderExtent(), TraceFlags, Actor,
                                  Actor->bCollideWorld ? GetLevelInfo() : 0);
        if (Actor->bCollideWorld || Actor->bBlockActors || Actor->bBlockPlayers) {
            for (FCheckResult *Test = FirstHit; Test; Test = Test->GetNext()) {
                if (bIgnoreBases && Actor->IsBasedOn(Test->Actor))
                    continue;
                if (Test->Actor->IsBasedOn(Actor))
                    continue;
                bBlocked = 1;
                if (Actor->IsBlockedBy(Test->Actor)) {
                    Hit = *Test;
                    break;
                }
            }
        }
    }

    FVector FinalDelta = Delta;
    if (Hit.Time < 1.f && !bNoFail)
        FinalDelta = TraceDelta * Hit.Time;

    if (!bTest && !bNoFail && Actor->IsMovingMesh()
        && CheckEncroachment(Actor, Actor->Location + FinalDelta, NewRotation, bTouch)) {
        Mark.Pop();
        return 0;
    }
    if (Actor->bCollideActors && Hash)
        Hash->RemoveActor(Actor);

    if (Refused) {
        *Refused = FinalDelta;
        Refused->X -= FinalDelta.X;
        Refused->Y -= FinalDelta.Y;
        Refused->Z -= FinalDelta.Z;
    }
    Actor->Location += FinalDelta;
    FRotator OldRotation = Actor->Rotation;
    Actor->Rotation = NewRotation;

    if (Actor->Attached.Num() > 0 && !bTest) {
        FRotator DeltaRotation(0, 0, 0);
        FCoords OldCoords = GMath.UnitCoords / OldRotation;
        FCoords NewCoords = GMath.UnitCoords / NewRotation;
        if (OldRotation != Actor->Rotation)
            DeltaRotation =
                FRotator((Actor->Rotation.Pitch & 0xfffc) - (OldRotation.Pitch & 0xfffc),
                         (Actor->Rotation.Yaw & 0xfffc) - (OldRotation.Yaw & 0xfffc),
                         (Actor->Rotation.Roll & 0xfffc) - (OldRotation.Roll & 0xfffc));
        FMatrix ActorMatrix =
            FRotationMatrix(Actor->Rotation) * FTranslationMatrix(Actor->Location);

        for (INT i = 0; i < Actor->Attached.Num(); i++) {
            AActor *Other = Actor->Attached(i);
            if (Other && (!Other->IsA(&Unnamed_10cc1568) || !Actor->IsA(&Unnamed_10cc1568))) {
                FVector OtherDelta(0.f, 0.f, 0.f);
                FCheckResult OtherHit(1.f);
                if (Other->bHardAttach && !Other->bBlockActors && !Other->bBlockPlayers) {
                    FMatrix OtherMatrix = Other->HardRelMatrix * ActorMatrix;
                    FVector NewLocation(OtherMatrix.M[3][0], OtherMatrix.M[3][1],
                                        OtherMatrix.M[3][2]);
                    FRotator OtherRotation =
                        (GMath.UnitCoords * OtherMatrix.Coords()).OrthoRotation();
                    MoveActor(Other, NewLocation - Other->Location, OtherRotation, OtherHit, 0, 0,
                              1);
                } else if (Other->AttachmentBone == NAME_None) {
                    FRotator OtherRotation = Other->Rotation + DeltaRotation;
                    if (OldRotation != Actor->Rotation) {
                        if (Other->bIsAPawn) {
                            APawn *Pawn = Cast<APawn>(Other);
                            if (Pawn && Pawn->Controller)
                                Pawn->Controller->Rotation += DeltaRotation;
                        }
                        OtherRotation.Roll = Other->Rotation.Roll;
                        OtherRotation.Pitch = Other->Rotation.Pitch;
                        OtherDelta =
                            NewCoords.XAxis * (OldCoords.XAxis | Other->RelativeLocation)
                            + NewCoords.YAxis * (OldCoords.YAxis | Other->RelativeLocation)
                            + NewCoords.ZAxis * (OldCoords.ZAxis | Other->RelativeLocation)
                            - Other->RelativeLocation;
                    }
                    if (Actor->IsA(&AMover::PrivateStaticClass)) {
                        FLOAT OldZ = Other->Location.Z;
                        MoveActor(Other, OtherDelta + FinalDelta, OtherRotation, OtherHit, 0, 0, 1);
                        if ((FLOAT)fabs(Other->Location.Z - FinalDelta.Z - OtherDelta.Z - OldZ)
                            > 0.05f)
                            MoveActor(Other,
                                      FVector(Other->Location.X, Other->Location.Y,
                                              OldZ + (OtherDelta.Z + FinalDelta.Z))
                                      - Other->Location,
                                      OtherRotation, OtherHit, 0, 0, 1);
                    } else {
                        MoveActor(Other, OtherDelta + FinalDelta, OtherRotation, OtherHit, 0, 0, 1);
                    }
                }

                if (!bNoFail && Other->IsBlockedBy(Actor)) {
                    FCheckResult TestHit(1.f);
                    UBOOL bOverlaps;
                    if (Other->Brush && Other->bIsAVolume)
                        bOverlaps = !Other->GetPrimitive()->PointCheck(
                            TestHit, Other, Actor->Location, Actor->GetCylinderExtent(), 0);
                    else
                        bOverlaps = !Actor->GetPrimitive()->PointCheck(
                            TestHit, Actor, Other->Location, Other->GetCylinderExtent(), 0);
                    if (bOverlaps && Actor->eventEncroachingOn(Other)) {
                        // The attached actor has no room: everything goes back.
                        Actor->Location -= FinalDelta;
                        Actor->Rotation = OldRotation;
                        if (Actor->bCollideActors && Hash)
                            Hash->AddActor(Actor);
                        for (INT j = 0; j < Actor->Attached.Num(); j++) {
                            if (Actor->Attached(j))
                                MoveActor(Actor->Attached(j), FinalDelta * -1.f,
                                          Actor->Attached(j)->Rotation, OtherHit, 0, 0, 1);
                        }
                        Mark.Pop();
                        return 0;
                    }
                }
            }
        }
    }

    if (!bTest && !Actor->bOnlyDrawIfAttached) {
        if (Actor->Base && Actor->AttachmentBone == NAME_None)
            Actor->RelativeLocation = Actor->Location - Actor->Base->Location;
        if (OldRotation != Actor->Rotation)
            Actor->UpdateRelativeRotation();
    }

    if (Actor->bCollideActors && Hash)
        Hash->AddActor(Actor);

    if (!bTest) {
        if (Hit.Actor && !Hit.Actor->bWorldGeometry && !Actor->IsBasedOn(Hit.Actor)) {
            Hit.Actor->NotifyBump(Actor);
            Actor->NotifyBump(Hit.Actor);
        }
        if (bBlocked || !Actor->bBlockActors || !Actor->bBlockPlayers) {
            for (FCheckResult *Test = FirstHit; Test && Test->Time < Hit.Time;
                 Test = Test->GetNext()) {
                if ((!bIgnoreBases || !ActorsRelated_91680(Actor, Test->Actor))
                    && !Actor->IsBlockedBy(Test->Actor) && Actor != Test->Actor)
                    Actor->BeginTouch(Test->Actor, Test->Location, Test->Normal);
            }
        }
        for (INT i = 0; i < Actor->Touching.Num();) {
            if (Actor->Touching(i) && !Actor->IsOverlapping(Actor->Touching(i), 0))
                Actor->EndTouch(Actor->Touching(i), 0);
            else
                i++;
        }
    }
    Actor->SetZone(bTest, 0);
    PopExpanded(Mark);
    if (!bTest)
        Actor->ClearRenderData();
    return Hit.Time > 0.f;
}
