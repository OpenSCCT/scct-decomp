// handlers.h -- what hears about the events of pages and widgets
//
// The events of a widget have the names that the library's own name table lists for a menu file. The other
// names are invented.
#ifndef CAMPAIGN_MAGMA_HANDLERS_H
#define CAMPAIGN_MAGMA_HANDLERS_H

#include "block_pool.h"
#include "geometry.h"
#include "reference.h"
#include "visitor.h"
#include <vector>

namespace magma {

// The library's name table for the events of an ACTIONEVENTHANDLER, in its order.
enum Event {
    EVENT_SetFocus,
    EVENT_KillFocus,
    EVENT_Activate,
    EVENT_Escape,
    EVENT_KeyDown,
    EVENT_KeyUp,
    EVENT_MouseDown,
    EVENT_MouseUp,
    EVENT_MouseDblClick,
    EVENT_MouseMove,
    EVENT_MouseEnter,
    EVENT_MouseLeave,
    EVENT_Count
};

// Virtual key codes. The two buttons are the library's own.
enum Key {
    KEY_Backspace = 0x08,
    KEY_Tab = 0x09,
    KEY_Enter = 0x0d,
    KEY_Escape = 0x1b,
    KEY_End = 0x23,
    KEY_Home = 0x24,
    KEY_Left = 0x25,
    KEY_Up = 0x26,
    KEY_Right = 0x27,
    KEY_Down = 0x28,
    KEY_Delete = 0x2e,
    KEY_ConfirmButton = 0xc5,
    KEY_CancelButton = 0xc6,
    KEY_BackButton = 0xca,
    KEY_StickUp = 0xec,
    KEY_StickDown = 0xed
};

struct KeyEvent {
    int key;
    unsigned short character;
};

struct MouseEvent {
    MouseEvent(int inButton, const Point &inPosition) : button(inButton), position(inPosition) {}

    int button;
    Point position;
};

// A counted object that hears about events while it is active.
class Handler : public ReferenceCounted {
public:
    Handler(bool inActive = true) : active(inActive) {}

    bool active;
};

// Hears about the events of a page. True ends the walk over the page's handlers.
class PageHandler : public Handler {
public:
    virtual bool OnActivate(Page *page) { return false; }
    virtual bool OnDeactivate(Page *page) { return false; }
    virtual bool OnPagePushed(Page *page, Page *pushed) { return false; }
    virtual bool OnPagePopped(Page *page, Page *popped) { return false; }
    virtual bool OnTick(Page *page, int elapsed) { return false; }

    bool Activate(Page *page) { return active && OnActivate(page); }
    bool Deactivate(Page *page) { return active && OnDeactivate(page); }
    bool PagePushed(Page *page, Page *pushed) { return active && OnPagePushed(page, pushed); }
    bool PagePopped(Page *page, Page *popped) { return active && OnPagePopped(page, popped); }
    bool Tick(Page *page, int elapsed) { return active && OnTick(page, elapsed); }
};

typedef Reference<PageHandler> PageHandlerReference;
typedef std::vector<PageHandlerReference, Allocator<PageHandlerReference> > PageHandlerVector;

// Hears about the drawing of a child. True ends the walk over the child's handlers.
class DrawHandler : public Handler {
public:
    virtual bool OnDraw(Child *child) { return false; }

    bool Draw(Child *child) { return active && OnDraw(child); }
};

typedef Reference<DrawHandler> DrawHandlerReference;

class DrawHandlerVector : public std::vector<DrawHandlerReference, Allocator<DrawHandlerReference> > {
public:
    DECLARE_MAGMA_ALLOCATION
};

// Hears about the events of a widget. True means that it took the event. GetType is an index into the
// library's name table CLIENTDEFINED, ACTIONEVENTHANDLER.
class WidgetHandler : public Handler, public Object {
public:
    WidgetHandler(bool inActive = true) : Handler(inActive) {}
    virtual ~WidgetHandler() {}
    virtual int GetType() const { return 0; }
    virtual bool OnSetFocus(Widget &widget) { return false; }
    virtual bool OnKillFocus(Widget &widget) { return false; }
    virtual bool OnActivate(Widget &widget) { return false; }
    virtual bool OnEscape(Widget &widget) { return false; }
    virtual bool OnKeyDown(Widget &widget, const KeyEvent &event) { return false; }
    virtual bool OnKeyUp(Widget &widget, const KeyEvent &event) { return false; }
    virtual bool OnMouseDown(Widget &widget, const MouseEvent &event) { return false; }
    virtual bool OnMouseUp(Widget &widget, const MouseEvent &event) { return false; }
    virtual bool OnMouseDblClick(Widget &widget, const MouseEvent &event) { return false; }
    virtual bool OnMouseMove(Widget &widget, const MouseEvent &event) { return false; }
    virtual bool OnMouseEnter(Widget &widget) { return false; }
    virtual bool OnMouseLeave(Widget &widget) { return false; }
    virtual void Accept(Visitor &visitor) {}
};

typedef Reference<WidgetHandler> WidgetHandlerReference;
typedef std::vector<WidgetHandlerReference, Allocator<WidgetHandlerReference> > WidgetHandlerVector;

// What GetType gives an action: an index into the library's name table.
enum ActionType {
    ACTION_GotoFrame,
    ACTION_Stop,
    ACTION_Continue,
    ACTION_PushPage,
    ACTION_PopPage
};

// Something a timeline or an event of a widget runs.
class Action : public Object {
public:
    virtual void Execute() = 0;
    virtual int GetType() const = 0;
};

class ActionVector : public std::vector<Action *, Allocator<Action *> > {
public:
    DECLARE_MAGMA_POOL(ActionVector)
};

// Runs a list of actions for each event and lets the event pass on. Vtables at VA 0x1113b744 and 0x1113b74c.
class ActionEventHandler : public WidgetHandler {
public:
    DECLARE_MAGMA_POOL(ActionEventHandler)

    ActionEventHandler(bool inActive);
    virtual ~ActionEventHandler();
    virtual int GetType() const { return 1; }
    virtual bool OnSetFocus(Widget &widget);
    virtual bool OnKillFocus(Widget &widget);
    virtual bool OnActivate(Widget &widget);
    virtual bool OnEscape(Widget &widget);
    virtual bool OnKeyDown(Widget &widget, const KeyEvent &event);
    virtual bool OnKeyUp(Widget &widget, const KeyEvent &event);
    virtual bool OnMouseDown(Widget &widget, const MouseEvent &event);
    virtual bool OnMouseUp(Widget &widget, const MouseEvent &event);
    virtual bool OnMouseDblClick(Widget &widget, const MouseEvent &event);
    virtual bool OnMouseMove(Widget &widget, const MouseEvent &event);
    virtual bool OnMouseEnter(Widget &widget);
    virtual bool OnMouseLeave(Widget &widget);
    virtual void Accept(Visitor &visitor);

    int GetActionCount(int event) const { return actions[event] ? actions[event]->size() : 0; }
    Action *GetAction(int index, int event) const { return (*actions[event])[index]; }
    void RunActions(int event);
    void ReserveActions(int count, int event);
    void AddAction(Action *action, int event);
    Action *RemoveAction(Action *action, int event);
    Action *RemoveAction(int index, int event);

    ActionVector *actions[EVENT_Count];
};

} // namespace magma

#endif // CAMPAIGN_MAGMA_HANDLERS_H
