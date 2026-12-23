// property_item_base_link.cpp -- the property item base's constructor, linked in
// as context
#include "property_items.h"

// FPropertyItemBase::FPropertyItemBase
__declspec(noinline) FPropertyItemBase::FPropertyItemBase(WPropertiesBase *InOwnerProperties,
    FTreeItem *InParent, const TCHAR *InCaption, DWORD InFlagMask)
    : FHeaderItem(InOwnerProperties, InParent), Caption(InCaption), FlagMask(InFlagMask),
      BaseClass(0)
{
}
