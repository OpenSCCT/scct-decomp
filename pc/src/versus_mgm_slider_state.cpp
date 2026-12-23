// versus_mgm_slider_state.cpp -- range, value, part states, input and drawing of the Magma slider

#include "versus_mgm_contents.h"
#include "versus_mgm_draw_state.h"

// MgmAreaLink::SetTiming
void MgmAreaLink::SetTiming(INT Index)
{
    Timing = GMgmTimings->GetTiming(Index);
}

// MgmSlider::IsBelowMax
bool MgmSlider::IsBelowMax() const
{
    return bSnapping ? GetNearestValue() < RangeMax : Value < RangeMax;
}

// MgmSlider::IsAboveMin
bool MgmSlider::IsAboveMin() const
{
    return bSnapping ? GetNearestValue() > RangeMin : Value > RangeMin;
}

// MgmSlider::Tick
void MgmSlider::Tick(FLOAT Seconds, FLOAT DeltaSeconds)
{
    if (Header.Area)
        Header.Timing->Advance(&HeaderTime, &HeaderPlaying, Header.Area, DeltaSeconds);
    if (Handle.Area)
        Handle.Timing->Advance(&HandleTime, &HandlePlaying, Handle.Area, DeltaSeconds);
    if (Knob.Area)
        Knob.Timing->Advance(&KnobTime, &KnobPlaying, Knob.Area, DeltaSeconds);
    if (Footer.Area)
        Footer.Timing->Advance(&FooterTime, &FooterPlaying, Footer.Area, DeltaSeconds);
}

// MgmSlider::CanMoveHeader
bool MgmSlider::CanMoveHeader() const
{
    if (IsReversed())
        return IsBelowMax();
    return IsAboveMin();
}

// MgmSlider::CanMoveFooter
bool MgmSlider::CanMoveFooter() const
{
    if (IsReversed())
        return IsAboveMin();
    return IsBelowMax();
}

// MgmSlider::UpdateHeader
void MgmSlider::UpdateHeader()
{
    if (Header.Area && (Header.Area->GetType() == MGMAREA_Button || Header.Area->GetType() == MGMAREA_CheckBox)) {
        MgmStateArea *Button = (MgmStateArea *)Header.Area;
        INT State = 2;
        if (CanMoveHeader() && bEnabled) {
            if (PressedPart == MGMSLIDER_Header)
                State = 1;
            else
                State = HoverPart == MGMSLIDER_Header ? 4 : 0;
        }
        Button->SetState(State, 1, Header.Timing->GetsPlaying());
        HeaderTime = Button->GetTime();
        HeaderPlaying = Button->Playing;
    }
}

// MgmSlider::UpdateFooter
void MgmSlider::UpdateFooter()
{
    if (Footer.Area && (Footer.Area->GetType() == MGMAREA_Button || Footer.Area->GetType() == MGMAREA_CheckBox)) {
        // BUG: the header's area, not the footer's, takes the footer's state.
        MgmStateArea *Button = (MgmStateArea *)Header.Area;
        INT State = 2;
        if (CanMoveFooter() && bEnabled) {
            if (PressedPart == MGMSLIDER_Footer)
                State = 1;
            else
                State = HoverPart == MGMSLIDER_Footer ? 4 : 0;
        }
        Button->SetState(State, 1, Footer.Timing->GetsPlaying());
        FooterTime = Button->GetTime();
        FooterPlaying = Button->Playing;
    }
}

// MgmSlider::UpdateKnob
void MgmSlider::UpdateKnob()
{
    if (Knob.Area && (Knob.Area->GetType() == MGMAREA_Button || Knob.Area->GetType() == MGMAREA_CheckBox)) {
        MgmStateArea *Button = (MgmStateArea *)Knob.Area;
        INT State;
        if (!bEnabled)
            State = 2;
        else if (PressedPart == MGMSLIDER_Knob)
            State = 1;
        else if (HoverPart == MGMSLIDER_Knob)
            State = 4;
        else
            State = bFocused ? 3 : 0;
        Button->SetState(State, 1, Knob.Timing->GetsPlaying());
        KnobTime = Button->GetTime();
        KnobPlaying = Button->Playing;
    }
}

