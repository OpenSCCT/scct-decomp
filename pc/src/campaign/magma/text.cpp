// text.cpp -- layout and drawing of the text content
#include "text.h"
#include "min_max.h"
#include "render_state.h"
#include "slider_content.h"
#include <wchar.h>

namespace magma {

// Characters that stand for something else in a text while it is laid out.
enum {
    CHARACTER_SoftBreak = 1,
    CHARACTER_LinkMark = 2
};

// Text::SetObserver
void Text::SetObserver(TextObserver *value)
{
    observer = value;
}

// Text::ClearObserver
void Text::ClearObserver()
{
    observer = 0;
}

// Text::GetScale
float Text::GetScale() const
{
    if (font && font->IsScalable()) {
        float height = GetKeyframe()->GetHeight();
        return height / font->GetLineHeight();
    }
    return 1.0f;
}

// Text::GetSpacing
float Text::GetSpacing() const
{
    if (font)
        return GetScale() * font->GetLineHeight() * GetKeyframe()->GetTracking() * 0.001f;
    return 0.0f;
}

// Text::GetIndent
int Text::GetIndent(const wchar_t *line) const
{
    if (font && alignment != ALIGN_Left && alignment != ALIGN_Justify) {
        const TextKeyframe *current = GetKeyframe();
        int width = font->GetLineWidth(line) * GetScale() + (GetLineLength(line, 0) - 1) * GetSpacing();
        if (autoSized)
            return -(alignment == ALIGN_Center ? width / 2 : width);
        if (alignment == ALIGN_Center)
            return (current->region.GetWidth() - width) / 2;
        return current->region.GetWidth() - width;
    }
    return 0;
}

// Text::GetLineHeight
int Text::GetLineHeight() const
{
    if (font) {
        if (font->IsScalable()) {
            if (GetKeyframe())
                return GetKeyframe()->GetHeight();
        } else {
            return font->GetLineHeight();
        }
    }
    return 10;
}

// Text::LeaveSlider
void Text::LeaveSlider(Child *child)
{
    if (child) {
        Slider *content = static_cast<Slider *>(child->content);
        content->RemoveScrollable(this);
    }
}

// Text::SetScrollPosition
void Text::SetScrollPosition(short position)
{
}

// Text::ResetScrollRange
void Text::ResetScrollRange()
{
    static_cast<Slider *>(slider->content)->SetRange(0, 100);
}

// Text::Measure grows a region to hold the text. Every line after the first counts its line break as a
// character.
void Text::Measure(Region &bounds) const
{
    const wchar_t *string = renderState->GetTextOverride();
    if (!string)
        string = text.c_str();
    int lines = 1;
    int width = 0;
    int characters = 0;
    float scale = GetScale();
    float spacing = GetSpacing();
    if (font) {
        for (; *string; ++string) {
            if (*string == '\n' || *string == CHARACTER_SoftBreak) {
                short lineWidth = characters * spacing + width * scale;
                bounds.right = Max(bounds.right, bounds.left + lineWidth);
                ++lines;
                width = 0;
                characters = 0;
            } else {
                width += font->GetCharacterWidth(*string);
            }
            ++characters;
        }
        short lineWidth = characters * spacing + width * scale;
        bounds.right = Max(bounds.right, bounds.left + lineWidth);
        bounds.bottom = bounds.top + lines * GetKeyframe()->GetLeading();
    }
}

// Text::CountLines
int Text::CountLines(const WideString &string) const
{
    int count = 1;
    for (const wchar_t *character = string.c_str(); *character; ++character) {
        if (*character == '\n')
            ++count;
    }
    return count;
}

// Text::GetSpaceWidth
float Text::GetSpaceWidth(const WideString &string, int index)
{
    float scale = GetScale();
    float spacing = GetSpacing();
    int width = 0;
    int spaces = 0;
    int start = index;
    while (string[index]) {
        if (string[index] == ' ')
            ++spaces;
        if (string[index] == '\n')
            return 0.0f;
        if (string[index] == CHARACTER_SoftBreak)
            break;
        width += font->GetCharacterWidth(string[index]);
        ++index;
    }
    if (spaces) {
        Region bounds;
        GetBounds(bounds);
        return (bounds.GetWidth() - (width * scale + (index - start) * spacing)) / spaces;
    }
    return 0.0f;
}

// Text::GetBounds
Region &Text::GetBounds(Region &bounds)
{
    const TextKeyframe *current = GetKeyframe();
    bounds.left = current->region.left;
    bounds.top = current->region.top;
    if (autoSized) {
        bounds.right = current->region.left;
        bounds.bottom = current->region.top;
        Measure(bounds);
        if (alignment != ALIGN_Left && alignment != ALIGN_Justify) {
            int offset = alignment == ALIGN_Center ? bounds.GetWidth() / 2 : bounds.GetWidth();
            bounds.left -= offset;
            bounds.right -= offset;
        }
    } else {
        bounds.right = current->region.right;
        bounds.bottom = current->region.bottom;
    }
    return bounds;
}

// Text::Wrap
int Text::Wrap(WideString &string) const
{
    int width = GetKeyframe()->region.GetWidth();
    int lines = 1;
    float scale = GetScale();
    float spacing = GetSpacing();
    int i = 0;
    int lineStart = 0;
    int lineWidth = 0;
    int lastBreak = -1;
    bool inLink = false;
    while (string[i]) {
        if (string[i] == '\n') {
            lineStart = i + 1;
            lineWidth = 0;
            lastBreak = -1;
            ++lines;
        } else if (string[i] != '\r') {
            lineWidth += font->GetCharacterWidth(string[i]);
            if ((i - lineStart) * spacing + lineWidth * scale > width) {
                if (string[i] == ' ') {
                    string[i] = CHARACTER_SoftBreak;
                    lineStart = i + 1;
                } else if (lastBreak > lineStart) {
                    if (string[lastBreak] == ' ') {
                        string[lastBreak] = CHARACTER_SoftBreak;
                        lineStart = lastBreak + 1;
                    } else {
                        ++lastBreak;
                        string.insert(lastBreak, 1, CHARACTER_SoftBreak);
                        lineStart = lastBreak + 1;
                    }
                } else if (i > lineStart) {
                    string.insert(i, 1, CHARACTER_SoftBreak);
                    lineStart = i + 1;
                } else {
                    ++i;
                    continue;
                }
                lineWidth = 0;
                lastBreak = -1;
                ++lines;
                i = lineStart;
                continue;
            }
            if (string[i] == ' ' || string[i] == '-' || string[i] == ',' || string[i] == '.' || string[i] == ';'
                || string[i] == '/') {
                if (!inLink)
                    lastBreak = i;
            } else if (string[i] == CHARACTER_LinkMark) {
                inLink = !inLink;
            }
        }
        ++i;
    }
    return lines;
}

// Text::Text
Text::Text()
    : Content(&key), font(0), observer(0), sliderId(0), text(L"New text"), alignment(ALIGN_Left), bold(false),
      underlined(false), italics(false), wrapping(false), clipping(false), ellipsis(false), autoSized(false),
      drewLastLine(false), overflowed(false), hasLinks(false)
{
    slider = 0;
}

// Text::Shorten
int Text::Shorten(WideString &string) const
{
    int width = GetKeyframe()->region.GetWidth() - font->GetLineWidth(L"...");
    float scale = GetScale();
    float spacing = GetSpacing();
    int lineWidth = 0;
    int i = 0;
    while (string[i]) {
        lineWidth += font->GetCharacterWidth(string[i]);
        if ((i + 3) * spacing + lineWidth * scale > width || string[i] == '\n') {
            string.replace(i, string.size(), L"...");
            break;
        }
        ++i;
    }
    return 1;
}

// Text::Draw lays the text out and draws each line. The observer hears where a link starts and ends.
void Text::Draw()
{
    if (!font)
        return;
    TextKeyframe current;
    renderState->Combine(current, *keyframe);
    WideString string;
    if (renderState->GetTextOverride())
        string = renderState->GetTextOverride();
    else
        string = text.c_str();
    int lines;
    if (ellipsis && !autoSized)
        lines = Shorten(string);
    else if (wrapping && !autoSized)
        lines = Wrap(string);
    else
        lines = CountLines(string);
    float offsetY = current.GetOffsetY();
    Point position;
    int end = 0;
    int line = 1;
    int leading = current.GetLeading();
    if (slider) {
        Slider *content = static_cast<Slider *>(slider->content);
        if (content) {
            if (leading * lines <= current.region.GetHeight() && !hasLinks) {
                content->SetRange(0, 0);
            } else {
                if (!hasLinks)
                    content->SetRange(0, 1000);
                offsetY += content->GetNearestValue() / (float)(content->rangeMax - content->rangeMin);
            }
        }
        current.scrollOffset = -current.region.GetHeight() * offsetY;
    }
    renderState->PushColor();
    renderState->MultiplyColor(LinearColor(current.stateColor));
    int lineHeight = font->IsScalable() ? current.GetHeight() : font->GetLineHeight();
    TextStyle style(GetScale(), renderState->GetColor().ToColor(), bold, italics, underlined, GetSpacing());
    renderState->PopColor();
    if (observer)
        observer->BeginText(style, false);
    bool inLink = false;
    int linkStart = 0;
    int linkEnd = 0;
    for (;;) {
        int breaks = 0;
        while (string[end] == '\n' || string[end] == CHARACTER_SoftBreak) {
            ++line;
            ++end;
            ++breaks;
        }
        if (!string[end])
            break;
        int start = end;
        int characters = 0;
        int width = 0;
        if (observer) {
            if (hasLinks) {
                if (!inLink) {
                    while (string[end] != CHARACTER_SoftBreak && string[end] != CHARACTER_LinkMark
                        && string[end] != '\n' && string[end])
                        ++end;
                    if (string[end] == CHARACTER_LinkMark) {
                        linkStart = end;
                        ++end;
                        start = end;
                        while (string[end] != CHARACTER_LinkMark && string[end] != '\n' && string[end]) {
                            if (string[end] == CHARACTER_SoftBreak)
                                --lines;
                            ++end;
                        }
                        inLink = true;
                        observer->BeginLink(style, false);
                        linkEnd = end;
                    }
                } else {
                    characters = linkEnd - linkStart;
                    for (int i = linkStart; i < linkEnd; ++i)
                        width += font->GetCharacterWidth(string[i]);
                    string[linkEnd] = ' ';
                    start = linkEnd + 1;
                    while (string[end] != CHARACTER_SoftBreak && string[end] != '\n' && string[end])
                        ++end;
                    observer->EndLink(style, false);
                    inLink = false;
                    linkEnd = 0;
                }
            }
        } else {
            while (string[end] != '\n' && string[end] != CHARACTER_SoftBreak && string[end])
                ++end;
        }
        float spaceWidth = 0.0f;
        if (alignment == ALIGN_Justify && line < lines)
            spaceWidth = GetSpaceWidth(string, start);
        if (hasLinks && !inLink) {
            --characters;
            int offset = characters * GetSpacing() + width * GetScale();
            position.x = current.region.left + offset;
        } else {
            position.x = current.region.left + GetIndent(&string[start]);
        }
        position.y = renderState->GetCanvasHeight() - (line - 1) * leading - current.GetHeight()
            - current.region.top + (float)leading * lines * offsetY + current.GetScrollOffset();
        if (clipping && !autoSized) {
            if (position.y > renderState->GetCanvasHeight() - current.region.top - lineHeight
                || position.y < renderState->GetCanvasHeight() - current.region.bottom) {
                if (position.y < renderState->GetCanvasHeight() - current.region.bottom)
                    break;
                continue;
            }
        }
        if (observer && !hasLinks) {
            if (breaks > 1)
                observer->BeginLink(style, false);
            else
                observer->EndLink(style, false);
        }
        font->DrawText(&string[start], position.x, position.y, style, spaceWidth, end - start);
        drewLastLine = line == lines;
    }
    overflowed = position.y <= renderState->GetCanvasHeight() - current.region.bottom;
}

// Text::SetSlider
void Text::SetSlider(Child *child)
{
    slider = child;
    if (child) {
        Slider *content = static_cast<Slider *>(child->content);
        content->AddScrollable(this);
    } else {
        GetKeyframe()->offsetY = 0.0f;
    }
}

} // namespace magma
