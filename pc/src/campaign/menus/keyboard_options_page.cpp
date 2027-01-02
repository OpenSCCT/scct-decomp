// keyboard_options_page.cpp -- the page on which the player chooses the keys of the game
#include "string_cleanup.h"
#include "keyboard_options_page.h"
#include "in_game_session.h"
#include "../actor/player_input.h"
#include "../core/app_text.h"
#include "../core/compiled_out_check.h"
#include "../core/config_cache.h"
#include "../engine/client.h"
#include "../engine/engine.h"

// The names of the pages and their widgets, as numbers.
extern const magma::Id KeyboardPageName;            // P_Controls_keyboard
extern const magma::Id KeyPopupName;                // P_Controls_Popup_Selection
extern const magma::Id TitleListName;               // Lst_ControlTitles
extern const magma::Id NameListName;                // Lst_ControlNames
extern const magma::Id ItemAName;                   // Lst_ControlItemA
extern const magma::Id ItemBName;                   // Lst_ControlItemB
extern const magma::Id ItemCName;                   // Lst_ControlItemC
extern const magma::Id SensitivityName;             // S_Sensitivity
extern const magma::Id SensitivityValueName;        // L_SensitivityValue
extern const magma::Id InvertBoxName;               // B_InvertMouse
extern const magma::Id InvertValueName;             // L_InvertMouseValue
extern const magma::Id JoystickButtonName;

// The commands that have a key, at VA 0x111c24fc to 0x111c256c.
extern const TCHAR *KeysSection;                    // Keys
extern const TCHAR *CommandMoveForward;
extern const TCHAR *CommandMoveBackward;
extern const TCHAR *CommandStrafeLeft;
extern const TCHAR *CommandStrafeRight;
extern const TCHAR *CommandDuck;
extern const TCHAR *CommandZoomIn;
extern const TCHAR *CommandZoomOut;
extern const TCHAR *CommandSwitchHand;
extern const TCHAR *CommandFire;
extern const TCHAR *CommandAltFire;
extern const TCHAR *CommandJump;
extern const TCHAR *CommandInteraction;
extern const TCHAR *CommandReload;
extern const TCHAR *CommandScope;
extern const TCHAR *CommandWhistle;
extern const TCHAR *CommandSwitchAttachment;
extern const TCHAR *CommandOpsatMenu;
extern const TCHAR *CommandZoomToggle;
extern const TCHAR *CommandNightVision;
extern const TCHAR *CommandThermalVision;
extern const TCHAR *CommandEEVMode;
extern const TCHAR *CommandStickyCamMode;
extern const TCHAR *CommandQuickInventory;
extern const TCHAR *CommandShowInGameChat;
extern const TCHAR *CommandCoopAction;
extern const TCHAR *CommandPauseMenu;
extern const TCHAR *CommandQuickSave;
extern const TCHAR *CommandQuickLoad;

// VIEW: part of UInput, to be joined with input/input.h: its class object
struct FInputClass {
    static UClass *PrivateStaticClass;
    static UClass *GetPrivateStaticClassUInput(const TCHAR *Package);
    static void InitializePrivateStaticClassUInput();
    static UClass *StaticClass()
    {
        if (!PrivateStaticClass) {
            PrivateStaticClass = GetPrivateStaticClassUInput(L"Engine");
            InitializePrivateStaticClassUInput();
        }
        return PrivateStaticClass;
    }
};
inline void *operator new(unsigned int, UObject *InOuter, FInputClass *, FName InName = NAME_None, DWORD SetFlags = 0)
{
    return UObject::StaticAllocateObject(FInputClass::StaticClass(), InOuter, InName, SetFlags);
}

// CKeyboardPage::OnEscape: leaves the question for a key, or the page; class and method names are invented
bool CKeyboardPage::OnEscape(magma::Widget &Widget)
{
    bool bHandled = false;
    if (Manager->IsTopPage(Popup)) {
        StopBinding();
        bHandled = true;
    } else if (CSettingsPage::OnEscape(Widget)) {
        return true;
    }
    Manager->bKeyHandled = bHandled;
    return bHandled;
}

