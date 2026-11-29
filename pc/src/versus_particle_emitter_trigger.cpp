// versus_particle_emitter_trigger.cpp -- ParticleEmitter.Trigger, the script native that
// triggers an emitter
#include "versus_build.h"
#include "versus_particle_emitter_natives.h"

// UParticleEmitter::execTrigger
void UParticleEmitter::execTrigger(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    if (unk_1e4_0)
        unk_1e0_11 = !unk_1e0_11;
    if (unk_1e4_1)
        VirtualSlot24();
    FLOAT Alpha = appFrand();
    unk_3e4 = (unk_320 - unk_324) * Alpha + unk_3e4 + unk_324;
    if (unk_3e4) {
        unk_1e4_3 = 0;
        unk_1e4_4 = 0;
    }
}
