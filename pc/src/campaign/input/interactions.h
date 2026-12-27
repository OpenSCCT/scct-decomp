// interactions.h -- UInteractions and UInteraction, what takes part in the keys and the drawing of a viewport
#ifndef CAMPAIGN_INPUT_INTERACTIONS_H
#define CAMPAIGN_INPUT_INTERACTIONS_H

#include "../core/containers.h"
#include "../object/class.h"

class UCanvas;
class UClient;
class UInteractionMaster;
class UPlayer;
class UViewport;

extern FName name_Initialized;     // constructed from the retail name "Initialized"

// Engine.Interactions: 0x28 bytes, 24 virtual functions
class UInteractions : public UObject {
public:
    virtual ~UInteractions();

    DECLARE_LAZY_CLASS_IN(UInteractions, L"Engine")
};

// Engine.Interaction: 0x34 bytes, 24 virtual functions
class UInteraction : public UInteractions {
public:
    virtual ~UInteraction();

    DWORD                bActive : 1;       // 0x28
    DWORD                bVisible : 1;
    DWORD                bRequiresTick : 1;
    UPlayer             *ViewportOwner;     // 0x2c
    UInteractionMaster  *IMaster;           // 0x30

    UBOOL ConsoleCommand(FString S);
    void eventInitialized();

    void execConsoleCommand(FFrame &Stack, void *const Result);
    void execInitialize(FFrame &Stack, void *const Result);
};

// Engine.InteractionMaster: 0x40 bytes, 24 virtual functions. Hands every event to the interactions of all players and
// of one.
class UInteractionMaster : public UInteractions {
public:
    virtual ~UInteractionMaster();

    void eventProcess_Message(const FString &Msg, FLOAT MsgLife, TArray<UInteraction *> InteractionArray);     // 0x10c080
    void eventProcess_Tick(TArray<UInteraction *> InteractionArray, FLOAT DeltaTime);                   // 0x10c1a0
    void eventProcess_PostRender(TArray<UInteraction *> InteractionArray, UCanvas *Canvas);             // 0x10c250
    void eventProcess_PreRender(TArray<UInteraction *> InteractionArray, UCanvas *Canvas);              // 0x10c300
    UBOOL eventProcess_KeyEvent(TArray<UInteraction *> InteractionArray, BYTE &Key, BYTE &Action, FLOAT Delta); // 0x10c3b0
    UBOOL eventProcess_KeyType(TArray<UInteraction *> InteractionArray, BYTE &Key);                     // 0x10c490

    // Each hands one event to the interactions of all players and to those of one. The names are invented.
    UBOOL ProcessKeyType(INT Key);                          // 0x10c620
    UBOOL ProcessKeyEvent(INT Key, INT Action, FLOAT Delta, UPlayer *Player);       // 0x10c6a0

    void ProcessTick(FLOAT DeltaTime);                      // 0x10c720
    void ProcessPreRender(UViewport *Viewport);             // 0x10c780
    void ProcessPostRender(UViewport *Viewport);            // 0x10c7c0
    void ProcessMessage(const FString &Msg, FLOAT MsgLife); // 0x10c800

    UClient                 *Client;                // 0x28
    UInteraction            *BaseMenu;              // 0x2c
    UInteraction            *Console;               // 0x30
    TArray<UInteraction *>   GlobalInteractions;    // 0x34
};

#endif // CAMPAIGN_INPUT_INTERACTIONS_H
