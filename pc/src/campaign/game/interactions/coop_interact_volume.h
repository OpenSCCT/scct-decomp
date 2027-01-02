// coop_interact_volume.h -- AECoopInteractVolume
#ifndef CAMPAIGN_GAME_INTERACTIONS_COOP_INTERACT_VOLUME_H
#define CAMPAIGN_GAME_INTERACTIONS_COOP_INTERACT_VOLUME_H

#include "../../actor/volumes.h"
#include "../../actor/pawns.h"

class UClass;
enum _CoopInteraction {
    DualRappellingUpStart,
    DualRappellingUpFinish,
    HangoverWithRope,
    ClimbOnTeammateShoulders,
};

// Echelon.ECoopInteractVolume: 0x3e4 bytes, 168 virtual functions
class AECoopInteractVolume : public APhysicsVolume {
public:
    BYTE CoopInteraction;  // _CoopInteraction
    FLOAT Limit;
    FLOAT RopeLength;
    DWORD bAlignAtCenter : 1;
    FSPatternTrigger ActionInitiated;
    FSPatternTrigger ActionCompleted;
    FSPatternTrigger ActionAborted;
    UClass *RappellingInitClass;  // class<Engine.ECoopInteractObject>
    UClass *RappellingFinishClass;  // class<Engine.ECoopInteractObject>
    UClass *HangOverClass;  // class<Engine.ECoopInteractObject>
    UClass *TeammateShoulderClass;  // class<Engine.ECoopInteractObject>
    UClass *ExitInteractClass;  // class<Echelon.EExitInteraction>

    virtual ~AECoopInteractVolume() { ConditionalDestroy(); }

    DECLARE_LAZY_CLASS_IN(AECoopInteractVolume, L"Echelon")
};

#endif // CAMPAIGN_GAME_INTERACTIONS_COOP_INTERACT_VOLUME_H
