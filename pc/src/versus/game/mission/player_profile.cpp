// player_profile.cpp -- script natives that store and read a player's profile

#include "player_profile_natives.h"
#include "../../script/core_natives.h"
#include "profile_directory.h"
#include "../../ubi/ubi_globals.h"
#include "player_profile_files.h"
#include "../../core/array_destroy.h"
#include "player_profile_keyboard.h"

typedef void (USPlayerProfile::*FProfileNative)(FFrame &Stack, RESULT_DECL);

FProfileNative GProfileNatives[] = {
    &USPlayerProfile::execSaveProfile, &USPlayerProfile::execLoadProfile,
    &USPlayerProfile::execLoadKeyboardConfig, &USPlayerProfile::execSaveKeyboardConfig,
    &USPlayerProfile::execSetMapTutorialDone, &USPlayerProfile::execGetMapTutorialDone,
    &USPlayerProfile::execisMapAlreadyPlayed
};

extern "C" {
__declspec(dllimport) TCHAR *__cdecl wcscpy(TCHAR *Dest, const TCHAR *Src);
__declspec(dllimport) TCHAR *__cdecl wcscat(TCHAR *Dest, const TCHAR *Src);
__declspec(dllimport) int __cdecl _mkdir(const ANSICHAR *Path);
__declspec(dllimport) INT __stdcall WideCharToMultiByte(UINT CodePage, DWORD Flags,
    const TCHAR *Src, INT SrcLen, ANSICHAR *Dest, INT DestLen, const ANSICHAR *Default,
    INT *UsedDefault);
__declspec(dllimport) long __stdcall SHGetFolderPathA(void *Owner, INT Folder, void *Token,
    DWORD Flags, ANSICHAR *Path);
void *__cdecl _alloca(unsigned int Size);
}

enum { CSIDL_COMMON_APPDATA = 0x23 };

// The count of characters a wide string converts to, terminator included.
inline INT winGetSizeANSI(const TCHAR *Text)
{
    return WideCharToMultiByte(0, 0, Text, -1, 0, 0, 0, 0);
}

// Converts a wide string into the given buffer.
inline ANSICHAR *winToANSI(ANSICHAR *Dest, const TCHAR *Text, INT Count)
{
    WideCharToMultiByte(0, 0, Text, -1, Dest, Count, 0, 0);
    return Dest;
}

#define appAlloca(size) ((size == 0) ? 0 : _alloca((size + 7) & ~7))

#define TCHAR_TO_ANSI(str) \
    winToANSI((ANSICHAR *)appAlloca(winGetSizeANSI(str)), str, winGetSizeANSI(str))

extern template class TArray<FString>;

FProfileNative GProfileFileNatives[] = {
    &USPlayerProfile::execDeleteProfile, &USPlayerProfile::execGetProfileList
};

// MakeProfileDirectory: creates the folder of the saved games, one level at a time. The name is
// ours.
void MakeProfileDirectory()
{
    ANSICHAR Folder[300];
    SHGetFolderPathA(0, CSIDL_COMMON_APPDATA, 0, 0, Folder);
    appFromAnsi(Folder, GProfileDirectory);
    wcscat(GProfileDirectory, L"\\Ubisoft");
    _mkdir(TCHAR_TO_ANSI(GProfileDirectory));
    wcscat(GProfileDirectory, L"\\Tom Clancy's Splinter Cell Chaos Theory");
    _mkdir(TCHAR_TO_ANSI(GProfileDirectory));
    wcscpy(GUbiAccountsDir, GProfileDirectory);
    wcscat(GProfileDirectory, L"\\Saved Games");
    _mkdir(TCHAR_TO_ANSI(GProfileDirectory));
    wcscat(GProfileDirectory, L"\\Versus");
    _mkdir(TCHAR_TO_ANSI(GProfileDirectory));
}

// Scaffolding for the link, not part of the unit.
void Driver_profile_directory()
{
    MakeProfileDirectory();
}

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

// USPlayerProfile::execDeleteProfile
void USPlayerProfile::execDeleteProfile(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(ProfileName);
    P_FINISH;

    TCHAR Pattern[256];
    TCHAR Filename[400];
    appSprintf(Pattern, L"*.ini");
    appSprintf(Filename, L"%s\\%s_prf.ini", GProfileDirectory, ProfileName);

    TCHAR Path[400] = L"";
    wcscat(Path, GProfileDirectory);
    wcscat(Path, L"\\");
    wcscat(Path, Pattern);
    TArray<FString> Files = GFileManager->FindFiles(Path, 1, 0);
    for (INT i = 0; i < Files.Num(); i++) {
        if (wcscmp(Filename, *Files(i)) == 0) {
            *wcsstr(Path, Pattern) = 0;
            wcscat(Path, Filename);
            GFileManager->Delete(Filename, 0, 0);
        }
    }
}

// USPlayerProfile::execGetProfileList: the names of the profiles, without the end of the file name.
void USPlayerProfile::execGetProfileList(FFrame &Stack, RESULT_DECL)
{
    TArray<FString> ListT[256];
    GPropAddr = 0;
    Stack.Step(Stack.Object, ListT);
    if (GPropObject)
        GPropObject->NetDirty(GProperty);
    TArray<FString> *List = GPropAddr ? (TArray<FString> *)GPropAddr : ListT;
    P_FINISH;

    TCHAR Pattern[256];
    appSprintf(Pattern, L"*.ini");
    List->Empty(0);

    TCHAR Name[400] = L"";
    wcscat(Name, GProfileDirectory);
    wcscat(Name, L"\\");
    wcscat(Name, Pattern);
    TArray<FString> Files = GFileManager->FindFiles(Name, 1, 0);
    for (INT i = 0; i < Files.Num(); i++) {
        wcscpy(Name, *Files(i));
        if (wcsstr(Name, L"_prf.ini")) {
            *wcsstr(Name, L"_prf.ini") = 0;
            new (*List) FString(Name);
        }
    }
}

void Driver_player_profile_files()
{
    Escape(GProfileFileNatives);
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

void Driver_player_profile_natives()
{
    Escape(GProfileNatives);
}

// Never a unit of its own: the body follows the unit versus-vd-c660.

// The link reads the functions below as context. Other sources record them.

void TArray<FString>::Empty(INT Slack)
{
    for (INT i = 0; i < ArrayNum; i++)
        (*this)(i).~FString();
    FArray::Empty(sizeof(FString), Slack);
}

// Never a unit of its own. The two bodies are stand-ins that give the link the conventions the two
// functions have in the executable.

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

// Never a unit of its own: the body stands for the function, so that the link chooses
// the convention it has in the original.

// FAKEMATCH: the original is the member FString::Right (0x40310), which the shared header does not
// declare.
FString MapNumberText(const FString &Map, INT Count);

// USPlayerProfile::HasPlayedMap: a map's number is the last two characters of its name.
bool USPlayerProfile::HasPlayedMap(FString Map)
{
    TCHAR Digits[4];
    wcscpy(Digits, *MapNumberText(Map, 2));
    if (Digits[0] >= '0' && Digits[0] <= '9' && Digits[1] >= '0' && Digits[1] <= '9') {
        INT Number = (Digits[0] - '0') * 10 + Digits[1] - '0';
        if (Number >= 0 && Number <= 63) {
            INT *Played = &MapsPlayed[0];
            if (Number >= 32) {
                Played = &MapsPlayed[1];
                Number -= 32;
            }
            if ((*Played | 1 << Number) != *Played)
                return false;
        }
    }
    return true;
}
