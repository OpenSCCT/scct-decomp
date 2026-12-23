// versus_pawn_net_receive.cpp -- what ASBasePawn does around the reading of a network update
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#include "versus_pawn_action_layout.h"
#include "versus_pawn_actions.h"

// Whether two replicated animations differ in what they play. Retail also has it out of line at
// 0x92f40. Name invented.
inline UBOOL AnimationsDiffer(FAnimRep A, FAnimRep B)
{
    return A.AnimSequence != B.AnimSequence || A.AnimRate != B.AnimRate
        || A.AnimLoop != B.AnimLoop;
}

// ASBasePawn::PreNetReceive -- keeps the replicated position and animation of the pawn, then
// those of the actor.
void ASBasePawn::PreNetReceive(FActorStateRecord *Saved)
{
    Saved->PawnPosition = PawnPosition;
    Saved->AnimAction = AnimAction;
    AActor::PreNetReceive(Saved);
    iSavedDesiredYawPitch = iDesiredYawPitch;
}

// ASBasePawn::PostNetReceive -- puts the old state back and moves the pawn to the new one, so
// that everything that depends on it follows.
void ASBasePawn::PostNetReceive(FActorStateRecord *Saved)
{
    Exchange(Rotation, Saved->Rotation);
    Exchange(RelativeLocation, Saved->RelativeLocation);
    Exchange(RelativeRotation, Saved->RelativeRotation);
    Exchange(Base, Saved->Base);
    UBOOL bOldCollideActors = bCollideActors;
    bCollideActors = Saved->bCollideActors;
    Saved->bCollideActors = bOldCollideActors;
    Exchange(DrawType, Saved->DrawType);
    Exchange(RepSkin, Saved->RepSkin);
    if (iSavedDesiredYawPitch != iDesiredYawPitch) {
        iReceivedDesiredYawPitch = iDesiredYawPitch;
        iDesiredYawPitch = iSavedDesiredYawPitch;
    }
    if (bCollideActors)
        GetLevel()->Hash->AddActor(this);
    if (Mesh && AnimationsDiffer(SimAnim, Saved->SimAnim))
        UpdateReplicatedAnim();
    if (bCollideActors != Saved->bCollideActors)
        SetCollision(Saved->bCollideActors, bBlockActors, bBlockPlayers);
    if (DrawType != Saved->DrawType)
        SetDrawType((EDrawType)Saved->DrawType);
    UBOOL bBaseChanged = Base != Saved->Base;
    if (bBaseChanged) {
        if (Saved->Base) {
            eventBump(Saved->Base);
            Saved->Base->eventBump(this);
        }
        UBOOL bLocationChanged = Saved->RelativeLocation != RelativeLocation;
        UBOOL bRotationChanged = Saved->RelativeRotation != RelativeRotation;
        SetBase(Saved->Base, GMath_UnitZ, 1);
        if (!bLocationChanged)
            Saved->RelativeLocation = RelativeLocation;
        if (!bRotationChanged)
            Saved->RelativeRotation = RelativeRotation;
    }
    if (Base && !Base->bWorldGeometry && !Base->IsKindOf(ASBasePawn::StaticClass())) {
        if (bAlwaysZeroBoneOffset && Base->Mesh && Base->Mesh->IsA(USkeletalMesh::StaticClass()))
            Saved->RelativeLocation = GMath_Zero;
        if (AttachmentBone != NAME_None) {
            RelativeLocation = Saved->RelativeLocation;
            RelativeRotation = Saved->RelativeRotation;
        } else {
            if (bBaseChanged || RelativeLocation != Saved->RelativeLocation) {
                GetLevel()->FarMoveActor(this, Base->Location + Saved->RelativeLocation, 0, 1, 1);
                RelativeLocation = Saved->RelativeLocation;
            }
            if (bBaseChanged || RelativeRotation != Saved->RelativeRotation) {
                FCheckResult Hit;
                FCoords BaseCoords = GMath.UnitCoords / Base->Rotation;
                FCoords Coords = GMath.UnitCoords / Saved->RelativeRotation;
                Coords = Coords * BaseCoords.Transpose();
                FRotator NewRotation = Coords.OrthoRotation();
                GetLevel()->MoveActor(this, GMath_Zero, NewRotation, Hit, 0, 0, 0, 1);
            }
        }
    }
    bJustTeleported = 0;
    if (Saved->RepSkin != RepSkin) {
        if (Skins.Num() == 0) {
            if (Saved->RepSkin)
                Skins.AddItem(Saved->RepSkin);
        } else {
            Skins(0) = Saved->RepSkin;
        }
        RepSkin = Saved->RepSkin;
    }
    if (bNetNotify)
        eventPostNetReceive();
    if (Role == ROLE_SimulatedProxy && Physics != PHYS_FollowParent && Rotation != Saved->Rotation)
        ReceivedRotation = Saved->Rotation;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_NetReceive(ASBasePawn *Pawn, FActorStateRecord *Saved)
{
    Pawn->ASBasePawn::PostNetReceive(Saved);
    Escape((void *)&GMath_Zero);
    Escape((void *)&GMath_UnitZ);
}
