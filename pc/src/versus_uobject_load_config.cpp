// versus_uobject_load_config.cpp -- an object's configured properties, read from their files
#include "versus_core_class.h"
#include "versus_ubi_globals.h"

// Retail keeps these texts in writable data, apart from the pooled literals.
TCHAR UserAccountsFolder[] = L"UbiAccounts";
TCHAR UserAccountsPathFormat[] = L"%s\\UbiAccounts";
TCHAR ConfigArrayFormat[] = L"%s[%i]";

// UObject::LoadConfig
void UObject::LoadConfig(UBOOL bPropagate, UClass *InClass, const TCHAR *InFilename)
{
    if (!InClass)
        InClass = GetClass();
    if (!(InClass->ClassFlags & CLASS_Config))
        return;
    if (bPropagate && InClass->GetSuperClass())
        LoadConfig(bPropagate, InClass->GetSuperClass(), InFilename);

    UBOOL bPerObject = (GetClass()->ClassFlags & CLASS_PerObjectConfig) && GetIndex() != -1;
    TCHAR Filename[400];
    appSprintf(Filename, InFilename ? InFilename
        : bPerObject && Outer != GObjTransientPkg ? GetOuter()->GetName()
        : GetLocalizedPackageName(GetClass()->ClassConfigName));
    if (wcsstr(Filename, UserAccountsFolder))
        appSprintf(Filename, UserAccountsPathFormat, GUbiAccountsDir);

    for (TFieldIterator<UProperty, CLASS_IsAUProperty> It(InClass); It; ++It) {
        if (!(It->PropertyFlags & CPF_Config))
            continue;
        UClass *Base = InClass;
        if (It->PropertyFlags & CPF_GlobalConfig)
            Base = It->GetOwnerClass();
        const TCHAR *Section = bPerObject ? GetName() : Base->GetPathName();
        TCHAR ArrayKey[256];
        const TCHAR *Key = It->ArrayDim == 1 ? It->GetName() : ArrayKey;
        UArrayProperty *Array = Cast<UArrayProperty>(*It);
        if (Array) {
            FConfigSection *Values = GConfig->GetSectionPrivate(Section, 0, 0, 1, Filename);
            if (Values) {
                TArray<FString> List;
                Values->MultiFind(FString(Key), List);
                if (List.Num()) {
                    FArray *Target = (FArray *)((BYTE *)this + Array->Offset);
                    INT Size = Array->Inner->ElementSize;
                    Array->DestroyValue(Target);
                    Target->AddZeroed(Size, List.Num());
                    for (INT i = List.Num() - 1, j = 0; i >= 0; i--, j++) {
                        BYTE *Data = (BYTE *)Target->Data;
                        Array->Inner->ImportText(*List(i), Data + j * Size, 0);
                    }
                }
            }
        } else {
            FString SectionName(Section);
            for (INT i = 0; i < It->ArrayDim; i++) {
                if (It->ArrayDim != 1)
                    appSprintf(ArrayKey, ConfigArrayFormat, *It->GetFName(), i);
                const TCHAR *Value = GConfig->GetStr(*SectionName, 0, Key, Filename);
                if (Value)
                    It->ImportText(Value, (BYTE *)this + It->Offset + i * It->ElementSize, 0);
            }
        }
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_LoadConfig(UObject *Object, UClass *Class)
{
    Object->LoadConfig();
    Object->LoadConfig(1, Class);
}
