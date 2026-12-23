// list_box_context.cpp -- what the right button does in a list box
#include "control_events.h"

// WListBox::OnRightButtonDown: selects the entry under the mouse, then calls the delegate.
void WListBox::OnRightButtonDown()
{
    SetCurrent(ItemFromPoint(GetCursorPos()), 1);
    RightClickDelegate();
}
