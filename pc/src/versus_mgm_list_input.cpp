// versus_mgm_list_input.cpp -- keyboard and mouse handling of the Magma list

#include "versus_mgm_heap.h"
#include "versus_mgm_contents.h"

// MgmList::OnKeyDown
bool MgmList::OnKeyDown(MgmWidget &Widget, const MgmKeyEvent &Event)
{
    bool bHandled = Widget.KeyDown(Event);
    if (!bHandled && bEnabled) {
        switch (Event.Key) {
        case MGMKEY_Up:
            if (SelectPrevious()) {
                Widget.BeginFocus(0);
                SetPressed(MGMLIST_None);
                SetHovered(MGMLIST_None);
            } else {
                Widget.MoveFocus(MGMDIR_Up);
            }
            bHandled = true;
            break;
        case MGMKEY_Down:
            if (SelectNext()) {
                Widget.BeginFocus(0);
                SetPressed(MGMLIST_None);
                SetHovered(MGMLIST_None);
            } else {
                Widget.MoveFocus(MGMDIR_Down);
            }
            bHandled = true;
            break;
        case MGMKEY_Left:
            if (bWholeLine)
                Widget.MoveFocus(MGMDIR_Left);
            else if (PreviousColumn())
                Widget.BeginFocus(0);
            else
                Widget.MoveFocus(MGMDIR_Left);
            bHandled = true;
            break;
        case MGMKEY_Right:
            if (bWholeLine)
                Widget.MoveFocus(MGMDIR_Right);
            else if (NextColumn())
                Widget.BeginFocus(0);
            else
                Widget.MoveFocus(MGMDIR_Right);
            bHandled = true;
            break;
        case MGMKEY_Home:
            if (SelectFirst()) {
                Widget.BeginFocus(0);
                SetPressed(MGMLIST_None);
                SetHovered(MGMLIST_None);
            }
            bHandled = true;
            break;
        case MGMKEY_End:
            if (SelectLast()) {
                Widget.BeginFocus(0);
                SetPressed(MGMLIST_None);
                SetHovered(MGMLIST_None);
            }
            bHandled = true;
            break;
        }
    }
    return bHandled;
}

// MgmList::OnKeyUp
bool MgmList::OnKeyUp(MgmWidget &Widget, const MgmKeyEvent &Event)
{
    bool bHandled = Widget.KeyUp(Event);
    if (!bHandled && bEnabled) {
        switch (Event.Key) {
        case MGMKEY_Enter:
        case MGMKEY_ConfirmButton:
            Widget.Press();
            SetPressed(MGMLIST_None);
            SetHovered(MGMLIST_None);
            bHandled = true;
            break;
        case MGMKEY_Escape:
        case MGMKEY_CancelButton:
            Widget.Release();
            SetPressed(MGMLIST_None);
            SetHovered(MGMLIST_None);
            bHandled = true;
            break;
        }
    }
    return bHandled;
}

// MgmList::OnMouseUp
bool MgmList::OnMouseUp(MgmWidget &Widget, const MgmMouseEvent &Event)
{
    Widget.MouseUp(Event);
    if (bEnabled) {
        if (Up.Area && UpBounds.Contains(Event.Position) && Pressed == MGMLIST_Up) {
            if (SelectPrevious())
                Widget.BeginFocus(0);
        } else if (Down.Area && DownBounds.Contains(Event.Position) && Pressed == MGMLIST_Down) {
            if (SelectNext())
                Widget.BeginFocus(0);
        } else {
            INT Line = FindLine(Event.Position);
            if (Line >= 0 && Line == Pressed) {
                Select(Line, false);
                Widget.BeginFocus(0);
                Widget.Press();
            }
        }
        SetPressed(MGMLIST_None);
    }
    return !bEnabled;
}

// MgmList::OnMouseLeave
bool MgmList::OnMouseLeave(MgmWidget &Widget)
{
    Widget.MouseLeave();
    if (bEnabled) {
        SetPressed(MGMLIST_None);
        SetHovered(MGMLIST_None);
    }
    return !bEnabled;
}
