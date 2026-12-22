// versus_player_profile_keyboard.cpp -- reads a player's keyboard configuration file
#include "versus_player_profile_keyboard.h"

// USPlayerProfile::LoadKeyboard: every input object takes its bindings from the player's file, or
// from the default one when the player has none.
void USPlayerProfile::LoadKeyboard(const TCHAR *ProfileName, BYTE ConfigNumber)
{
    bKeyboardConfigHasChanged = 1;

    TCHAR Filename[400];
    TCHAR IniName[256];
    appSprintf(Filename, L"%s\\%s_kbd_%u", GProfileDirectory, ProfileName, ConfigNumber);
    wcscpy(IniName, Filename);
    wcscat(IniName, L".ini");
    if (GFileManager->FileSize(IniName) == -1)
        appSprintf(Filename, L"Default_kbd_%u", ConfigNumber);

    for (TObjectIterator<UInput> It; It; ++It) {
        It->VirtualSlot35();
        GConfig->SetString(ANSI_TO_TCHAR("Engine.Input"), 0, ANSI_TO_TCHAR("IK_MouseX"),
                           ANSI_TO_TCHAR("Axis aMouseX Speed=6.0"), Filename);
        GConfig->SetString(ANSI_TO_TCHAR("Engine.Input"), 0, ANSI_TO_TCHAR("IK_MouseY"),
                           ANSI_TO_TCHAR("Axis aMouseY Speed=6.0"), Filename);
        GConfig->SetString(ANSI_TO_TCHAR("Engine.Input"), 0, ANSI_TO_TCHAR("IK_MouseWheelDown"),
                           ANSI_TO_TCHAR("WheelDown"), Filename);
        GConfig->SetString(ANSI_TO_TCHAR("Engine.Input"), 0, ANSI_TO_TCHAR("IK_MouseWheelUp"),
                           ANSI_TO_TCHAR("WheelUp"), Filename);
        GConfig->SetString(ANSI_TO_TCHAR("Engine.Input"), 0, ANSI_TO_TCHAR("IK_Escape"),
                           ANSI_TO_TCHAR("ShowMenu"), Filename);
        GConfig->SetString(ANSI_TO_TCHAR("Engine.Input"), 0, ANSI_TO_TCHAR("IK_F5"),
                           ANSI_TO_TCHAR("Talk"), Filename);
        GConfig->SetString(ANSI_TO_TCHAR("Engine.Input"), 0, ANSI_TO_TCHAR("IK_F6"),
                           ANSI_TO_TCHAR("TeamTalk"), Filename);
        It->LoadConfig(0, It->Class, Filename);
        FNameFromText ConfigName(Filename, FNAME_Add);
        ((UInputClass *)It->Class)->ConfigName = ConfigName;
        It->VirtualSlot34();
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_player_profile_keyboard(USPlayerProfile **Profiles, const TCHAR *Name)
{
    Profiles[0]->LoadKeyboard(Name, Profiles[0]->SelectedKeyboard);
    Profiles[1]->LoadKeyboard(Name + 1, Profiles[2]->SelectedKeyboard);
}