// MgmSlider::UpdateHandle
void MgmSlider::UpdateHandle()
{
    if (Handle.Area && (Handle.Area->GetType() == MGMAREA_Button || Handle.Area->GetType() == MGMAREA_CheckBox)) {
        MgmStateArea *Button = (MgmStateArea *)Handle.Area;
        INT State = 2;
        if (bEnabled) {
            if (PressedPart == MGMSLIDER_Handle)
                State = 1;
            else
                State = HoverPart == MGMSLIDER_Handle ? 4 : 0;
        }
        Button->SetState(State, 1, Handle.Timing->GetsPlaying());
        HandleTime = Button->GetTime();
        HandlePlaying = Button->Playing;
    }
}

// MgmSlider::UpdatePart
void MgmSlider::UpdatePart(INT Part)
{
    switch (Part) {
    case MGMSLIDER_None:
        return;
    case MGMSLIDER_Header:
        UpdateHeader();
        return;
    case MGMSLIDER_Footer:
        UpdateFooter();
        return;
    case MGMSLIDER_Knob:
        UpdateKnob();
        return;
    case MGMSLIDER_Handle:
        UpdateHandle();
        return;
    }
}

// MgmSlider::SetHoverPart
void MgmSlider::SetHoverPart(INT Part)
{
    INT Previous = HoverPart;
    HoverPart = Part;
    if (Part != Previous) {
        UpdatePart(Previous);
        UpdatePart(HoverPart);
    }
}

// MgmSlider::SetPressedPart
void MgmSlider::SetPressedPart(INT Part)
{
    INT Previous = PressedPart;
    PressedPart = Part;
    if (Part != Previous) {
        UpdatePart(Previous);
        UpdatePart(PressedPart);
    }
}

// MgmSlider::SetRange
void MgmSlider::SetRange(INT InMin, INT InMax)
{
    bool bWasBelowMax = IsBelowMax();
    bool bWasAboveMin = IsAboveMin();
    RangeMin = InMin;
    RangeMax = InMax;
    if (!IsBelowMax() || !bWasBelowMax) {
        if (IsReversed())
            UpdateHeader();
        else
            UpdateFooter();
    }
    if (!IsAboveMin() || !bWasAboveMin) {
        if (IsReversed())
            UpdateFooter();
        else
            UpdateHeader();
    }
}

// MgmSlider::SetValue
void MgmSlider::SetValue(FLOAT NewValue)
{
    if (Value != NewValue) {
        bool bWasBelowMax = IsBelowMax();
        bool bWasAboveMin = IsAboveMin();
        Value = NewValue;
        if (!IsBelowMax() || !bWasBelowMax) {
            if (IsReversed())
                UpdateHeader();
            else
                UpdateFooter();
        }
        if (!IsAboveMin() || !bWasAboveMin) {
            if (IsReversed())
                UpdateFooter();
            else
                UpdateHeader();
        }
    }
}

// MgmSlider::DragTo
void MgmSlider::DragTo(const MgmPoint &Position)
{
    INT Max = RangeMax;
    INT Min = RangeMin;
    INT Range = Max - Min;
    FLOAT NewValue;
    if (Orientation == 0) {
        INT Inset = KnobBounds.GetWidth() / 2 + Margin;
        if (Position.X < HandleBounds.Left + Inset) {
            if (Order == 0)
                SetWholeValue(Min);
            else
                SetWholeValue(Max);
        } else if (Position.X > HandleBounds.Right - Inset) {
            if (Order == 0)
                SetWholeValue(Max);
            else
                SetWholeValue(Min);
        } else {
            FLOAT Span = Range;
            FLOAT Offset = Position.X - HandleBounds.Left - Inset;
            Offset = Offset * Span / (HandleBounds.GetWidth() - Inset * 2);
            if (Order == 1)
                NewValue = Span - Offset + Min;
            else
                NewValue = Min + Offset;
            SetValue(NewValue);
        }
    } else {
        INT Inset = KnobBounds.GetHeight() / 2 + Margin;
        if (Position.Y < HandleBounds.Top + Inset) {
            if (Order == 0)
                SetWholeValue(Max);
            else
                SetWholeValue(Min);
        } else if (Position.Y > HandleBounds.Bottom - Inset) {
            if (Order == 0)
                SetWholeValue(Min);
            else
                SetWholeValue(Max);
        } else {
            FLOAT Span = Range;
            FLOAT Offset = Position.Y - HandleBounds.Top - Inset;
            Offset = Offset * Span / (HandleBounds.GetHeight() - Inset * 2);
            if (Order == 0)
                NewValue = Span - Offset + Min;
            else
                NewValue = Min + Offset;
            SetValue(NewValue);
        }
    }
}

