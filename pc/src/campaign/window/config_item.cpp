// config_item.cpp -- the lines of the preferences window, and the window itself
//
// The names of the functions are those of Versus. FConfigItem and FObjectConfigItem are allocation tags of the
// executable.
#include "property_window.h"
#include "window_resources.h"
#include "../core/app_text.h"
#include "../core/config_cache.h"
#include "../core/notify_hook.h"
#include "../object/checked_cast.h"
#include "../object/field_iterator.h"
#include "../object/registry_object_info.h"

#define CPF_Config 0x00001000
#define CPF_GlobalConfig 0x00008000

// FConfigItem::GetCaption
FString FConfigItem::GetCaption()
{
    return Prefs.Caption;
}

// FObjectConfigItem::GetReadAddress: the value in the defaults of the class.
BYTE *FObjectConfigItem::GetReadAddress(FTreeItem *Child, INT Index, bool bOnlyThat)
{
    return Child->GetBase((BYTE *)Class->Defaults.Data);
}

// FObjectConfigItem::OnItemSetFocus
void FObjectConfigItem::OnItemSetFocus()
{
    FHeaderItem::OnItemSetFocus();
    AddButton(LocalizeGeneral("DefaultsButton", GPackage, 0),
        FDelegate(this, (TDelegate)&FObjectConfigItem::OnResetToDefaults));
}

// FObjectConfigItem::OnResetToDefaults
void FObjectConfigItem::OnResetToDefaults()
{
    LazyLoadClass();
    if (Class) {
        UObject::ResetConfig(Class, L"", 1);
        InvalidateRect(OwnerProperties->List, 0, 1);
        UpdateWindow(OwnerProperties->List);
    }
    Redraw();
}

// FObjectConfigItem::LazyLoadClass: finds the class on first use, and says so in the caption when
// it cannot be loaded.
void FObjectConfigItem::LazyLoadClass()
{
    if (!Class && !Failed) {
        Class = UObject::StaticLoadClass(UObject::StaticClass(), 0, *ClassName, 0, 2, 0);
        if (!Class) {
            Failed = 1;
            // The original passes the string itself, not its text, to the format.
            Caption = FString::Printf(LocalizeError("FailedConfigLoad", GPackage, 0), ClassName);
        }
    }
}

// FObjectConfigItem::Expand: a line for each property of the class that the configuration keeps.
void FObjectConfigItem::Expand()
{
    LazyLoadClass();
    if (Class) {
        if (!Children.Num()) {
            Class->GetDefaultObject()->LoadConfig(1, 0, 0);
            for (TFieldIterator<UProperty> It(Class); It; ++It)
                if (AcceptFlags(It->PropertyFlags)
                    && (Class == It->GetOwnerClass() || !(It->PropertyFlags & CPF_GlobalConfig))
                    && (Category == NAME_None || It->Category == Category))
                    Children(Children.Add()) = new(L"FPropertyItem") FPropertyItem(OwnerProperties, this, *It,
                        It->GetFName(), It->Offset, -1, 666);
        }
        FTreeItem::Expand();
    } else {
        Expandable = 0;
        Redraw();
    }
}

// FObjectConfigItem::SetProperty: a driver's caption is stored as the driver's class. An element
// of an array goes into the defaults, which are then saved. Anything else is set everywhere.
void FObjectConfigItem::SetProperty(FTreeItem *Child, const TCHAR *Value)
{
    FPropertyItem *Item = static_cast<FPropertyItem *>(Child);
    if (OwnerProperties->NotifyHook)
        OwnerProperties->NotifyHook->NotifyPreChange(OwnerProperties);
    if (Cast<UClassProperty>(Item->Property) && !appStricmp(*Item->Property->Category, L"Drivers")) {
        UClassProperty *ClassProperty = CastChecked<UClassProperty>(Item->Property);
        TArray<FRegistryObjectInfo> Classes;
        UObject::GetRegistryObjects(Classes, UClass::StaticClass(), ClassProperty->MetaClass, 0);
        for (INT i = 0; i < Classes.Num(); i++) {
            TCHAR Path[4096];
            appStrcpy(Path, *Classes(i).Object);
            TCHAR *Dot = (TCHAR *)appStrstr(Path, L".");
            const TCHAR *Text;
            if (Dot) {
                *Dot++ = 0;
                Text = Localize(Dot, L"ClassCaption", Path, 0, 0, 1);
            } else {
                Text = Localize("Language", "Language", L"Core", Path, 0, 1);
            }
            if (!appStricmp(Text, Value))
                GConfig->SetString(Item->Property->GetOwnerClass()->GetPathName(), Item->Property->GetName(),
                    *Classes(i).Object, 0);
        }
    } else if (Cast<UArrayProperty>(Item->Property->GetOuter())) {
        Item->Property->ImportText(Value, GetReadAddress(Item), 1);
        Class->GetDefaultObject()->SaveConfig();
    } else {
        UObject::GlobalSetProperty(Value, Class, Item->Property, Item->Property->Offset, Immediate);
    }
    if (OwnerProperties->NotifyHook)
        OwnerProperties->NotifyHook->NotifyPostChange(OwnerProperties);
}
