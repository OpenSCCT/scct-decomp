// viewport_objects.cpp -- UViewport: its construction, its end, its menus and the list of its players
#include "viewport_construction_views.h"
#include "client.h"
#include "engine.h"
#include "event_names.h"
#include "../canvas/ucanvas.h"
#include "../core/app_text.h"
#include "../core/fstring_inline.h"
#include "../input/input.h"
#include "../menus/magma_interaction.h"
#include "../render/render_device.h"
#include "../render/render_interface.h"
#include "../sound/audio_subsystem.h"

// What the mouse can hit in an editor viewport: a header in front of the description. The name of the class is in its
// allocations, the members are invented.
struct HHitProxy {
    const void *Methods;
    INT Size;
};

// VIEW: part of UInteractionMaster, to be joined with input/interactions.h
class UInteractionMasterEvents : public UInteractionMaster {
public:
    UInteraction *eventAddInteraction(const FString &InteractionName, UPlayer *AttachTo);
};

// VIEW: part of UViewport, to be joined with engine/viewport.h
class UHitViewport : public UViewport {
public:
    void PushHit(HHitProxy &Hit, INT Count);
    void PopHit(INT Option1, INT Option2);
};

// VIEW: part of USCMagmaInteraction, to be joined with menus/magma_interaction.h. The name of the slot is invented.
class UStartedMenu : public USCMagmaInteraction {
public:
    virtual UBOOL Start(UEngine *Engine);        // slot 24
};

// VIEW: part of UInput, to be joined with input/input.h
class UInputClassView : public UInput {
public:
    DECLARE_LAZY_CLASS_IN(UInputClassView, L"Engine")
};

// ActorInputSelector::ActorInputSelector
//
// Starts with no player. The class is named by the tag of its allocation, "ActorInputSelector".
ActorInputSelector::ActorInputSelector(UViewport *InViewport) : Viewport(InViewport)
{
    unk_10 = ParseParam(appCmdLine(), L"CAM") ? 1 : -1;
}

// ActorInputSelector::~ActorInputSelector
//
// Gives up the list of players (called when the viewport ends; named after its class).
ActorInputSelector::~ActorInputSelector()
{
    Players.Empty();
}

// ActorInputSelector::AddPlayer
//
// Adds a player ("viewPortPlayer" is the tag of the allocation) and returns its index; the name is invented.
INT ActorInputSelector::AddPlayer()
{
    FViewportPlayer *Player = new(L"viewPortPlayer") FViewportPlayer;
    if (Player)
        Players.AddItem(Player);
    return Players.Num() - 1;
}

// UViewport::Serialize
//
// Hands a text of the log to the interactions as a message (slot 0 of the FOutputDevice table of UViewport).
void UViewport::Serialize(const TCHAR *Text, EName Event)
{
    if (InteractionMaster) {
        FString Message(Text);
        InteractionMaster->ProcessMessage(Message, Event);
    }
}

// UViewport::PushHit
//
// Notes what the following drawing stands for and tells the render interface (name from the hit proxies it takes; invented).
void UHitViewport::PushHit(HHitProxy &Hit, INT Count)
{
    Hit.Size = Count;
    unk_1b0.AddItem(Count);
    RI->VirtualSlot7((INT)&Hit, Count);
}

// UViewport::PopHit
//
// Takes the last hit proxy back (the counterpart of PushHit at 0x146580; the name is invented).
void UHitViewport::PopHit(INT Option1, INT Option2)
{
    RI->VirtualSlot8(unk_1b0.Pop(), Option1, Option2);
}

// UInteractionMaster::eventAddInteraction
//
// Calls the script event AddInteraction, whose parameters the script declares.
UInteraction *UInteractionMasterEvents::eventAddInteraction(const FString &InteractionName, UPlayer *AttachTo)
{
    struct {
        FString InteractionName;
        UPlayer *AttachTo;
        UInteraction *ReturnValue;
    } Parms;
    Parms.ReturnValue = 0;
    Parms.InteractionName = InteractionName;
    Parms.AttachTo = AttachTo;
    ProcessEvent(FindFunctionChecked(ENGINE_AddInteraction), &Parms);
    return Parms.ReturnValue;
}

