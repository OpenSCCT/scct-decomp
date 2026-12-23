// versus_mgm_text_entry_keys.cpp -- what the keys do to a text being edited

#include "versus_mgm_heap.h"
#include "versus_mgm_contents.h"

// MgmTextEntry::OnKeyDown
bool MgmTextEntry::OnKeyDown(MgmWidget &Widget, const MgmKeyEvent &Event)
{
    bool bHandled = Widget.KeyDown(Event);
    if (Event.Key == MGMKEY_None) {
        if (Text.length() < Limit || Limit == 0)
            Text.insert(Text.begin() + CaretIndex++, Event.Character);
        return true;
    }
    switch (Event.Key) {
    case MGMKEY_Enter:
        Widget.Press();
        EndEdit(false);
        CaretIndex = Text.length();
        Widget.MoveFocus(MGMDIR_Down);
        return true;
    case MGMKEY_Escape:
    case MGMKEY_CancelButton:
        Widget.Release();
        EndEdit(true);
        CaretIndex = Text.length();
        return true;
    case MGMKEY_Left:
        if (CaretIndex > 0)
            --CaretIndex;
        return true;
    case MGMKEY_Right:
        if (CaretIndex < Text.length())
            ++CaretIndex;
        return true;
    case MGMKEY_Up:
        if (Widget.MoveFocus(MGMDIR_Up) != &Widget) {
            EndEdit(false);
            CaretIndex = Text.length();
        }
        return true;
    case MGMKEY_Down:
        if (Widget.MoveFocus(MGMDIR_Down) != &Widget) {
            EndEdit(false);
            CaretIndex = Text.length();
        }
        return true;
    case MGMKEY_Home:
        if (CaretIndex > 0)
            CaretIndex = 0;
        return true;
    case MGMKEY_End:
        if (CaretIndex < Text.length())
            CaretIndex = Text.length();
        return true;
    case MGMKEY_Backspace:
        if (CaretIndex > 0)
            Text.erase(Text.begin() + --CaretIndex);
        return true;
    case MGMKEY_Delete:
        if (CaretIndex < Text.length())
            Text.erase(Text.begin() + CaretIndex);
        return true;
    }
    return bHandled;
}
