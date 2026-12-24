// coop_interact_object.h -- AECoopInteractObject
#ifndef CAMPAIGN_GAME_INTERACTIONS_COOP_INTERACT_OBJECT_H
#define CAMPAIGN_GAME_INTERACTIONS_COOP_INTERACT_OBJECT_H

#include "interact_object.h"
#include "../../engine/event_names.h"

class AEInteractObject;
class APlayerController;

// Engine.ECoopInteractObject.IEPCInfo: 0x8 bytes
struct FIEPCInfo {
    APlayerController *EPC;
    AEInteractObject *ExitInteract;
};

// Engine.ECoopInteractObject: 0x2e8 bytes, 176 virtual functions
class AECoopInteractObject : public AEInteractObject {
public:
    DWORD IsMaster : 1;
    DWORD SyncInteraction : 1;
    DWORD Synched : 1;
    APlayerController *PeerPC;
    FName JumpState;
    FName MasterAnimation[2];
    FName SlaveAnimation[2];
    FName UsedAnimation;

    virtual ~AECoopInteractObject() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void PostBeginPlay();

    // New virtual functions, with their slots.
    virtual UBOOL IsValidCoopInteraction();  // 175

    // Events that the scripts define.
    void eventSetup(UBOOL master, APlayerController *peer)
    {
        struct {
            UBOOL master;
            APlayerController *peer;
        } Parms;
        Parms.master = master;
        Parms.peer = peer;
        ProcessEvent(FindFunctionChecked(ENGINE_Setup), &Parms);
    }

    DECLARE_LAZY_CLASS_IN(AECoopInteractObject, L"Engine")
};

#endif // CAMPAIGN_GAME_INTERACTIONS_COOP_INTERACT_OBJECT_H
