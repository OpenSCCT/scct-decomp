// torch_laser_distant.cpp -- ASGadTorcheLaser::execNativeReplaceLaserDistant

#include "../camera/level.h"
#include "../../math/core_math.h"

enum { TRACE_Laser = 0xc00bf };     // name invented

class UMesh {
public:
    UMeshInstance *MeshGetInstance(const AActor *Owner);
};

class USkeletalMesh : public UMesh {
public:
    UBOOL SetAttachmentLocation(AActor *Owner, AActor *Attached);
};

class USkeletalMeshInstance {
public:
    INT MatchRefBone(FName Name);
    FCoords GetBoneCoords(DWORD BoneIndex, UBOOL bForce);
};

// ASGadTorcheLaser::execNativeReplaceLaserDistant: for the players who only see the weapon's
// holder, puts the beam between the weapon the holder shows and what it points at
void ASGadTorcheLaser::execNativeReplaceLaserDistant(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    if (Instigator && ((ASBasePawn *)Instigator)->UsedObject
        && ((ASBasePawn *)Instigator)->UsedObject->IsA(ASCamNetwork::StaticClass())) {
        FRotator Rotation = ((ASBasePawn *)Instigator)->UsedObject->Rotation;
        FCoords Coords = GMath.UnitCoords / Rotation;
        FVector Start = ((ASBasePawn *)Instigator)->UsedObject->Location;
        Start += Coords.XAxis * 20.0f - Coords.YAxis * 11.0f + Coords.ZAxis * 11.0f;
        FVector End = Start + Coords.XAxis * 15000.0f;
        FCheckResult Hit(1.0f);
        Hit = TraceBone(End, Start, false, false);
        // the beam goes through what bullets go through
        while (Hit.Actor && Hit.Actor->bBulletGoTru) {
            if (!Hit.GetNext()) {
                Hit.Actor = 0;
                break;
            }
            Hit = *Hit.GetNext();
        }
        if (!Hit.Actor) {
            Hit.Location = Start + Coords.XAxis * 15000.0f;
            TimeTarget = 0;
            TargetPawn = 0;
        } else if (Hit.Actor->IsA(ASBasePawn::StaticClass())) {
            if (TargetPawn != Hit.Actor) {
                TimeTarget = (INT)Level->TimeSeconds;
                TargetPawn = (ASBasePawn *)Hit.Actor;
            }
        } else {
            TimeTarget = 0;
            TargetPawn = 0;
        }
        XLevel->FarMoveActor(LaserBeam, Start, 0, 0, 0);
        FCheckResult MoveHit(1.0f);
        XLevel->MoveActor(LaserBeam, GMath_Zero, (Hit.Location - Start).Rotation(), MoveHit, 0, 0,
                          0, 0, 0);
        LaserBeam->SetDrawScale3D(GMath_UnitX * (Hit.Location - Start).Size()
                                  + FVector(1.0f, 1.0f, 1.0f));
        if (CoronaLight)
            CoronaLight->bCorona = 0;
    } else if (Instigator && ((ASPAWNDEFENSE *)Instigator)->WeaponDummy
               && ((ASPAWNDEFENSE *)Instigator)->WeaponDummy->Mesh) {
        ((ASPAWNDEFENSE *)Instigator)->WeaponDummy->Mesh->MeshGetInstance(this);
        INT Bone = ((USkeletalMeshInstance *)MeshInstance)->MatchRefBone(NAME_FX);
        USkeletalMeshInstance *Weapon =
            (USkeletalMeshInstance *)((ASPAWNDEFENSE *)Instigator)->WeaponDummy->MeshInstance;
        if (Weapon) {
            if (Instigator->Mesh)
                ((USkeletalMesh *)Instigator->Mesh)->SetAttachmentLocation(
                    Instigator, ((ASPAWNDEFENSE *)Instigator)->WeaponDummy);
            FCoords BoneCoords = Weapon->GetBoneCoords(Bone < 0 ? 0 : Bone, 1);
            FVector Start = BoneCoords.Origin;
            FRotator Rotation;
            if (((ASBasePawn *)Instigator)->IK_Type == 1) {
                Rotation = BoneCoords.XAxis.Rotation();
            } else {
                Rotation = Instigator->Rotation;
                Rotation.Pitch = (((ASBasePawn *)Instigator)->iDesiredYawPitch >> 16) & 0xffff;
                if (Rotation.Pitch > 0x8000)
                    Rotation.Pitch -= 0x10000;
                Rotation.Yaw = ((ASBasePawn *)Instigator)->iDesiredYawPitch & 0xffff;
                if (Rotation.Yaw > 0x8000)
                    Rotation.Yaw -= 0x10000;
            }
            FCoords Coords = GMath.UnitCoords / Rotation;
            FVector End;
            if (Instigator->bIsCrouched)
                End = Instigator->Location + FVector(0, 0, 48.0f) + Coords.XAxis * 15000.0f;
            else
                End = Instigator->Location + FVector(0, 0, 55.5f) + Coords.XAxis * 15000.0f;
            FCheckResult Hit(1.0f);
            XLevel->SingleLineCheck(Hit, this, End, Start, TRACE_Laser);
            if (!Hit.Actor)
                Hit.Location = Start + Coords.XAxis * 15000.0f;
            XLevel->FarMoveActor(LaserBeam, Start, 0, 0, 0);
            FCheckResult MoveHit(1.0f);
            XLevel->MoveActor(LaserBeam, GMath_Zero, (Hit.Location - Start).Rotation(), MoveHit, 0,
                              0, 0, 0, 0);
            if (CoronaLight) {
                CoronaLight->bCorona = 1;
                XLevel->FarMoveActor(CoronaLight, Start, 0, 0, 0);
                XLevel->MoveActor(CoronaLight, GMath_Zero, (Hit.Location - Start).Rotation(),
                                  MoveHit, 0, 0, 0, 0, 0);
            }
            LaserBeam->SetDrawScale3D(GMath_UnitX * (Hit.Location - Start).Size()
                                      + FVector(1.0f, 1.0f, 1.0f));
        }
    }
}

