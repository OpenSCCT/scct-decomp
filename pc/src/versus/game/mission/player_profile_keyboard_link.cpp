// player_profile_keyboard_link.cpp -- loading and saving a keyboard, linked in as context
//
// Never a unit of its own. The two bodies are stand-ins that give the link the conventions the two
// functions have in the executable.
#include "player_profile_keyboard.h"

// Stands for the work on each input object. The name is invented.
void KeyboardPart(UObject *Input, const TCHAR *Filename);

// USPlayerProfile::LoadKeyboard
// FAKEMATCH: the original is 0x18d320, 2424 bytes, matched in
// game/mission/player_profile_keyboard.cpp. This body goes over all objects, where the original
// goes over the input objects and loads their
// keys.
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
    for (INT Index = 0; Index < GObjObjects.Num(); Index++) {
        GConfig->SetString(ANSI_TO_TCHAR("Engine.Input"), 0, ANSI_TO_TCHAR("IK_MouseX"),
                           ANSI_TO_TCHAR("Axis aMouseX Speed=6.0"), Filename);
        GConfig->SetString(ANSI_TO_TCHAR("Engine.Input"), 0, ANSI_TO_TCHAR("IK_MouseY"),
                           ANSI_TO_TCHAR("Axis aMouseY Speed=6.0"), Filename);
        KeyboardPart(GObjObjects(Index), Filename);
    }
}

// USPlayerProfile::SaveKeyboard
// FAKEMATCH: the original is 0x18dd60, matched in game/mission/player_profile_keyboard_save.cpp.
// This body is shortened.
void USPlayerProfile::SaveKeyboard(const TCHAR *ProfileName, BYTE ConfigNumber)
{
    TCHAR Filename[400];
    appSprintf(Filename, L"%s\\%s_kbd_%u", GProfileDirectory, ProfileName, ConfigNumber);
    for (INT Index = 0; Index < GObjObjects.Num(); Index++)
        GObjObjects(Index)->SaveConfig(0x4000, Filename, 1);
}
