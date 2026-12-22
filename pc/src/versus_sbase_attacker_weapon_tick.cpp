// versus_sbase_attacker_weapon_tick.cpp -- ASWeaponAttaque::execTickSWeaponAttaque: where the
// attacker's weapon hangs, its laser sight and its muzzle flash
#include "versus_sbase_attacker_weapon.h"

enum { WEAPON_Holstered = 0, WEAPON_LeftHand = 7 };     // values of WeaponLoaded, names invented
enum { NM_DedicatedServer = 1 };

// SBase.SWeaponAttaque.TickSWeaponAttaque
void ASWeaponAttaque::execTickSWeaponAttaque(FFrame &Stack, RESULT_DECL)
{
    P_GET_FLOAT(DeltaTime);
    P_FINISH;
    if (!SBPawn)
        SBPawn = (ASBasePawn *)Instigator;
    if (SBPawn && SBPawn->WeaponLoaded != OldWeaponLoaded) {
        if (SBPawn->WeaponLoaded != WEAPON_Holstered) {
            if (SBPawn->WeaponLoaded == WEAPON_LeftHand) {
                SBPawn->AttachToBone(this, NAME_B_L_Hand);
                RelativeRotation = FRotator(0, 0, 0x8000);
                RelativeLocation = FVector(2.0f, -8.0f, 2.0f);
            } else {
                SBPawn->AttachToBone(this, NAME_B_R_Hand);
                RelativeRotation = FRotator(0, 0, 0);
                RelativeLocation = FVector(0.0f, 0.0f, 0.0f);
            }
        } else {
            SBPawn->AttachToBone(this, NAME_HOLSTER);
            RelativeRotation = FRotator(0, 0, 0);
            RelativeLocation = FVector(0.0f, 0.0f, 0.0f);
        }
        OldWeaponLoaded = SBPawn->WeaponLoaded;
    }
    if (bLaserOn) {
        if (Level->NetMode != NM_DedicatedServer) {
            if (!LaserProjector) {
                LaserProjector = (AProjector *)GetLevel()->SpawnActor(
                    FIND_SBASE_CLASS(NAME_SLaserProjector), NAME_None, *GMathZero,
                    FRotator(0, 0, 0), 0, 0, 0, 0, 0);
                Level->FindLocalPlayerController();
                if (Level->LocalPlayerController
                    && Level->LocalPlayerController->Pawn == Instigator)
                    eventEventServerSound(SndLaserOn, 0, 10);
            } else {
                LaserProjector->VirtualSlot79(1);
            }
            if (!LaserBeam) {
                Level->FindLocalPlayerController();
                if (Level->LocalPlayerController
                    && Level->LocalPlayerController->Pawn == Instigator)
                    LaserBeam = (ASLaserBeam *)GetLevel()->SpawnActor(
                        FIND_SBASE_CLASS(NAME_SLaserBeam), NAME_None, *GMathZero,
                        FRotator(0, 0, 0), 0, 0, 0, 0, 0);
            }
        }
    } else {
        if (LaserProjector) {
            LaserProjector->VirtualSlot79(1);
            LaserProjector->GetLevel()->DestroyActor(LaserProjector, 0);
            LaserProjector = 0;
        }
        if (LaserBeam) {
            LaserBeam->GetLevel()->DestroyActor(LaserBeam, 0);
            LaserBeam = 0;
        }
    }
    if (MuzzleCount > MyMuzzleCount) {
        MyMuzzleCount++;
        if (Rotation.Yaw != 0 && Rotation.Pitch != 0 && Rotation.Roll != 0) {
            AActor *Muzzle = GetLevel()->SpawnActor(FIND_SBASE_CLASS(NAME_SMuzzleSticky), NAME_None,
                                                *GMathZero, FRotator(0, 0, 0), 0, 0, 0, 0, 0);
            if (Muzzle)
                AttachToBone(Muzzle, NAME_FX);
        }
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
Native Driver_AttackerWeaponTick()
{
    Escape(&GMathZero);
    return (Native)&ASWeaponAttaque::execTickSWeaponAttaque;
}