// Scaffolding for the link, not part of the unit.
Native Driver_ReplaceLaserDistant()
{
    return (Native)&ASGadTorcheLaser::execNativeReplaceLaserDistant;
}

// Never a unit of its own and not a reconstruction. The bodies tell the link
// what the callers may assume: the actor and the hit result change, and no address passed in is
// kept. The traces come from collision/actor_trace_link.cpp.

// The link reads the functions below as context. Other sources record them.

void AnyMemory(FCheckResult Hit);

// FCheckResult::FCheckResult (retail 0x927b0), whose real source is recorded from
// collision/check_result.cpp. The stores in the body are not in retail. They make the function too
// large for the link to inline where the call is conditional: retail inlines it only where the call
// always happens, and with the plain body this link inlines it everywhere.
// FAKEMATCH: the original body has no such stores.
FCheckResult::FCheckResult(FLOAT InTime, FCheckResult *InNext)
    : FIteratorActorList(InNext, 0), Location(GMath_Zero), Normal(GMath_Zero), Primitive(0),
      Time(InTime), Item(-1), Material(0), unk_34(0)
{
    (this + 1)->Item = Item + 1;
    (this + 1)->Time = InTime * 2.0f;
}

// ULevel::MoveActor (retail 0x11b780)
// FAKEMATCH: the original is the move itself, 4328 bytes, not matched yet.
__declspec(noinline) UBOOL ULevel::MoveActor(AActor *Actor, const FVector &Delta,
                                             const FRotator &NewRotation, FCheckResult &Hit,
                                             UBOOL bTest, UBOOL bIgnorePawns, UBOOL bIgnoreBases,
                                             UBOOL bNoFail, FVector *Refused)
{
    AnyMemory(Hit);
    if (bTest || bNoFail || bIgnorePawns || bIgnoreBases || Refused)
        return Actors.Num();
    Hit.Time = 1.0f;
    Actor->Location.X += Delta.X;
    Actor->Location.Y += Delta.Y;
    Actor->Location.Z += Delta.Z;
    Actor->Rotation = NewRotation;
    AnyMemory(Hit);
    return 1;
}

// ULevel::FarMoveActor (retail 0x11b4b0)
// FAKEMATCH: the original is recorded from level/level_movement_far_move_actor.cpp.
__declspec(noinline) UBOOL ULevel::FarMoveActor(AActor *Actor, const FVector &Destination,
                                                UBOOL bTest, UBOOL bNoCheck, UBOOL bUnknown)
{
    AnyMemory(FCheckResult());
    if (bTest || bNoCheck || bUnknown)
        return Actors.Num();
    Actor->Location.X = Destination.X;
    Actor->Location.Y = Destination.Y;
    Actor->Location.Z = Destination.Z;
    AnyMemory(FCheckResult());
    return 1;
}
