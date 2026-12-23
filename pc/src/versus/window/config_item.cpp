// config_item.cpp -- the lines of the configuration window
#include "property_items.h"
#include "../core/memory_operators.h"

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

// FObjectConfigItem::FObjectConfigItem
FObjectConfigItem::FObjectConfigItem(WPropertiesBase *InOwnerProperties, FTreeItem *InParent,
    const TCHAR *InCaption, const TCHAR *InClassName, UBOOL InImmediate, FName InCategory)
    : FPropertyItemBase(InOwnerProperties, InParent, InCaption, CPF_Config),
      ClassName(InClassName), Category(InCategory), Class(0), Failed(0), Immediate(InImmediate)
{
}

// Scaffolding for the link, not part of the unit.
inline void *operator new(unsigned int, void *Mem) { return Mem; }

void Driver_1ec80(void **Mem, WPropertiesBase *Owner, FTreeItem **Items, UBOOL *Values,
    FName *Names, const TCHAR **Text)
{
    new (Mem[0]) FObjectConfigItem(Owner, Items[0], Text[0], Text[1], Values[0], Names[0]);
    new (Mem[1]) FObjectConfigItem(Owner, Items[1], Text[2], Text[3], Values[1], Names[1]);
}

// Scaffolding for the link, not part of the unit.
void Driver_1de20(FObjectConfigItem **Items, TDelegate *Actions)
{
    Items[0]->LazyLoadClass();
    Items[1]->LazyLoadClass();
    Actions[0] = (TDelegate)&FObjectConfigItem::OnResetToDefaults;
}
