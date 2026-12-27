// base_door_methods.cpp -- AEBaseDoor: what every kind of door does
#include "../../script/script_frame.h"
#include "../../actor/pawns.h"
#include "../../actor/level_infos.h"
#include "../../engine/engine.h"
#include "../../level/level.h"
#include "../../level/primitive.h"
#include "../../sound/audio_subsystem.h"
#include "../../sound/noise.h"
#include "../pawn/echelon_pawn.h"
#include "../mission/echelon_level_info.h"
#include "door_opener.h"
#include "base_door.h"

// AEBaseDoor::execFinishedOpening: script native. The door stands open: plays its sound, starts
// its pattern and tells the characters.
void AEBaseDoor::execFinishedOpening(FFrame &Stack, void *const Result)
{
    P_FINISH;

    if (eStatus != 1 && !DontPlaySound) {
        if (Instigator && Instigator->bIsPlayerPawn)
            PlayActorSound(OpenedSound, 8, 0.0f, 0, 0.0f, 0.0f);
        else
            PlayActorSound(OpenedSound, 0, 0.0f, 0, 0.0f, 0.0f);
    }
    DontPlaySound = 0;
    eStatus = 1;
    if (TriggingType == 0 && PatternID != NAME_None && JumpLabel != NAME_None)
        ((AEchelonLevelInfo *)Level)->sendPatternEvent(PatternID, JumpLabel, 0);
    if (Instigator && Instigator->bIsPlayerPawn) {
        RemoveChangedActor(0);
        AddChangedActor(bBrokenLock ? AI_CHANGED_DOOR_BROKEN : AI_CHANGED_DOOR_OPENED);
    }
}

// AEBaseDoor::execGetLocationSide: script native. The side of the door on which a place lies.
void AEBaseDoor::execGetLocationSide(FFrame &Stack, void *const Result)
{
    P_GET_VECTOR(Location);
    P_FINISH;

    *(BYTE *)Result = GetLocationSide(Location);
}

// AEBaseDoor::DoOpen: overrides the virtual function in slot 187. The door starts to open.
void AEBaseDoor::DoOpen()
{
    if (!DontPlaySound && eStatus != DST_Opening && eStatus != DST_Opened
            && eStatus != DST_Closing) {
        if (NoisyDoor && Instigator && Instigator->bIsPlayerPawn) {
            FVector Direction = GDefaultVector;
            PlayActorSound(OpeningSound, 8, 0, 0, 30.0f, 0);
            MakeNoise(GetNoiseRadius(30.0f), 77, Location, Instigator, Direction, 0, 1);
        } else if (Instigator && Instigator->bIsPlayerPawn)
            PlayActorSound(OpeningSound, 8, 0, 0, 0, 0);
        else
            PlayActorSound(OpeningSound, 0, 0, 0, 0, 0);
        DontPlaySound = 0;
    } else
        DontPlaySound = 1;
    UAudioSubsystem *Audio = XLevel->Engine->Audio;
    if (Audio && Audio->IsPlaying(this, ClosingSound))
        XLevel->Engine->Audio->StopSound(this, ClosingSound, 1.0f, 0);
    eStatus = DST_Opening;
    InterpolateTo(EIT_OpenedPosition);
    if (Instigator && Instigator->bIsPlayerPawn)
        AddChangedActor((AIEventType)74);
}

// AEBaseDoor::OpenerChanged: overrides the virtual function in slot 183. The opener of one side has
// come or gone. An opener that served both sides leaves the other one. The opener that remains
// takes the door.
void AEBaseDoor::OpenerChanged(UBOOL bFrontOpener)
{
    if (bFrontOpener) {
        if (FrontOpener) {
            if (FrontOpener == BackOpener)
                BackOpener = 0;
            FrontOpener->AssignedTo(this);
        }
    } else {
        if (BackOpener) {
            if (BackOpener == FrontOpener)
                FrontOpener = 0;
            BackOpener->AssignedTo(this);
        }
    }
}

