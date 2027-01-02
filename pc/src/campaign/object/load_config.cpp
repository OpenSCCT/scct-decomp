// load_config.cpp -- an object's settings, read from its file of settings
#include "../core/config_cache.h"
#include "../core/config_maps.h"
#include "../core/fstring_inline.h"
#include "class.h"
#include "field_iterator.h"
#include "full_path.h"
#include "property.h"

enum { CLASS_Config = 0x4, CLASS_PerObjectConfig = 0x400 };
enum { CPF_GlobalConfig = 0x8000 };

// The keys and values of one section of a file. The same key can stand in it several times.
// VIEW: part of FConfigSection, to be joined with core/config_cache_ini.h
class FConfigSection : public TMap<FString, FString> {
public:
    // 0x3d2f80. Adds the values of all pairs with a key to a list.
    void MultiFind(const FString &Key, TArray<FString> &Values)
    {
        for (INT i = Hash[GetTypeHash(Key) & (HashCount - 1)]; i != -1; i = Pairs(i).HashNext)
            if (Pairs(i).Key == Key)
                new(Values) FString(Pairs(i).Value);
    }
};

// UObject::LoadConfig (0x3dd760): reads the properties that are marked as settings. The section is named after the class
// or, for a class whose objects have settings of their own, after the object. Propagate reads those of the base
// classes first.
void UObject::LoadConfig(UBOOL Propagate, UClass *InClass, const TCHAR *InFilename)
{
    if (!InClass)
        InClass = GetClass();
    if (!(InClass->ClassFlags & CLASS_Config))
        return;
    if (Propagate && InClass->GetSuperClass())
        LoadConfig(Propagate, InClass->GetSuperClass(), InFilename);

    UBOOL PerObject = (GetClass()->ClassFlags & CLASS_PerObjectConfig) && GetIndex() != -1;
    FString Filename(InFilename ? InFilename
        : PerObject && Outer != GObjTransientPkg ? Outer->GetName() : *GetClass()->ClassConfigName);
    for (TFieldIterator<UProperty> It(InClass); It; ++It) {
        if (It->PropertyFlags & CPF_Config) {
            TCHAR NumberedKey[256];
            TCHAR Value[1024] = L"";
            UClass *BaseClass = It->PropertyFlags & CPF_GlobalConfig ? It->GetOwnerClass() : InClass;
            const TCHAR *Section = PerObject ? GetName() : GetFullPath(BaseClass);
            const TCHAR *Key = It->ArrayDim == 1 ? It->GetName() : NumberedKey;
            UArrayProperty *ArrayProperty = Cast<UArrayProperty>(*It);
            UMapProperty *MapProperty = Cast<UMapProperty>(*It);
            if (ArrayProperty) {
                FConfigSection *Keys = GConfig->GetSectionPrivate(Section, 0, 1, *Filename);
                if (Keys) {
                    TArray<FString> List;
                    Keys->MultiFind(FString(Key), List);
                    FArray *Array = (FArray *)((BYTE *)this + It->Offset);
                    INT Size = ArrayProperty->Inner->ElementSize;
                    ArrayProperty->DestroyValue(Array);
                    Array->AddZeroed(Size, List.Num());
                    for (INT i = List.Num() - 1, j = 0; i >= 0; i--, j++) {
                        BYTE *Data = (BYTE *)Array->Data;
                        ArrayProperty->Inner->ImportText(*List(i), Data + j * Size, 0);
                    }
                }
            } else if (MapProperty) {
                FConfigSection *Keys = GConfig->GetSectionPrivate(Section, 0, 1, *Filename);
                if (Keys) {
                    TArray<FString> List;
                    Keys->MultiFind(Key, List);
                }
            } else {
                for (INT i = 0; i < It->ArrayDim; i++) {
                    if (It->ArrayDim != 1)
                        appSprintf(NumberedKey, L"%s[%i]", It->GetName(), i);
                    if (GConfig->GetString(Section, Key, Value, ARRAY_COUNT(Value), *Filename))
                        It->ImportText(Value, (BYTE *)this + It->Offset + i * It->ElementSize, 0);
                }
            }
        }
    }
}
