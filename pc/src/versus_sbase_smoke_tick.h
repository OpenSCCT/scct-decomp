// versus_sbase_smoke_tick.h -- the smoke cloud, as its tick uses it
#ifndef VERSUS_SBASE_SMOKE_TICK_H
#define VERSUS_SBASE_SMOKE_TICK_H

#include "versus_sbase_launchers_layout.h"

// SBase.SSmokeEmitter: 0x380 bytes
class ASSmokeEmitter : public AEmitter {
public:
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);
    void eventDetectedSPlayerController(ASPlayerController *Target);

    USound *SoundEffect;
    BITFIELD SoundOn : 1;
    FLOAT TimeBaseToCought;
    FLOAT TimeBaseToFaint;
    FLOAT TimeBaseToJamming;
    FLOAT ForceBaseToJamming;
    FLOAT RadiusEffect;
};
typedef char SizeOfASSmokeEmitter[sizeof(ASSmokeEmitter) == 0x380 ? 1 : -1];

#endif