// AEBaseDoor::SetBase: overrides the virtual function in slot 65. Keeps the place on the base as
// the closed one.
void AEBaseDoor::SetBase(AActor *NewBase, FVector NewFloor, INT bNotifyActor)
{
    AEGameplayObject::SetBase(NewBase, NewFloor, bNotifyActor);
    RelativeClosedPosition = RelativeLocation;
}

// AEBaseDoor::OpenerTrigger: overrides the virtual function in slot 193. An opener was used.
void AEBaseDoor::OpenerTrigger(AEDoorOpener *other, APawn *instigator)
{
    if (instigator && instigator->bIsPlayerPawn)
        UsedByPlayer = 1;
    Toggle(0);
}

// AEBaseDoor::CanDoTrigger: overrides the virtual function in slot 194.
UBOOL AEBaseDoor::CanDoTrigger(AActor *other, APawn *instigator)
{
    return Usable;
}

// AEBaseDoor::CanGetInteraction: overrides the virtual function in slot 195. Whether a character is
// offered the interaction of the door itself.
UBOOL AEBaseDoor::CanGetInteraction(APawn *pawn)
{
    return GetInteraction(pawn) == Interaction;
}

// AEBaseDoor::VirtualSlot99: overrides the virtual function in slot 99. Shuts the door at once.
void AEBaseDoor::VirtualSlot99()
{
    ForceStatus(DST_Closed);
}

// AEBaseDoor::GetOpenedRotation: overrides the virtual function in slot 186.
FRotator AEBaseDoor::GetOpenedRotation(const eDoorSide &side)
{
    return OpenedRotation;
}

// AEBaseDoor::GetVisualLocation: overrides the virtual function in slot 179.
FVector AEBaseDoor::GetVisualLocation()
{
    return MiddleFramePosition;
}

// AEBaseDoor::IsBlockedBy: overrides the virtual function in slot 42. Volumes do not stop a door.
INT AEBaseDoor::IsBlockedBy(const AActor *Other, DWORD TraceFlags) const
{
    if (Other && Other->bIsVolume)
        return 0;
    return AEGameplayObject::IsBlockedBy(Other, TraceFlags);
}

// AEBaseDoor::GetLocationSide: the side of the door on which a place lies, as the door stands or as
// it stands when it is closed.
eDoorSide AEBaseDoor::GetLocationSide(const FVector &pt, UBOOL bUseClosedDoor)
{
    FVector Place;
    FRotator Facing;
    if (bUseClosedDoor) {
        Facing = ClosedRotation;
        Place = ClosedPosition;
    } else {
        Facing = Rotation;
        Place = Location;
    }
    FVector Along = Facing.Vector();
    FVector Delta = pt - Place;
    return (Along ^ Delta).Z <= 0.0f ? eSide_Front : eSide_Back;
}

// AEBaseDoor::IsInsideDoor: whether a place lies between the door as it stands and the closed door.
UBOOL AEBaseDoor::IsInsideDoor(const FVector &pt)
{
    eDoorSide ClosedSide = GetLocationSide(pt, 1);
    return GetLocationSide(pt, 0) != ClosedSide;
}

// AEBaseDoor::Close: overrides the virtual function in slot 184. A character shuts the door.
void AEBaseDoor::Close(AEPawn *pawn)
{
    Instigator = pawn;
    eventClose();
}