// MgmSlider::FindPart
INT MgmSlider::FindPart(const MgmPoint &Position) const
{
    if (bEnabled) {
        if (HeaderBounds.Contains(Position) && CanMoveHeader())
            return MGMSLIDER_Header;
        if (FooterBounds.Contains(Position) && CanMoveFooter())
            return MGMSLIDER_Footer;
        if (KnobBounds.Contains(Position))
            return MGMSLIDER_Knob;
        if (HandleBounds.Contains(Position))
            return MGMSLIDER_Handle;
    }
    return MGMSLIDER_None;
}

// MgmSlider::Increase
void MgmSlider::Increase()
{
    FLOAT NewValue = Value + 1.0f;
    FLOAT Limit = RangeMax;
    SetValue(NewValue < Limit ? NewValue : Limit);
}

// MgmSlider::Decrease
void MgmSlider::Decrease()
{
    FLOAT NewValue = Value - 1.0f;
    FLOAT Limit = RangeMin;
    SetValue(NewValue > Limit ? NewValue : Limit);
}

// MgmSlider::OnMouseUp
bool MgmSlider::OnMouseUp(MgmWidget &Widget, const MgmMouseEvent &Event)
{
    Widget.MouseUp(Event);
    INT Part = FindPart(Event.Position);
    if (Part == PressedPart) {
        INT OldValue = GetNearestValue();
        switch (Part) {
        case MGMSLIDER_Header:
            if (IsReversed())
                Increase();
            else
                Decrease();
            break;
        case MGMSLIDER_Footer:
            if (IsReversed())
                Decrease();
            else
                Increase();
            break;
        case MGMSLIDER_Knob:
            if (bDragging)
                DragTo(Event.Position);
            break;
        case MGMSLIDER_Handle:
            DragTo(Event.Position);
            break;
        }
        if (GetNearestValue() != OldValue)
            Widget.Press();
    }
    SetPressedPart(MGMSLIDER_None);
    SetHoverPart(Part);
    bDragging = false;
    return false;
}

// MgmSlider::OnMouseMove
bool MgmSlider::OnMouseMove(MgmWidget &Widget, const MgmMouseEvent &Event)
{
    Widget.MouseMove(Event);
    if (bDragging) {
        INT OldValue = GetNearestValue();
        DragTo(Event.Position);
        if (GetNearestValue() != OldValue)
            Widget.Press();
    } else {
        SetHoverPart(FindPart(Event.Position));
        if (PressedPart != HoverPart)
            SetPressedPart(MGMSLIDER_None);
    }
    return false;
}

// MgmSlider::OnMouseLeave
bool MgmSlider::OnMouseLeave(MgmWidget &Widget)
{
    Widget.MouseLeave();
    SetPressedPart(MGMSLIDER_None);
    SetHoverPart(MGMSLIDER_None);
    return false;
}

// MgmSlider::GetType
INT MgmSlider::GetType() const
{
    return MGMCONTENT_Slider;
}

// MgmSlider::IsDragging
bool MgmSlider::IsDragging()
{
    return bDragging;
}

// MgmSlider::OnKeyUp
bool MgmSlider::OnKeyUp(MgmWidget &Widget, const MgmKeyEvent &Event)
{
    bool bHandled = Widget.KeyUp(Event);
    switch (Event.Key) {
    case MGMKEY_Enter:
    case MGMKEY_ConfirmButton:
        Widget.Press();
        return true;
    case MGMKEY_Escape:
    case MGMKEY_CancelButton:
        Widget.Cancel();
        return true;
    default:
        return bHandled;
    }
}

// MgmSlider::OnMouseDown
bool MgmSlider::OnMouseDown(MgmWidget &Widget, const MgmMouseEvent &Event)
{
    Widget.MouseDown(Event);
    SetPressedPart(FindPart(Event.Position));
    SetHoverPart(PressedPart);
    if (PressedPart == MGMSLIDER_Knob)
        bDragging = true;
    return false;
}

