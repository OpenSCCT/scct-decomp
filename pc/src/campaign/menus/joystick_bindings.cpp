// joystick_bindings.cpp -- what the buttons of the joystick do, on the page with the settings of the joystick
#include "joystick_options_page.h"
#include "string_cleanup.h"
#include "widget_access.h"
#include "../core/app_strings.h"
#include "../core/app_text.h"
#include "../input/input.h"

extern const magma::Id JoystickKeyListName;         // Lst_JoystickBindings

// The commands that have a button, at VA 0x111c2374 to 0x111c23d4.
extern const TCHAR *JoystickKeysSection;            // Keys
extern const TCHAR *JoystickDuck;
extern const TCHAR *JoystickSwitchHandZoom;
extern const TCHAR *JoystickFire;
extern const TCHAR *JoystickAltFire;
extern const TCHAR *JoystickJump;
extern const TCHAR *JoystickInteraction;
extern const TCHAR *JoystickScope;
extern const TCHAR *JoystickWhistle;
extern const TCHAR *JoystickOpsatMenu;
extern const TCHAR *JoystickZoomToggle;
extern const TCHAR *JoystickNightVision;
extern const TCHAR *JoystickThermalVision;
extern const TCHAR *JoystickEEVMode;
extern const TCHAR *JoystickStickyCamMode;
extern const TCHAR *JoystickQuickInventory;
extern const TCHAR *JoystickPauseMenu;
extern const TCHAR *JoystickQuickSave;
extern const TCHAR *JoystickQuickLoad;

// The keys of the joystick: sixteen buttons, and the four directions of its hat.
enum {
    KEY_Button1 = 0xc8,
    KEY_Button16 = 0xd7,
    KEY_HatUp = 0x97,
    KEY_HatDown = 0x98,
    KEY_HatLeft = 0x99,
    KEY_HatRight = 0x9a
};
enum { BUTTON_HatUp = 16, BUTTON_HatDown, BUTTON_HatLeft, BUTTON_HatRight };

// CJoystickPage::StopBinding: takes the question for a button away; the name is invented
void CJoystickPage::StopBinding()
{
    ((CKeyManager *)Manager)->GetKeyListener() = 0;
    Manager->ShowPage(Popup, false, false, 0);
    APlayerController *Controller = Manager->GetController();
    Controller->bBlockInput = false;
}

// CJoystickPage::GetButton: the number of the button that has a key; the name is invented
INT CJoystickPage::GetButton(INT Key)
{
    INT Button = -1;
    if (Key >= KEY_Button1 && Key <= KEY_Button16) {
        Button = Key - KEY_Button1;
    } else {
        switch (Key) {
        case KEY_HatUp:
            Button = BUTTON_HatUp;
            break;
        case KEY_HatDown:
            Button = BUTTON_HatDown;
            break;
        case KEY_HatLeft:
            Button = BUTTON_HatLeft;
            break;
        case KEY_HatRight:
            Button = BUTTON_HatRight;
            break;
        }
    }
    return Button;
}

// CJoystickPage::FindKey: the key of the button that has a command; the name is invented
EInputKey CJoystickPage::FindKey(const TCHAR *Command)
{
    if (!Command)
        return IK_None;
    for (INT i = 0; i < Bindings.Num(); i++) {
        if (!appStricmp(Command, *Bindings(i))) {
            INT Key = KEY_Button1 + i;
            if (Key <= KEY_Button16)
                return (EInputKey)Key;
            switch (Key - KEY_Button1) {
            case BUTTON_HatUp:
                return (EInputKey)KEY_HatUp;
            case BUTTON_HatDown:
                return (EInputKey)KEY_HatDown;
            case BUTTON_HatLeft:
                return (EInputKey)KEY_HatLeft;
            case BUTTON_HatRight:
                return (EInputKey)KEY_HatRight;
            }
        }
    }
    return IK_None;
}

// CJoystickPage::ClearLists: removes all lines; the name is invented
void CJoystickPage::ClearLists()
{
    TitleList->Clear();
    NameList->Clear();
    KeyList->Clear();
    Keys.Empty();
}

// CJoystickPage::AddEmptyKey: adds a line without a button that nobody can choose; the name is invented
void CJoystickPage::AddEmptyKey()
{
    INT Line = KeyList->AddLine(L"", 0);
    Keys.AddItem(IK_None);
    KeyList->DisableLine(Line);
}

// CJoystickPage::AddCommand: adds a line with a command and its button; the name is invented
void CJoystickPage::AddCommand(const TCHAR *Text, const TCHAR *Command)
{
    TitleList->AddLine(L"", 0);
    NameList->AddLine(Localize(JoystickKeysSection, Text, L"Localization\\PreGame_PC", 0, 0, 1),
                      (magma::Material *)Command);
    EInputKey Key = FindKey(Command);
    FString Name;
    ((CKeyManager *)Manager)->GetKeyName(Key, Name);
    KeyList->AddLine(*Name, 0);
    Keys.AddItem(Key);
}

