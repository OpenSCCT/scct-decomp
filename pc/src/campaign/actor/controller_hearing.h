// controller_hearing.h -- what a controller does when it hears a noise
#ifndef CAMPAIGN_ACTOR_CONTROLLER_HEARING_H
#define CAMPAIGN_ACTOR_CONTROLLER_HEARING_H

#include "actor_ticks.h"

// VIEW: part of AController, to be joined with controllers.h. The names are invented.
class AControllerHearing {
public:
    TEN_SLOTS(VirtualSlot0)
    TEN_SLOTS(VirtualSlot1)
    TEN_SLOTS(VirtualSlot2)
    TEN_SLOTS(VirtualSlot3)
    TEN_SLOTS(VirtualSlot4)
    TEN_SLOTS(VirtualSlot5)
    TEN_SLOTS(VirtualSlot6)
    TEN_SLOTS(VirtualSlot7)
    TEN_SLOTS(VirtualSlot8)
    TEN_SLOTS(VirtualSlot9)
    TEN_SLOTS(VirtualSlot10)
    TEN_SLOTS(VirtualSlot11)
    TEN_SLOTS(VirtualSlot12)
    TEN_SLOTS(VirtualSlot13)
    TEN_SLOTS(VirtualSlot14)
    TEN_SLOTS(VirtualSlot15)
    TEN_SLOTS(VirtualSlot16)
    virtual void VirtualSlot170();
    virtual void VirtualSlot171();
    virtual FLOAT GetHearingThreshold();                                            // 172
    virtual void HearNoise(AActor *NoiseMaker, INT nType, const FVector &NoiseLoc, const FVector &Direction,
        AActor *NoiseSource, FLOAT Factor);                                         // 173
};

#endif // CAMPAIGN_ACTOR_CONTROLLER_HEARING_H
