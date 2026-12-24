// slider_content.cpp -- layout, value, input and drawing of the slider content
#include "slider_content.h"
#include "min_max.h"
#include "render_state.h"
#include "text.h"

namespace magma {

// Slider::IsBelowMax
bool Slider::IsBelowMax() const
{
    return snapping ? GetNearestValue() < rangeMax : value < rangeMax;
}

// Slider::IsAboveMin
bool Slider::IsAboveMin() const
{
    return snapping ? GetNearestValue() > rangeMin : value > rangeMin;
}

// Slider::Accept
void Slider::Accept(Visitor &visitor)
{
    visitor.VisitSlider(*this);
}

// Slider::Tick
void Slider::Tick(int milliseconds, int elapsed)
{
    if (header.area)
        header.timing->Advance(&headerTime, &headerPlaying, header.area, milliseconds, elapsed);
    if (handle.area)
        handle.timing->Advance(&handleTime, &handlePlaying, handle.area, milliseconds, elapsed);
    if (knob.area)
        knob.timing->Advance(&knobTime, &knobPlaying, knob.area, milliseconds, elapsed);
    if (footer.area)
        footer.timing->Advance(&footerTime, &footerPlaying, footer.area, milliseconds, elapsed);
}

// Slider::OnKeyUp
bool Slider::OnKeyUp(Widget &widget, const KeyEvent &event)
{
    bool handled = widget.KeyUp(event);
    switch (event.key) {
    case KEY_Enter:
    case KEY_ConfirmButton:
        widget.Press();
        return true;
    case KEY_Escape:
    case KEY_CancelButton:
    case KEY_BackButton:
        widget.Cancel();
        return true;
    default:
        return handled;
    }
}

// Slider::Layout places the parts in a row or a column, centered on each other.
void Slider::Layout()
{
    if (header.area)
        header.area->GetBounds(bounds.header);
    else
        bounds.header = Region();
    if (handle.area)
        handle.area->GetBounds(bounds.handle);
    else
        bounds.handle = Region();
    if (footer.area)
        footer.area->GetBounds(bounds.footer);
    else
        bounds.footer = Region();
    if (knob.area)
        knob.area->GetBounds(bounds.knob);
    else
        bounds.knob = Region();

    const PositionKeyframe *origin = static_cast<const PositionKeyframe *>(keyframe);
    int range = rangeMax - rangeMin;
    if (orientation == ORIENTATION_Horizontal) {
        int extent = Max(bounds.header.bottom,
            Max(bounds.footer.bottom, Max(bounds.knob.bottom, bounds.handle.bottom)));
        bounds.header.MoveTo(origin->position.x,
            (extent - bounds.header.GetHeight()) / 2 + origin->position.y);
        bounds.handle.MoveTo(bounds.header.left + bounds.header.GetWidth(),
            (extent - bounds.handle.GetHeight()) / 2 + origin->position.y);
        bounds.footer.MoveTo(bounds.handle.left + bounds.handle.GetWidth(),
            (extent - bounds.footer.GetHeight()) / 2 + origin->position.y);
        int travel = bounds.handle.GetWidth() - bounds.knob.GetWidth() - margin * 2;
        int offset = 0;
        if (range > 0) {
            if (snapping)
                offset = (GetNearestValue() - rangeMin) * travel / range;
            else
                offset = int((value - rangeMin) * travel / range);
        }
        if (order == ORDER_Descending)
            offset = travel - offset;
        bounds.knob.MoveTo(bounds.handle.left + margin + offset,
            (extent - bounds.knob.GetHeight()) / 2 + origin->position.y);
    } else {
        int extent = Max(bounds.header.right,
            Max(bounds.footer.right, Max(bounds.knob.right, bounds.handle.right)));
        bounds.header.MoveTo((extent - bounds.header.GetWidth()) / 2 + origin->position.x, origin->position.y);
        bounds.handle.MoveTo((extent - bounds.handle.GetWidth()) / 2 + origin->position.x,
            bounds.header.top + bounds.header.GetHeight());
        bounds.footer.MoveTo((extent - bounds.footer.GetWidth()) / 2 + origin->position.x,
            bounds.handle.top + bounds.handle.GetHeight());
        int travel = bounds.handle.GetHeight() - bounds.knob.GetHeight() - margin * 2;
        int offset = 0;
        if (range > 0) {
            if (snapping)
                offset = (GetNearestValue() - rangeMin) * travel / range;
            else
                offset = int((value - rangeMin) * travel / range);
        }
        if (order == ORDER_Ascending)
            offset = travel - offset;
        bounds.knob.MoveTo((extent - bounds.knob.GetWidth()) / 2 + origin->position.x,
            bounds.handle.top + margin + offset);
    }
}

// Slider::GetBounds
Region &Slider::GetBounds(Region &out)
{
    Layout();
    out = bounds.header;
    out.SetUnion(out, bounds.handle);
    out.SetUnion(out, bounds.footer);
    out.SetUnion(out, bounds.knob);
    return out;
}

// Slider::UpdateHeader
void Slider::UpdateHeader()
{
    if (header.area && (header.area->GetType() == AREA_Button || header.area->GetType() == AREA_CheckBox)) {
        ButtonArea *button = static_cast<ButtonArea *>(header.area);
        int state;
        if (CanMoveHeader() && enabled) {
            if (pressedPart == SLIDER_Header)
                state = STATE_Pressed;
            else if (hoverPart == SLIDER_Header)
                state = STATE_Over;
            else
                state = STATE_Enabled;
        } else {
            state = STATE_Disabled;
        }
        button->SetState(state, true, header.timing->GetsPlaying());
        headerTime = button->GetTime();
        headerPlaying = button->playing;
    }
}

// Slider::UpdateFooter
void Slider::UpdateFooter()
{
    if (footer.area && (footer.area->GetType() == AREA_Button || footer.area->GetType() == AREA_CheckBox)) {
        // BUG: the header's area, not the footer's, takes the footer's state.
        ButtonArea *button = static_cast<ButtonArea *>(header.area);
        int state;
        if (CanMoveFooter() && enabled) {
            if (pressedPart == SLIDER_Footer)
                state = STATE_Pressed;
            else if (hoverPart == SLIDER_Footer)
                state = STATE_Over;
            else
                state = STATE_Enabled;
        } else {
            state = STATE_Disabled;
        }
        button->SetState(state, true, footer.timing->GetsPlaying());
        footerTime = button->GetTime();
        footerPlaying = button->playing;
    }
}

// Slider::UpdateKnob
void Slider::UpdateKnob()
{
    if (knob.area && (knob.area->GetType() == AREA_Button || knob.area->GetType() == AREA_CheckBox)) {
        ButtonArea *button = static_cast<ButtonArea *>(knob.area);
        int state;
        if (!enabled)
            state = STATE_Disabled;
        else if (pressedPart == SLIDER_Knob)
            state = STATE_Pressed;
        else if (hoverPart == SLIDER_Knob)
            state = STATE_Over;
        else
            state = focused ? STATE_Selected : STATE_Enabled;
        button->SetState(state, true, knob.timing->GetsPlaying());
        knobTime = button->GetTime();
        knobPlaying = button->playing;
    }
}

// Slider::UpdateHandle
void Slider::UpdateHandle()
{
    if (handle.area && (handle.area->GetType() == AREA_Button || handle.area->GetType() == AREA_CheckBox)) {
        ButtonArea *button = static_cast<ButtonArea *>(handle.area);
        int state = STATE_Disabled;
        if (enabled) {
            if (pressedPart == SLIDER_Handle)
                state = STATE_Pressed;
            else
                state = hoverPart == SLIDER_Handle ? STATE_Over : STATE_Enabled;
        }
        button->SetState(state, true, handle.timing->GetsPlaying());
        handleTime = button->GetTime();
        handlePlaying = button->playing;
    }
}

// Slider::GetAnchor
Point Slider::GetAnchor()
{
    Layout();
    return Point(bounds.knob.left + bounds.knob.GetWidth() / 2,
        bounds.knob.bottom - bounds.knob.GetHeight() / 4);
}

// Slider::Draw
void Slider::Draw()
{
    Layout();
    if (endsChanged) {
        UpdateHeader();
        UpdateFooter();
        endsChanged = false;
    }
    PositionKeyframe position;
    renderState->PushColor();
    renderState->MultiplyColor(LinearColor(keyframe->stateColor));
    if (header.area) {
        header.area->SetTime(headerTime, false);
        position.position.x = bounds.header.left;
        position.position.y = bounds.header.top;
        renderState->PushPosition(position);
        renderState->PushDepth();
        header.area->Draw();
        renderState->PopDepth();
        renderState->PopPosition();
    }
    if (footer.area) {
        footer.area->SetTime(footerTime, false);
        position.position.x = bounds.footer.left;
        position.position.y = bounds.footer.top;
        renderState->PushPosition(position);
        renderState->PushDepth();
        footer.area->Draw();
        renderState->PopDepth();
        renderState->PopPosition();
    }
    if (handle.area) {
        handle.area->SetTime(handleTime, false);
        position.position.x = bounds.handle.left;
        position.position.y = bounds.handle.top;
        renderState->PushPosition(position);
        renderState->PushDepth();
        handle.area->Draw();
        renderState->PopDepth();
        renderState->PopPosition();
    }
    if (knob.area && enabled) {
        knob.area->SetTime(knobTime, false);
        position.position.x = bounds.knob.left;
        position.position.y = bounds.knob.top;
        renderState->PushPosition(position);
        renderState->PushDepth();
        knob.area->Draw();
        renderState->PopDepth();
        renderState->PopPosition();
    }
    renderState->PopColor();
}

// Slider::OnStateChanged
void Slider::OnStateChanged(Widget &widget)
{
    bool wasFocused = focused;
    bool wasEnabled = enabled;
    bool knobUpdated = false;
    focused = widget.focused;
    enabled = widget.enabled && rangeMax - rangeMin > 0;
    if (focused != wasFocused) {
        UpdateKnob();
        knobUpdated = true;
    }
    if (enabled != wasEnabled) {
        UpdateHandle();
        if (!knobUpdated)
            UpdateKnob();
    }
}

// Slider::FindPart
int Slider::FindPart(const Point &position) const
{
    if (enabled) {
        if (bounds.header.Contains(position) && CanMoveHeader())
            return SLIDER_Header;
        if (bounds.footer.Contains(position) && CanMoveFooter())
            return SLIDER_Footer;
        if (bounds.knob.Contains(position))
            return SLIDER_Knob;
        if (bounds.handle.Contains(position))
            return SLIDER_Handle;
    }
    return SLIDER_None;
}

// Slider::UpdatePart
void Slider::UpdatePart(int part)
{
    switch (part) {
    case SLIDER_None:
        return;
    case SLIDER_Header:
        UpdateHeader();
        break;
    case SLIDER_Footer:
        UpdateFooter();
        break;
    case SLIDER_Knob:
        UpdateKnob();
        break;
    case SLIDER_Handle:
        UpdateHandle();
        break;
    }
}

// Slider::SetHoverPart
void Slider::SetHoverPart(int part)
{
    int previous = hoverPart;
    hoverPart = part;
    if (part != previous) {
        UpdatePart(previous);
        UpdatePart(hoverPart);
    }
}

// Slider::SetPressedPart
void Slider::SetPressedPart(int part)
{
    int previous = pressedPart;
    pressedPart = part;
    if (part != previous) {
        UpdatePart(previous);
        UpdatePart(pressedPart);
    }
}

// Slider::SetValue tells the contents that follow the slider when the nearest whole value changes.
void Slider::SetValue(float newValue)
{
    if (value != newValue) {
        bool wasBelowMax = IsBelowMax();
        bool wasAboveMin = IsAboveMin();
        int oldValue = GetNearestValue();
        value = newValue;
        if (!IsBelowMax() || !wasBelowMax) {
            if (IsReversed())
                UpdateHeader();
            else
                UpdateFooter();
        }
        if (!IsAboveMin() || !wasAboveMin) {
            if (IsReversed())
                UpdateFooter();
            else
                UpdateHeader();
        }
        if (GetNearestValue() != oldValue) {
            for (unsigned int i = 0; i < scrollables.size(); ++i)
                scrollables[i]->SetScrollPosition(GetNearestValue());
        }
    }
}

// Slider::SetWholeValue
void Slider::SetWholeValue(int newValue)
{
    SetValue((float)newValue);
}

// Slider::OnMouseUp
bool Slider::OnMouseUp(Widget &widget, const MouseEvent &event)
{
    widget.MouseUp(event);
    SetPressedPart(SLIDER_None);
    SetHoverPart(FindPart(event.position));
    dragging = false;
    return false;
}

// Slider::OnMouseLeave
bool Slider::OnMouseLeave(Widget &widget)
{
    widget.MouseLeave();
    SetPressedPart(SLIDER_None);
    SetHoverPart(SLIDER_None);
    return false;
}

// Slider::DragTo
void Slider::DragTo(const Point &position)
{
    int max = rangeMax;
    int min = rangeMin;
    int range = max - min;
    float newValue;
    if (orientation == ORIENTATION_Horizontal) {
        int inset = bounds.knob.GetWidth() / 2 + margin;
        if (position.x < bounds.handle.left + inset) {
            if (order == ORDER_Ascending)
                SetWholeValue(min);
            else
                SetWholeValue(max);
        } else if (position.x > bounds.handle.right - inset) {
            if (order == ORDER_Ascending)
                SetWholeValue(max);
            else
                SetWholeValue(min);
        } else {
            float span = range;
            float offset = position.x - bounds.handle.left - inset;
            offset = offset * span / (bounds.handle.GetWidth() - inset * 2);
            if (order == ORDER_Descending)
                newValue = span - offset + min;
            else
                newValue = min + offset;
            SetValue(newValue);
        }
    } else {
        int inset = bounds.knob.GetHeight() / 2 + margin;
        if (position.y < bounds.handle.top + inset) {
            if (order == ORDER_Ascending)
                SetWholeValue(max);
            else
                SetWholeValue(min);
        } else if (position.y > bounds.handle.bottom - inset) {
            if (order == ORDER_Ascending)
                SetWholeValue(min);
            else
                SetWholeValue(max);
        } else {
            float span = range;
            float offset = position.y - bounds.handle.top - inset;
            offset = offset * span / (bounds.handle.GetHeight() - inset * 2);
            if (order == ORDER_Ascending)
                newValue = span - offset + min;
            else
                newValue = min + offset;
            SetValue(newValue);
        }
    }
}

// Slider::SetRange
void Slider::SetRange(int inMin, int inMax)
{
    bool wasBelowMax = IsBelowMax();
    bool wasAboveMin = IsAboveMin();
    rangeMin = inMin;
    rangeMax = inMax;
    enabled = inMax - inMin > 0;
    if (value > inMax)
        SetWholeValue(inMax);
    else if (value < inMin)
        SetWholeValue(inMin);
    if (!IsBelowMax() || !wasBelowMax) {
        if (IsReversed())
            UpdateHeader();
        else
            UpdateFooter();
    }
    if (!IsAboveMin() || !wasAboveMin) {
        if (IsReversed())
            UpdateFooter();
        else
            UpdateHeader();
    }
}

// Slider::Increase
void Slider::Increase()
{
    float newValue = value + 1.0f;
    float limit = rangeMax;
    SetValue(newValue < limit ? newValue : limit);
}

// Slider::Decrease
void Slider::Decrease()
{
    float newValue = value - 1.0f;
    float limit = rangeMin;
    SetValue(newValue > limit ? newValue : limit);
}

// Slider::MoveForward
void Slider::MoveForward()
{
    if (orientation == ORIENTATION_Vertical) {
        if (order == ORDER_Ascending && IsBelowMax())
            Increase();
        else if (order == ORDER_Descending && IsAboveMin())
            Decrease();
    } else if (orientation == ORIENTATION_Horizontal) {
        if (order == ORDER_Ascending && IsBelowMax())
            Increase();
        else if (order == ORDER_Descending && IsAboveMin())
            Decrease();
    }
}

// Slider::MoveBack
void Slider::MoveBack()
{
    if (orientation == ORIENTATION_Vertical) {
        if (order == ORDER_Ascending && IsAboveMin())
            Decrease();
        else if (order == ORDER_Descending && IsBelowMax())
            Increase();
    } else if (orientation == ORIENTATION_Horizontal) {
        if (order == ORDER_Ascending && IsAboveMin())
            Decrease();
        else if (order == ORDER_Descending && IsBelowMax())
            Increase();
    }
}

// Slider::OnKeyDown
bool Slider::OnKeyDown(Widget &widget, const KeyEvent &event)
{
    bool handled = widget.KeyDown(event);
    int oldValue = GetNearestValue();
    switch (event.key) {
    case KEY_Up:
        if (orientation == ORIENTATION_Vertical && order == ORDER_Ascending && IsBelowMax())
            Increase();
        else if (orientation == ORIENTATION_Vertical && order == ORDER_Descending && IsAboveMin())
            Decrease();
        else
            widget.MoveFocus(DIRECTION_Up);
        break;
    case KEY_Down:
        if (orientation == ORIENTATION_Vertical && order == ORDER_Ascending && IsAboveMin())
            Decrease();
        else if (orientation == ORIENTATION_Vertical && order == ORDER_Descending && IsBelowMax())
            Increase();
        else
            widget.MoveFocus(DIRECTION_Down);
        break;
    case KEY_Left:
        if (orientation == ORIENTATION_Horizontal && order == ORDER_Ascending && IsAboveMin())
            Decrease();
        else if (orientation == ORIENTATION_Horizontal && order == ORDER_Descending && IsBelowMax())
            Increase();
        else
            widget.MoveFocus(DIRECTION_Left);
        break;
    case KEY_Right:
        if (orientation == ORIENTATION_Horizontal && order == ORDER_Ascending && IsBelowMax())
            Increase();
        else if (orientation == ORIENTATION_Horizontal && order == ORDER_Descending && IsAboveMin())
            Decrease();
        else
            widget.MoveFocus(DIRECTION_Right);
        break;
    case KEY_Home:
        if (IsReversed())
            SetWholeValue(rangeMax);
        else
            SetWholeValue(rangeMin);
        break;
    case KEY_End:
        if (IsReversed())
            SetWholeValue(rangeMin);
        else
            SetWholeValue(rangeMax);
        break;
    case KEY_Tab:
        if (widget.MoveFocus(DIRECTION_Right) == &widget)
            widget.MoveFocus(DIRECTION_Down);
        return true;
    case KEY_StickUp:
        MoveForward();
        break;
    case KEY_StickDown:
        MoveBack();
        break;
    }
    SetPressedPart(SLIDER_None);
    SetHoverPart(SLIDER_None);
    dragging = false;
    if (GetNearestValue() != oldValue)
        return widget.Press();
    return handled;
}

// Slider::OnMouseDown
bool Slider::OnMouseDown(Widget &widget, const MouseEvent &event)
{
    widget.MouseDown(event);
    int part = FindPart(event.position);
    SetPressedPart(part);
    SetHoverPart(pressedPart);
    int oldValue = GetNearestValue();
    switch (part) {
    case SLIDER_Header:
        if (IsReversed())
            Increase();
        else
            Decrease();
        break;
    case SLIDER_Footer:
        if (IsReversed())
            Decrease();
        else
            Increase();
        break;
    case SLIDER_Knob:
        dragging = true;
        DragTo(event.position);
        break;
    case SLIDER_Handle:
        dragging = true;
        DragTo(event.position);
        SetPressedPart(SLIDER_Knob);
        SetHoverPart(pressedPart);
        break;
    }
    if (GetNearestValue() != oldValue)
        widget.Press();
    return false;
}

// Slider::OnMouseMove
bool Slider::OnMouseMove(Widget &widget, const MouseEvent &event)
{
    widget.MouseMove(event);
    if (dragging) {
        int oldValue = GetNearestValue();
        DragTo(event.position);
        if (GetNearestValue() != oldValue)
            widget.Press();
    } else {
        SetHoverPart(FindPart(event.position));
        if (pressedPart != hoverPart)
            SetPressedPart(SLIDER_None);
    }
    return false;
}

// Slider::RemoveScrollable
void Slider::RemoveScrollable(Scrollable *scrollable)
{
    for (std::vector<Scrollable *, Allocator<Scrollable *> >::iterator it = scrollables.begin();
         it != scrollables.end(); ++it) {
        if (*it == scrollable) {
            scrollables.erase(it);
            return;
        }
    }
}

// Slider::Slider
Slider::Slider()
    : Content(&key), headerTime(0), footerTime(0), knobTime(0), handleTime(0), rangeMin(0), rangeMax(10), value(0.0f),
      margin(0), pressedPart(SLIDER_None), hoverPart(SLIDER_None), orientation(ORIENTATION_Horizontal),
      order(ORDER_Ascending), headerPlaying(true), footerPlaying(true), knobPlaying(true), handlePlaying(true),
      focused(false), enabled(true), dragging(false), snapping(false), endsChanged(true)
{
}

// Slider::GetType
int Slider::GetType() const
{
    return CONTENT_Slider;
}

// Slider::IsDragging
bool Slider::IsDragging()
{
    return dragging;
}

// Slider::~Slider
Slider::~Slider()
{
}

} // namespace magma