// CJoystickPage::AddTitle: adds a line with the name of a group; the name is invented
void CJoystickPage::AddTitle(const TCHAR *Text)
{
    TitleList->AddLine(Localize(JoystickKeysSection, Text, L"Localization\\PreGame_PC", 0, 0, 1), 0);
    NameList->AddLine(L"", 0);
    AddEmptyKey();
}

// CJoystickPage::ShowKeys: shows the button of each command; the name is invented
void CJoystickPage::ShowKeys()
{
    for (INT i = 0; i < NameList->GetLineCount(); i++) {
        EInputKey Key = FindKey((const TCHAR *)GetLineNumber(NameList, i));
        FString Name;
        ((CKeyManager *)Manager)->GetKeyName(Key, Name);
        KeyList->SetLineText(i, *Name);
        Keys(i) = (EInputKey)Key;
    }
}

// CJoystickPage::FillLists: shows all commands and their buttons; the name is invented
void CJoystickPage::FillLists()
{
    ClearLists();
    AddTitle(L"Title_Move");
    AddCommand(L"K_Jump", JoystickJump);
    AddCommand(L"K_DuckJoystick", JoystickDuck);
    AddCommand(L"k_SwitchHandZoom", JoystickSwitchHandZoom);
    AddTitle(L"Title_Actions");
    AddCommand(L"K_Fire", JoystickFire);
    AddCommand(L"K_AltFire", JoystickAltFire);
    AddCommand(L"K_InteractionReload", JoystickInteraction);
    AddCommand(L"K_Scope", JoystickScope);
    AddCommand(L"K_CoopWhistle", JoystickWhistle);
    AddCommand(L"K_QuickInventoryJoystick", JoystickQuickInventory);
    AddTitle(L"Title_Visions");
    AddCommand(L"K_Opsat", JoystickOpsatMenu);
    AddCommand(L"K_ZoomToggle", JoystickZoomToggle);
    AddCommand(L"K_NightVision", JoystickNightVision);
    AddCommand(L"K_HeatVision", JoystickThermalVision);
    AddCommand(L"K_EEVVision", JoystickEEVMode);
    AddCommand(L"K_StickyCam", JoystickStickyCamMode);
    AddTitle(L"Title_System");
    AddCommand(L"K_PauseMenu", JoystickPauseMenu);
    AddCommand(L"K_QuickSave", JoystickQuickSave);
    AddCommand(L"K_QuickLoad", JoystickQuickLoad);
    ShowKeys();
}

// CJoystickPage::RemoveKey: takes a button away from the command that it had; the name is invented
void CJoystickPage::RemoveKey(INT Key, const FString &Command)
{
    if (Command != L"") {
        for (INT i = 0; i < NameList->GetLineCount(); i++) {
            const TCHAR *Name = (const TCHAR *)GetLineNumber(NameList, i);
            if (Name && !appStricmp(*Command, Name)) {
                if (Key == Keys(i)) {
                    KeyList->SetLineText(i, L"");
                    Keys(i) = IK_None;
                }
                break;
            }
        }
    }
}

// CJoystickPage::OnKeyDown: clears the button of a command; the name is invented
bool CJoystickPage::OnKeyDown(magma::Widget &Widget, const magma::KeyEvent &Event)
{
    if (Widget.GetId() == JoystickKeyListName) {
        if (Event.key == 8 || Event.key == 0x2e) {
            INT Line = KeyList->selected;
            if (Line == -1)
                return false;
            INT Button = GetButton(Keys(Line));
            if (Button < 0 || Button >= Bindings.Num())
                return false;
            Bindings(Button) = L"";
            KeyList->SetLineText(Line, L"");
            Keys(Line) = IK_None;
            bChanged = true;
        }
    }
    Manager->bKeyHandled = false;
    return false;
}

// CJoystickPage::OnKey: gives the chosen command the button; the name is invented
UBOOL CJoystickPage::OnKey(INT Key, INT Action, FLOAT Delta)
{
    if (!Manager->IsTopPage(Popup)) {
        ((CKeyManager *)Manager)->GetKeyListener() = 0;
        return false;
    }
    UInput *Input = Manager->GetInput();
    INT Line = KeyList->selected;
    if (Input && Line != -1 && Line <= KeyList->GetLineCount()) {
        bool bUsable = false;
        if (Action == IST_Release) {
            if (Key != IK_LeftMouse && Key != IK_RightMouse && UInput::IsPadKey(Key))
                bUsable = true;
        }
        if (!bUsable)
            return false;
        INT Button = GetButton(Keys(Line));
        if (Button >= 0 && Button < Bindings.Num())
            Bindings(Button) = L"";
        Button = GetButton(Key);
        if (Button < 0 || Button >= Bindings.Num())
            return false;
        FString OldCommand = Bindings(Button);
        Bindings(Button) = (const TCHAR *)GetLineNumber(NameList, Line);
        RemoveKey(Key, OldCommand);
        FString Name;
        if (((CKeyManager *)Manager)->GetKeyName(Key, Name)) {
            KeyList->SetLineText(Line, *Name);
            Keys(Line) = (EInputKey)Key;
        } else {
            KeyList->SetLineText(Line, L"");
            Keys(Line) = IK_None;
        }
        StopBinding();
        bChanged = true;
        return true;
    }
    StopBinding();
    return false;
}