// CKeyboardPage::FindWidgets: looks the widgets of the page up by name; class and method names are invented
bool CKeyboardPage::FindWidgets()
{
    magma::Child *Child;
    Page = (magma::Page *)FindArea(Package, KeyboardPageName);
    if (!Page)
        return false;
    Popup = (magma::Page *)FindArea(Package, KeyPopupName);
    if (!Popup)
        return false;
    Child = FindChild(Page, TitleListName);
    if (!Child)
        return false;
    TitleList = (magma::List *)Child->content;
    Child = FindChild(Page, NameListName);
    if (!Child)
        return false;
    NameList = (magma::List *)Child->content;
    ItemA = (magma::Widget *)FindChild(Page, ItemAName);
    if (!ItemA)
        return false;
    ListA = (CKeyList *)ItemA->content;
    ItemB = (magma::Widget *)FindChild(Page, ItemBName);
    if (!ItemB)
        return false;
    ListB = (CKeyList *)ItemB->content;
    ItemC = (magma::Widget *)FindChild(Page, ItemCName);
    if (!ItemC)
        return false;
    ListC = (CKeyList *)ItemC->content;
    Child = FindChild(Page, SensitivityName);
    if (!Child)
        return false;
    Sensitivity = (magma::Slider *)Child->content;
    Child = FindChild(Page, SensitivityValueName);
    if (!Child)
        return false;
    SensitivityText = (magma::Text *)Child->content;
    InvertBox = (magma::CheckButton *)FindChild(Page, InvertBoxName);
    if (!InvertBox)
        return false;
    InvertText = (magma::Text *)FindContent(Page, InvertValueName);
    if (!InvertText)
        return false;
    return true;
}

// CKeyboardPage::Save: uses and keeps what the page shows; class and method names are invented
void CKeyboardPage::Save()
{
    UInput *Input = Manager->GetInput();
    if (Input) {
        for (INT i = 0; i < Commands.Num(); i++) {
            if (!UInput::IsPadKey(i))
                Input->Bindings[i] = Commands(i);
        }
    }
    UPlayerInput *PlayerInput = Manager->GetController()->PlayerInput;
    if (PlayerInput) {
        PlayerInput->bInvertMouseUp = InvertBox->checked;
        PlayerInput->MouseSensitivity = Sensitivity->GetNearestValue();
        if (Manager->GetEngine()->IsOnlineGame()) {
            FMouseMessage Message;
            Message.Number = GetPlayerNumber();
            Message.Sensitivity = PlayerInput->MouseSensitivity;
            Message.bInvert = PlayerInput->bInvertMouseUp;
            SendCoopMessage(7, &Message);
        }
        bChanged = false;
    }
}

// CKeyboardPage::MoveFocus: goes to the same line of another list; class and method names are invented
void CKeyboardPage::MoveFocus(magma::List *From, magma::List *To, magma::Widget *Target, magma::Widget *Source)
{
    if (To && Target && From && !(Source->GetId() == Target->GetId())) {
        short Line = From->selected;
        if (To->Select(Line, false, false)) {
            Source->EndFocus();
            Target->BeginFocus();
        }
    }
}

// CKeyboardPage::ClearLists: removes all lines; class and method names are invented
void CKeyboardPage::ClearLists()
{
    TitleList->Clear();
    NameList->Clear();
    ListA->Clear();
    ListB->Clear();
    ListC->Clear();
    KeysA.Reset();
    KeysB.Reset();
    KeysC.Reset();
}

// CKeyboardPage::OnPageDeactivated: empties the lists and lets the player use the keys; class and method names are
// invented
bool CKeyboardPage::OnPageDeactivated(magma::Page *InPage)
{
    if (InPage->GetId() == Page->GetId()) {
        ClearLists();
        APlayerController *Controller = Manager->GetController();
        Controller->bBlockInput = false;
        return true;
    }
    return false;
}

