// versus_player_profile_keyboard_save.cpp -- writes a player's keyboard configuration file
#include "versus_player_profile_keyboard.h"

// USPlayerProfile::SaveKeyboard
void USPlayerProfile::SaveKeyboard(const TCHAR *ProfileName, BYTE ConfigNumber)
{
    TCHAR Filename[400];
    appSprintf(Filename, L"%s\\%s_kbd_%u", GProfileDirectory, ProfileName, ConfigNumber);
    for (TObjectIterator<UInput> It; It; ++It)
        It->SaveConfig(0x4000, Filename, 1);
}

// Scaffolding for the link, not part of the unit.
void Driver_player_profile_keyboard_save(USPlayerProfile **Profiles, const TCHAR *Name)
{
    Profiles[0]->SaveKeyboard(Name, Profiles[0]->SelectedKeyboard);
    Profiles[1]->SaveKeyboard(Name + 1, Profiles[2]->SelectedKeyboard);
}
