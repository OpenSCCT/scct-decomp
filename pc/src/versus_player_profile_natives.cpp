// versus_player_profile_natives.cpp -- script natives that store and read a player's profile
#include "versus_player_profile_natives.h"

// USPlayerProfile::execSaveProfile
void USPlayerProfile::execSaveProfile(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(ProfileName);
    P_FINISH;

    TCHAR Filename[400];
    appSprintf(Filename, L"%s\\%s_prf", GProfileDirectory, *ProfileName);
    SaveConfig(0x4000, Filename, 1);
}

// USPlayerProfile::execLoadProfile
void USPlayerProfile::execLoadProfile(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(ProfileName);
    P_FINISH;

    TCHAR Filename[400];
    appSprintf(Filename, L"%s\\%s_prf", GProfileDirectory, *ProfileName);
    LoadConfig(0, Class, Filename);
    LoadKeyboard(*ProfileName, SelectedKeyboard);
}

// USPlayerProfile::execLoadKeyboardConfig
void USPlayerProfile::execLoadKeyboardConfig(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(ProfileName);
    P_GET_BYTE(ConfigNumber);
    P_FINISH;

    TCHAR Filename[400];
    appSprintf(Filename, L"%s\\%s", GProfileDirectory, *ProfileName);
    LoadKeyboard(*ProfileName, ConfigNumber);
}

// USPlayerProfile::execSaveKeyboardConfig
void USPlayerProfile::execSaveKeyboardConfig(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(ProfileName);
    P_GET_BYTE(ConfigNumber);
    P_FINISH;
    SaveKeyboard(*ProfileName, ConfigNumber);
}

// USPlayerProfile::execSetMapTutorialDone
void USPlayerProfile::execSetMapTutorialDone(FFrame &Stack, RESULT_DECL)
{
    P_GET_BYTE(NumTut);
    P_GET_BYTE(Team);
    P_FINISH;
    NumTut++;
    if (Team == 0)
        TutorialAdvancementATT |= (BYTE)pow(2.0, NumTut);
    else
        TutorialAdvancementDEF |= (BYTE)pow(2.0, NumTut);
}

// USPlayerProfile::execGetMapTutorialDone
void USPlayerProfile::execGetMapTutorialDone(FFrame &Stack, RESULT_DECL)
{
    P_GET_BYTE(NumTut);
    P_GET_BYTE(Team);
    P_FINISH;
    *(bool *)Result = IsTutorialDone(NumTut, Team);
}

// USPlayerProfile::IsTutorialDone
bool USPlayerProfile::IsTutorialDone(BYTE NumTut, BYTE Team)
{
    NumTut++;
    if (Team == 0)
        return TutorialAdvancementATT & (BYTE)pow(2.0, NumTut) ? true : false;
    else
        return TutorialAdvancementDEF & (BYTE)pow(2.0, NumTut) ? true : false;
}

// USPlayerProfile::execisMapAlreadyPlayed
void USPlayerProfile::execisMapAlreadyPlayed(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(Map);
    P_FINISH;
    *(bool *)Result = HasPlayedMap(Map);
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
typedef void (USPlayerProfile::*FProfileNative)(FFrame &Stack, RESULT_DECL);
FProfileNative GProfileNatives[] = {
    &USPlayerProfile::execSaveProfile, &USPlayerProfile::execLoadProfile,
    &USPlayerProfile::execLoadKeyboardConfig, &USPlayerProfile::execSaveKeyboardConfig,
    &USPlayerProfile::execSetMapTutorialDone, &USPlayerProfile::execGetMapTutorialDone,
    &USPlayerProfile::execisMapAlreadyPlayed
};

void Driver_player_profile_natives()
{
    Escape(GProfileNatives);
}
