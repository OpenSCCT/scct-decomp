// versus_player_profile_keyboard_link.cpp -- loading and saving a keyboard, linked in as context
//
// Never a unit of its own: shortened bodies of versus-player-profile-load-keyboard and
// versus-player-profile-save-keyboard, which use registers the same way. They give the link the
// conventions the two have in retail.
#include "versus_player_profile_keyboard.h"

void KeyboardPart(UObject *Input, const TCHAR *Filename);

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

void USPlayerProfile::SaveKeyboard(const TCHAR *ProfileName, BYTE ConfigNumber)
{
    TCHAR Filename[400];
    appSprintf(Filename, L"%s\\%s_kbd_%u", GProfileDirectory, ProfileName, ConfigNumber);
    for (INT Index = 0; Index < GObjObjects.Num(); Index++)
        GObjObjects(Index)->SaveConfig(0x4000, Filename, 1);
}
