// versus_spy_bullet_launch.cpp -- ASSpyBulletLauncher::execUseSpyBullet
#include "versus_spy_bullet_launch.h"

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
