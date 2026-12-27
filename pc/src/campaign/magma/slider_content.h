// slider_content.h -- the slider content of an area
//
// The orientations and orders come from the library's own name tables. Other names are invented.
#ifndef CAMPAIGN_MAGMA_SLIDER_CONTENT_H
#define CAMPAIGN_MAGMA_SLIDER_CONTENT_H

#include "children.h"
#include "contents.h"

namespace magma {

class Scrollable;

enum Orientation {
    ORIENTATION_Horizontal,
    ORIENTATION_Vertical
};

enum Order {
    ORDER_Ascending,
    ORDER_Descending
};

// The parts of a slider that the mouse can be over.
enum SliderPart {
    SLIDER_None,
    SLIDER_Header,
    SLIDER_Footer,
    SLIDER_Knob,
    SLIDER_Handle
};

// Where the parts of a slider are drawn.
struct SliderBounds {
    Region header, footer, knob, handle;
};

// A value between two limits. Vtable at VA 0x1113b630.
class Slider : public Content {
public:
    DECLARE_MAGMA_POOL(Slider)

    Slider();
    virtual ~Slider();
    virtual void Accept(Visitor &visitor);
    virtual void Draw();
    virtual int GetType() const;
    virtual Region &GetBounds(Region &bounds);
    virtual void Tick(int milliseconds, int elapsed);
    virtual bool OnKeyDown(Widget &widget, const KeyEvent &event);
    virtual bool OnKeyUp(Widget &widget, const KeyEvent &event);
    virtual bool OnMouseDown(Widget &widget, const MouseEvent &event);
    virtual bool OnMouseUp(Widget &widget, const MouseEvent &event);
    virtual bool OnMouseMove(Widget &widget, const MouseEvent &event);
    virtual bool OnMouseLeave(Widget &widget);
    virtual void OnStateChanged(Widget &widget);
    virtual bool IsDragging();
    virtual Point GetAnchor();

    AreaLink &GetHeader() { return header; }
    AreaLink &GetFooter() { return footer; }
    AreaLink &GetKnob() { return knob; }
    AreaLink &GetHandle() { return handle; }
    void SetMargin(int value) { margin = value; }
    void SetOrientation(int value) { orientation = value; }
    void SetOrder(int value) { order = value; }
    void SetSnapping(bool value) { snapping = value; }
    int GetNearestValue() const { return int(value + 0.5f); }
    __forceinline bool IsReversed() const
    {
        return (orientation == ORIENTATION_Vertical && order == ORDER_Ascending)
            || (orientation == ORIENTATION_Horizontal && order == ORDER_Descending);
    }
    bool IsBelowMax() const;
    bool IsAboveMin() const;
    bool CanMoveHeader() const { return IsReversed() ? IsBelowMax() : IsAboveMin(); }
    bool CanMoveFooter() const { return IsReversed() ? IsAboveMin() : IsBelowMax(); }
    void UpdateHeader();
    void UpdateFooter();
    void UpdateKnob();
    void UpdateHandle();
    void UpdatePart(int part);
    void Layout();
    static const int DefaultRangeMin;
    static const int DefaultRangeMax;

    void SetRange(int inMin, int inMax);
    void SetValue(float newValue);
    void SetWholeValue(int newValue);
    void DragTo(const Point &position);
    int FindPart(const Point &position) const;
    void Increase();
    void Decrease();
    void MoveForward();
    void MoveBack();
    void SetHoverPart(int part);
    void SetPressedPart(int part);

    // The contents that follow the slider's value.
    void AddScrollable(Scrollable *scrollable) { scrollables.push_back(scrollable); }
    void RemoveScrollable(Scrollable *scrollable);

    PositionKeyframe key;
    int headerTime;
    int footerTime;
    int knobTime;
    int handleTime;
    AreaLink header;
    AreaLink footer;
    AreaLink knob;
    AreaLink handle;
    std::vector<Scrollable *, Allocator<Scrollable *> > scrollables;
    int rangeMin;
    int rangeMax;
    float value;
    int margin;
    int pressedPart;
    int hoverPart;
    int orientation;
    int order;
    SliderBounds bounds;
    bool headerPlaying;
    bool footerPlaying;
    bool knobPlaying;
    bool handlePlaying;
    bool focused : 1;
    bool enabled : 1;
    bool dragging : 1;
    bool snapping : 1;
    bool endsChanged : 1;
};

} // namespace magma

#endif // CAMPAIGN_MAGMA_SLIDER_CONTENT_H
