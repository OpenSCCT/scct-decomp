// versus_mgm_content_input.cpp -- how a button and a text entry of the Magma library take input

#include "versus_mgm_heap.h"
#include "versus_mgm_elements.h"

// MgmButtonContent::OnKeyDown
bool MgmButtonContent::OnKeyDown(MgmWidget &Widget, const MgmKeyEvent &Event)
{
    bool bHandled = Widget.KeyDown(Event);
    if (!bHandled && bTakesInput) {
        switch (Event.Key) {
        case MGMKEY_Up:
            Widget.MoveFocus(MGMDIR_Up);
            return true;
        case MGMKEY_Down:
            Widget.MoveFocus(MGMDIR_Down);
            return true;
        case MGMKEY_Left:
            Widget.MoveFocus(MGMDIR_Left);
            return true;
        case MGMKEY_Right:
            Widget.MoveFocus(MGMDIR_Right);
            return true;
        }
    }
    return bHandled;
}

// MgmButtonContent::OnKeyUp
bool MgmButtonContent::OnKeyUp(MgmWidget &Widget, const MgmKeyEvent &Event)
{
    bool bHandled = Widget.KeyUp(Event);
    if (!bHandled && bTakesInput) {
        switch (Event.Key) {
        case MGMKEY_Enter:
        case MGMKEY_ConfirmButton:
            Widget.Press();
            return true;
        case MGMKEY_Escape:
        case MGMKEY_CancelButton:
            Widget.Release();
            return true;
        }
        Widget.SetPressed(false);
    }
    return bHandled;
}

// MgmButtonContent::OnMousePressed
bool MgmButtonContent::OnMousePressed(MgmWidget &Widget, const MgmMouseEvent &Event)
{
    Widget.MousePressed(Event);
    if (bTakesInput)
        Widget.SetPressed(true);
    return !bTakesInput;
}

// MgmButtonContent::OnMouseReleased
bool MgmButtonContent::OnMouseReleased(MgmWidget &Widget, const MgmMouseEvent &Event)
{
    Widget.MouseReleased(Event);
    if (bTakesInput) {
        Widget.SetPressed(false);
        Widget.Press();
    }
    return !bTakesInput;
}

// MgmButtonContent::OnMouseEntered
bool MgmButtonContent::OnMouseEntered(MgmWidget &Widget)
{
    Widget.MouseEntered();
    if (bTakesInput)
        Widget.SetHovered(true);
    return !bTakesInput;
}

// MgmButtonContent::OnMouseLeft
bool MgmButtonContent::OnMouseLeft(MgmWidget &Widget)
{
    Widget.MouseLeft();
    if (bTakesInput) {
        Widget.SetHovered(false);
        Widget.SetPressed(false);
    }
    return !bTakesInput;
}

// MgmButtonContent::Tick
void MgmButtonContent::Tick(FLOAT, FLOAT DeltaSeconds)
{
    if (Link.Area)
        Link.Timing->Advance(&Time, &bPlaying, Link.Area, DeltaSeconds);
}

// MgmAreaContent::SetPlaying
void MgmAreaContent::SetPlaying(BYTE Value)
{
    if (Link.Area)
        Link.Timing->SetPlaying(Link.Area, Value);
}

// MgmAreaContent::SetTime
void MgmAreaContent::SetTime(FLOAT Seconds)
{
    if (Link.Area)
        Link.Timing->SetTime(Link.Area, Seconds);
}

// MgmAreaContent::Tick
void MgmAreaContent::Tick(FLOAT Seconds, FLOAT DeltaSeconds)
{
    if (Link.Area)
        Link.Timing->Start(Link.Area, Seconds, DeltaSeconds);
}

// MgmTextEntry::GetBounds
MgmImageRegion &MgmTextEntry::GetBounds(MgmImageRegion &Bounds)
{
    if (Background.Area)
        Background.Area->GetBounds(Bounds);
    else
        Bounds = MgmImageRegion();
    MgmPoint Position;
    Keyframe->GetPosition(Position);
    Bounds.Translate(Position.X, Position.Y);
    return Bounds;
}

// MgmTextEntry::OnMouseEntered
bool MgmTextEntry::OnMouseEntered(MgmWidget &Widget)
{
    bool bHandled = Widget.MouseEntered();
    Widget.SetHovered(true);
    return bHandled;
}

// MgmTextEntry::OnMouseLeft
bool MgmTextEntry::OnMouseLeft(MgmWidget &Widget)
{
    bool bHandled = Widget.MouseLeft();
    Widget.SetHovered(false);
    return bHandled;
}

// MgmTextEntry::OnMousePressed
bool MgmTextEntry::OnMousePressed(MgmWidget &Widget, const MgmMouseEvent &Event)
{
    bool bHandled = Widget.MousePressed(Event);
    PlaceCaret(Widget, Event.Position);
    return bHandled;
}

// MgmTextEntry::GetType
INT MgmTextEntry::GetType() const
{
    return 7;
}

// MgmCheckButton::GetState
INT MgmCheckButton::GetState() const
{
    if (bChecked) {
        if (!bEnabled)
            return 7;
        if (bPressed)
            return 6;
        if (bHovered)
            return 9;
        return bFocused ? 8 : 5;
    }
    return MgmWidget::GetState();
}
