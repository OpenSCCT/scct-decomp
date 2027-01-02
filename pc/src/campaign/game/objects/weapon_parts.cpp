// weapon_parts.cpp -- AEWeapon: the magazine and the muzzle flash a weapon carries, and the mark of a hit
// The names come from the script natives, the list of methods and the virtual functions these methods replace.

#include "../../actor/pawns.h"
#include "../../level/level.h"
#include "../../math/app_math.h"
#include "../../object/checked_cast.h"
#include "muzzle_flash.h"
#include "wall_hit.h"
#include "weapon.h"
#include "weapon_attachment.h"

// AEWeapon::PostScriptDestroyed (0x2f7fa0) -- destroys the magazine together with the weapon.
void AEWeapon::PostScriptDestroyed()
{
    AEGameplayObject::PostScriptDestroyed();
    if (Magazine)
        XLevel->DestroyActor(Magazine);
}

// AEWeapon::GetPrimaryAmmo (0x2f80b0) -- the bullets in the clip and all bullets of the weapon.
bool AEWeapon::GetPrimaryAmmo(INT &iCurrentClipAmmo, INT &iTotalAmmo)
{
    iCurrentClipAmmo = AmmoPool.ClipAmmo;
    iTotalAmmo = AmmoPool.TotalAmmo;
    return true;
}

// AEWeapon::GetFireStart (0x2f8b10) -- where a shot starts: the script says it for a player, the muzzle for others.
FVector AEWeapon::GetFireStart()
{
    if (Controller->bIsPlayer)
        return ((AEPlayerController *)Controller)->eventGetFireStart();
    return ToWorld(MuzzleOffset);
}

// AEWeapon::RefreshMuzzleFlash (0x2f8b70) -- creates the muzzle flash if the weapon needs one, and puts it in its place.
void AEWeapon::RefreshMuzzleFlash()
{
    if (MuzzleFlash || MuzzleOffset != GDefaultVector) {
        if (!MuzzleFlash)
            MuzzleFlash = Cast<AEMuzzleFlash>(
                XLevel->SpawnActor(AEMuzzleFlash::StaticClass(), NAME_None, GDefaultVector, FRotator(0, 0, 0)));
        MuzzleFlash->eventSetupRelative(this, MuzzleOffset, MuzzleMesh);
    }
}

// AEWeapon::SpawnWallHit (0x2f8c80) -- puts the mark of a shot on what it hit.
void AEWeapon::SpawnWallHit(const AActor *hitActor, const FVector &hitLocation, const FVector &hitNormal,
    const FVector &hitDir, UMaterial *material, UBOOL bSlient)
{
    BulletMaterial = material;
    FRotator HitRotation = hitNormal.Rotation();
    HitRotation.Roll = (INT)appFrand() * 65536;
    AActor *Spawned;
    if (bSlient)
        Spawned = XLevel->SpawnActor(AEWallHit::StaticClass(), NAME_None,
            hitLocation + hitNormal, HitRotation, 0, 0, 0, 0);
    else
        Spawned = XLevel->SpawnActor(AEWallHit::StaticClass(), NAME_None,
            hitLocation + hitNormal, HitRotation, 0, 0, 0, Controller->Pawn);
    AEWallHit *Hit = Cast<AEWallHit>(Spawned);
    Hit->Setup(hitActor, material, hitDir);
}

// AEWeapon::PostBeginPlay (0x2f8d90) -- creates the magazine and the muzzle flash.
void AEWeapon::PostBeginPlay()
{
    AEGameplayObject::PostBeginPlay();
    if (MagazineMesh) {
        Magazine = Cast<AEWeaponAttachment>(
            XLevel->SpawnActor(AEWeaponAttachment::StaticClass(), NAME_None, Location, Rotation, 0, 0, 0, this));
        Magazine->bCheckSum = 0;
        Magazine->SetStaticMesh(MagazineMesh);
        Magazine->AttachOffset = MagazineOffset;
        eventResetAttachment(Magazine, Magazine->AttachOffset);
    }
    RefreshMuzzleFlash();
}
