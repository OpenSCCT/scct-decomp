// spy_bullet_launch.cpp -- ASSpyBulletLauncher::execUseSpyBullet

#include "spy_bullet_launch.h"

// ASSpyBulletLauncher::execUseSpyBullet: throws a bullet from the right hand of the player. An
// empty launcher only plays its sound.
void ASSpyBulletLauncher::execUseSpyBullet(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;

    ASBasePawn *Pawn = (ASBasePawn *)Owner;
    if (!Pawn || !Pawn->Mesh || !Pawn->MyWeapon)
        return;
    if (!Pawn->WeaponLoaded)
        return;
    if (Level->TimeSeconds - LastUsed < RefireRate)
        return;
    if (Charge <= 0) {
        if (GetLevel()->Engine->Audio)
            GetLevel()->Engine->Audio->PlaySound(this, 1, SND_EmptyCharge, Location, 1.0f, 100.0f,
                                                 1.0f, 0, 0, 0, -1);
        return;
    }

    LastUsed = Level->TimeSeconds;
    Pawn->Mesh->MeshGetInstance(Pawn);
    INT Bone = ((USkeletalMeshInstance *)Pawn->MeshInstance)->FindBoneIndex(NAME_B_R_Hand);
    FCoords Coords = ((USkeletalMeshInstance *)Pawn->MeshInstance)
                         ->GetBoneCoords(Bone < 0 ? 0 : Bone, 1);
    FVector Start = Coords.Origin + Coords.XAxis * 30.0f - Coords.YAxis * 4.0f
                    + Coords.ZAxis * 8.0f;
    eventThrowBullet(Start, Start + Coords.XAxis * 15000.0f);
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_SpyBullet()
{
    void (ASSpyBulletLauncher::*Use)(FFrame &, RESULT_DECL) =
        &ASSpyBulletLauncher::execUseSpyBullet;
    Escape(&Use);
}

// Never a unit of its own: retail has the function at 0x1a2cf0, recorded from
// script/event_parameter_thunks.cpp under a placeholder class. The launcher passes this in
// the register the link chooses for this body.

// The link reads the functions below as context. Other sources record them.

struct ASSpyBulletLauncher_eventThrowBullet_Parms {
    FVector GrOrigin;
    FVector GrRotation;
};

// ASSpyBulletLauncher::eventThrowBullet, 0x1a2cf0
__declspec(noinline) void ASSpyBulletLauncher::eventThrowBullet(FVector GrOrigin,
                                                                FVector GrRotation)
{
    ASSpyBulletLauncher_eventThrowBullet_Parms Parms;
    Parms.GrOrigin = GrOrigin;
    Parms.GrRotation = GrRotation;
    ProcessEvent(FindFunctionChecked(NAME_ThrowBullet, 0), &Parms, 0);
}
