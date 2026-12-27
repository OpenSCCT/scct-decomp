// pawn_tick.cpp -- what ASBasePawn does around the reading of a network update

#include "pawn_action_layout.h"
#include "pawn_actions.h"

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
    if (Base && !Base->bWorldGeometry && !Base->IsKindOfClass(ASBasePawn::StaticClass())) {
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

// Never a unit of its own. Each function has a unit elsewhere; these copies are written on this
// header's classes, so that the link gives the callers the registers retail uses.

// The link reads the functions below as context. Other sources record them.

INT appRound(FLOAT Value);

// AActor::UpdateReplicatedAnim (retail 0x8ee50)
__declspec(noinline) void AActor::UpdateReplicatedAnim()
{
    Mesh->MeshGetInstance(this);
    MeshInstance->PlayAnim(0, SimAnim.AnimSequence, (SimAnim.AnimRate - 124.f) * (1.f / 31.f),
                           SimAnim.TweenRate * .25f, SimAnim.AnimLoop & ~0x80, 0, 0, 0);
}

// AActor::SetDrawType (retail 0x90440)
__declspec(noinline) void AActor::SetDrawType(EDrawType NewDrawType)
{
    if (bCollideActors && XLevel->Hash)
        XLevel->Hash->RemoveActor(this);
    DrawType = (BYTE)NewDrawType;
    if (bCollideActors && XLevel->Hash)
        XLevel->Hash->AddActor(this);
    bNetDirty = 1;
}

// AActor::eventBump (retail 0x92dc0)
struct Bump_Parms {
    AActor *Other;
};

__declspec(noinline) void AActor::eventBump(AActor *Other)
{
    if (!StateFrame || (StateFrame->ProbeMask & ((QWORD)1 << 15))) {
        Bump_Parms Parms;
        Parms.Other = Other;
        ProcessEvent(FindFunctionChecked(NAME_Bump, 0), &Parms, 0);
    }
}

// FCoords::Transpose (retail 0x92c40)
__declspec(noinline) FCoords FCoords::Transpose() const
{
    return FCoords(-Origin.TransformVectorBy(*this), FVector(XAxis.X, YAxis.X, ZAxis.X),
                   FVector(XAxis.Y, YAxis.Y, ZAxis.Y), FVector(XAxis.Z, YAxis.Z, ZAxis.Z));
}

// FCoords::operator* (retail 0x92d00)
__declspec(noinline) FCoords FCoords::operator*(const FCoords &Coords) const
{
    return FCoords(*this) *= Coords;
}

// FCoords::OrthoRotation (retail 0x50770)
__declspec(noinline) FRotator FCoords::OrthoRotation() const
{
    FRotator R;
    R.Pitch = appRound(appAtan2(XAxis.Z, appSqrt(XAxis.X * XAxis.X + XAxis.Y * XAxis.Y))
                       * 10430.378f);
    R.Yaw = appRound(appAtan2(XAxis.Y, XAxis.X) * 10430.378f);
    R.Roll = appRound(appAtan2(YAxis.Z, ZAxis.Z) * 10430.378f);
    return R;
}

// Scaffolding for the link.
void Driver_NetReceiveCallees(AActor *A, AActor *B, FCoords *C, FRotator *R, EDrawType Value)
{
    A->UpdateReplicatedAnim();
    B->UpdateReplicatedAnim();
    A->SetDrawType(Value);
    B->SetDrawType(DT_Sprite);
    A->eventBump(B);
    B->eventBump(A);
    C[0] = C[1].Transpose();
    C[2] = C[3].Transpose();
    C[4] = C[5] * C[6];
    C[7] = C[8] * C[9];
    R[0] = C[10].OrthoRotation();
    R[1] = C[11].OrthoRotation();
}
