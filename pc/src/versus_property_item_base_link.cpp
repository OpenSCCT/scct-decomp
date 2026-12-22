// versus_property_item_base_link.cpp -- the property item base's constructor and destructor,
// linked in as context
//
// The body follows the unit versus-vd-5e10 and versus-fpropertyitembase-destructor. Never a unit of its own; noinline stands for the
// callers this link does not have.
#include "versus_property_items.h"

// FPropertyItemBase::FPropertyItemBase
__declspec(noinline) FPropertyItemBase::FPropertyItemBase(WPropertiesBase *InOwnerProperties,
    FTreeItem *InParent, const TCHAR *InCaption, DWORD InFlagMask)
    : FHeaderItem(InOwnerProperties, InParent), Caption(InCaption), FlagMask(InFlagMask),
      BaseClass(0)
{
}

// FPropertyItemBase::~FPropertyItemBase
__declspec(noinline) FPropertyItemBase::~FPropertyItemBase()
{
}
