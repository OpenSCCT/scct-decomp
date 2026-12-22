// versus_config_item_create.cpp -- how the configuration window's class item begins and ends
#include "versus_property_items.h"

// FObjectConfigItem::FObjectConfigItem
FObjectConfigItem::FObjectConfigItem(WPropertiesBase *InOwnerProperties, FTreeItem *InParent,
    const TCHAR *InCaption, const TCHAR *InClassName, INT InUnk68, UBOOL InImmediate)
    : FPropertyItemBase(InOwnerProperties, InParent, InCaption, CPF_Config),
      ClassName(InClassName), Immediate(InImmediate), Class(0), Failed(0), unk_68(InUnk68)
{
}

// Scaffolding for the link, not part of the unit.
inline void *operator new(unsigned int, void *Mem) { return Mem; }
void Driver_1ec80(void **Mem, WPropertiesBase *Owner, FTreeItem **Items, INT *Values,
    const TCHAR **Text)
{
    new (Mem[0]) FObjectConfigItem(Owner, Items[0], Text[0], Text[1], Values[0], Values[1]);
    new (Mem[1]) FObjectConfigItem(Owner, Items[1], Text[2], Text[3], Values[2], Values[3]);
}
