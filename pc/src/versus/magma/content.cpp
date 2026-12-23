// content.cpp -- how a button and a text entry of the Magma library take input
#include "heap.h"
#include "contents.h"
#include "inlines.h"
#include "interface/library.h"

template class std::_Tree<std::_Tmap_traits<INT, MagmaWideString, std::less<INT>,
    MagmaAllocator<std::pair<const INT, MagmaWideString> >, false> >;

template class std::_Tree<std::_Tmap_traits<INT, INT, std::less<INT>,
    MagmaAllocator<std::pair<const INT, INT> >, false> >;

template class std::basic_string<wchar_t, std::char_traits<wchar_t>, MagmaAllocator<wchar_t> >;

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
            Widget.Cancel();
            return true;
        }
        Widget.SetPressed(false);
    }
    return bHandled;
}

// MgmButtonContent::OnMouseDown
bool MgmButtonContent::OnMouseDown(MgmWidget &Widget, const MgmMouseEvent &Event)
{
    Widget.MouseDown(Event);
    if (bTakesInput)
        Widget.SetPressed(true);
    return !bTakesInput;
}

// MgmButtonContent::OnMouseUp
bool MgmButtonContent::OnMouseUp(MgmWidget &Widget, const MgmMouseEvent &Event)
{
    Widget.MouseUp(Event);
    if (bTakesInput) {
        Widget.SetPressed(false);
        Widget.Press();
    }
    return !bTakesInput;
}

// MgmButtonContent::OnMouseEnter
bool MgmButtonContent::OnMouseEnter(MgmWidget &Widget)
{
    Widget.MouseEnter();
    if (bTakesInput)
        Widget.SetHovered(true);
    return !bTakesInput;
}

// MgmButtonContent::OnMouseLeave
bool MgmButtonContent::OnMouseLeave(MgmWidget &Widget)
{
    Widget.MouseLeave();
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

// MgmTextEntry::OnMouseEnter
bool MgmTextEntry::OnMouseEnter(MgmWidget &Widget)
{
    bool bHandled = Widget.MouseEnter();
    Widget.SetHovered(true);
    return bHandled;
}

// MgmTextEntry::OnMouseLeave
bool MgmTextEntry::OnMouseLeave(MgmWidget &Widget)
{
    bool bHandled = Widget.MouseLeave();
    Widget.SetHovered(false);
    return bHandled;
}

// MgmTextEntry::OnMouseDown
bool MgmTextEntry::OnMouseDown(MgmWidget &Widget, const MgmMouseEvent &Event)
{
    bool bHandled = Widget.MouseDown(Event);
    PlaceCaret(Widget, Event.Position);
    return bHandled;
}

// MgmTextEntry::GetType
INT MgmTextEntry::GetType() const
{
    return MGMCONTENT_EditBox;
}

// MgmAreaContent::SetPlaying
void MgmAreaContent::SetPlaying(bool bValue)
{
    if (Link.Area)
        Link.Timing->SetPlaying(Link.Area, bValue);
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

// MgmText::GetType
INT MgmText::GetType() const
{
    return MGMCONTENT_Text;
}

// MgmRectContent::GetType
INT MgmRectContent::GetType() const
{
    return MGMCONTENT_Placeholder;
}
