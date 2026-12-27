// children.h -- the children of an area: their timelines, and those that take input
//
// The names are invented unless a comment says otherwise.
#ifndef CAMPAIGN_MAGMA_CHILDREN_H
#define CAMPAIGN_MAGMA_CHILDREN_H

#include "areas.h"
#include "contents.h"
#include "keyframes.h"

namespace magma {

// A keyframe at a frame, with the actions run there. Vtable at VA 0x1113b94c.
class TimedKey : public Object {
public:
    DECLARE_MAGMA_POOL(TimedKey)

    TimedKey(Keyframe *inValue);
    virtual ~TimedKey();
    virtual void Accept(Visitor &visitor);

    void ReserveActions(int count);
    void AddAction(Action *action);
    bool RemoveAction(Action *action);

    int GetFrame() const { return frame; }
    void SetFrame(int value) { frame = value; }
    void SetInterpolation(int value) { interpolation = value; }
    InterpolationMode GetInterpolation() const { return (InterpolationMode)interpolation; }
    int GetActionCount() const { return actions ? actions->size() : 0; }
    Action *GetAction(int index) const { return (*actions)[index]; }

    Keyframe *value;
    ActionVector *actions;
    int frame : 12;
    int interpolation : 4;
};

class TimedKeyVector : public std::vector<TimedKey *, Allocator<TimedKey *> > {
public:
    DECLARE_MAGMA_POOL(TimedKeyVector)
};

// One element of an area: a content and its timeline. Vtable at VA 0x1113a918.
class Child : public Object {
public:
    DECLARE_MAGMA_POOL(Child)

    enum { NoKey = -1, ConstantKey = -2 };

    Child(Content *inContent);
    virtual ~Child();
    virtual void Accept(Visitor &visitor);

    Id GetId() const { return id; }
    void SetId(Id value) { id = value; }
    void SetHidden(bool value) { visible = !value; }
    void SetVisible(bool value) { visible = value; }
    void SetMaskMode(int value) { maskMode = value; }
    // Keeps the state of the only key.
    void SetConstant();
    TimedKey *GetKey(int index) const { return (*keys)[index]; }
    int GetKeyCount() const { return keys ? keys->size() : 0; }
    // None gives 0.
    TimedKey *GetCurrentKey() const { return currentKey < 0 ? 0 : (*keys)[currentKey]; }
    int FindKey(unsigned int milliseconds, int millisecondsPerFrame) const;
    TimedKey *GetKeyAtFrame(int frame) const;
    void EvaluateTime(int milliseconds, int millisecondsPerFrame, bool update);
    void SetTime(int milliseconds, int millisecondsPerFrame, bool update);
    void Tick(int milliseconds, int elapsed, int millisecondsPerFrame, bool update);
    void Draw();
    void ReserveKeys(int count);
    TimedKey *RemoveKey(TimedKey *key);
    void AddKey(TimedKey *key);
    void PushDrawHandler(DrawHandlerReference handler);
    DrawHandlerReference PopDrawHandler();
    void ClearDrawHandlers();

    Id id;
    Content *content;
    TimedKeyVector *keys;
    DrawHandlerVector *drawHandlers;
    int currentKey : 12;
    int maskMode : 3;
    bool visible : 1;
};

// The library's name table for DIRECTION, in its order.
enum Direction {
    DIRECTION_Up,
    DIRECTION_Down,
    DIRECTION_Left,
    DIRECTION_Right,
    DIRECTION_Count
};

// The library's name table for the states of a button and a check box, in its order.
enum State {
    STATE_Enabled,
    STATE_Pressed,
    STATE_Disabled,
    STATE_Selected,
    STATE_Over,
    STATE_CheckedEnabled,
    STATE_CheckedPressed,
    STATE_CheckedDisabled,
    STATE_CheckedSelected,
    STATE_CheckedOver
};

// A child that takes input. Vtable at VA 0x1113a8a4.
class Widget : public Child {
public:
    DECLARE_MAGMA_POOL(Widget)

