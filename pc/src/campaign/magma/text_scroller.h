// text_scroller.h -- scrolls a text that is too long, by time and by two keys
//
// The names are invented.
#ifndef CAMPAIGN_MAGMA_TEXT_SCROLLER_H
#define CAMPAIGN_MAGMA_TEXT_SCROLLER_H

#include "text.h"

namespace magma {

// Moves the text of a child up or down by a step each time an interval has passed. Vtable at VA
// 0x1113b52c.
class TextScroller {
public:
    enum { NoDelay = -1 };
    enum Direction {
        SCROLL_None,
        SCROLL_Up,
        SCROLL_Down
    };

    TextScroller(Child *inChild, int inInterval, signed char inStep, bool inWraps,
                 int inFirstDelay, int inLastDelay);
    virtual ~TextScroller() {}

    short GetPosition() const { return position; }
    Child *GetChild() const { return child; }
    void SetDirection(int value) { direction = value; }

    void ScrollUp();
    void Reset();
    void ScrollDown();
    void Tick(int milliseconds);

    Child *child;
    int interval;
    // How long the text rests at its start and at its end.
    int firstDelay;
    int lastDelay;
    int elapsed;
    signed char step;
    short position;
    // How far the last line can still move.
    unsigned short remaining;
    int direction : 4;
    bool wraps : 1;
};

// Scrolls while one of two keys is down. Vtables at VA 0x1113b538 and 0x1113b530.
class TextScrollerKeys : public WidgetHandler {
public:
    TextScrollerKeys(TextScroller *inScroller, int inUpKey, int inDownKey);
    virtual bool OnKeyDown(Widget &widget, const KeyEvent &event);
    virtual bool OnKeyUp(Widget &widget, const KeyEvent &event);

    TextScroller *scroller;
    int upKey;
    int downKey;
};

// Gives a drawn text its place. Vtable at VA 0x1113b570.
class TextScrollerDrawing : public DrawHandler {
public:
    TextScrollerDrawing(TextScroller *inScroller);
    virtual bool OnDraw(Child *child);

    TextScroller *scroller;
};

// Tells a scroller how much time has passed. Vtable at VA 0x1113b578.
class TextScrollerClock : public PageHandler {
public:
    TextScrollerClock(TextScroller *inScroller);
    virtual bool OnTick(Page *page, int elapsed);

    TextScroller *scroller;
};

} // namespace magma

#endif // CAMPAIGN_MAGMA_TEXT_SCROLLER_H
