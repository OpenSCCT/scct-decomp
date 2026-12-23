// engine/interactions.h -- the objects that see input and draw over the level
//
// Members and event parameters are those that the retail script packages record, sizes and bases
// those of the class registrations. UInteractions and UInteractionMaster add no virtual function
// to UObject; UInteraction adds six.
#ifndef VERSUS_ENGINE_INTERACTIONS_H
#define VERSUS_ENGINE_INTERACTIONS_H

#include "../core/containers.h"
#include "../core/string_no_init.h"
#include "../object/object.h"
#include "../script/script_delegate.h"
#include "../input/input_keys.h"

class UCanvas;
class UClient;
class UFont;
class UInteractionMaster;
class UMaterial;
class UPlayer;

// Engine.Interactions: 0x28 bytes
class UInteractions : public UObject {
public:
    virtual ~UInteractions();
    static void InternalConstructor(void *Mem);
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// Engine.Interaction: 0x34 bytes
class UInteraction : public UInteractions {
public:
    virtual ~UInteraction();
    static void InternalConstructor(void *Mem);

    virtual void NativeMessage(const FString Msg, FLOAT MsgLife);       // slot 22
    virtual UBOOL NativeKeyType(BYTE &iKey, TCHAR Unicode);
    virtual UBOOL NativeKeyEvent(BYTE &iKey, BYTE &State, FLOAT Delta);
    virtual void NativeTick(FLOAT DeltaTime);
    virtual void NativePreRender(UCanvas *Canvas);
    virtual void NativePostRender(UCanvas *Canvas);                     // slot 27

    void eventInitialized() { ProcessEvent(FindFunctionChecked(NAME_Initialized, 0), 0, 0); }

    void execInitialize(FFrame &Stack, void *const Result);
    void execConsoleCommand(FFrame &Stack, void *const Result);
    void execWorldToScreen(FFrame &Stack, void *const Result);
    void execScreenToWorld(FFrame &Stack, void *const Result);
    void execEnableCommandFilter(FFrame &Stack, void *const Result);
    void execDisableCommandFilter(FFrame &Stack, void *const Result);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    BITFIELD bActive : 1;
    BITFIELD bVisible : 1;
    BITFIELD bRequiresTick : 1;
    BITFIELD bNativeEvents : 1;
    UPlayer *ViewportOwner;
    UInteractionMaster *Master;
};

// Engine.InteractionMaster: 0x44 bytes. It hands each event to the interactions of a player and
// then to the global ones.
class UInteractionMaster : public UInteractions {
public:
    virtual ~UInteractionMaster();
    static void InternalConstructor(void *Mem);

    UBOOL MasterProcessKeyType(EInputKey iKey, TCHAR Unicode);
    UBOOL MasterProcessKeyEvent(EInputKey iKey, EInputAction State, FLOAT Delta);
    void MasterProcessTick(FLOAT DeltaTime);
    void MasterProcessPreRender(UCanvas *Canvas);
    void MasterProcessPostRender(UCanvas *Canvas);
    void MasterProcessMessage(const FString &Msg, FLOAT MsgLife);

    UInteraction *eventAddInteraction(FName PackageName, FName InteractionName, UPlayer *AttachTo);
    UBOOL eventProcess_KeyType(TArray<UInteraction *> InteractionArray, BYTE &Key,
        const FString &Unicode);
    UBOOL eventProcess_KeyEvent(TArray<UInteraction *> InteractionArray, BYTE &Key, BYTE &Action,
        FLOAT Delta);
    void eventProcess_Tick(TArray<UInteraction *> InteractionArray, FLOAT DeltaTime);
    void eventProcess_PreRender(TArray<UInteraction *> InteractionArray, UCanvas *Canvas);
    void eventProcess_PostRender(TArray<UInteraction *> InteractionArray, UCanvas *Canvas);
    void eventProcess_Message(const FString &Msg, FLOAT MsgLife,
        TArray<UInteraction *> InteractionArray);

    void execTravel(FFrame &Stack, void *const Result);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    UClient *Client;
    UInteraction *BaseMenu;
    UInteraction *Console;
    TArrayNoInit<UInteraction *> GlobalInteractions;
    BITFIELD bRequireRawJoystick : 1;
};

struct FBaseGUIController_CloseMenu_Parms {
    BITFIELD bCanceled;
    FName    fnameParam;
    FString  Param1;
    FString  Param2;
    BITFIELD ReturnValue;

    __declspec(noinline) ~FBaseGUIController_CloseMenu_Parms() {}   // out of line in retail
};

// Engine.BaseGUIController: 0xc50 bytes. The menus' controller, as far as the engine knows it.
class UBaseGUIController : public UInteraction {
public:
    UBaseGUIController();
    virtual ~UBaseGUIController();
    static void InternalConstructor(void *Mem);

    void FillMapList();

    void eventInitializeController()
    {
        ProcessEvent(FindFunction(NAME_InitializeController, 0), 0, 0);
    }

    BITFIELD eventCloseMenu(BITFIELD bCanceled, FName fnameParam, const FString &Param1,
        const FString &Param2)
    {
        FBaseGUIController_CloseMenu_Parms Parms;
        Parms.ReturnValue = 0;
        Parms.bCanceled = bCanceled;
        Parms.fnameParam = fnameParam;
        Parms.Param1 = Param1;
        Parms.Param2 = Param2;
        ProcessEvent(FindFunctionChecked(NAME_CloseMenu, 0), &Parms, 0);
        return Parms.ReturnValue;
    }

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    FStringNoInit LocalizedKeyName[256];
    UMaterial *DefaultPens[3];
    INT SaveOfOldPage;
    BITFIELD bFirstTime : 1;
    BITFIELD bInGame : 1;
    BITFIELD bInMatch : 1;
    BITFIELD bNewProfile : 1;
    FScriptDelegate __OnAdminReply__Delegate;
};

// Engine.Console: 0x1ec bytes
class UConsole : public UInteraction {
public:
    UConsole();
    virtual ~UConsole();
    static void InternalConstructor(void *Mem);
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    BYTE ConsoleKey;
    INT HistoryTop;
    INT HistoryBot;
    INT HistoryCur;
    FStringNoInit TypedStr;
    FStringNoInit History[16];
    INT CmdHistoryTop;
    INT CmdHistoryBot;
    INT CmdHistoryCur;
    FStringNoInit CmdHistory[16];
    INT iEnterEventCount;
    BITFIELD bTyping : 1;
    BITFIELD bIgnoreKeys : 1;
    BITFIELD bSayCommand : 1;
    BITFIELD bTeamSayCommand : 1;
    BITFIELD bFirstKey : 1;
    BYTE ExitKey;
    UFont *MyFont;
};

// The interaction that runs the Magma menus, an Engine.MagmaInteraction. The name is invented.
extern UInteraction *GMagmaInteraction;

#endif // VERSUS_ENGINE_INTERACTIONS_H
