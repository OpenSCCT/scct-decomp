// base_pattern.h -- ABasePattern
#ifndef CAMPAIGN_GAME_AI_BASE_PATTERN_H
#define CAMPAIGN_GAME_AI_BASE_PATTERN_H

#include "pattern.h"


// EchelonAI.BasePattern: 0x7c4 bytes
class ABasePattern : public AEPattern {
public:
    INT CurrentStep;
    FLOAT Stress_LastEventTime;
    INT iNbConsecutiveOrganicEvent;
    TArrayNoInit<FVector> OrganicEventLocations;

    virtual ~ABasePattern() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void VirtualSlot29();  // 29: 0x2ca30
    virtual UBOOL IsStressed();  // 166: 0x28ca0

    void execAIEventStressFilter(FFrame &Stack, void *const Result);

    // Functions of the class with an address. Parameters come from the script natives that call them.
    // 0x29e80
    void AIEventStressFilter(FEAIEvent &Event);

    DECLARE_LAZY_CLASS_IN(ABasePattern, L"EchelonAI")
};

#endif // CAMPAIGN_GAME_AI_BASE_PATTERN_H
