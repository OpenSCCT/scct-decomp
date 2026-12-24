// player_profile.cpp -- script natives that store and read a player's profile
#include "player_profile_natives.h"
#include "../../script/core_natives.h"
#include "profile_directory.h"
#include "../../ubi/ubi_globals.h"
#include "player_profile_files.h"
#include "../../core/array_destroy.h"

typedef void (USPlayerProfile::*FProfileNative)(FFrame &Stack, RESULT_DECL);

FProfileNative GProfileNatives[] = {
    &USPlayerProfile::execSaveProfile, &USPlayerProfile::execLoadProfile,
    &USPlayerProfile::execLoadKeyboardConfig, &USPlayerProfile::execSaveKeyboardConfig,
    &USPlayerProfile::execSetMapTutorialDone, &USPlayerProfile::execGetMapTutorialDone,
    &USPlayerProfile::execisMapAlreadyPlayed
};

typedef unsigned int UINT;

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
