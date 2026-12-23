// versus_sbase_mine_prox_tick.cpp -- what a proximity mine does each frame
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#include "versus_sbase_mine_types.h"

// ASMineProx::Tick: looks for spies when its timer is due, explodes some time after one set it off
// or when what it is stuck to moves, and shows and sounds its light.
UBOOL ASMineProx::Tick(FLOAT DeltaTime, ELevelTick TickType)
{
    if (Role == ROLE_Authority) {
        if (!Explode && !Exploded && TimerRate > 0.0f && DeltaTime + TimerCounter >= TimerRate)
            CheckMovingSpies();
        else if (Explode && GetLevel()->TimeSeconds - fTRef > TempsAvantExplosion)
            Explosion();
    }
    if (!AActor::Tick(DeltaTime, TickType))
        return 0;
    if (Role == ROLE_Authority) {
        if (MoverWhereIAm
            && (MoverWhereIAm->Velocity.X != 0.0f || MoverWhereIAm->Velocity.Y != 0.0f
                || MoverWhereIAm->Velocity.Z != 0.0f))
            Explosion();
    } else if (CurrentSkin != Skins(1)) {
        Skins(1) = CurrentSkin;
    }
    if (!AmbientSound && CurrentSkin == LightOn)
        AmbientSound = BipSound;
    return 1;
}

// Scaffolding for the link, not part of the unit.
void Driver_Tick(ASMineProx *Mine, FLOAT DeltaTime, ELevelTick TickType)
{
    Mine->ASMineProx::Tick(DeltaTime, TickType);
}
