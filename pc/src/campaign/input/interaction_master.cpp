// interaction_master.cpp -- UInteractionMaster: hands keys, time, messages and drawing to the interactions
#include "../canvas/ucanvas.h"
#include "../core/containers.h"
#include "../engine/client.h"
#include "../engine/event_names.h"
#include "../engine/viewport.h"
#include "../object/class.h"
#include "interactions.h"

// UInteractionMaster::eventProcess_Message: calls the script event Process_Message, whose parameters the script declares.
void UInteractionMaster::eventProcess_Message(const FString &Msg, FLOAT MsgLife, TArray<UInteraction *> InteractionArray)
{
    struct {
        FString Msg;
        FLOAT MsgLife;
        TArray<UInteraction *> InteractionArray;
    } Parms;
    Parms.Msg = Msg;
    Parms.MsgLife = MsgLife;
    Parms.InteractionArray = InteractionArray;
    ProcessEvent(FindFunctionChecked(ENGINE_Process_Message), &Parms);
}

// UInteractionMaster::eventProcess_Tick: calls the script event Process_Tick, whose parameters the script declares.
void UInteractionMaster::eventProcess_Tick(TArray<UInteraction *> InteractionArray, FLOAT DeltaTime)
{
    struct {
        TArray<UInteraction *> InteractionArray;
        FLOAT DeltaTime;
    } Parms;
    Parms.InteractionArray = InteractionArray;
    Parms.DeltaTime = DeltaTime;
    ProcessEvent(FindFunctionChecked(ENGINE_Process_Tick), &Parms);
}

// UInteractionMaster::eventProcess_PostRender: calls the script event Process_PostRender, whose parameters the script declares.
void UInteractionMaster::eventProcess_PostRender(TArray<UInteraction *> InteractionArray, UCanvas *Canvas)
{
    struct {
        TArray<UInteraction *> InteractionArray;
        UCanvas *Canvas;
    } Parms;
    Parms.InteractionArray = InteractionArray;
    Parms.Canvas = Canvas;
    ProcessEvent(FindFunctionChecked(ENGINE_Process_PostRender), &Parms);
}

// UInteractionMaster::eventProcess_PreRender: calls the script event Process_PreRender, whose parameters the script declares.
void UInteractionMaster::eventProcess_PreRender(TArray<UInteraction *> InteractionArray, UCanvas *Canvas)
{
    struct {
        TArray<UInteraction *> InteractionArray;
        UCanvas *Canvas;
    } Parms;
    Parms.InteractionArray = InteractionArray;
    Parms.Canvas = Canvas;
    ProcessEvent(FindFunctionChecked(ENGINE_Process_PreRender), &Parms);
}

// UInteractionMaster::eventProcess_KeyEvent: calls the script event Process_KeyEvent, whose parameters the script declares.
UBOOL UInteractionMaster::eventProcess_KeyEvent(TArray<UInteraction *> InteractionArray, BYTE &Key, BYTE &Action, FLOAT Delta)
{
    struct {
        TArray<UInteraction *> InteractionArray;
        BYTE Key;
        BYTE Action;
        FLOAT Delta;
        UBOOL ReturnValue;
    } Parms;
    Parms.ReturnValue = 0;
    Parms.InteractionArray = InteractionArray;
    Parms.Key = Key;
    Parms.Action = Action;
    Parms.Delta = Delta;
    ProcessEvent(FindFunctionChecked(ENGINE_Process_KeyEvent), &Parms);
    Key = Parms.Key;
    Action = Parms.Action;
    return Parms.ReturnValue;
}

// UInteractionMaster::eventProcess_KeyType: calls the script event Process_KeyType, whose parameters the script declares.
UBOOL UInteractionMaster::eventProcess_KeyType(TArray<UInteraction *> InteractionArray, BYTE &Key)
{
    struct {
        TArray<UInteraction *> InteractionArray;
        BYTE Key;
        UBOOL ReturnValue;
    } Parms;
    Parms.ReturnValue = 0;
    Parms.InteractionArray = InteractionArray;
    Parms.Key = Key;
    ProcessEvent(FindFunctionChecked(ENGINE_Process_KeyType), &Parms);
    Key = Parms.Key;
    return Parms.ReturnValue;
}

// UInteractionMaster::ProcessKeyType: returns whether an interaction has used the typed character. The name is invented.
UBOOL UInteractionMaster::ProcessKeyType(INT Key)
{
    BYTE KeyByte = Key;
    if (eventProcess_KeyType(GlobalInteractions, KeyByte)) {
        return 1;
    }
    for (INT i = 0; i < Client->Viewports.Num(); i++) {
        if (eventProcess_KeyType(Client->Viewports(i)->LocalInteractions, KeyByte)) {
            return 1;
        }
    }
    return 0;
}

// UInteractionMaster::ProcessKeyEvent: returns whether an interaction has used the key. The name is invented.
UBOOL UInteractionMaster::ProcessKeyEvent(INT Key, INT Action, FLOAT Delta, UPlayer *Player)
{
    BYTE KeyByte = Key;
    BYTE ActionByte = Action;
    if (eventProcess_KeyEvent(GlobalInteractions, KeyByte, ActionByte, Delta)) {
        return 1;
    }
    return eventProcess_KeyEvent(Player->LocalInteractions, KeyByte, ActionByte, Delta) != 0;
}

// UInteractionMaster::ProcessTick: hands the time that has passed to every interaction. The name is invented.
void UInteractionMaster::ProcessTick(FLOAT DeltaTime)
{
    eventProcess_Tick(GlobalInteractions, DeltaTime);
    for (INT i = 0; i < Client->Viewports.Num(); i++) {
        eventProcess_Tick(Client->Viewports(i)->LocalInteractions, DeltaTime);
    }
}

// UInteractionMaster::ProcessPreRender: before the frame of a player is drawn. The name is invented.
void UInteractionMaster::ProcessPreRender(UViewport *Viewport)
{
    eventProcess_PreRender(Viewport->LocalInteractions, Viewport->Canvas);
    eventProcess_PreRender(GlobalInteractions, Viewport->Canvas);
}

// UInteractionMaster::ProcessPostRender: after the frame of a player is drawn. The name is invented.
void UInteractionMaster::ProcessPostRender(UViewport *Viewport)
{
    eventProcess_PostRender(Viewport->LocalInteractions, Viewport->Canvas);
    eventProcess_PostRender(GlobalInteractions, Viewport->Canvas);
}