// CKeyboardPage::AddEmptyKeys: adds a line without keys that nobody can choose; class and method names are invented
void CKeyboardPage::AddEmptyKeys()
{
    INT Line = ListA->AddLine(L"", 0);
    ListB->AddLine(L"", 0);
    ListC->AddLine(L"", 0);
    KeysA.AddItem(0);
    KeysB.AddItem(0);
    KeysC.AddItem(0);
    ListA->DisableLine(Line);
    ListB->DisableLine(Line);
    ListC->DisableLine(Line);
}

// CKeyboardPage::FindKeys: lists the keys that have a command; class and method names are invented
void CKeyboardPage::FindKeys(const TCHAR *Command, TArray<INT> &Keys)
{
    check(Command);
    for (INT i = 0; i < Commands.Num(); i++) {
        if (!UInput::IsPadKey(i) && !appStricmp(Command, *Commands(i))) {
            INT Key = i;
            Keys.AddItem(Key);
        }
    }
}

// CKeyboardPage::CKeyboardPage: remembers the manager; the class name is invented
CKeyboardPage::CKeyboardPage(CMenuManager *InManager)
    : CSettingsPage(InManager), Popup(0), TitleList(0), NameList(0), ListA(0), ListB(0), ListC(0), ItemA(0), ItemB(0),
      ItemC(0), InvertBox(0), InvertText(0), Sensitivity(0), SensitivityText(0), EditedList(0), EditedKeys(0),
      EditedLine(-1), EditedName(-1)
{
}

// CKeyboardPage::~CKeyboardPage: closes the page; the class name is invented
CKeyboardPage::~CKeyboardPage()
{
    Close();
}

// CKeyboardPage::Open: opens the page once and prepares the question for a key; class and method names are invented
bool CKeyboardPage::Open(magma::Package *InPackage)
{
    if (bOpened)
        return true;
    bool bResult = false;
    if (CSettingsPage::Open(InPackage)) {
        Manager->AddCursor(Popup);
        Popup->PushWidgetHandler(CWidgetListener::Handler);
        Popup->PushHandler(CPageListener::Handler);
        Popup->PushWidgetHandler(Manager->SoundHandler);
        TitleList->enabled = false;
        NameList->enabled = false;
        ListA->pressesOnDblClick = true;
        ListB->pressesOnDblClick = true;
        ListC->pressesOnDblClick = true;
        UClient *Client = Manager->GetEngine()->Client;
        TArray<FString> Joysticks;
        if (Client->GetJoystickNames(Joysticks))
            ((magma::Widget *)FindChild(Page, JoystickButtonName))->SetEnabled(true);
        else
            ((magma::Widget *)FindChild(Page, JoystickButtonName))->SetEnabled(false);
        bResult = true;
    }
    bOpened = bResult;
    return bResult;
}

// CKeyboardPage::AddTitle: adds a line with the name of a group; class and method names are invented
void CKeyboardPage::AddTitle(const TCHAR *Text, bool bLocalize)
{
    if (bLocalize)
        TitleList->AddLine(Localize(KeysSection, Text, L"Localization\\PreGame_PC", 0, 0, 1), 0);
    else
        TitleList->AddLine(Text, 0);
    NameList->AddLine(L"", 0);
    AddEmptyKeys();
}

