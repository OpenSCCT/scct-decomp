// versus_mgm_list_input.cpp -- keyboard and mouse handling of the Magma list

#include "versus_mgm_heap.h"
#include "versus_mgm_list.h"

struct MgmKeyEvent {
    INT Key;
};

struct MgmMouseEvent {
    INT Button;
    MgmPoint Position;
};

enum { MGMDIR_Up, MGMDIR_Down, MGMDIR_Left, MGMDIR_Right };

// Virtual key codes.
enum {
    MGMKEY_Enter = 0x0d,
    MGMKEY_Escape = 0x1b,
    MGMKEY_End = 0x23,
    MGMKEY_Home,
    MGMKEY_Left,
    MGMKEY_Up,
    MGMKEY_Right,
    MGMKEY_Down,
    MGMKEY_ConfirmButton = 0x80,
    MGMKEY_CancelButton
};

// The widget that owns the list. A true result from a dispatcher means a handler took the event.
class MgmListWidget {
public:
    virtual ~MgmListWidget();
    virtual void Accept(void *Visitor);
    virtual void WidgetSlot2();
    virtual void BeginFocus(INT Direction);
    virtual void EndFocus();
    virtual void Press();
    virtual void Release();

    MgmListWidget *MoveFocus(INT Direction);
    bool KeyDown(const MgmKeyEvent &Event);
    bool KeyUp(const MgmKeyEvent &Event);
    bool MouseUp(const MgmMouseEvent &Mouse);
    bool MouseLeave();
};

// The list's side of its widget's events.
class MgmInputList : public MgmList {
public:
    bool OnKeyDown(MgmListWidget *Widget, const MgmKeyEvent &Event);
    bool OnKeyUp(MgmListWidget *Widget, const MgmKeyEvent &Event);
    bool OnMouseUp(MgmListWidget *Widget, const MgmMouseEvent &Mouse);
    bool OnMouseLeave(MgmListWidget *Widget);
};

// MgmInputList::OnKeyDown
bool MgmInputList::OnKeyDown(MgmListWidget *Widget, const MgmKeyEvent &Event)
{
    bool bHandled = Widget->KeyDown(Event);
    if (!bHandled && bEnabled) {
        switch (Event.Key) {
        case MGMKEY_Up:
            if (SelectPrevious()) {
                Widget->BeginFocus(0);
                SetPressed(MGMLIST_None);
                SetHovered(MGMLIST_None);
            } else {
                Widget->MoveFocus(MGMDIR_Up);
            }
            bHandled = true;
            break;
        case MGMKEY_Down:
            if (SelectNext()) {
                Widget->BeginFocus(0);
                SetPressed(MGMLIST_None);
                SetHovered(MGMLIST_None);
            } else {
                Widget->MoveFocus(MGMDIR_Down);
            }
            bHandled = true;
            break;
        case MGMKEY_Left:
            if (bWholeLine)
                Widget->MoveFocus(MGMDIR_Left);
            else if (PreviousColumn())
                Widget->BeginFocus(0);
            else
                Widget->MoveFocus(MGMDIR_Left);
            bHandled = true;
            break;
        case MGMKEY_Right:
            if (bWholeLine)
                Widget->MoveFocus(MGMDIR_Right);
            else if (NextColumn())
                Widget->BeginFocus(0);
            else
                Widget->MoveFocus(MGMDIR_Right);
            bHandled = true;
            break;
        case MGMKEY_Home:
            if (SelectFirst()) {
                Widget->BeginFocus(0);
                SetPressed(MGMLIST_None);
                SetHovered(MGMLIST_None);
            }
            bHandled = true;
            break;
        case MGMKEY_End:
            if (SelectLast()) {
                Widget->BeginFocus(0);
                SetPressed(MGMLIST_None);
                SetHovered(MGMLIST_None);
            }
            bHandled = true;
            break;
        }
    }
    return bHandled;
}

// MgmInputList::OnKeyUp
bool MgmInputList::OnKeyUp(MgmListWidget *Widget, const MgmKeyEvent &Event)
{
    bool bHandled = Widget->KeyUp(Event);
    if (!bHandled && bEnabled) {
        switch (Event.Key) {
        case MGMKEY_Enter:
        case MGMKEY_ConfirmButton:
            Widget->Press();
            SetPressed(MGMLIST_None);
            SetHovered(MGMLIST_None);
            bHandled = true;
            break;
        case MGMKEY_Escape:
        case MGMKEY_CancelButton:
            Widget->Release();
            SetPressed(MGMLIST_None);
            SetHovered(MGMLIST_None);
            bHandled = true;
            break;
        }
    }
    return bHandled;
}

// MgmInputList::OnMouseUp
bool MgmInputList::OnMouseUp(MgmListWidget *Widget, const MgmMouseEvent &Mouse)
{
    Widget->MouseUp(Mouse);
    if (bEnabled) {
        if (Up.Area && UpBounds.Contains(Mouse.Position) && Pressed == MGMLIST_Up) {
            if (SelectPrevious())
                Widget->BeginFocus(0);
        } else if (Down.Area && DownBounds.Contains(Mouse.Position) && Pressed == MGMLIST_Down) {
            if (SelectNext())
                Widget->BeginFocus(0);
        } else {
            INT Line = FindLine(Mouse.Position);
            if (Line >= 0 && Line == Pressed) {
                Select(Line, 0);
                Widget->BeginFocus(0);
                Widget->Press();
            }
        }
        SetPressed(MGMLIST_None);
    }
    return !bEnabled;
}

// MgmInputList::OnMouseLeave
bool MgmInputList::OnMouseLeave(MgmListWidget *Widget)
{
    Widget->MouseLeave();
    if (bEnabled) {
        SetPressed(MGMLIST_None);
        SetHovered(MGMLIST_None);
    }
    return !bEnabled;
}
