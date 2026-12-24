// list_content.cpp -- layout, selection, input, drawing and lines of the list content
#include "list_content.h"
#include "lookups.h"
#include "render_state.h"
#include <algorithm>

namespace magma {

// The column that CompareCells compares.
extern signed char sortColumn;

// List::Accept
void List::Accept(Visitor &visitor)
{
    visitor.VisitList(*this);
}

// List::SetTopLine
void List::SetTopLine(short line)
{
    if (slider && layout.topLine != line)
        static_cast<Slider *>(slider->content)->SetWholeValue(line);
    layout.topLine = line;
}

// List::AdvancePosition
void List::AdvancePosition(Point &position, const Region &bounds) const
{
    switch (orientation) {
    case ORIENTATION_Horizontal:
        position.y += bounds.GetHeight();
        break;
    case ORIENTATION_Vertical:
        position.x += bounds.GetWidth();
        break;
    }
}

// List::Center
void List::Center(Region &bounds)
{
    switch (orientation) {
    case ORIENTATION_Horizontal:
        if (bounds.GetWidth() < layout.lines.GetWidth()) {
            int offset = (layout.lines.GetWidth() - bounds.GetWidth()) / 2;
            bounds.left += offset;
            bounds.right += offset;
        } else {
            int offset = (bounds.GetWidth() - layout.lines.GetWidth()) / 2;
            layout.lines.left += offset;
            layout.lines.right += offset;
        }
        break;
    case ORIENTATION_Vertical:
        if (bounds.GetHeight() < layout.lines.GetHeight()) {
            int offset = (layout.lines.GetHeight() - bounds.GetHeight()) / 2;
            bounds.top += offset;
            bounds.bottom += offset;
        } else {
            int offset = (bounds.GetHeight() - layout.lines.GetHeight()) / 2;
            layout.lines.top += offset;
            layout.lines.bottom += offset;
        }
        break;
    }
}

// List::FindLine by a point
short List::FindLine(const Point &position) const
{
    if (lineArea.GetArea() && layout.lines.Contains(position)) {
        Region line;
        lineArea.GetArea()->GetBounds(line);
        line.MoveTo(layout.lines.left, layout.lines.top);
        for (short i = 0; i < layout.shownCount; ++i) {
            if (line.Contains(position))
                return layout.topLine + i;
            int step = layout.spacing + line.GetHeight();
            line.top += step;
            line.bottom += step;
        }
    }
    return None;
}

// List::PreviousColumn
bool List::PreviousColumn()
{
    if (lines.empty() || GetColumnCount() == 0 || IsFirstColumn())
        return false;
    --column;
    return true;
}

// List::NextColumn
bool List::NextColumn()
{
    if (lines.empty() || GetColumnCount() == 0 || IsLastColumn())
        return false;
    ++column;
    return true;
}

// List::UpdateTopLine
void List::UpdateTopLine()
{
    short line = layout.topLine;
    if (centered) {
        line = selected - layout.shownCount / 2;
        if (line < 0)
            line = 0;
        else if (line + layout.shownCount >= (int)lines.size())
            line = lines.size() - layout.shownCount;
    } else {
        if (selected == None)
            line = 0;
        else if (selected < line)
            line = selected;
        else if (selected > line + layout.shownCount - 1)
            line = selected - layout.shownCount + 1;
    }
    SetTopLine(line);
}

// List::FindPart
short List::FindPart(const Point &position) const
{
    if (upArea.GetArea() && layout.up.Contains(position) && !IsFirstSelected())
        return UpButton;
    if (downArea.GetArea() && layout.down.Contains(position) && !IsLastSelected())
        return DownButton;
    return FindLine(position);
}

// List::SetScrollPosition
void List::SetScrollPosition(short position)
{
    layout.topLine = Max(0, Min(position, GetLineCount() - layout.shownCount));
}

// List::ResetScrollRange
void List::ResetScrollRange()
{
    if (slider) {
        Slider *content = static_cast<Slider *>(slider->content);
        content->SetRange(0, Max(0, GetLineCount() - layout.shownCount));
    }
}

// List::UpdateUpButton
void List::UpdateUpButton()
{
    if (upArea.GetArea()
        && (upArea.GetArea()->GetType() == AREA_Button || upArea.GetArea()->GetType() == AREA_CheckBox)) {
        ButtonArea *button = static_cast<ButtonArea *>(upArea.GetArea());
        int state;
        if (!IsFirstSelected() && !IsEmpty()) {
            if (pressed == UpButton)
                state = STATE_Pressed;
            else
                state = hovered == UpButton ? STATE_Over : STATE_Enabled;
        } else {
            state = STATE_Disabled;
        }
        button->SetState(state, true, upArea.GetTiming()->GetsPlaying());
        upTime = button->GetTime();
        upPlaying = button->IsPlaying();
    }
}

// List::UpdateDownButton
void List::UpdateDownButton()
{
    if (downArea.GetArea()
        && (downArea.GetArea()->GetType() == AREA_Button || downArea.GetArea()->GetType() == AREA_CheckBox)) {
        ButtonArea *button = static_cast<ButtonArea *>(downArea.GetArea());
        int state;
        if (!IsLastSelected() && !IsEmpty()) {
            if (pressed == DownButton)
                state = STATE_Pressed;
            else
                state = hovered == DownButton ? STATE_Over : STATE_Enabled;
        } else {
            state = STATE_Disabled;
        }
        button->SetState(state, true, downArea.GetTiming()->GetsPlaying());
        downTime = button->GetTime();
        downPlaying = button->IsPlaying();
    }
}

// List::Layout
void List::Layout()
{
    Point position;
    keyframe->GetPosition(position);
    if (upArea.GetArea()) {
        upArea.GetArea()->GetBounds(layout.up);
        layout.up.SetPosition(position);
        AdvancePosition(position, layout.up);
    } else {
        layout.up = Region(position, position);
    }
    if (lineArea.GetArea()) {
        unsigned char limit = lineLimit;
        layout.shownCount = Min(limit, (unsigned char)lines.size());
        if (centered || !slider)
            UpdateTopLine();
        if (layout.topLine + layout.shownCount > (int)lines.size())
            SetTopLine(layout.topLine - 1);
        lineArea.GetArea()->GetBounds(layout.lines);
        layout.lines.SetPosition(position);
        layout.lines.SetHeight(layout.lines.GetHeight() * lineLimit + (lineLimit - 1) * layout.spacing);
        AdvancePosition(position, layout.lines);
    } else {
        layout.shownCount = 0;
        SetTopLine(0);
        layout.lines = Region(position, position);
    }
    if (downArea.GetArea()) {
        downArea.GetArea()->GetBounds(layout.down);
        layout.down.SetPosition(position);
        Center(layout.down);
    } else {
        layout.down = Region(position, position);
    }
    if (upArea.GetArea())
        Center(layout.up);
}

// List::GetAnchor
Point List::GetAnchor()
{
    Layout();
    if (lineArea.GetArea() && selected != None) {
        int row = selected - layout.topLine;
        Region line;
        lineArea.GetArea()->GetBounds(line);
        line.MoveTo(layout.lines.left, layout.lines.top);
        int offset = line.GetHeight() * row;
        line.bottom += offset;
        line.top += offset;
        return Point(line.left + line.GetWidth() / 2, line.bottom - line.GetHeight() / 4);
    }
    return Content::GetAnchor();
}

// List::Tick
void List::Tick(int milliseconds, int elapsed)
{
    if (upArea.GetArea())
        upArea.GetTiming()->Advance(&upTime, &upPlaying, upArea.GetArea(), milliseconds, elapsed);
    Area *area = lineArea.GetArea();
    if (area) {
        for (unsigned int i = 0; i < lines.size(); ++i) {
            if (!lines[i].disabled)
                lineArea.GetTiming()->Advance(&lines[i].time, &lines[i].playing, area, milliseconds, elapsed);
        }
    }
    if (downArea.GetArea())
        downArea.GetTiming()->Advance(&downTime, &downPlaying, downArea.GetArea(), milliseconds, elapsed);
}

// List::GetBounds
Region &List::GetBounds(Region &bounds)
{
    Layout();
    bounds = layout.up;
    bounds.SetUnion(bounds, layout.lines);
    bounds.SetUnion(bounds, layout.down);
    return bounds;
}

// List::FindLine by its text
short List::FindLine(const wchar_t *text) const
{
    for (unsigned int i = 0; i < lines.size(); ++i) {
        if (lines[i].text == text)
            return i;
    }
    return None;
}

// List::UpdateLine
void List::UpdateLine(short line)
{
    if (line >= 0 && line <= GetLineCount() - 1) {
        if (lineArea.GetArea()->GetType() == AREA_Button || lineArea.GetArea()->GetType() == AREA_CheckBox) {
            ButtonArea *button = static_cast<ButtonArea *>(lineArea.GetArea());
            int state;
            if (line == pressed) {
                state = STATE_Pressed;
            } else if (line == hovered) {
                if (!showsHoveredSelection && selected == line && showsSelection && (keepsSelection || focused))
                    state = STATE_Selected;
                else
                    state = STATE_Over;
            } else if (line == selected && showsSelection && (keepsSelection || focused)) {
                state = STATE_Selected;
            } else {
                state = STATE_Enabled;
            }
            button->SetState(state, true, lineArea.GetTiming()->GetsPlaying());
            if (!lines[line].disabled) {
                lines[line].time = button->GetTime();
                lines[line].playing = button->IsPlaying();
            }
        }
    }
}

// List::SetLineState
void List::SetLineState(short line, int state)
{
    if (lineArea.GetArea()->GetType() == AREA_Button || lineArea.GetArea()->GetType() == AREA_CheckBox) {
        ButtonArea *button = static_cast<ButtonArea *>(lineArea.GetArea());
        button->SetState(state, true, lineArea.GetTiming()->GetsPlaying());
        lines[line].time = button->GetTime();
        lines[line].playing = button->IsPlaying();
    }
}

// List::TickCell
void List::TickCell(short line, signed char lineColumn, int childIndex)
{
    if (lineArea.GetArea()->GetType() == AREA_Button || lineArea.GetArea()->GetType() == AREA_CheckBox) {
        ButtonArea *button = static_cast<ButtonArea *>(lineArea.GetArea());
        if (button) {
            int state;
            if (line == selected && lineColumn == column && showsSelection && (keepsSelection || focused))
                state = STATE_Selected;
            else
                state = STATE_Enabled;
            Child *child = button->children[childIndex];
            if (child)
                child->Tick(button->GetStateTime(state), 0, button->GetMillisecondsPerFrame(), false);
        }
    }
}

// List::SetSelectionFlags
void List::SetSelectionFlags(bool inShowsSelection, bool inKeepsSelection)
{
    showsSelection = inShowsSelection;
    keepsSelection = inKeepsSelection;
    if (selected >= 0)
        UpdateLine(selected);
}

// List::DrawLine
void List::DrawLine(short line, const PositionKeyframe &position)
{
    if (line >= (int)lines.size())
        return;
    if (wholeLine && lineArea.GetArea() && lines.size() > 0)
        lineArea.GetArea()->SetTime(lines[line].time + lines[line].timeOffset, false);
    drawnLine = line;
    renderState->PushPosition(position);
    renderState->SetTextOverride(lines[line].text.c_str());
    if (columns.empty()) {
        renderState->PushDepth();
        lineArea.GetArea()->Draw();
        renderState->PopDepth();
    } else {
        renderState->PushDepth();
        Area *area = lineArea.GetArea();
        for (int i = 0; i < area->GetChildCount(); ++i) {
            std::vector<unsigned int, Allocator<unsigned int> >::iterator it = columns.begin();
            std::vector<ListCell, Allocator<ListCell> >::iterator cell = lines[line].cells.begin();
            signed char index = 0;

            for (; it != columns.end(); ++it, ++cell, ++index) {
                if (*it == area->GetChild(i)->GetId().value)
                    goto found;
            }
            renderState->SetTextOverride(lines[line].text.c_str());
            area->GetChild(i)->Draw();
            continue;

found:
            renderState->SetTextOverride(cell->text.c_str());
            renderState->SetMaterialOverride(cell->material);
            if (!wholeLine)
                TickCell(line, index, i);
            area->GetChild(i)->Draw();
            renderState->SetTextOverride(0);
            renderState->SetMaterialOverride(0);
        }
        renderState->PopDepth();
    }
    renderState->SetTextOverride(0);
    renderState->PopPosition();
}

// List::OnStateChanged
void List::OnStateChanged(Widget &widget)
{
    bool wasFocused = focused;
    focused = widget.focused;
    if (focused != wasFocused)
        UpdateLine(selected);
}

// List::Select
bool List::Select(short line, bool force, bool scroll)
{
    short previous = selected;
    bool wasFirst = IsFirstSelected();
    bool wasLast = IsLastSelected();
    if (line != None && (line >= (int)lines.size() || lines[line].disabled)) {
        selected = None;
        return false;
    }
    selected = line;
    if (scroll || !slider)
        UpdateTopLine();
    if (selected != previous || force) {
        UpdateLine(previous);
        UpdateLine(selected);
    }
    if (IsFirstSelected() || wasFirst)
        UpdateUpButton();
    if (IsLastSelected() || wasLast)
        UpdateDownButton();
    return true;
}

// List::UpdatePart
void List::UpdatePart(short part)
{
    if (part >= 0)
        UpdateLine(part);
    else if (part == UpButton)
        UpdateUpButton();
    else if (part == DownButton)
        UpdateDownButton();
}

// List::SelectFirst
bool List::SelectFirst()
{
    if (lines.empty() || IsFirstSelected())
        return false;
    for (short line = 0; line < GetLineCount(); ++line) {
        if (Select(line, false, true))
            return true;
    }
    return false;
}

// List::SelectLast
bool List::SelectLast()
{
    if (lines.empty() || IsLastSelected())
        return false;
    for (short line = GetLineCount() - 1; line >= 0; --line) {
        if (Select(line, false, true))
            return true;
    }
    return false;
}

// List::Draw
void List::Draw()
{
    drawnLine = 0;
    if (needsUpdate) {
        UpdateUpButton();
        UpdateDownButton();
        Layout();
        needsUpdate = false;
    }
    renderState->PushColor();
    renderState->MultiplyColor(LinearColor(keyframe->stateColor));
    PositionKeyframe position;
    if (upArea.GetArea()) {
        upArea.GetArea()->SetTime(upTime, false);
        layout.up.GetPosition(position.position);
        renderState->PushPosition(position);
        renderState->PushDepth();
        upArea.GetArea()->Draw();
        renderState->PopDepth();
        renderState->PopPosition();
    }
    if (lineArea.GetArea()) {
        Region bounds;
        lineArea.GetArea()->GetBounds(bounds);
        int height = bounds.GetHeight();
        layout.lines.GetPosition(position.position);
        for (short i = 0; i < layout.shownCount; ++i) {
            DrawLine(layout.topLine + i, position);
            int step = height;
            if (i - 1 != layout.shownCount)
                step = layout.spacing + height;
            position.position.y += step;
        }
    }
    if (downArea.GetArea()) {
        downArea.GetArea()->SetTime(downTime, false);
        layout.down.GetPosition(position.position);
        renderState->PushPosition(position);
        renderState->PushDepth();
        downArea.GetArea()->Draw();
        renderState->PopDepth();
        renderState->PopPosition();
    }
    renderState->PopColor();
}

// List::SetHoveredPart
void List::SetHoveredPart(short part)
{
    short previous = hovered;
    hovered = part;
    if (part != previous) {
        UpdatePart(previous);
        UpdatePart(hovered);
    }
}

// List::SetPressedPart
void List::SetPressedPart(short part)
{
    short previous = pressed;
    pressed = part;
    if (part != previous) {
        UpdatePart(previous);
        UpdatePart(pressed);
    }
}

// List::SelectPrevious
bool List::SelectPrevious()
{
    bool changed = false;
    if (!lines.empty()) {
        if (selected != 0) {
            for (short line = selected - 1; line >= 0; --line) {
                if (Select(line, false, true))
                    return true;
            }
        }
        if (wraps) {
            SelectLast();
            changed = true;
        }
    }
    return changed;
}

// List::SelectNext
bool List::SelectNext()
{
    bool changed = false;
    if (!lines.empty()) {
        if (!IsLastSelected()) {
            for (short line = selected + 1; line < GetLineCount(); ++line) {
                if (Select(line, false, true))
                    return true;
            }
        }
        if (wraps) {
            SelectFirst();
            changed = true;
        }
    }
    return changed;
}

// List::OnKeyDown
bool List::OnKeyDown(Widget &widget, const KeyEvent &event)
{
    bool handled = widget.KeyDown(event);
    if (enabled) {
        switch (event.key) {
        case KEY_Up:
            if (SelectPrevious()) {
                widget.BeginFocus();
                SetPressedPart(None);
                SetHoveredPart(None);
            } else {
                widget.MoveFocus(DIRECTION_Up);
            }
            return true;
        case KEY_Down:
            if (SelectNext()) {
                widget.BeginFocus();
                SetPressedPart(None);
                SetHoveredPart(None);
            } else {
                widget.MoveFocus(DIRECTION_Down);
            }
            return true;
        case KEY_Left:
            if (wholeLine)
                widget.MoveFocus(DIRECTION_Left);
            else if (PreviousColumn())
                widget.BeginFocus();
            else
                widget.MoveFocus(DIRECTION_Left);
            return true;
        case KEY_Right:
            if (wholeLine)
                widget.MoveFocus(DIRECTION_Right);
            else if (NextColumn())
                widget.BeginFocus();
            else
                widget.MoveFocus(DIRECTION_Right);
            return true;
        case KEY_Home:
            if (SelectFirst()) {
                widget.BeginFocus();
                SetPressedPart(None);
                SetHoveredPart(None);
            }
            return true;
        case KEY_End:
            if (SelectLast()) {
                widget.BeginFocus();
                SetPressedPart(None);
                SetHoveredPart(None);
            }
            return true;
        case KEY_Tab:
            if (!wholeLine && NextColumn()) {
                widget.BeginFocus();
            } else if (selectsHovered) {
                if (SelectNext()) {
                    widget.BeginFocus();
                    SetPressedPart(None);
                    SetHoveredPart(None);
                }
            } else {
                if (&widget == widget.MoveFocus(DIRECTION_Right) && event.key == KEY_Tab)
                    widget.MoveFocus(DIRECTION_Down);
            }
            return true;
        case KEY_StickUp:
            if (slider) {
                static_cast<Slider *>(slider->content)->MoveForward();
            } else if (SelectPrevious()) {
                widget.BeginFocus();
                SetPressedPart(None);
                SetHoveredPart(None);
            } else {
                widget.MoveFocus(DIRECTION_Up);
            }
            return true;
        case KEY_StickDown:
            if (slider) {
                static_cast<Slider *>(slider->content)->MoveBack();
            } else if (SelectNext()) {
                widget.BeginFocus();
                SetPressedPart(None);
                SetHoveredPart(None);
            } else {
                widget.MoveFocus(DIRECTION_Down);
            }
            return true;
        }
    }
    return handled;
}

// List::OnKeyUp
bool List::OnKeyUp(Widget &widget, const KeyEvent &event)
{
    bool handled = widget.KeyUp(event);
    if (enabled) {
        switch (event.key) {
        case KEY_Enter:
        case KEY_ConfirmButton:
            if (selected != None && !lines[selected].disabled) {
                widget.Press();
                SetPressedPart(None);
                SetHoveredPart(None);
            }
            handled = true;
            break;
        case KEY_Escape:
        case KEY_CancelButton:
        case KEY_BackButton:
            widget.Cancel();
            SetPressedPart(None);
            SetHoveredPart(None);
            handled = true;
            break;
        }
    }
    return handled;
}

// List::OnMouseDown
bool List::OnMouseDown(Widget &widget, const MouseEvent &event)
{
    widget.MouseDown(event);
    if (enabled) {
        SetPressedPart(FindLine(event.position));
        SetHoveredPart(pressed);
    }
    return !enabled;
}

// List::OnMouseUp
bool List::OnMouseUp(Widget &widget, const MouseEvent &event)
{
    widget.MouseUp(event);
    if (enabled) {
        if (upArea.GetArea() && layout.up.Contains(event.position) && pressed == UpButton) {
            if (SelectPrevious())
                widget.BeginFocus();
        } else if (downArea.GetArea() && layout.down.Contains(event.position) && pressed == DownButton) {
            if (SelectNext())
                widget.BeginFocus();
        } else {
            short line = FindLine(event.position);
            if (line >= 0 && line == pressed && Select(line, false, false)) {
                widget.BeginFocus();
                if (!pressesOnDblClick)
                    widget.Press();
            }
        }
        SetPressedPart(None);
    }
    return !enabled;
}

// List::OnMouseDblClick
bool List::OnMouseDblClick(Widget &widget, const MouseEvent &event)
{
    widget.MouseDblClick(event);
    if (enabled && pressesOnDblClick) {
        if (!(upArea.GetArea() && layout.up.Contains(event.position))
            && !(downArea.GetArea() && layout.down.Contains(event.position))) {
            short line = FindLine(event.position);
            if (line >= 0 && line == selected)
                widget.Press();
        }
        SetPressedPart(None);
    }
    return !enabled;
}

// List::OnMouseMove
bool List::OnMouseMove(Widget &widget, const MouseEvent &event)
{
    widget.MouseMove(event);
    if (enabled) {
        if (selectsHovered) {
            Select(FindLine(event.position), false, false);
            if (selected != pressed)
                SetPressedPart(None);
        } else {
            SetHoveredPart(FindLine(event.position));
            if (pressed != hovered)
                SetPressedPart(None);
        }
    }
    return !enabled;
}

// List::OnMouseLeave
bool List::OnMouseLeave(Widget &widget)
{
    widget.MouseLeave();
    if (enabled) {
        SetPressedPart(None);
        SetHoveredPart(None);
        if (selectsHovered)
            Select(None, false, false);
    }
    return !enabled;
}

// List::AddColumn
signed char List::AddColumn(Id childId)
{
    unsigned int i;
    for (i = 0; i < columns.size(); ++i) {
        if (columns[i] == childId.value)
            break;
    }
    if (i == columns.size())
        columns.push_back(childId.value);
    return i;
}

// List::SetSlider
void List::SetSlider(Child *child)
{
    slider = child;
    if (child) {
        Slider *content = static_cast<Slider *>(child->content);
        content->AddScrollable(this);
        ResetScrollRange();
    }
}

// List::AddColumn by name
signed char List::AddColumn(const char *childName)
{
    return AddColumn(HashName(childName));
}

// CompareCells puts the lines in the order of the texts of one column.
static bool CompareCells(ListLine first, ListLine second)
{
    return first.cells[sortColumn] < second.cells[sortColumn];
}

// List::SetCellText
void List::SetCellText(short line, signed char cell, const WideString &text)
{
    if (lines[line].cells.size() < columns.size())
        lines[line].cells.resize(columns.size());
    lines[line].cells[cell].text = text;
}

// List::SetCellMaterial
void List::SetCellMaterial(short line, signed char cell, Material *material)
{
    if (lines[line].cells.size() < columns.size())
        lines[line].cells.resize(columns.size());
    lines[line].cells[cell].material = material;
}

// List::SetCellText with a plain text
void List::SetCellText(short line, signed char cell, const wchar_t *text)
{
    SetCellText(line, cell, WideString(text));
}

// List::RemoveLine
void List::RemoveLine(short line)
{
    lines.erase(lines.begin() + line);
    if (selected > line)
        Select(selected - 1, false, false);
    else
        Select(Min(selected, GetLineCount() - 1), true, false);
    Layout();
    ResetScrollRange();
}

// List::Clear
void List::Clear()
{
    lines.clear();
    Select(None, false, false);
    layout.topLine = 0;
    layout.shownCount = 0;
    Layout();
    ResetScrollRange();
}

// List::List
List::List(bool inCentered, bool inShowsSelection, bool inKeepsSelection)
    : Content(&key), upTime(0), downTime(0), upPlaying(true), downPlaying(true), slider(0), lineLimit(0),
      selected(None), pressed(None), hovered(None), orientation(ORIENTATION_Horizontal), wraps(false),
      enabled(true), showsSelection(inShowsSelection), keepsSelection(inKeepsSelection), centered(inCentered),
      focused(false), needsUpdate(true), pressesOnDblClick(false), selectsHovered(false),
      showsHoveredSelection(false), wholeLine(true), column(-1), drawnLine(0), selectsFirst(true)
{
}

// List::AddLine
int List::AddLine(const wchar_t *text, Material *material)
{
    lines.push_back(ListLine(text, material));
    if (lines.size() == 1 && selectsFirst) {
        if (lineArea.GetTiming()->GetsPlaying() && !focused) {
            focused = true;
            Select(0, false, false);
            focused = false;
        } else {
            Select(0, false, false);
        }
        if (!wholeLine)
            column = 0;
    } else if (lines.size() == 2) {
        UpdateDownButton();
    }
    Layout();
    ResetScrollRange();
    return lines.size() - 1;
}

// List::AddLine with a string
int List::AddLine(const WideString &text, Material *material)
{
    lines.push_back(ListLine(text, material));
    if (lines.size() == 1) {
        if (lineArea.GetTiming()->GetsPlaying() && !focused) {
            focused = true;
            Select(0, false, false);
            focused = false;
        } else {
            Select(0, false, false);
        }
        if (!wholeLine)
            column = 0;
    } else if (lines.size() == 2) {
        UpdateDownButton();
    }
    Layout();
    ResetScrollRange();
    return lines.size() - 1;
}

// List::SortLines keeps the selected text selected.
void List::SortLines()
{
    WideString selectedText = lines[selected].text;
    std::sort(lines.begin(), lines.end());
    selected = 0;
    for (unsigned int i = 0; i < lines.size(); ++i) {
        if (lines[i].text == selectedText) {
            selected = i;
            break;
        }
    }
}

// List::SortLines by a column
void List::SortLines(signed char cell)
{
    if (GetLineCount() >= 2 && cell >= 0 && cell < GetColumnCount()) {
        sortColumn = cell;
        std::sort(lines.begin(), lines.end(), CompareCells);
    }
}

} // namespace magma