// CKeyboardPage::AddCommand: adds a line with a command and its first three keys; class and method names are invented
void CKeyboardPage::AddCommand(const TCHAR *Text, const TCHAR *Command, bool bLocalize)
{
    TitleList->AddLine(L"", 0);
    TitleList->AddLine(L"", 0);
    if (bLocalize)
        NameList->AddLine(Localize(KeysSection, Text, L"Localization\\PreGame_PC", 0, 0, 1), (magma::Material *)Command);
    else
        NameList->AddLine(Text, (magma::Material *)Command);
    AddEmptyKeys();
    NameList->AddLine(L"", 0);
    TArray<INT> Keys;
    FindKeys(Command, Keys);
    INT KeyA = Keys.Num() >= 1 ? Keys(0) : 0;
    INT KeyB = Keys.Num() >= 2 ? Keys(1) : 0;
    INT KeyC = Keys.Num() >= 3 ? Keys(2) : 0;
    FString Name;
    ((CKeyManager *)Manager)->GetKeyName(KeyA, Name);
    ListA->AddLine(*Name, 0);
    KeysA.AddItem(KeyA);
    ((CKeyManager *)Manager)->GetKeyName(KeyB, Name);
    ListB->AddLine(*Name, 0);
    KeysB.AddItem(KeyB);
    ((CKeyManager *)Manager)->GetKeyName(KeyC, Name);
    ListC->AddLine(*Name, 0);
    KeysC.AddItem(KeyC);
}

// CKeyboardPage::FillLists: shows all commands and their keys; class and method names are invented
void CKeyboardPage::FillLists()
{
    ClearLists();
    AddTitle(L"Title_Move", true);
    AddCommand(L"K_MoveForward", CommandMoveForward, true);
    AddCommand(L"K_MoveBackward", CommandMoveBackward, true);
    AddCommand(L"K_StrafeLeft", CommandStrafeLeft, true);
    AddCommand(L"K_StrafeRight", CommandStrafeRight, true);
    AddCommand(L"K_Jump", CommandJump, true);
    AddCommand(L"K_Duck", CommandDuck, true);
    AddCommand(L"K_Accel", CommandZoomIn, true);
    AddCommand(L"K_Decell", CommandZoomOut, true);
    AddCommand(L"k_BackToWall", CommandSwitchHand, true);
    AddTitle(L"Title_Actions", true);
    AddCommand(L"K_Fire", CommandFire, true);
    AddCommand(L"K_AltFire", CommandAltFire, true);
    AddCommand(L"K_Interaction", CommandInteraction, true);
    AddCommand(L"K_Scope", CommandScope, true);
    AddCommand(L"K_Reload", CommandReload, true);
    AddCommand(L"K_Whistle", CommandWhistle, true);
    AddCommand(L"K_QuickInventory", CommandQuickInventory, true);
    AddCommand(L"K_SwitchAttach", CommandSwitchAttachment, true);
    AddTitle(L"Title_Visions", true);
    AddCommand(L"K_Opsat", CommandOpsatMenu, true);
    AddCommand(L"K_ZoomToggle", CommandZoomToggle, true);
    AddCommand(L"K_NightVision", CommandNightVision, true);
    AddCommand(L"K_HeatVision", CommandThermalVision, true);
    AddCommand(L"K_EEVVision", CommandEEVMode, true);
    AddCommand(L"K_StickyCam", CommandStickyCamMode, true);
    AddTitle(L"Title_Coop", true);
    AddCommand(L"K_ShowChatIngame", CommandShowInGameChat, true);
    AddCommand(L"K_CoopAction", CommandCoopAction, true);
    AddTitle(L"Title_System", true);
    AddCommand(L"K_PauseMenu", CommandPauseMenu, true);
    AddCommand(L"K_QuickSave", CommandQuickSave, true);
    AddCommand(L"K_QuickLoad", CommandQuickLoad, true);
}

// CKeyboardPage::OnPageActivated: fills the lists, or waits for a key; class and method names are invented
bool CKeyboardPage::OnPageActivated(magma::Page *InPage)
{
    if (InPage->GetId() == Page->GetId()) {
        FillLists();
        return true;
    }
    if (InPage->GetId() == Popup->GetId())
        ((CKeyManager *)Manager)->GetKeyListener() = this;
    return true;
}

