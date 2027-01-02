// interaction_views.h -- what the natives of the interactions need beside interactions.h
#ifndef CAMPAIGN_INPUT_INTERACTION_VIEWS_H
#define CAMPAIGN_INPUT_INTERACTION_VIEWS_H

#include "interactions.h"
#include "../actor/controllers.h"
#include "../engine/client.h"
#include "../engine/viewport.h"
#include "../script/script_params.h"

// VIEW: part of UInteractionMaster, to be joined with interactions.h
class CInteractionMasterNatives : public UInteractionMaster {
public:
    UBOOL Exec(const TCHAR *Cmd, FOutputDevice &Ar);                // 0x10b700
    void execTravel(FFrame &Stack, void *const Result);
};

// VIEW: part of UInteraction, to be joined with interactions.h
class CInteractionNatives : public UInteraction {
public:
    // Gives the point in the world that lies under a point of the screen, and the place of the camera.
    AActor *ScreenToWorld(const FVector &Screen, FVector &World, FVector &Camera);      // 0x10d050
    UBOOL ConsoleCommand(FString S);

    void execWorldToScreen(FFrame &Stack, void *const Result);
    void execScreenToWorld(FFrame &Stack, void *const Result);

    // The viewport of the player, or the first one of the client.
    UViewport *GetViewport() const
    {
        return ViewportOwner ? (UViewport *)ViewportOwner : IMaster->Client->Viewports(0);
    }
};

#endif // CAMPAIGN_INPUT_INTERACTION_VIEWS_H
