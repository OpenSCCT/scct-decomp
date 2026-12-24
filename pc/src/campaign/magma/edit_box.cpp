// edit_box.cpp -- the content the player types a text into
#include "edit_box.h"
#include "render_state.h"
#include <wctype.h>

namespace magma {

// EditBox::GetBounds
Region &EditBox::GetBounds(Region &bounds)
{
    if (background.GetArea())
        background.GetArea()->GetBounds(bounds);
    else
        bounds = Region();
    Point position;
    keyframe->GetPosition(position);
    bounds.Translate(position.x, position.y);
    return bounds;
}

// EditBox::OnMouseUp
bool EditBox::OnMouseUp(Widget &widget, const MouseEvent &event)
{
    return widget.MouseUp(event);
}

// EditBox::OnMouseMove
bool EditBox::OnMouseMove(Widget &widget, const MouseEvent &event)
{
    return widget.MouseMove(event);
}

// EditBox::OnMouseEnter
bool EditBox::OnMouseEnter(Widget &widget)
{
    bool handled = widget.MouseEnter();
    widget.SetHovered(true);
    return handled;
}

// EditBox::OnMouseLeave
bool EditBox::OnMouseLeave(Widget &widget)
{
    bool handled = widget.MouseLeave();
    widget.SetHovered(false);
    return handled;
}

// EditBox::Tick
void EditBox::Tick(int milliseconds, int elapsed)
{
    if (background.GetArea())
        background.GetTiming()->Advance(&time, &playing, background.GetArea(), milliseconds, elapsed);
    if (caret.GetArea())
        caret.GetTiming()->Start(caret.GetArea(), caret.GetArea()->GetTime(), elapsed);
}

// EditBox::FindLabel
Child *EditBox::FindLabel() const
{
    for (int i = 0; i < background.GetArea()->GetChildCount(); ++i) {
        Child *child = background.GetArea()->GetChild(i);
        if (child->content->GetType() == CONTENT_Text)
            return child;
    }
    return 0;
}

// EditBox::UpdateCursor
void EditBox::UpdateCursor()
{
    Child *child = FindLabel();
    if (child) {
        Text *label = static_cast<Text *>(child->content);
        float scale = label->GetScale();
        Font *font = label->GetFont();
        Region bounds;
        label->GetBounds(bounds);
        cursor.SetWidth(bounds.GetWidth());
        cursor.SetFont(font);
        cursor.SetScale(scale);
        cursor.SetAlignment(label->GetAlignment());
        cursor.SetSpacing(label->GetSpacing());
    }
}

// EditBox::PlaceCaret
void EditBox::PlaceCaret(Widget &widget, const Point &point)
{
    Child *child = FindLabel();
    if (child) {
        Text *label = static_cast<Text *>(child->content);
        float scale = label->GetScale();
        WideString shown;
        cursor.GetShownText(shown);
        unsigned short count = shown.length();
        const TextKeyframe *labelOrigin = label->GetKeyframe();
        const PositionKeyframe *origin = static_cast<const PositionKeyframe *>(keyframe);
        int x = point.x - origin->position.x - labelOrigin->region.left - label->GetIndent(shown.c_str());
        int width = 0;
        int first = -label->GetFont()->GetCharacterWidth(' ') * scale * 0.5f;
        if (x >= first) {
            for (unsigned short i = 0; i < count; ++i) {
                int characterWidth = label->GetFont()->GetCharacterWidth(shown[i]);
                if (label->GetSpacing() * i + (characterWidth * 0.5f + width) * scale > x) {
                    count = i;
                    break;
                }
                width += characterWidth;
            }
        }
        cursor.SetOffset(count);
    }
}

// EditBox::OnMouseDown
bool EditBox::OnMouseDown(Widget &widget, const MouseEvent &event)
{
    bool handled = widget.MouseDown(event);
    PlaceCaret(widget, event.position);
    return handled;
}

// EditBox::UpdateMask
void EditBox::UpdateMask()
{
    maskedText.erase();
    maskedText.insert(0, text.length(), maskCharacter);
}

// EditBox::SetMask
void EditBox::SetMask(wchar_t character)
{
    maskCharacter = character;
    if (character) {
        UpdateMask();
        shownText = &maskedText;
    } else {
        shownText = &text;
    }
    cursor.SetText(shownText);
}

// EditBox::EditBox
EditBox::EditBox()
    : Content(&key), time(0), playing(true), limit(0), maskCharacter(0), editing(false), uppercase(false),
      endsWhenFull(false), filter(0)
{
    shownText = &text;
    cursor.SetText(shownText);
}

// EditBox::SetText
void EditBox::SetText(const WideString &value)
{
    if (limit > 0 && value.length() > limit)
        text = value.substr(0, limit);
    else
        text = value;
    if (maskCharacter)
        UpdateMask();
    cursor.TextChanged();
}

// EditBox::Draw
void EditBox::Draw()
{
    if (background.GetArea()) {
        UpdateCursor();
        background.GetArea()->SetTime(time, false);
        const PositionKeyframe *origin = static_cast<const PositionKeyframe *>(keyframe);
        renderState->PushPosition(*origin);
        renderState->PushDepth();
        renderState->PushColor();
        renderState->MultiplyColor(LinearColor(origin->stateColor));
        WideString shown;
        cursor.GetShownText(shown);
        unsigned short offset = cursor.GetOffset();
        renderState->SetTextOverride(shown.c_str());
        background.GetArea()->Draw();
        renderState->SetTextOverride(0);
        renderState->PopColor();
        renderState->PopDepth();
        renderState->PopPosition();
        if (caret.GetArea()) {
            PositionKeyframe position(*origin);
            Child *child = FindLabel();
            if (child) {
                Text *label = static_cast<Text *>(child->content);
                float scale = label->GetScale();
                float spacing = label->GetSpacing();
                WideString before = shown.substr(0, offset);
                position.position.x += int(
                    label->GetFont()->GetLineWidth(before.c_str()) * scale + label->GetIndent(shown.c_str()));
                if (before.length())
                    position.position.x += int((before.length() - 1) * spacing);
            }
            renderState->PushPosition(position);
            renderState->PushDepth();
            renderState->PushColor();
            renderState->MultiplyColor(LinearColor(position.stateColor));
            caret.GetArea()->Draw();
            renderState->PopColor();
            renderState->PopDepth();
            renderState->PopPosition();
        }
    }
}

// EditBox::BeginEdit
void EditBox::BeginEdit()
{
    editing = true;
    savedText = text;
}

// EditBox::EndEdit
void EditBox::EndEdit(bool restore)
{
    if (restore)
        SetText(savedText);
    editing = false;
}

// EditBox::OnKeyUp
bool EditBox::OnKeyUp(Widget &widget, const KeyEvent &event)
{
    if (event.key == KEY_Enter) {
        widget.Press();
        EndEdit(false);
        return true;
    }
    if (event.key == KEY_CancelButton || event.key == KEY_Escape) {
        widget.Cancel();
        EndEdit(true);
        return true;
    }
    return widget.KeyUp(event);
}

// EditBox::OnStateChanged
void EditBox::OnStateChanged(Widget &widget)
{
    ButtonArea *area = static_cast<ButtonArea *>(background.GetArea());
    if (area && (area->GetType() == AREA_Button || area->GetType() == AREA_CheckBox)) {
        area->SetState(widget.GetState(), true, background.GetTiming()->GetsPlaying());
        time = area->GetTime();
        playing = area->IsPlaying();
    }
    if (caret.GetArea()) {
        if (!caret.GetArea()->visible && widget.focused)
            caret.GetArea()->SetTime(0, true);
        caret.GetArea()->SetVisible(widget.focused, false);
        caret.GetArea()->SetPlaying(widget.focused && caret.GetTiming()->GetsPlaying());
    }
    if (widget.focused) {
        if (!editing)
            BeginEdit();
    } else if (editing) {
        EndEdit(false);
    }
}

// EditBox::OnKeyDown
bool EditBox::OnKeyDown(Widget &widget, const KeyEvent &event)
{
    bool handled = widget.KeyDown(event);
    if (event.key == 0) {
        if (event.character == KEY_Backspace) {
            if (cursor.GetPosition() > 0) {
                int position = cursor.GetPosition();
                text.erase(position - 1, 1);
                if (maskCharacter)
                    maskedText.erase(position - 1, 1);
                cursor.CharacterErased();
            }
        } else if (text.length() < 0xffff && (limit == 0 || text.length() < limit) && event.character >= ' ') {
            if (filter) {
                if (filter(event)) {
                    unsigned short index = cursor.GetPosition();
                    wchar_t character = event.character;
                    if (uppercase && iswctype(character, _ALPHA))
                        character = towupper(event.character);
                    text.insert(index, 1, character);
                    if (maskCharacter)
                        maskedText.insert(index, 1, maskCharacter);
                    cursor.CharacterInserted();
                    if (endsWhenFull && limit > 0 && text.length() == limit) {
                        if (widget.MoveFocus(DIRECTION_Right) != &widget
                            || widget.MoveFocus(DIRECTION_Down) != &widget)
                            EndEdit(false);
                    }
                }
            } else {
                unsigned short index = cursor.GetPosition();
                text.insert(index, 1, event.character);
                if (maskCharacter)
                    maskedText.insert(index, 1, maskCharacter);
                cursor.CharacterInserted();
                if (endsWhenFull && limit > 0 && text.length() == limit) {
                    if (widget.MoveFocus(DIRECTION_Right) != &widget || widget.MoveFocus(DIRECTION_Down) != &widget)
                        EndEdit(false);
                }
            }
        }
        return true;
    }
    switch (event.key) {
    case KEY_Left:
        cursor.MoveLeft();
        return true;
    case KEY_Right:
        cursor.MoveRight();
        return true;
    case KEY_Up:
        if (widget.MoveFocus(DIRECTION_Up) != &widget)
            EndEdit(false);
        return true;
    case KEY_Home:
        cursor.MoveHome();
        return true;
    case KEY_End:
        cursor.MoveEnd();
        return true;
    case KEY_Tab:
        if (widget.MoveFocus(DIRECTION_Right) != &widget || widget.MoveFocus(DIRECTION_Down) != &widget)
            EndEdit(false);
        return true;
    case KEY_Down:
        if (widget.MoveFocus(DIRECTION_Down) != &widget)
            EndEdit(false);
        return true;
    case KEY_Delete: {
        int index = cursor.GetPosition();
        if (index < text.length()) {
            text.erase(index, 1);
            if (maskCharacter)
                maskedText.erase(index, 1);
            cursor.CharacterDeleted();
        }
        return true;
    }
    case KEY_Enter:
    case KEY_Escape:
    case KEY_CancelButton:
        return true;
    default:
        return handled;
    }
}

} // namespace magma
