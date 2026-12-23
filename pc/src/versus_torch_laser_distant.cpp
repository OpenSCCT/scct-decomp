// versus_torch_laser_distant.cpp -- ASGadTorcheLaser::execNativeReplaceLaserDistant
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#include "versus_player_cam_level.h"
#include "versus_core_math.h"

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
