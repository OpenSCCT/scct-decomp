// actor_base.cpp -- owner and base of an actor: what it stands on or hangs from, and its place relative to that
#include "../level/check_result.h"
#include "../level/level.h"
#include "../math/app_math.h"
#include "actor.h"

// AActor::UpdateRelativeRotation: works out how the actor is turned in the axes of its base. The name is that of the
// Versus function.
void AActor::UpdateRelativeRotation()
{
    if (Base && !Base->bBSPGeometry && AttachmentBone == NAME_None && AttachmentAnimation == -1) {
        FCoords BaseCoords = GMath.UnitCoords / Base->Rotation;
        FCoords Coords = GMath.UnitCoords * Rotation;
        FCoords Relative = Coords * BaseCoords.OrthoRotation();
        RelativeRotation = Relative.OrthoRotation();
    }
}

// AActor::SetOwner: gives the actor another owner and tells the old and the new one. The name is that of the native.
void AActor::SetOwner(AActor *NewOwner)
{
    if (Owner) {
        Owner->eventLostChild(this);
    }
    Owner = NewOwner;
    if (Owner) {
        Owner->eventGainedChild(this);
    }
}

// SetAttachedViaSkel: marks an actor and all that hangs from it as hanging from a bone. The name is invented after the
// member it sets.
static void SetAttachedViaSkel(AActor *Actor, UBOOL bAttached)
{
    for (INT i = 0; i < Actor->Attached.Num(); i++) {
        SetAttachedViaSkel(Actor->Attached(i), bAttached);
    }
    Actor->bAttachViaSkel = bAttached;
}

// AActor::SetRelativeLocation: moves the actor to a place in the axes of its base. The name is that of the native.
UBOOL AActor::SetRelativeLocation(const FVector &NewLocation)
{
    RelativeLocation = NewLocation;
    if (AttachmentBone == NAME_None && AttachmentAnimation == -1) {
        if (Base) {
            FCoords Coords = GMath.UnitCoords * Base->Rotation;
            FVector WorldLocation = Base->Location + Coords.XAxis * RelativeLocation.X
                + Coords.YAxis * RelativeLocation.Y + Coords.ZAxis * RelativeLocation.Z;
            return GetLevel()->FarMoveActor(this, WorldLocation, 0, 0, 1);
        }
        return 0;
    }
    return 1;
}

// AActor::SetRelativeRotation: turns the actor in the axes of its base. The name is that of the native.
UBOOL AActor::SetRelativeRotation(const FRotator &NewRotation)
{
    RelativeRotation = NewRotation;
    if (AttachmentBone == NAME_None && AttachmentAnimation == -1) {
        if (Base) {
            FCoords BaseCoords = GMath.UnitCoords * Base->Rotation;
            FCoords Coords = (GMath.UnitCoords * RelativeRotation) * BaseCoords.Inverse();
            FCheckResult Hit(1.0f);
            return GetLevel()->MoveActor(this, GDefaultVector, Coords.OrthoRotation(), Hit, 0, 0, 1);
        }
        return 0;
    }
    return 1;
}

// AActor::SetBase: stands the actor on another one, or on nothing. The name is that of the native.
void AActor::SetBase(AActor *NewBase, FVector NewFloor, INT bNotifyActor)
{
    // An actor cannot stand on something that stands on it.
    AActor *Loop = NewBase;
    if (Loop) {
        for (; Loop; Loop = Loop->Base) {
            if (Loop == this) {
                return;
            }
        }
    }

    if (NewBase != Base) {
        if (Base && !Base->bBSPGeometry) {
            if (AttachmentBone != NAME_None || AttachmentAnimation != -1
                || (Base->bAttachViaSkel && !bIsPlayerPawn)) {
                SetAttachedViaSkel(this, 0);
            }
            Base->Attached.RemoveItem(this);
            Base->eventDetach(this);
        }

        Base = NewBase;
        if (Base && AttachmentBone == NAME_None && AttachmentAnimation == -1) {
            RelativeLocation = (Location - Base->Location).TransformVectorBy(Base->ToWorld());
            UpdateRelativeRotation();
        }

        if (Base && !Base->bBSPGeometry) {
            if (AttachmentBone != NAME_None || AttachmentAnimation != -1
                || (Base->bAttachViaSkel && !bIsPlayerPawn)) {
                SetAttachedViaSkel(this, 1);
            }
            Base->Attached.AddItem(this);
            Base->eventAttach(this);
        }
        if (bNotifyActor) {
            eventBaseChange();
        }
    }

    if (!Base || Base->bBSPGeometry) {
        AttachmentBone = NAME_None;
        AttachmentAnimation = -1;
    }
}
