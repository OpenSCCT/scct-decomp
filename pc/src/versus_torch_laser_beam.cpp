// versus_torch_laser_beam.cpp -- ASGadTorcheLaser::ReplaceLaserLocal and its native
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#include "versus_player_cam_level.h"
#include "versus_core_math.h"

class UMesh {
public:
    UMeshInstance *MeshGetInstance(const AActor *Owner);
};

class USkeletalMeshInstance {
public:
    INT MatchRefBone(FName Name);
    FCoords GetBoneCoords(DWORD BoneIndex, UBOOL bForce);
};

// ASGadTorcheLaser::ReplaceLaserLocal: for the player who holds the weapon, puts the beam between
// the weapon and what it points at, and remembers the pawn it points at
void ASGadTorcheLaser::ReplaceLaserLocal()
{
    if (bInUse && LaserBeam) {
        FCheckResult Hit(1.0f);
        FVector Start;
        FCoords Coords;
        FVector End;
        FRotator Rotation;
        ASBasePawn *Holder = (ASBasePawn *)Instigator;
        AActor *Used;
        if (Holder && (Used = Holder->UsedObject) != 0 && Used->IsA(ASCamNetwork::StaticClass())
            && Holder->bUsingCamNetwork) {
            Rotation = Used->Rotation;
            Coords = GMath.UnitCoords / Rotation;
            Start = ((ASBasePawn *)Instigator)->UsedObject->Location;
            Start += Coords.XAxis * 20.0f - Coords.YAxis * 11.0f + Coords.ZAxis * 11.0f;
            End = Start + Coords.XAxis * 15000.0f;
            Hit = ((ASBasePawn *)Instigator)->UsedObject->TraceBone(End, Start, false, false);
        } else {
            Holder->MyWeapon->Mesh->MeshGetInstance(this);
            INT Bone = ((USkeletalMeshInstance *)MeshInstance)->MatchRefBone(NAME_FX);
            {
                FCoords BoneCoords =
                    ((USkeletalMeshInstance *)((ASBasePawn *)Instigator)->MyWeapon->MeshInstance)
                        ->GetBoneCoords(Bone < 0 ? 0 : Bone, 1);
                Start = BoneCoords.Origin - BoneCoords.XAxis * 50.0f;
                Rotation = BoneCoords.XAxis.Rotation();
            }
            Coords = GMath.UnitCoords / Rotation;
            End = Instigator->Location + Coords.XAxis * 15000.0f;
            End.Z += Instigator->bIsCrouched ? 48.29f : 55.5f;
            Hit = TraceBone(End, Start, false, false);
        }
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
        } else if (Hit.Actor->IsA(ASBasePawn::StaticClass())
                   && ((ASBasePawn *)Hit.Actor)->Health > 0) {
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
    }
}

// ASGadTorcheLaser::execNativeReplaceLaserLocal
void ASGadTorcheLaser::execNativeReplaceLaserLocal(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    ReplaceLaserLocal();
}

// Scaffolding for the link, not part of the unit.
Native Driver_ReplaceLaserLocal() { return (Native)&ASGadTorcheLaser::execNativeReplaceLaserLocal; }