// AEBaseDoor::ForceStatus: overrides the virtual function in slot 185. Puts the door at once where
// the status wants it.
void AEBaseDoor::ForceStatus(const eDoorStatus &status, const eDoorSide &side)
{
    bInterpolating = 0;
    PhysAlpha = 0;
    switch (status) {
    case DST_Closed:
        if (Base)
            RelativeLocation = (ClosedPosition - Base->Location).TransformVectorBy(Base->ToWorld());
        GetLevel()->FarMoveActor(this, ClosedPosition, 0, 0, 1);
        SetRotation(ClosedRotation);
        break;
    case DST_Opened:
        if (Base)
            RelativeLocation = (ClosedPosition + ToWorldDir(OpenedPosition) - Base->Location)
                .TransformVectorBy(Base->ToWorld());
        GetLevel()->FarMoveActor(this, ClosedPosition + ToWorldDir(OpenedPosition), 0, 0, 1);
        SetRotation(ClosedRotation + GetOpenedRotation(side));
        break;
    case DST_Opening:
    case DST_Closing:
        return;
    }
    eStatus = status;
}

// AEBaseDoor::FinishedClosing: overrides the virtual function in slot 189. The door is shut: frees
// its openers, plays its sound, tells those that wait and starts its pattern.
void AEBaseDoor::FinishedClosing()
{
    if (ChangeType == AI_CHANGED_DOOR_OPENED)
        RemoveChangedActor(0);
    if (!UsedByPlayer) {
        if (FrontOpener)
            FrontOpener->DoorClosed();
        if (BackOpener)
            BackOpener->DoorClosed();
        Toggle(1);
    }
    if (!DontPlaySound && eStatus == DST_Closing) {
        if (Instigator && Instigator->bIsPlayerPawn)
            PlayActorSound(ClosedSound, 8, 0, 0, 0, 0);
        else
            PlayActorSound(ClosedSound, 0, 0, 0, 0, 0);
    }
    DontPlaySound = 0;
    if (SavedTrigger)
        SavedTrigger->eventEndEvent();
    SavedTrigger = 0;
    if (Instigator)
        Instigator->eventEndEvent();
    Instigator = 0;
    eStatus = DST_Closed;
    if (TriggingType == 1 && PatternID != NAME_None && JumpLabel != NAME_None)
        ((AEchelonLevelInfo *)Level)->sendPatternEvent(PatternID, JumpLabel, 0);
}

// AEBaseDoor::InterpolateTo: starts the way to the opened or to the closed position. A door that
// was on the opposite way turns round where it is.
void AEBaseDoor::InterpolateTo(eInterpolateTo it)
{
    if (it == EIT_OpenedPosition && eStatus == DST_Closing || it == EIT_ClosedPosition
            && eStatus == DST_Opening) {
        PhysAlpha = 1.0 - PhysAlpha;
        OldPos = ClosedPosition + OpenedPosition;
        OldRot = ClosedRotation + OpenedRotation;
    } else {
        OldPos = Location;
        PhysAlpha = 0;
        OldRot = Rotation;
    }
    SetPhysics(PHYS_MovingBrush, 0, FVector(0, 0, 1), 0);
    bInterpolating = 1;
    PhysRate = 1.0 / Max(MoveTime, 0.005f);
    if (it == EIT_OpenedPosition) {
        TargetPosition = OpenedPosition;
        TargetRotation = OpenedRotation;
    } else {
        TargetPosition = GDefaultVector;
        TargetRotation = FRotator(0, 0, 0);
    }
}

// AEBaseDoor::GetClosedPos: where the closed door stands. A base that moves takes the place with
// it.
FVector AEBaseDoor::GetClosedPos()
{
    if (!Base)
        return ClosedPosition;
    return Base->ToWorld(RelativeClosedPosition);
}

// AEBaseDoor::ValidToActor: overrides the virtual function in slot 124. Whether another actor
// notices what has changed at the door. Far away it does not.
EValidToActorReturn AEBaseDoor::ValidToActor(AActor *actor, INT currentStep, UBOOL bCheckLuminosity,
    INT *NextStep)
{
    FLOAT Distance = (actor->Location - Location).Size();
    if (ChangeType == AI_CHANGED_DOOR_BROKEN && Distance > 300.0f
            || ChangeType == AI_CHANGED_DOOR_OPENED && Distance > 700.0f
            || ChangeType == AI_CHANGED_DOOR_OPENING && Distance > 900.0f)
        return EVAR_False;
    if (Distance <= 300.0f && actor->CheckVisibilityCone(Location))
        return EVAR_True;
    return AEGameplayObject::ValidToActor(actor, currentStep, bCheckLuminosity, NextStep);
}