// MgmSlider::OnStateChanged
void MgmSlider::OnStateChanged(MgmWidget &Widget, INT)
{
    bool bWasFocused = bFocused;
    bool bWasEnabled = bEnabled;
    bool bKnobUpdated = false;
    bFocused = Widget.bFocused;
    bEnabled = Widget.bEnabled;
    if (bFocused != bWasFocused) {
        UpdateKnob();
        bKnobUpdated = true;
    }
    if (bEnabled != bWasEnabled) {
        UpdateHandle();
        if (!bKnobUpdated)
            UpdateKnob();
    }
}

// MgmSlider::OnKeyDown
bool MgmSlider::OnKeyDown(MgmWidget &Widget, const MgmKeyEvent &Event)
{
    bool bHandled = Widget.KeyDown(Event);
    INT OldValue = GetNearestValue();
    switch (Event.Key) {
    case MGMKEY_Up:
        if (Orientation == 1 && Order == 0 && IsBelowMax())
            Increase();
        else if (Orientation == 1 && Order == 1 && IsAboveMin())
            Decrease();
        else
            Widget.MoveFocus(MGMDIR_Up);
        break;
    case MGMKEY_Down:
        if (Orientation == 1 && Order == 0 && IsAboveMin())
            Decrease();
        else if (Orientation == 1 && Order == 1 && IsBelowMax())
            Increase();
        else
            Widget.MoveFocus(MGMDIR_Down);
        break;
    case MGMKEY_Left:
        if (Orientation == 0 && Order == 0 && IsAboveMin())
            Decrease();
        else if (Orientation == 0 && Order == 1 && IsBelowMax())
            Increase();
        else
            Widget.MoveFocus(MGMDIR_Left);
        break;
    case MGMKEY_Right:
        if (Orientation == 0 && Order == 0 && IsBelowMax())
            Increase();
        else if (Orientation == 0 && Order == 1 && IsAboveMin())
            Decrease();
        else
            Widget.MoveFocus(MGMDIR_Right);
        break;
    case MGMKEY_Home:
        if (IsReversed())
            SetWholeValue(RangeMax);
        else
            SetWholeValue(RangeMin);
        break;
    case MGMKEY_End:
        if (IsReversed())
            SetWholeValue(RangeMin);
        else
            SetWholeValue(RangeMax);
        break;
    }
    SetPressedPart(MGMSLIDER_None);
    SetHoverPart(MGMSLIDER_None);
    bDragging = false;
    if (GetNearestValue() != OldValue)
        return Widget.Press();
    return bHandled;
}

// MgmSlider::Draw
void MgmSlider::Draw()
{
    Layout();
    if (bEndsChanged) {
        UpdateHeader();
        UpdateFooter();
        bEndsChanged = false;
    }
    MgmPositionKeyframe Position;
    GMgmRenderState->PushColor();
    GMgmRenderState->MultiplyColor(FMagmaColor(Keyframe->StateColor));
    if (Header.Area) {
        Header.Area->SetTime(HeaderTime, false);
        Position.Position.X = HeaderBounds.Left;
        Position.Position.Y = HeaderBounds.Top;
        GMgmRenderState->PushPosition(Position);
        GMgmRenderState->PushDepth();
        Header.Area->Render();
        GMgmRenderState->PopDepth();
        GMgmRenderState->PopPosition();
    }
    if (Footer.Area) {
        Footer.Area->SetTime(FooterTime, false);
        Position.Position.X = FooterBounds.Left;
        Position.Position.Y = FooterBounds.Top;
        GMgmRenderState->PushPosition(Position);
        GMgmRenderState->PushDepth();
        Footer.Area->Render();
        GMgmRenderState->PopDepth();
        GMgmRenderState->PopPosition();
    }
    if (Handle.Area) {
        Handle.Area->SetTime(HandleTime, false);
        Position.Position.X = HandleBounds.Left;
        Position.Position.Y = HandleBounds.Top;
        GMgmRenderState->PushPosition(Position);
        GMgmRenderState->PushDepth();
        Handle.Area->Render();
        GMgmRenderState->PopDepth();
        GMgmRenderState->PopPosition();
    }
    if (Knob.Area) {
        Knob.Area->SetTime(KnobTime, false);
        Position.Position.X = KnobBounds.Left;
        Position.Position.Y = KnobBounds.Top;
        GMgmRenderState->PushPosition(Position);
        GMgmRenderState->PushDepth();
        Knob.Area->Render();
        GMgmRenderState->PopDepth();
        GMgmRenderState->PopPosition();
    }
    GMgmRenderState->PopColor();
}
