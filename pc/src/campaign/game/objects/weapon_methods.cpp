// weapon_methods.cpp -- AEWeapon: ammunition and shots
#include "../../script/script_frame.h"
#include "../../actor/controllers.h"
#include "../../actor/pawns.h"
#include "../../actor/level_infos.h"
#include "../../engine/game_info_class.h"
#include "../../engine/event_names.h"
#include "../../math/app_math.h"
#include "../player/echelon_player_controller.h"
#include "../camera/player_cam.h"
#include "../pawn/echelon_pawn.h"
#include "weapon.h"
#include "echelon_volume.h"

// AEWeapon::GetFireDirection: the virtual function in slot 182. Spreads the shots the less accurate
// the weapon is.
FVector AEWeapon::GetFireDirection(const FVector &shotDir)
{
    INT Cone = appSqrt(RealAccuracy) * 4.5;
    return GetVectorFrom(shotDir.Rotation(), Cone);
}

// AEWeapon::Tick: overrides the virtual function in slot 44. The accuracy of the player's weapon
// falls while he moves the view, walks, crouches or fires. It comes back with time.
UBOOL AEWeapon::Tick(FLOAT DeltaTime, ELevelTick TickType)
{
    if (!AEGameplayObject::Tick(DeltaTime, TickType))
        return 0;
    if (!InTargetingMode || !UseAccuracy || !Controller || !Controller->Pawn
            || !Controller->bIsPlayer)
        return 0;
    AEPlayerController *Player = (AEPlayerController *)Controller;
    AEPlayerCam *Camera = Player->m_camera;
    FLOAT Turn = Clamp(Camera->m_dampedTurn, -1.0f, 1.0f);
    FLOAT LookUp = Clamp(Camera->m_dampedLookUp, -1.0f, 1.0f);
    FLOAT Movement;
    if (IsInState(L"s_Reloading"))
        Movement = 1.0f;
    else
        Movement = Max(Abs(LookUp), Abs(Turn));
    FLOAT Best = Player->EPawn->bIsCrouched ? AccuracyBase * 0.6f : AccuracyBase;
    AccuracyDesired = Max(Best, Player->EPawn->MovementRatio * AccuracyMovementModifier);
    if (Movement > 0.4f)
        AccuracyDesired = Max(AccuracyDesired,
            Max(Best, AccuracyMovementModifier * ((Movement - 0.4f) * (1.0f / 0.6f))));
    if (bJustFired || Player->EPawn->bWasCrouched != Player->EPawn->bIsCrouched)
        AccuracyDesired = Min(AccuracyMovementModifier * 0.15f + Accuracy,
            AccuracyMovementModifier);
    bJustFired = 0;
    Player->EPawn->bWasCrouched = Player->EPawn->bIsCrouched;
    AActor *Target = Player->m_targetActor;
    UBOOL OnObject = Target && Target->bIsGamePlayObject
        && (!Target->Base || !Target->Base->bIsPawn);
    if (Accuracy < AccuracyDesired)
        Accuracy = AccuracyDesired;
    else if (Accuracy != AccuracyDesired) {
        FLOAT Ratio = Max((Accuracy - Best) / (AccuracyMovementModifier - Best), 0.01f);
        Accuracy = Max(Best, Max(Accuracy - (OnObject ? 2.0f : 1.0f) * AccuracyReturnModifier
            * Ratio * DeltaTime,
            AccuracyDesired));
    }
    RealAccuracy = Accuracy;
    if (Abs(Accuracy - Best) < 0.2f && OnObject)
        RealAccuracy *= 0.2f;
    return 1;
}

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
