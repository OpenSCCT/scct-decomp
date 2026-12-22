// versus_gui_events.cpp -- script events and delegates of the GUI classes that the native code
// calls
//
// Classes, members and parameters are those of the script packages. The name indexes are the
// engine's hard-coded ones, which the packages' name registrations bind to these strings.
#include "versus_build.h"
#include "unreal_types.h"

enum EName {
    NAME_OnClick           = 0xce86,
    NAME_ChangeHint        = 0xcfb6,
    NAME_GetMenuFont       = 0xd1db,
    NAME_OnNeedRawKeyPress = 0xd1fc
};

class FName {
public:
    FName(EName Name) : Index(Name) {}
    INT Index;
};

class FString {
public:
    FString() : Data(0), ArrayNum(0), ArrayMax(0) {}
    ~FString();
    FString &operator=(const FString &Other);

    void *Data;
    INT   ArrayNum;
    INT   ArrayMax;
};

class UObject;
class UFunction;
class UGUIFont;

struct FScriptDelegate {
    UObject *Object;
    INT      FunctionName;
};

class UObject {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void ProcessEvent(UFunction *Function, void *Parms, void *Result = 0);
    virtual void ProcessDelegate(FName DelegateName, FScriptDelegate *Delegate, void *Parms,
                                 void *Result = 0);

    INT  Index;
    BYTE unk_8[0x28 - 0x8];

    UFunction *FindFunctionChecked(FName InName, INT Global = 0);
};

// GUI.GUIComponent
class UGUIComponent;
struct UGUIComponent_eventOnClick_Parms {
    UGUIComponent *Sender;
    BITFIELD       ReturnValue;
};
class UGUIComponent : public UObject {
public:
    BYTE            unk_28[0x130 - 0x28];
    FScriptDelegate __OnClick__Delegate;

    BITFIELD delegateOnClick(UGUIComponent *Sender);
};

// GUI.GUIPage
struct UGUIPage_eventChangeHint_Parms {
    FString NewHint;
};
class UGUIPage : public UGUIComponent {
public:
    void eventChangeHint(const FString &NewHint);
};

// GUI.GUIController
struct UGUIController_eventOnNeedRawKeyPress_Parms {
    BYTE     NewKey;
    BITFIELD ReturnValue;
};
struct UGUIController_eventGetMenuFont_Parms {
    FString   FontName;
    UGUIFont *ReturnValue;
};
class UGUIController : public UObject {
public:
    BYTE            unk_28[0xe8c - 0x28];
    FScriptDelegate __OnNeedRawKeyPress__Delegate;

    BITFIELD delegateOnNeedRawKeyPress(BYTE NewKey);
    UGUIFont *eventGetMenuFont(const FString &FontName);
};

// UGUIComponent::delegateOnClick
BITFIELD UGUIComponent::delegateOnClick(UGUIComponent *Sender)
{
    UGUIComponent_eventOnClick_Parms Parms;
    Parms.Sender = Sender;
    Parms.ReturnValue = 0;
    ProcessDelegate(NAME_OnClick, &__OnClick__Delegate, &Parms);
    return Parms.ReturnValue;
}

// UGUIPage::eventChangeHint
void UGUIPage::eventChangeHint(const FString &NewHint)
{
    UGUIPage_eventChangeHint_Parms Parms;
    Parms.NewHint = NewHint;
    ProcessEvent(FindFunctionChecked(NAME_ChangeHint), &Parms);
}

// UGUIController::delegateOnNeedRawKeyPress
BITFIELD UGUIController::delegateOnNeedRawKeyPress(BYTE NewKey)
{
    UGUIController_eventOnNeedRawKeyPress_Parms Parms;
    Parms.NewKey = NewKey;
    Parms.ReturnValue = 0;
    ProcessDelegate(NAME_OnNeedRawKeyPress, &__OnNeedRawKeyPress__Delegate, &Parms);
    return Parms.ReturnValue;
}

// UGUIController::eventGetMenuFont
UGUIFont *UGUIController::eventGetMenuFont(const FString &FontName)
{
    UGUIController_eventGetMenuFont_Parms Parms;
    Parms.ReturnValue = 0;
    Parms.FontName = FontName;
    ProcessEvent(FindFunctionChecked(NAME_GetMenuFont), &Parms);
    return Parms.ReturnValue;
}

// Scaffolding for the link, not part of the unit.
BITFIELD Driver_GuiEvents(UGUIComponent *Component, UGUIPage *Page, UGUIController *Controller,
                          const FString *Text, UGUIFont **Fonts)
{
    BITFIELD Result = Component->delegateOnClick(Component);
    Result += Controller->delegateOnNeedRawKeyPress((BYTE)Text->ArrayNum);
    Page->eventChangeHint(Text[0]);
    Page->eventChangeHint(Text[1]);
    Fonts[0] = Controller->eventGetMenuFont(Text[2]);
    Fonts[1] = Controller->eventGetMenuFont(Text[3]);
    return Result;
}
