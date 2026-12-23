// handlers.h -- what hears about the events of Magma pages and widgets
//
// Class and method names are invented. The events of a widget have the names that the library's
// own name table lists for a menu file (table 17 at VA 0x10c40008).
#ifndef VERSUS_MAGMA_HANDLERS_H
#define VERSUS_MAGMA_HANDLERS_H

#include "visitor.h"
#include "counted.h"
#include "interface/allocator.h"
#include <vector>

// Virtual key codes. The buttons are the library's own.
enum EMgmKey {
    MGMKEY_None = 0,
    MGMKEY_Backspace = 0x08,
    MGMKEY_Enter = 0x0d,
    MGMKEY_Escape = 0x1b,
    MGMKEY_End = 0x23,
    MGMKEY_Home = 0x24,
    MGMKEY_Left = 0x25,
    MGMKEY_Up = 0x26,
    MGMKEY_Right = 0x27,
    MGMKEY_Down = 0x28,
    MGMKEY_Delete = 0x7f,
    MGMKEY_ConfirmButton = 0x80,
    MGMKEY_CancelButton = 0x81,
    MGMKEY_EndButton = 0x82,
    MGMKEY_HomeButton = 0x83,
    MGMKEY_ExtraButton = 0x84
};

enum EMgmEvent {
    MGMEVENT_SetFocus,
    MGMEVENT_KillFocus,
    MGMEVENT_Activate,
    MGMEVENT_Escape,
    MGMEVENT_KeyDown,
    MGMEVENT_KeyUp,
    MGMEVENT_MouseDown,
    MGMEVENT_MouseUp,
    MGMEVENT_MouseDblClick,
    MGMEVENT_MouseMove,
    MGMEVENT_MouseEnter,
    MGMEVENT_MouseLeave,
    MGMEVENT_Count
};

// A counted object that hears about events while it is active.
class MgmHandler : public MgmReferenceCounted {
public:
    MgmHandler(bool bInActive = true) : bActive(bInActive) {}

    bool bActive;
};

// Hears about the events of a page. True ends the walk over the page's handlers.
class MgmPageHandler : public MgmHandler {
public:
    virtual bool OnActivate(MgmPage *Page) { return false; }
    virtual bool OnDeactivate(MgmPage *Page) { return false; }
    virtual bool OnPagePushed(MgmPage *Page, MgmPage *Pushed) { return false; }
    virtual bool OnPagePopped(MgmPage *Page, MgmPage *Popped) { return false; }
    virtual bool OnTick(MgmPage *Page, FLOAT DeltaSeconds) { return false; }
};

typedef MgmReference<MgmPageHandler> MgmPageHandlerReference;
typedef std::vector<MgmPageHandlerReference, MagmaAllocator<MgmPageHandlerReference> >
    MgmPageHandlerVector;

// Hears about the drawing of a child. True ends the walk over the child's handlers.
class MgmDrawHandler : public MgmHandler {
public:
    virtual bool BeginDraw(MgmChild *Child) { return false; }
    virtual bool EndDraw(MgmChild *Child) { return false; }
};

typedef MgmReference<MgmDrawHandler> MgmDrawHandlerReference;
class MgmDrawHandlerVector
    : public std::vector<MgmDrawHandlerReference, MagmaAllocator<MgmDrawHandlerReference> > {};

// Hears about the events of a widget. True means that it took the event. GetType is an index into
// the library's name table 16, CLIENTDEFINED or ACTIONEVENTHANDLER. Vtable of the second base at
// VA 0x10be0f10.
class MgmWidgetHandler : public MgmHandler, public MgmInterface {
public:
    MgmWidgetHandler(bool bInActive = true) : MgmHandler(bInActive) {}
    virtual ~MgmWidgetHandler() {}
    virtual INT GetType() const { return 0; }
    virtual bool OnSetFocus(MgmWidget &Widget) { return false; }
    virtual bool OnKillFocus(MgmWidget &Widget) { return false; }
    virtual bool OnActivate(MgmWidget &Widget) { return false; }
    virtual bool OnEscape(MgmWidget &Widget) { return false; }
    virtual bool OnKeyDown(MgmWidget &Widget, const MgmKeyEvent &Event) { return false; }
    virtual bool OnKeyUp(MgmWidget &Widget, const MgmKeyEvent &Event) { return false; }
    virtual bool OnMouseDown(MgmWidget &Widget, const MgmMouseEvent &Event) { return false; }
    virtual bool OnMouseUp(MgmWidget &Widget, const MgmMouseEvent &Event) { return false; }
    virtual bool OnMouseDblClick(MgmWidget &Widget, const MgmMouseEvent &Event) { return false; }
    virtual bool OnMouseMove(MgmWidget &Widget, const MgmMouseEvent &Event) { return false; }
    virtual bool OnMouseEnter(MgmWidget &Widget) { return false; }
    virtual bool OnMouseLeave(MgmWidget &Widget) { return false; }
    virtual void Accept(MgmVisitor &Visitor) {}
};

typedef MgmReference<MgmWidgetHandler> MgmWidgetHandlerReference;
class MgmWidgetHandlerVector
    : public std::vector<MgmWidgetHandlerReference, MagmaAllocator<MgmWidgetHandlerReference> > {};

typedef std::vector<MgmAction *, MagmaAllocator<MgmAction *> > MgmActionVector;

// Runs a list of actions for each event and lets the event pass on. 0xd0 bytes; vtables at VA
// 0x10bf1540 and 0x10bf1538.
class MgmActionHandler : public MgmWidgetHandler {
public:
    MgmActionHandler(bool bInActive);
    virtual ~MgmActionHandler();
    virtual INT GetType() const { return 1; }
    virtual bool OnSetFocus(MgmWidget &Widget);
    virtual bool OnKillFocus(MgmWidget &Widget);
    virtual bool OnActivate(MgmWidget &Widget);
    virtual bool OnEscape(MgmWidget &Widget);
    virtual bool OnKeyDown(MgmWidget &Widget, const MgmKeyEvent &Event);
    virtual bool OnKeyUp(MgmWidget &Widget, const MgmKeyEvent &Event);
    virtual bool OnMouseDown(MgmWidget &Widget, const MgmMouseEvent &Event);
    virtual bool OnMouseUp(MgmWidget &Widget, const MgmMouseEvent &Event);
    virtual bool OnMouseDblClick(MgmWidget &Widget, const MgmMouseEvent &Event);
    virtual bool OnMouseMove(MgmWidget &Widget, const MgmMouseEvent &Event);
    virtual bool OnMouseEnter(MgmWidget &Widget);
    virtual bool OnMouseLeave(MgmWidget &Widget);
    virtual void Accept(MgmVisitor &Visitor);

    INT GetNumActions(INT Event) const;
    MgmAction *GetAction(INT Index, INT Event) const;
    void AddAction(MgmAction *Action, INT Event);
    void RunActions(INT Event);

    MgmActionVector Actions[MGMEVENT_Count];
};

#endif
