// announced_settings.cpp -- the objects and the pages of settings that the files of texts announce
#include "../core/app_strings.h"
#include "../core/app_text.h"
#include "../core/compiled_out_check.h"
#include "../core/preferences_info.h"
#include "class.h"
#include "name.h"
#include "registry_object_info.h"

extern TArray<FRegistryObjectInfo> GObjRegistryObjects;     // 0x113120cc, name invented
extern TArray<FPreferencesInfo> GObjPreferences;            // 0x113120c0, name invented

void ReadAnnouncedSettings(UBOOL ForceRefresh);             // 0x3ddf60, name invented

// UObject::GetPreferences (0x3dea40): the pages of settings below another page
void UObject::GetPreferences(TArray<FPreferencesInfo> &Results, const TCHAR *ParentCaption, UBOOL ForceRefresh)
{
    ReadAnnouncedSettings(ForceRefresh);
    Results.Empty();
    for (INT i = 0; i < GObjPreferences.Num(); i++) {
        check(i < GObjPreferences.Num());
        if (appStricmp(*GObjPreferences(i).ParentCaption, ParentCaption) == 0)
            new(Results) FPreferencesInfo(GObjPreferences(i));
    }
}

// UObject::GetPathName, in line here as well as a function of its own (0x3d8f20): the names of the owners and of the
// object, with points between them
__forceinline const TCHAR *GetFullPath(const UObject *Object)
{
    TCHAR *Text = appStaticString1024();
    *Text = 0;
    if (Object->Outer) {
        Object->Outer->GetPathName(0, Text);
        appStrcat(Text, L".");
    }
    appStrcat(Text, Object->GetName());
    return Text;
}

// UObject::GetRegistryObjects (0x3de8f0): the objects of a class that the files announce, those of the class Class by a
// class they stand for
void UObject::GetRegistryObjects(TArray<FRegistryObjectInfo> &Results, UClass *Class, UClass *MetaClass,
                                 UBOOL ForceRefresh)
{
    ReadAnnouncedSettings(ForceRefresh);
    const TCHAR *ClassName = *Class->Name;
    const TCHAR *MetaClassName = MetaClass ? GetFullPath(MetaClass) : L"";
    for (INT i = 0; i < GObjRegistryObjects.Num(); i++) {
        check(i < GObjRegistryObjects.Num());
        if (appStricmp(*GObjRegistryObjects(i).Class, ClassName) == 0
            && appStricmp(*GObjRegistryObjects(i).MetaClass, MetaClassName) == 0)
            new(Results) FRegistryObjectInfo(GObjRegistryObjects(i));
    }
}