// AEBaseDoor::IsLocked: whether the lock holds a character off.
UBOOL AEBaseDoor::IsLocked(AEPawn *pawn)
{
    if (!eLocked)
        return 0;
    if (pawn) {
        if (pawn->bIsNPCPawn)
            return 0;
        if (UsedByPlayer)
            return 0;
        if (eLocked != eSide_Both)
            return eLocked == GetLocationSide(pawn->Location);
    }
    return 1;
}

// AEBaseDoor::performPhysics: overrides the virtual function in slot 83. The second bump stops the
// body.
void AEBaseDoor::performPhysics(FLOAT DeltaSeconds)
{
    if (NumBump == 2) {
        NumBump = 3;
        StopRigidBody();
    }
    switch (Physics) {
    case PHYS_MovingBrush:
        physMovingBrush(DeltaSeconds);
        break;
    case PHYS_Trailer:
        physTrailer(DeltaSeconds);
        break;
    }
}

// The direction in the world of a direction of the actor.
static inline FVector GetWorldDir(const AActor *Actor, const FVector &Local)
{
    return Local.TransformVectorBy(GMath.UnitCoords * Actor->Rotation);
}

static inline FVector AddTo(const FVector &Start, const FVector &Offset)
{
    return Offset + Start;
}

static inline FVector GetTargetPos(AEBaseDoor *Door, const FVector &Local)
{
    FVector Offset = GetWorldDir(Door, Local);
    return Offset + Door->GetClosedPos();
}
static inline FVector GetOpenedPos(const FVector &Start, const FVector &Old, const FVector &Offset, FLOAT Glide)
{
    return Old + (Offset + Start - Old) * Glide;
}

// AEBaseDoor::physMovingBrush: moves the door between the closed and the open place, evenly or with a soft start and
// end. When something is in the way its sound stops.
void AEBaseDoor::physMovingBrush(FLOAT DeltaTime)
{
    FVector OldLocation = Location;
    FLOAT StartTime = DeltaTime;
    while (bInterpolating && DeltaTime > 0) {
        FLOAT NewAlpha = DeltaTime * PhysRate + PhysAlpha;
        if (NewAlpha > 1.0f) {
            DeltaTime *= (NewAlpha - 1.0f) / (NewAlpha - PhysAlpha);
            NewAlpha = 1.0f;
        } else
            DeltaTime = 0;
        FLOAT Glide = GlideType == 0 ? 3.0f * NewAlpha * NewAlpha - 2.0f * NewAlpha * NewAlpha * NewAlpha : NewAlpha;
        FCheckResult Hit(1.0f);
        FRotator NewRotation = InterpolateRotator(Glide, ClosedRotation + TargetRotation, OldRot);
        if (GetLevel()->MoveActor(this, GetOpenedPos(GetClosedPos(), OldPos, GetWorldDir(this, TargetPosition), Glide) - Location,
                NewRotation, Hit, 0, 0, 0, 0)) {
            PhysAlpha = NewAlpha;
            if (NewAlpha == 1.0f) {
                bInterpolating = 0;
                PhysAlpha = 0;
            }
        } else if (GetLevel()->Engine->Audio) {
            if (GetLevel()->Engine->Audio->IsPlaying(this, OpeningSound))
                XLevel->Engine->Audio->StopSound(this, OpeningSound, 0.1f, 7);
            else if (XLevel->Engine->Audio->IsPlaying(this, ClosingSound))
                XLevel->Engine->Audio->StopSound(this, ClosingSound, 0.1f, 7);
        }
    }
    Velocity = (Location - OldLocation) / StartTime;
}
