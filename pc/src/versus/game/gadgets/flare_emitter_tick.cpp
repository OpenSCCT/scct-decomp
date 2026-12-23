// flare_emitter_tick.cpp -- the light of a burning flare
//
// The Tick override of SBase's flare emitter: vtable slot 20 of the class that _place_ASFlareEmitter
// builds. The class layouts are compact views of their retail classes: the slots before Tick are left
// out, as only direct calls are made here.
#include "../../build.h"
#include "../../../unreal_types.h"

template<class T> inline T Max(const T A, const T B)
{
    return A >= B ? A : B;
}

enum ELevelTick {
    LEVELTICK_TimeOnly = 0,
    LEVELTICK_ViewportsOnly = 1,
    LEVELTICK_All = 2
};

class ALevelInfo {
public:
    BYTE unk_0[0x3b0];
    FLOAT TimeSeconds;                  // +0x3b0
};

class AEmitter {
public:
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);

    BYTE unk_4[0xf8 - 0x4];
    FLOAT LightBrightness;              // +0xf8
    BYTE unk_fc[0x1a0 - 0xfc];
    ALevelInfo *Level;                  // +0x1a0
    BYTE unk_1a4[0x364 - 0x1a4];
};

class ASFlareEmitter : public AEmitter {
public:
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);

    class USound *SoundEffect;
    FLOAT fDateEmission;                // +0x368
};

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
