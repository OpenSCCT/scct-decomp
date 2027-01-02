// reset_config.cpp -- the settings of a class as they were shipped
#include "../core/config_cache.h"
#include "../core/files.h"
#include "class.h"
#include "full_path.h"
#include "object_iterator.h"

// UObject::ResetConfig (0x3ddbd0): copies the settings of a class from the shipped file to the file of the player, all
// of them or only the first one whose name contains Part. The default objects of the class and of the classes below it
// and all objects of these classes read them again.
void UObject::ResetConfig(UClass *ObjectClass, const TCHAR *Part, INT Propagate)
{
    const TCHAR *Filename;
    if (ObjectClass->ClassConfigName == NAME_System)
        Filename = L"Default.ini";
    else if (ObjectClass->ClassConfigName == NAME_User)
        Filename = GetDefaultUserIni();
    else
        return;

    UBOOL OnlyPart = appStrcmp(Part, L"");
    TCHAR Lines[32000];
    if (GConfig->GetSection(GetFullPath(ObjectClass), Lines, ARRAY_COUNT(Lines), Filename)) {
        TCHAR *Key = Lines;
        while (*Key) {
            TCHAR *Next = Key + appStrlen(Key) + 1;
            TCHAR *Value = (TCHAR *)appStrstr(Key, L"=");
            if (Value) {
                *Value++ = 0;
                if (OnlyPart) {
                    if (appStrstr(Key, Part)) {
                        GConfig->SetString(ObjectClass->GetPathName(), Key, Value, *ObjectClass->ClassConfigName);
                        break;
                    }
                } else {
                    const TCHAR *Section = GetFullPath(ObjectClass);
                    if (Section)
                        GConfig->SetString(Section, Key, Value, *ObjectClass->ClassConfigName);
                }
            }
            Key = Next;
        }
    }
    for (TObjectIterator<UClass> ClassIt; ClassIt; ++ClassIt)
        if (ClassIt->IsChildOf(ObjectClass))
            ClassIt->GetDefaultObject()->LoadConfig(Propagate);
    for (FObjectIterator It(UObject::StaticClass()); It; ++It) {
        if ((*It)->IsA(ObjectClass)) {
            (*It)->LoadConfig(Propagate);
            (*It)->PostEditChange();
        }
    }
}
