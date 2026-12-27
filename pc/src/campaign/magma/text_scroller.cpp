// text_scroller.cpp -- scrolls a text that is too long, by time and by two keys
#include "text_scroller.h"
#include "min_max.h"

namespace magma {

// TextScroller::TextScroller
TextScroller::TextScroller(Child *inChild, int inInterval, signed char inStep, bool inWraps,
                           int inFirstDelay,
    int inLastDelay)
    : child(inChild), interval(inInterval), firstDelay(inFirstDelay), lastDelay(inLastDelay),
        elapsed(0),
      step(inStep), position(0), remaining(0), direction(SCROLL_None), wraps(inWraps)
{
}

// TextScroller::ScrollUp
void TextScroller::ScrollUp()
{
    if (position > 0) {
        position = Max(0, position - step);
    }
}

// TextScroller::Reset
void TextScroller::Reset()
{
    elapsed = 0;
    position = 0;
    remaining = 0;
    direction = SCROLL_None;
}

// TextScroller::ScrollDown
void TextScroller::ScrollDown()
{
    const Text *text = static_cast<const Text *>(child->content);
    if (text->overflowed) {
        position += step;
        remaining = text->GetLineHeight();
    } else if (wraps && remaining == 0) {
        position = 0;
    } else if (remaining != 0) {
        position += step;
        --remaining;
    }
}

// TextScroller::Tick
void TextScroller::Tick(int milliseconds)
{
    if (direction != SCROLL_None) {
        elapsed += milliseconds;
        if (firstDelay != NoDelay && position == 0 && elapsed < firstDelay)
            return;
        if (lastDelay != NoDelay && remaining == 0 && elapsed < lastDelay)
            return;
        if (elapsed >= interval) {
            switch (direction) {
            case SCROLL_Up:
                ScrollUp();
                break;
            case SCROLL_Down:
                ScrollDown();
                break;
            }
            elapsed = 0;
        }
    }
}

// TextScrollerKeys::TextScrollerKeys
TextScrollerKeys::TextScrollerKeys(TextScroller *inScroller, int inUpKey, int inDownKey)
    : scroller(inScroller), upKey(inUpKey), downKey(inDownKey)
{
}

// TextScrollerKeys::OnKeyDown
bool TextScrollerKeys::OnKeyDown(Widget &, const KeyEvent &event)
{
    if (event.key == upKey) {
        scroller->SetDirection(TextScroller::SCROLL_Up);
        return true;
    }
    if (event.key == downKey) {
        scroller->SetDirection(TextScroller::SCROLL_Down);
        return true;
    }
    return false;
}

// TextScrollerKeys::OnKeyUp
bool TextScrollerKeys::OnKeyUp(Widget &, const KeyEvent &event)
{
    if (event.key == upKey || event.key == downKey) {
        scroller->SetDirection(TextScroller::SCROLL_None);
        return true;
    }
    return false;
}

// TextScrollerDrawing::TextScrollerDrawing
TextScrollerDrawing::TextScrollerDrawing(TextScroller *inScroller)
    : scroller(inScroller)
{
}

// TextScrollerDrawing::OnDraw
bool TextScrollerDrawing::OnDraw(Child *)
{
    Text *text = static_cast<Text *>(scroller->GetChild()->content);
    text->GetKeyframe()->SetScrollOffset(scroller->GetPosition());
    return false;
}

// TextScrollerClock::TextScrollerClock
TextScrollerClock::TextScrollerClock(TextScroller *inScroller)
    : scroller(inScroller)
{
}

// TextScrollerClock::OnTick
bool TextScrollerClock::OnTick(Page *, int elapsed)
{
    scroller->Tick(elapsed);
    return false;
}

} // namespace magma
