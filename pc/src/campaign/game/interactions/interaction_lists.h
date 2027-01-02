// interaction_lists.h -- UGlobalInteractionManager with its members: which player can use which
// objects
#ifndef CAMPAIGN_GAME_INTERACTIONS_INTERACTION_LISTS_H
#define CAMPAIGN_GAME_INTERACTIONS_INTERACTION_LISTS_H

#include "interact_object.h"
#include "interaction_manager.h"
#include "../../actor/controllers.h"
#include "../../actor/pawns.h"

// What one player uses at the moment. The names of the structure and its members are invented.
struct FPlayerInteractions {
    FPlayerInteractions *Next;
    FPlayerInteractions *Previous;
    APlayerController *Player;
    TArray<AEInteractObject *> Used;
    AEInteractObject *Shared;

    FPlayerInteractions() : Next(0), Previous(0), Player(0), Used(0), Shared(0) {}
};

// An interaction that both players must start within two seconds. The names are invented.
#pragma pack(push, 4)
struct FTimedInteraction {
    INT InteractionID;
    DOUBLE StartTime;
    AEInteractObject *Object;
};
#pragma pack(pop)

// VIEW: part of UGlobalInteractionManager, to be joined with global_interaction_manager.h
// Engine.GlobalInteractionManager: 0x44 bytes. The names of the members are invented.
class UGlobalInteractionManager : public UObject {
public:
    INT PlayerCount;
    FTimedInteraction Timed;
    INT unk_3c;
    FPlayerInteractions *Players;

    virtual void Destroy();                                                     // 9

    void InitInteract(UEInteractionManager *Manager, AEInteractObject *Object);     // 0x9ea60
    void Interact(UEInteractionManager *Manager, AEInteractObject *Object);         // 0x9e9b0
    void PostInteract(UEInteractionManager *Manager, AEInteractObject *Object);     // 0x9ddb0
    void AddPlayer(APlayerController *Player);                                  // 0x9f590
    void RemovePlayer(APlayerController *Player);                               // 0x9f640
    void Tick();                                                                // 0x9ed40
};

// VIEW: part of UEngine, to be joined with ../../engine/engine.h
class UEngine : public UObject {
public:
    UBOOL IsOnline();                                       // 0x6950, the name is invented
};

#endif // CAMPAIGN_GAME_INTERACTIONS_INTERACTION_LISTS_H
