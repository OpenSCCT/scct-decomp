// object_cache_drivers.cpp -- reads the packages' .int files for the classes and preference
// pages they register

#include "object_drivers.h"
#include "object_flags.h"

// UObject::CacheDrivers
void CacheDrivers(UBOOL bForceRefresh)
{
    TCHAR Buffer[31500];
    TCHAR Filename[256];

    if (!bForceRefresh && appStricmp(GCachedLanguage, GLanguage) == 0)
        return;
    appStrcpy(GCachedLanguage, GLanguage);
    GObjPreferences.Empty(0);
    GObjDrivers.Empty(0);

    for (INT i = 0; i < GSys->Paths.Num(); i++) {
        appSprintf(Filename, L"%s%s", appBaseDir(), *GSys->Paths(i));
        TCHAR *Name = appStrstr(Filename, L"*.");
        if (!Name)
            continue;
        appSprintf(Name, L"*.int");
        TArray<FString> Files = GFileManager->FindFiles(Filename, 1, 0);
        for (INT j = 0; j < Files.Num(); j++) {
            appStrcpy(Name, *Files(j));
            TCHAR *Extension = Name + appStrlen(Name) - 4;
            appSprintf(Extension, L".%s", GLanguage);
            UBOOL Found = GConfig->GetSection(L"Public", 0, Buffer, ARRAY_COUNT(Buffer), Name);
            if (!Found) {
                appSprintf(Extension, L".int");
                Found = GConfig->GetSection(L"Public", 0, Buffer, ARRAY_COUNT(Buffer), Name);
            }
            if (!Found)
                continue;

            TCHAR *Next;
            for (TCHAR *Key = Buffer; *Key; Key = Next) {
                Next = Key + appStrlen(Key) + 1;
                TCHAR *Value = appStrstr(Key, L"=");
                if (!Value)
                    continue;
                *Value++ = 0;
                if (*Value == '(')
                    *Value++ = 0;
                if (*Value && Value[appStrlen(Value) - 1] == ')')
                    Value[appStrlen(Value) - 1] = 0;
                if (appStricmp(Key, L"Object") == 0) {
                    FRegistryObjectInfo &Info = *new(GObjDrivers) FRegistryObjectInfo;
                    Parse(Value, L"Name=", Info.Object);
                    Parse(Value, L"Class=", Info.Class);
                    Parse(Value, L"MetaClass=", Info.MetaClass);
                    Parse(Value, L"Description=", Info.Description);
                    Parse(Value, L"Autodetect=", Info.Autodetect);
                } else if (appStricmp(Key, L"Preferences") == 0) {
                    FPreferencesInfo &Info = *new(GObjPreferences) FPreferencesInfo;
                    Parse(Value, L"Caption=", Info.Caption);
                    Parse(Value, L"Parent=", Info.ParentCaption);
                    Parse(Value, L"Class=", Info.Class);
                    Parse(Value, L"Category=", Info.Category);
                    ParseUBOOL(Value, L"Immediate=", Info.Immediate);
                    Info.Category.SetFlags(RF_Native);
                }
            }
        }
    }

    // A file named after a package registers a class of its own.
    TArray<FString> Packages = GFileManager->FindFiles(L"Core.*", 1, 0);
    for (INT k = 0; k < Packages.Num(); k++) {
        FString Extension;
        if (Packages(k).Split(FString(L"."), 0, &Extension, 1)) {
            Extension = FString(L".") + Extension;
            if (appStricmp(*Extension, L".dll") && appStricmp(*Extension, L".u")
                && appStricmp(*Extension, L".ilk")) {
                FRegistryObjectInfo &Info = *new(GObjDrivers) FRegistryObjectInfo;
                Info.Object = appStrstr(*Packages(k), L".") + 1;
                Info.Class = L"Class";
                Info.MetaClass = UCommandlet::StaticClass()->GetPathName();
            }
        }
    }
}
