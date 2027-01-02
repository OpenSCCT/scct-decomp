// property_window_making.cpp -- the making of the property windows and of the line that heads a set of objects
//
// The names are those of window.h and tree_item.h.
#include "property_making_views.h"

// WPropertiesBase::WPropertiesBase: a window with a list, which hands the keys and buttons of the list to the window.
WPropertiesBase::WPropertiesBase(FName InPersistentName, WWindow *InOwnerWindow)
    : WWindow(InPersistentName, InOwnerWindow), ShowTreeLines(1), List(this), FocusItem(0)
{
    List.Snoop = this;
}

// FObjectsItem::FObjectsItem: a line with a caption and without any object yet.
FObjectsItem::FObjectsItem(WPropertiesBase *InOwnerProperties, FTreeItem *InParent, DWORD InFlagMask,
                           const TCHAR *InCaption, UBOOL InByCategory, UBOOL InNotifyParent)
    : FPropertyItemBase(InOwnerProperties, InParent, InFlagMask, InCaption), ByCategory(InByCategory),
      NotifyParent(InNotifyParent)
{
}
