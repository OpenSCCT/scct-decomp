// versus_particle_emitter_trigger.cpp -- ParticleEmitter.Trigger, the script native that
// triggers an emitter
#include "versus_build.h"
#include "versus_particle_emitter_natives.h"

// UParticleEmitter::execTrigger
void UParticleEmitter::execTrigger(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    if (TriggerDisabled)
        Disabled = !Disabled;
    if (ResetOnTrigger)
        ResetEmitter();
    FLOAT Alpha = appFrand();
    CurrentSpawnOnTrigger = (unk_320 - unk_324) * Alpha + CurrentSpawnOnTrigger + unk_324;
    if (CurrentSpawnOnTrigger) {
        Inactive = 0;
        AllParticlesDead = 0;
    }
}

// UParticleEmitter::execSpawnParticle
void UParticleEmitter::execSpawnParticle(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Amount);
    P_FINISH;
    DeferredParticles += Amount;
}
