// versus_window_list_box_context.cpp -- what the right button does in a list box
#include "versus_window_control_events.h"

// WListBox::OnRightButtonDown: selects the entry under the mouse, then calls the delegate.
void WListBox::OnRightButtonDown()
{
    SetCurrent(ItemFromPoint(GetCursorPos()), 1);
    RightClickDelegate();
}
