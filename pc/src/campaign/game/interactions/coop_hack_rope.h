// coop_hack_rope.h -- AECoopHackRope
#ifndef CAMPAIGN_GAME_INTERACTIONS_COOP_HACK_ROPE_H
#define CAMPAIGN_GAME_INTERACTIONS_COOP_HACK_ROPE_H

#include "coop_interact_object.h"

class AERapelRopeActor;
class APlayerController;

// Echelon.ECoopHackRope: 0x2fc bytes, 176 virtual functions
class AECoopHackRope : public AECoopInteractObject {
public:
    AERapelRopeActor *Rope;
    FLOAT fLength;
    TArrayNoInit<FIEPCInfo> Instigators;

    virtual ~AECoopHackRope() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual UBOOL IsAvailable();
    virtual void GetDescription(TArray<FstInteractionInfo> &actions, APlayerController *epc = 0);

    DECLARE_LAZY_CLASS_IN(AECoopHackRope, L"Echelon")
};

#endif // CAMPAIGN_GAME_INTERACTIONS_COOP_HACK_ROPE_H