// CKeyboardPage::RemoveKey: takes a key away from the command that it had; class and method names are invented
void CKeyboardPage::RemoveKey(INT Key, const FString &Command)
{
    if (Command != L"") {
        for (INT i = 0; i < NameList->GetLineCount(); i++) {
            const TCHAR *Name = (const TCHAR *)GetLineNumber(NameList, i);
            if (Name && !appStricmp(*Command, Name)) {
                INT Line = i + 1;
                if (Key == KeysA(Line)) {
                    ListA->SetLineText(Line, L"");
                    KeysA(Line) = 0;
                }
                if (Key == KeysB(Line)) {
                    ListB->SetLineText(Line, L"");
                    KeysB(Line) = 0;
                }
                if (Key == KeysC(Line)) {
                    ListC->SetLineText(Line, L"");
                    KeysA(Line) = 0;
                }
                break;
            }
        }
    }
}

// CKeyboardPage::OnActivate: does what the button says; class and method names are invented
bool CKeyboardPage::OnActivate(magma::Widget &Widget)
{
    bool bHandled = false;
    if (Manager->IsTopPage(Popup))
        return false;
    if (CSettingsPage::OnActivate(Widget))
        return true;
    if (Widget.GetId() == ItemAName) {
        EditedList = ListA;
        EditedKeys = &KeysA;
        bHandled = true;
    } else if (Widget.GetId() == ItemBName) {
        EditedList = ListB;
        EditedKeys = &KeysB;
        bHandled = true;
    } else if (Widget.GetId() == ItemCName) {
        EditedList = ListC;
        EditedKeys = &KeysC;
        bHandled = true;
    } else if (Widget.GetId() == SensitivityName) {
        ShowSensitivity(Sensitivity->GetNearestValue());
        return true;
    } else if (Widget.GetId() == InvertBoxName) {
        ShowInvert(InvertBox->checked);
        return true;
    }
    if (bHandled) {
        APlayerController *Controller = Manager->GetController();
        Controller->bBlockInput = true;
        EditedLine = EditedList->selected;
        EditedName = EditedLine - 1;
        magma::SelectDefaultWidget(Popup);
        Manager->ShowPage(Popup, true, false, 0);
    }
    Manager->bKeyHandled = bHandled;
    return bHandled;
}

// CKeyboardPage::OnKey: gives the chosen line the key; class and method names are invented
UBOOL CKeyboardPage::OnKey(INT Key, INT Action, FLOAT Delta)
{
    if (!Manager->IsTopPage(Popup)) {
        ((CKeyManager *)Manager)->GetKeyListener() = 0;
        return false;
    }
    UInput *Input = Manager->GetInput();
    if (Input && EditedLine != -1 && EditedName != -1) {
        // A mouse button counts when it goes down, a key when it comes up.
        bool bUsable = false;
        if (Action == IST_Press) {
            if (Key == IK_LeftMouse || Key == IK_RightMouse)
                bUsable = true;
        } else if (Action == IST_Release) {
            if (Key != IK_LeftMouse && Key != IK_RightMouse)
                bUsable = true;
        }
        if (bUsable && Key && Key != 0xff && Key != 0x1b && Key != 0x70 && Key != 0x74 && Key != 0x77 && Key != 0x5b
            && Key != 0x5c && Key != 0x5d && Key != 0xe0 && Key != 0xe1 && Key != 0xe2 && Key != 0xe9 && Key != 0xe3
            && Key != 0xe8 && Key != 0xc5 && Key != 0xc4 && Key != 0xc6 && Key != 0xc7 && Input->IsUsableKey(Key)
            && !UInput::IsPadKey(Key)) {
            if ((*EditedKeys)(EditedLine) == 0x1b)
                return false;
            INT OldKey = (*EditedKeys)(EditedLine);
            if (OldKey > 0 && OldKey < 0xff)
                Commands(OldKey) = L"";
            FString OldCommand = Commands(Key);
            Commands(Key) = (const TCHAR *)GetLineNumber(NameList, EditedName);
            RemoveKey(Key, OldCommand);
            FString Name;
            if (((CKeyManager *)Manager)->GetKeyName(Key, Name)) {
                EditedList->SetLineText(EditedLine, *Name);
                (*EditedKeys)(EditedLine) = Key;
            } else {
                EditedList->SetLineText(EditedLine, L"");
                (*EditedKeys)(EditedLine) = 0;
            }
            StopBinding();
            bChanged = true;
            return true;
        }
        return false;
    }
    StopBinding();
    return false;
}

