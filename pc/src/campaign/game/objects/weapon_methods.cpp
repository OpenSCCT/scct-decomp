// weapon_methods.cpp -- AEWeapon: ammunition and shots
#include "../../script/script_frame.h"
#include "../../actor/controllers.h"
#include "../../actor/pawns.h"
#include "../../actor/level_infos.h"
#include "../../engine/game_info_class.h"
#include "../../engine/event_names.h"
#include "weapon.h"
#include "echelon_volume.h"

// AEWeapon::execAddAmmo: script native. Gives the weapon clips or single rounds.
void AEWeapon::execAddAmmo(FFrame &Stack, void *const Result)
{
    P_GET_BYTE(BulletType);
    P_GET_INT_OPTX(nbClip, 0);
    P_GET_INT_OPTX(nbAmmo, 0);
    P_FINISH;

    AddAmmo((eBulletType)BulletType, nbClip, nbAmmo);
}

// AEWeapon::execTransitionCallback: script native. Tells the weapon that its holder begins or ends
// a movement.
void AEWeapon::execTransitionCallback(FFrame &Stack, void *const Result)
{
    P_GET_BYTE(eTransition);
    P_GET_UBOOL(bStart);
    P_FINISH;

    TransitionCallback((ePawnTransition)eTransition, bStart);
}

// AEWeapon::execReloadAmmo: script native. Fills the clip. The weapon of a player loses the rounds
// that are left in the old one.
void AEWeapon::execReloadAmmo(FFrame &Stack, void *const Result)
{
    P_FINISH;

    if (!Controller->bIsPlayer) {
        AmmoPool.ClipAmmo = AmmoPool.ClipCapacity;
        return;
    }
    AmmoPool.ClipAmmo = Min(AmmoPool.TotalAmmo, AmmoPool.ClipCapacity);
}

// AEWeapon::execFireEffectsNecessary: script native. Whether a player holds the weapon or looks
// towards it.
void AEWeapon::execFireEffectsNecessary(FFrame &Stack, void *const Result)
{
    P_FINISH;

    if (Owner && Owner->bIsPlayerPawn) {
        *(UBOOL *)Result = 1;
        return;
    }
    for (INT i = 0; i < Level->Game->pPlayerList.Num(); i++) {
        APlayerController *Player = Level->Game->pPlayerList(i);
        if (Player) {
            FVector PlayerLocation = Player->Location;
            FVector Direction = Location - PlayerLocation;
            FVector View(0, 0, 0);
            View = (GMath.UnitCoords / Player->Rotation).XAxis;
            if ((Direction | View) > 0.0f) {
                *(UBOOL *)Result = 1;
                return;
            }
        }
    }
    *(UBOOL *)Result = 0;
}

// AEWeapon::execFireWeapon: script native. Fires one shot.
void AEWeapon::execFireWeapon(FFrame &Stack, void *const Result)
{
    P_FINISH;

    BulletsToFire--;
    bJustFired = 1;
    FVector Start = GetFireStart();
    FVector Direction = GetFireEnd() - Start;
    Direction.Normalize();
    FVector End;
    if (Controller->bIsPlayer)
        End = Start + ShootingRange * GetFireDirection(Direction);
    else
        End = Start + ShootingRange * Direction;
    TraceOneShot(Controller->Pawn, End, Start, BulletInfos(AmmoPool.BulletType), 0);
    AmmoPool.ClipAmmo--;
    AmmoPool.TotalAmmo--;
    Controller->eventNotifyFiring();
    if (Controller->Pawn && Controller->Pawn->PhysicsVolume) {
        UClass *VolumeClass = AEVolume::StaticClass();
        APhysicsVolume *Volume = Controller->Pawn->PhysicsVolume;
        if (Volume->IsA(VolumeClass))
            ((AEVolume *)Volume)->EVolCheckExplosive(Location);
    }
}
