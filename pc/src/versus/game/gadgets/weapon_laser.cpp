// weapon_laser.cpp -- the laser sight of the attacker's weapon: the spot it projects
// and the beam up to it
#define VERSUS_ROTATION_ELSEWHERE
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#include "../objects/devices_layout.h"

class UMesh {
public:
    UMeshInstance *MeshGetInstance(const AActor *Owner);
};

class USkeletalMeshInstance {
public:
    INT MatchRefBone(FName Name);
    FCoords GetBoneCoords(DWORD BoneIndex, UBOOL bForce);
};

enum { WEAPON_LeftHand = 7 };       // a value of WeaponLoaded, name invented

// UObject::IsA
inline UBOOL UObject::IsA(UClass *SomeBase) const
{
    if (!SomeBase || Class == SomeBase)
        return 1;
    return Class->PrimeProduct % SomeBase->Prime == 0;
}

// ASWeaponAttaque::UpdateLaser: moves the laser's spot and beam to what the weapon points at. Called
// from the weapon's tick. The name is invented.
void ASWeaponAttaque::UpdateLaser()
{
    if (bLaserOn) {
        FVector Start;
        FCoords Hand;
        if (SBPawn->WeaponLoaded == WEAPON_LeftHand) {
            SBPawn->Mesh->MeshGetInstance(SBPawn);
            INT Bone = ((USkeletalMeshInstance *)SBPawn->MeshInstance)->MatchRefBone(NAME_B_L_Hand);
            Hand = ((USkeletalMeshInstance *)SBPawn->MeshInstance)
                       ->GetBoneCoords(Bone < 0 ? 0 : Bone, 1);
            Start = Hand.Origin + Hand.XAxis * 30.0f - Hand.YAxis * 4.0f - Hand.ZAxis * 8.0f;
        } else {
            SBPawn->Mesh->MeshGetInstance(SBPawn);
            INT Bone = ((USkeletalMeshInstance *)SBPawn->MeshInstance)->MatchRefBone(NAME_B_R_Hand);
            Hand = ((USkeletalMeshInstance *)SBPawn->MeshInstance)
                       ->GetBoneCoords(Bone < 0 ? 0 : Bone, 1);
            Start = Hand.Origin + Hand.XAxis * 30.0f - Hand.YAxis * 4.0f + Hand.ZAxis * 8.0f;
        }
        FVector End = Start + Hand.XAxis * (FLOAT)ShootingRange;
        FCheckResult Hit(1.0f, 0);
        Hit = TraceBone(End, Start, false, false);
        // the beam goes through what bullets go through
        while (Hit.Actor && Hit.Actor->bBulletGoTru) {
            if (!Hit.Next) {
                Hit.Actor = 0;
                break;
            }
            Hit = *Hit.Next;
        }
        if (!Hit.Actor) {
            Hit.Actor = this;
            Hit.Location = End;
        }
        FVector Direction = Hand.XAxis.SafeNormal();
        if (LaserProjector) {
            LaserProjector->VirtualSlot79(1);
            LaserProjector->GetLevel()->FarMoveActor(
                LaserProjector,
                Hit.Location - Direction * 0.5f * (FLOAT)LaserProjector->MaxTraceDistance, 0, 1, 0);
            FCheckResult MoveHit(1.0f, 0);
            LaserProjector->GetLevel()->MoveActor(LaserProjector, GMath_Zero, Direction.Rotation(),
                                              MoveHit, 0, 0, 0, 0, 0);
            Level->FindLocalPlayerController();
            FVector ViewLocation;
            FRotator ViewRotation;
            Level->LocalPlayerController->VirtualSlot22(ViewLocation, ViewRotation);
            FLOAT Scale = (FLOAT)sqrt((Hit.Location - ViewLocation).SizeSquared()) * (1.0f / 1500.0f);
            if (Scale < 0.05)
                Scale = 0.05f;
            LaserProjector->SetDrawScale(Scale);
            if (Hit.Actor->IsA(APawn::StaticClass())) {
                LaserProjector->bProjectOnBackfaces = 0;
                LaserProjector->bProjectActor = 1;
                LaserProjector->bDynamicAttach = 0;
                LaserProjector->AttachToActor(Hit.Actor);
            } else {
                LaserProjector->bProjectOnBackfaces = 1;
                LaserProjector->bProjectActor = 0;
                LaserProjector->bDynamicAttach = 1;
                LaserProjector->VirtualSlot78();
            }
            if (LaserBeam) {
                LaserBeam->SetDrawScale3D(
                    FVector((Hit.Location - Start).Size() + 1.0f, 0.5f, 0.5f));
                FCheckResult MoveHit(1.0f, 0);
                LaserBeam->GetLevel()->MoveActor(LaserBeam, GMath_Zero,
                                             (Hit.Location - Start).Rotation(), MoveHit, 0,
                                             0, 0, 0, 0);
                LaserBeam->GetLevel()->FarMoveActor(LaserBeam, Start, 0, 0, 0);
            }
        }
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_UpdateLaser(ASWeaponAttaque **Weapons)
{
    Weapons[0]->UpdateLaser();
    Weapons[1]->UpdateLaser();
}
