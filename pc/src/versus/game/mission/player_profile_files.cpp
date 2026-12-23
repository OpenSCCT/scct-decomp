// player_profile_files.cpp -- script natives that list and delete a player's profile files
#include "player_profile_files.h"
#include "../../core/array_destroy.h"

extern template class TArray<FString>;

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

// Scaffolding for the link, not part of the unit.
void Escape(void *);
typedef void (USPlayerProfile::*FProfileNative)(FFrame &Stack, RESULT_DECL);
FProfileNative GProfileFileNatives[] = {
    &USPlayerProfile::execDeleteProfile, &USPlayerProfile::execGetProfileList
};

void Driver_player_profile_files()
{
    Escape(GProfileFileNatives);
}
