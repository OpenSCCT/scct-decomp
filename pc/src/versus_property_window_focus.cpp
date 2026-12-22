// versus_property_window_focus.cpp -- a property window's focused item and its end
#include "versus_property_items.h"

// The property windows waiting to be deleted; the name is ours.
extern TArray<WPropertiesBase *> DeletedPropertyWindows;

// WPropertiesBase::SetItemFocus: moves the focus to the current line of the list, or drops it.
void WPropertiesBase::SetItemFocus(UBOOL bFocus)
{
    if (FocusItem)
        FocusItem->OnItemKillFocus(0);
    FocusItem = 0;
    if (bFocus && List.GetCount() > 0)
        FocusItem = List.GetItem(List.GetCurrent());
    if (FocusItem)
        FocusItem->OnItemSetFocus();
}

// WPropertiesBase::OnDestroy
void WPropertiesBase::OnDestroy()
{
    WWindow::OnDestroy();
    DeletedPropertyWindows.AddItem(this);
}
