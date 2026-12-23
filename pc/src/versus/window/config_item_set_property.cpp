// config_item_set_property.cpp -- a value typed below the configuration window's class item
#include "../object/registry_objects.h"
#include "../core/array_destroy.h"

TCHAR *appFromAnsi(const ANSICHAR *Str, TCHAR *UCh = 0);
const TCHAR *Localize(const TCHAR *Section, const TCHAR *Key, const TCHAR *Package,
    const TCHAR *LangExt = 0, UBOOL bOptional = 0);

// Localize, with a narrow section and key
inline const TCHAR *Localize(const ANSICHAR *Section, const ANSICHAR *Key, const TCHAR *Package,
    const TCHAR *LangExt = 0, UBOOL bOptional = 0)
{
    return Localize(appFromAnsi(Section), appFromAnsi(Key), Package, LangExt, bOptional);
}

// FObjectConfigItem::SetProperty: a driver's caption is stored as the driver's class; an element
// of an array goes into the defaults, which are then saved; anything else is set everywhere.
void FObjectConfigItem::SetProperty(FTreeItem *Child, const TCHAR *Value)
{
    FPropertyItem *Item = static_cast<FPropertyItem *>(Child);
    if (OwnerProperties->NotifyHook)
        OwnerProperties->NotifyHook->NotifyPreChange(OwnerProperties);
    if (Cast<UClassProperty>(Item->Property)
        && !appStricmp(*Item->Property->Category, L"Drivers")) {
        UClassProperty *ClassProperty = static_cast<UClassProperty *>(Item->Property);
        TArray<FRegistryObjectInfo> Classes;
        GetRegistryObjects(Classes, UClass::StaticClass(), ClassProperty->MetaClass, 0);
        for (INT i = 0; i < Classes.Num(); i++) {
            TCHAR Path[4096];
            appStrcpy(Path, *Classes(i).Object);
            TCHAR *Dot = wcsstr(Path, L".");
            const TCHAR *Caption;
            if (Dot) {
                *Dot++ = 0;
                Caption = Localize(Dot, L"ClassCaption", Path);
            } else {
                Caption = Localize("Language", "Language", L"Core", Path);
            }
            if (!appStricmp(Caption, Value))
                GConfig->SetString(Item->Property->GetOwnerClass()->GetPathName(), 0,
                    Item->Property->GetName(), *Classes(i).Object, 0);
        }
    } else if (Cast<UArrayProperty>(Item->Property->GetOuter())) {
        Item->Property->ImportText(Value, GetReadAddress(Item), 1);
        reinterpret_cast<UObject *>(&Class->Defaults(0))->SaveConfig();
    } else {
        UStructProperty *Struct = 0;
        if (Item->Parent && Item->Parent->IsProperty())
            Struct = Cast<UStructProperty>(static_cast<FPropertyItem *>(Item->Parent)->Property);
        UObject::GlobalSetProperty(Value, Class, Item->Property,
            Struct ? Struct->Offset + Item->Property->Offset : Item->Property->Offset, Immediate);
    }
    if (OwnerProperties->NotifyHook)
        OwnerProperties->NotifyHook->NotifyPostChange(OwnerProperties);
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);

void Driver_SetProperty(FObjectConfigItem *Item, FTreeItem *Child, const TCHAR *Value)
{
    Escape(&GMalloc);
    Item->FObjectConfigItem::SetProperty(Child, Value);
}
