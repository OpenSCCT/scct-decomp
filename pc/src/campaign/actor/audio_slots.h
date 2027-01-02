// audio_slots.h -- functions of UAudioSubsystem that actors call, with the parameters that the callers prove
#ifndef CAMPAIGN_ACTOR_AUDIO_SLOTS_H
#define CAMPAIGN_ACTOR_AUDIO_SLOTS_H

#include "actor_ticks.h"

// VIEW: part of UAudioSubsystem, to be joined with engine/engine_classes.h. The names are invented.
class UAudioSlots {
public:
    TEN_SLOTS(VirtualSlot0)
    TEN_SLOTS(VirtualSlot1)
    TEN_SLOTS(VirtualSlot2)
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void StopAllSoundsActor(AActor *Actor, UBOOL Option2, UBOOL bExceptAmbient, FLOAT Fade, INT FadeType); // 37
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    TEN_SLOTS(VirtualSlot4)
    TEN_SLOTS(VirtualSlot5)
    TEN_SLOTS(VirtualSlot6)
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    // How much of a noise reaches a pawn. Distance is the way that it takes.
    virtual FLOAT GetNoiseFactor(FVector NoiseLoc, APawn *Listener, FLOAT &Distance);                               // 78
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual void VirtualSlot87();
    virtual void VirtualSlot88();
    virtual FLOAT GetMaskingLevel(APawn *Listener);                                                                 // 89
    TEN_SLOTS(VirtualSlot9)
    virtual void VirtualSlot100();
    // Tells the other machine of a noise.
    virtual void SendNoise(AActor *Actor, FLOAT Radius, INT nType, const FVector &NoiseLoc, AActor *NoiseMaker,
        const FVector &Direction, AActor *NoiseSource);                                                             // 101
};

#endif // CAMPAIGN_ACTOR_AUDIO_SLOTS_H
