// flash_grenade_methods.cpp -- AEFlashGrenade: a grenade that blinds the player
#include "../../actor/controllers.h"
#include "../pawn/echelon_pawn.h"
#include "../../math/app_math.h"
#include "flash_grenade.h"

// AEFlashGrenade::ExplosionEffect: overrides the virtual function in slot 172. Blinds a player the
// longer the more he looked at the grenade.
void AEFlashGrenade::ExplosionEffect(AActor *actor, const FLOAT &fDistance,
    const FVector &incomingDir)
{
    if (!actor || !actor->bIsPawn || !actor->bIsPlayerPawn)
        return;
    APlayerController *Player = (APlayerController *)((APawn *)actor)->Controller;
    if (!Player)
        return;
    FLOAT FlashTime = 0;
    FLOAT Angle = RadiansToDegrees(appAcos(-incomingDir | actor->Rotation.Vector()));
    FLOAT HalfAngle = FlashMinAngle * 0.5f;
    if (Angle < HalfAngle)
        FlashTime = (1.0f - Angle / HalfAngle) * (FlashMaxTime - FlashMinTime) + FlashMinTime;
    if (fDistance <= FlashMinRadius)
        FlashTime = Clamp(FlashTime, FlashMinTime, FlashTime);
    if (FlashTime > 0)
        Player->StartFlashBang(FlashTime, 1.0f - Angle / 180.0f);
}