// CKeyboardPage::Refresh: shows the keys in use; class and method names are invented
void CKeyboardPage::Refresh()
{
    UInput *Input = Manager->GetInput();
    if (Input) {
        check(Input);
        Commands.Reset();
        for (INT i = 0; i < 255; i++)
            new (Commands) FString(Input->Bindings[i]);
        UPlayerInput *PlayerInput = Manager->GetController()->PlayerInput;
        if (PlayerInput) {
            ShowInvert(PlayerInput->bInvertMouseUp);
            ShowSensitivity(PlayerInput->MouseSensitivity);
        }
    }
}

// CKeyboardPage::ShowDefaults: shows the keys that the game came with; class and method names are invented
void CKeyboardPage::ShowDefaults()
{
    UInput *Input = ::new (UObject::GetTransientPackage(), (FInputClass *)0) UInput;
    if (Input) {
        check(Input);
        Commands.Reset();
        for (INT i = 0; i < 255; i++)
            new (Commands) FString(Input->Bindings[i]);
    }
    FillLists();
    UBOOL bInvert = false;
    if (GConfig->GetBool(L"Engine.PlayerInput", L"bInvertMouseUp", bInvert, L"SplinterCell3DefaultUser"))
        ShowInvert(bInvert);
    FLOAT Value = 100.0f;
    if (GConfig->GetFloat(L"Engine.PlayerInput", L"MouseSensitivity", Value, L"SplinterCell3DefaultUser"))
        ShowSensitivity(Value);
    bChanged = true;
    delete Input;
}

// CKeyboardPage::OnKeyDown: moves between the three lists or clears a key; class and method names are invented
bool CKeyboardPage::OnKeyDown(magma::Widget &Widget, const magma::KeyEvent &Event)
{
    bool bHandled = false;
    magma::List *From;
    magma::List *To;
    magma::Widget *Target;
    if (Manager->IsTopPage(Page)) {
        INT Key = Event.key;
        if (Key == 0x25) {
            if (Widget.GetId() == ItemA->GetId()) {
                From = ListA;
                To = ListC;
                Target = ItemC;
            } else if (Widget.GetId() == ItemB->GetId()) {
                From = ListB;
                To = ListA;
                Target = ItemA;
            } else if (Widget.GetId() == ItemC->GetId()) {
                From = ListC;
                To = ListB;
                Target = ItemB;
            } else {
                return false;
            }
            MoveFocus(From, To, Target, &Widget);
        } else if (Key == 0x27 || Key == 9) {
            if (Widget.GetId() == ItemA->GetId()) {
                From = ListA;
                To = ListB;
                Target = ItemB;
            } else if (Widget.GetId() == ItemB->GetId()) {
                From = ListB;
                To = ListC;
                Target = ItemC;
            } else if (Widget.GetId() == ItemC->GetId()) {
                if (Key == 9)
                    return false;
                From = ListC;
                To = ListA;
                Target = ItemA;
            } else {
                return false;
            }
            MoveFocus(From, To, Target, &Widget);
        } else if (Key == 8 || Key == 0x2e) {
            CKeyList *List;
            TArray<INT> *Keys;
            if (Widget.GetId() == ItemAName) {
                List = ListA;
                Keys = &KeysA;
            } else if (Widget.GetId() == ItemBName) {
                List = ListB;
                Keys = &KeysB;
            } else if (Widget.GetId() == ItemCName) {
                List = ListC;
                Keys = &KeysC;
            } else {
                return false;
            }
            if (Keys && List)
                ClearKey(List, Keys);
        } else {
            return false;
        }
        bHandled = true;
    }
    Manager->bKeyHandled = bHandled;
    return bHandled;
}