// UViewport::VirtualSlot64
//
// Opens the menu interaction of a kind (slot 64 of UViewport; the settings of the game name the three classes).
UBOOL UViewport::VirtualSlot64(INT Kind, BYTE Option2, UBOOL Option3, UBOOL Option4)
{
    if (!InteractionMaster)
        return 0;
    UInteraction *Menu = 0;
    switch (Kind) {
    case 1: {
        FString Name(L"ini:Engine.Engine.PREGameMenuInteraction");
        Menu = ((UInteractionMasterEvents *)InteractionMaster)->eventAddInteraction(Name, this);
        break;
    }
    case 2: {
        FString Name(L"ini:Engine.Engine.SPGameMenuInteraction");
        Menu = ((UInteractionMasterEvents *)InteractionMaster)->eventAddInteraction(Name, this);
        break;
    }
    case 3: {
        FString Name(L"ini:Engine.Engine.MPGameMenuInteraction");
        Menu = ((UInteractionMasterEvents *)InteractionMaster)->eventAddInteraction(Name, this);
        break;
    }
    }
    if (!Menu)
        return 0;
    MenuInteraction = Menu;
    MenuKind = Kind;
    Menu->bVisible = Option3;
    MenuInteraction->bActive = Option4;
    ((USCMagmaInteraction *)MenuInteraction)->m_eMenuPage = Option2;
    return ((UStartedMenu *)MenuInteraction)->Start(((UClient *)GetOuter())->Engine);
}

// UViewport::VirtualSlot29
//
// Passes a setting on to the input of the first player (slot 29 of UViewport).
void UViewport::VirtualSlot29(INT Option)
{
    if (Input)
        *(INT *)((BYTE *)Input + 0xebc) = Option;
}

// UViewport::Destroy
//
// Ends everything the viewport owns (slot 9 of UViewport; called by the Windows viewport's Destroy).
void UViewport::Destroy()
{
    UAudioSubsystem *Audio = ((UClient *)GetOuter())->Engine->Audio;
    if (Audio && Audio->GetViewport() == this)
        ((UClient *)GetOuter())->Engine->Audio->SetViewport(0);
    MenuInteraction = 0;
    MenuKind = 0;
    unk_74 = 0;
    delete InputSelector;
    delete Console;
    delete Canvas;
    if (RenDev) {
        RenDev->CloseViewport(this);
        if (RenDev != ((UClient *)GetOuter())->Engine->GRenDev)
            delete RenDev;
    }
    CloseWindow();
    ((UClient *)GetOuter())->Viewports.RemoveItem(this);
    UPlayer::Destroy();
}

// UViewport::UViewport
//
// Makes the canvas, the players with their inputs and the first settings (stores the tables of UViewport).
UViewport::UViewport(INT PlayerCount)
{
    ((UClient *)GetOuter())->Viewports.AddItem(this);
    InputSelector = new(L"ActorInputSelector") ActorInputSelector(this);
    unk_68 = 0;
    UClass *CanvasClass = UObject::StaticLoadClass(UCanvas::StaticClass(), 0, L"ini:Engine.Engine.Canvas", 0, 1, 0);
    Canvas = Cast<UCanvas>(UObject::StaticConstructObject(CanvasClass, UObject::GetTransientPackage()));
    Canvas->Init(this);
    UClass *InputClass = UObject::StaticLoadClass(UInputClassView::StaticClass(), 0, L"ini:Engine.Engine.Input", 0, 1, 0);
    for (INT i = 0; i < PlayerCount; i++) {
        InputSelector->AddPlayer();
        UInput *NewInput = (UInput *)UObject::StaticConstructObject(InputClass, UObject::GetTransientPackage());
        InputSelector->SetInput(i, NewInput);
    }
    Input = InputSelector->GetFirstInput();
    LastUpdateTime = ((UClient *)GetOuter())->Engine->GetSeconds();
    unk_cc = GDefaultVector;
    unk_108 = GDefaultVector;
    unk_114 = GDefaultVector;
    unk_9c = unk_a0 = 1.f;
    unk_120 = 0;
    unk_128 = 0;
    unk_124 = 0;
    ColorBytes = 4;
    unk_98 = 0;
    unk_94 = 0;
    unk_150 = 0;
    unk_154 = 1.66f;
    InteractionMaster = ((UClient *)GetOuter())->InteractionMaster;
    if (InteractionMaster)
        Console = InteractionMaster->Console;
    unk_fc = 1;
    unk_1dc = 1;
    unk_1e0 = 0x400;
    unk_1e4 = 0x400;
    MenuInteraction = 0;
    MenuKind = 0;
    unk_74 = 0;
    unk_100 = 0;
    unk_1d8 = 0;
    unk_1ec = 0;
    unk_1e8 = 0;
    unk_1d4 = 0;
}
