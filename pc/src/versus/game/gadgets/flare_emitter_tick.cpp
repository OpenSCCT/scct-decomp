// flare_emitter_tick.cpp -- the light of a burning flare
//
// The Tick override of SBase's flare emitter: vtable slot 20 of the class that _place_ASFlareEmitter
// builds. The class layouts are compact views of their retail classes: the slots before Tick are left
// out, as only direct calls are made here.
#include "../../build.h"
#include "../../../unreal_types.h"
#include "../../actor/actor_types.h"
#include "../../actor/info.h"
#include "../objects/emitters.h"

template<class T> inline T Max(const T A, const T B)
{
    return A >= B ? A : B;
}

// ASFlareEmitter::Tick: flickers for fifteen seconds, then fades out over five.
UBOOL ASFlareEmitter::Tick(FLOAT DeltaTime, ELevelTick TickType)
{
    if (!AEmitter::Tick(DeltaTime, TickType))
        return 0;
    if (Level->TimeSeconds > fDateEmission) {
        FLOAT Elapsed = Level->TimeSeconds - fDateEmission;
        if (Elapsed < 15.0) {
            LightBrightness = 100 + ((INT)(Elapsed * 1234.567f) & 15);
        } else {
            LightBrightness = Max(0.f, 100.f - (Elapsed - 15.f) * 20.f
                                           + ((INT)(Elapsed * 1234.567f) & 7));
        }
    }
    return 1;
}