    Widget(Content *inContent);
    virtual ~Widget();
    virtual void Accept(Visitor &visitor);
    virtual int GetState() const;
    virtual bool BeginFocus();
    virtual bool EndFocus();
    virtual bool Press();
    virtual bool Cancel();

    void SetNeighborId(int direction, Id value) { neighborIds[direction] = value; }
    void SetNeighbor(int direction, Widget *widget) { neighbors[direction] = widget; }
    void SetDefault(bool value) { isDefault = value; }
    void SetEnabled(bool value);
    void SetPressed(bool value);
    void SetFocused(bool value);
    void SetHovered(bool value);
    Widget *MoveFocus(Direction direction);

    // Each tells the widget's handlers. True means one of them took the event.
    bool SetFocus();
    bool KillFocus();
    bool Activate();
    bool Escape();
    bool KeyDown(const KeyEvent &event);
    bool KeyUp(const KeyEvent &event);
    bool MouseDown(const MouseEvent &event);
    bool MouseUp(const MouseEvent &event);
    bool MouseDblClick(const MouseEvent &event);
    bool MouseMove(const MouseEvent &event);
    bool MouseEnter();
    bool MouseLeave();
    int GetHandlerCount() const { return handlers.size(); }
    WidgetHandlerReference GetHandler(int index) const { return handlers[index]; }
    WidgetHandlerReference PopHandler();
    void ClearHandlers();
    void PushHandler(WidgetHandlerReference handler);

    Id neighborIds[DIRECTION_Count];
    WidgetHandlerVector handlers;
    Widget *neighbors[DIRECTION_Count];
    bool isDefault : 1;
    bool enabled : 1;
    bool pressed : 1;
    bool focused : 1;
    bool hovered : 1;
};

// A widget that is on or off. Vtable at VA 0x1113b784.
class CheckButton : public Widget {
public:
    DECLARE_MAGMA_POOL(CheckButton)

    CheckButton(Content *inContent);
    virtual void Accept(Visitor &visitor);
    virtual int GetState() const;
    virtual bool Press();
    virtual void SetChecked(bool value);

    bool checked;
};

class RadioButton;
typedef std::vector<RadioButton *, Allocator<RadioButton *> > RadioButtonVector;

// A check button that turns off the others it is linked to. Vtable at VA 0x1113b810.
class RadioButton : public CheckButton {
public:
    DECLARE_MAGMA_POOL(RadioButton)

    RadioButton(Content *inContent);
    virtual void Accept(Visitor &visitor);
    virtual bool Press();
    virtual void SetChecked(bool value);

    void ClearGroup(RadioButtonVector &visited);
};

// By the type of a child's content: whether it takes input, is on or off, or is a radio button.
bool IsWidget(const Child *child);
bool IsCheckButton(const Child *child);
bool IsRadioButton(const Child *child);

// Page::SetCaptured
inline void Page::SetCaptured(Widget *widget)
{
    captured = widget->content->IsDragging() ? widget : 0;
}

// Area::RemoveDrawHandlers
inline void Area::RemoveDrawHandlers()
{
    for (int i = 0; i < GetChildCount(); i++) {
        bool removed;
        do {
            DrawHandlerReference handler = GetChild(i)->PopDrawHandler();
            removed = handler.IsValid();
        } while (removed);
    }
}

// Page::RemoveWidgetHandlers
inline void Page::RemoveWidgetHandlers()
{
    for (int i = 0; i < GetChildCount(); i++) {
        if (IsWidget(GetChild(i))) {
            bool removed;
            do {
                WidgetHandlerReference handler = static_cast<Widget *>(GetChild(i))->PopHandler();
                removed = handler.IsValid();
            } while (removed);
        }
    }
}

// Page::SetFocused
inline void Page::SetFocused(Widget *widget)
{
    if (focused)
        focused->EndFocus();
    if (widget)
        widget->BeginFocus();
    focused = widget;
}

} // namespace magma

#endif // CAMPAIGN_MAGMA_CHILDREN_H
