// versus_config_item_class.cpp -- finding the class a configuration item stands for
#include "versus_property_items.h"

// FObjectConfigItem::LazyLoadClass: finds the class on first use, and says so in the caption when
// it cannot be loaded.
void FObjectConfigItem::LazyLoadClass()
{
    if (!Class && !Failed) {
        Class = UObject::StaticLoadClass(UObject::StaticClass(), 0, *ClassName, 0, 2, 0);
        if (!Class) {
            Failed = 1;
            // The original passes the string itself, not its text, to the format.
            Caption = FString::Printf(L"%s (failed load)", ClassName);
        }
    }
}

// FObjectConfigItem::OnResetToDefaults
void FObjectConfigItem::OnResetToDefaults()
{
    LazyLoadClass();
    if (Class) {
        ResetConfig(Class);
        InvalidateRect(OwnerProperties->List, 0, 1);
        UpdateWindow(OwnerProperties->List);
    }
    Redraw();
}

// Scaffolding for the link, not part of the unit.
void Driver_1de20(FObjectConfigItem **Items, TDelegate *Actions)
{
    Items[0]->LazyLoadClass();
    Items[1]->LazyLoadClass();
    Actions[0] = (TDelegate)&FObjectConfigItem::OnResetToDefaults;
}
