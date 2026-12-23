// versus_new_object_item.cpp -- the line that offers to make a new object
#include "versus_property_items.h"
#include "versus_window_globals.h"

// The class last chosen in such a line; the name is ours.

// FNewObjectItem::OnComboSelectionEndCancel: goes back to the class that was chosen before.
void FNewObjectItem::OnComboSelectionEndCancel()
{
    INT Index = ComboControl->FindString(*ClassName);
    ComboControl->SetCurrent(Index >= 0 ? Index : 0);
}

// FNewObjectItem::OnComboSelectionEndOk
void FNewObjectItem::OnComboSelectionEndOk()
{
    ClassName = ComboControl->GetString(ComboControl->GetCurrent());
    GLastNewObjectClass = ClassName;
    Redraw();
}
