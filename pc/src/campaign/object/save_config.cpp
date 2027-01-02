// save_config.cpp -- an object's settings, written to its file of settings
#include "../core/compiled_out_check.h"
#include "../core/config_cache.h"
#include "../core/config_maps.h"
#include "../core/fstring_inline.h"
#include "class.h"
#include "field_iterator.h"
#include "full_path.h"
#include "object_iterator.h"
#include "property.h"

enum { CLASS_Config = 0x4, CLASS_PerObjectConfig = 0x400 };
enum { CPF_GlobalConfig = 0x8000 };

// The keys and values of one section of a file
// VIEW: part of FConfigSection, to be joined with core/config_cache_ini.h
class FConfigSection : public TMap<FString, FString> {};

// UObject::SaveConfig (0x3df1e0): writes the properties that have all of Flags. The section is named after the class or,
// for a class whose objects have settings of their own, after the object. After that the default objects of all classes
// that share the settings read them again.
void UObject::SaveConfig(DWORD Flags, const TCHAR *InFilename)
{
    UBOOL PerObject = (GetClass()->ClassFlags & CLASS_PerObjectConfig) && GetIndex() != -1;
    FString Filename(InFilename ? InFilename
        : PerObject && Outer != GObjTransientPkg ? Outer->GetName() : *GetClass()->ClassConfigName);
    for (TFieldIterator<UProperty> It(GetClass()); It; ++It) {
        if ((It->PropertyFlags & Flags) == Flags) {
            TCHAR NumberedKey[256];
            TCHAR Value[1024] = L"";
            const TCHAR *Key = *It->Name;
            const TCHAR *Section;
            if (PerObject)
                Section = *Name;
            else if (It->PropertyFlags & CPF_GlobalConfig)
                Section = GetFullPath(It->GetOwnerClass());
            else
                Section = GetFullPath(GetClass());
            UArrayProperty *ArrayProperty = Cast<UArrayProperty>(*It);
            UMapProperty *MapProperty = Cast<UMapProperty>(*It);
            if (ArrayProperty) {
                FConfigSection *Keys = GConfig->GetSectionPrivate(Section, 1, 0, *Filename);
                check(Keys);
                Keys->Remove(Key);
                FArray *Array = (FArray *)((BYTE *)this + It->Offset);
                INT Size = ArrayProperty->Inner->ElementSize;
                for (INT i = 0; i < Array->ArrayNum; i++) {
                    TCHAR Text[1024] = L"";
                    BYTE *Element = (BYTE *)Array->Data + i * Size;
                    ArrayProperty->Inner->ExportTextItem(Text, Element, Element, 0);
                    check(Keys);
                    Keys->Add(Key, Text);
                }
            } else if (MapProperty) {
                FConfigSection *Keys = GConfig->GetSectionPrivate(Section, 1, 0, *Filename);
                Keys->Remove(Key);
            } else {
                for (INT i = 0; i < It->ArrayDim; i++) {
                    if (It->ArrayDim != 1) {
                        appSprintf(NumberedKey, L"%s[%i]", It->GetName(), i);
                        Key = NumberedKey;
                    }
                    It->ExportText(i, Value, (BYTE *)this, (BYTE *)this, 0);
                    GConfig->SetString(Section, Key, Value, *Filename);
                }
            }
        }
    }
    GConfig->Flush(0);

    UClass *BaseClass = GetClass();
    while (BaseClass->GetSuperClass() && (BaseClass->GetSuperClass()->ClassFlags & CLASS_Config))
        BaseClass = BaseClass->GetSuperClass();
    for (TObjectIterator<UClass> ClassIt; ClassIt; ++ClassIt)
        if (ClassIt->IsChildOf(BaseClass))
            ClassIt->GetDefaultObject()->LoadConfig(1);
}
