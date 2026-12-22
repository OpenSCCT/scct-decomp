// versus_mgm_action_events.cpp -- what a Magma action handler does for each event of a widget
//
// The event names are the ones the library's own name table lists for a menu file (table 17 at
// VA 0x10c40008). The slot of each method is the one the widget's dispatcher calls. The class
// and method names are invented.

#include "unreal_types.h"

class MgmWidget;
struct MgmKeyEvent;
struct MgmMouseEvent;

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
    MGMEVENT_MouseLeave
};

// Hears about the events of a widget. True means that it took the event.
class MgmEventHandler {
public:
    virtual ~MgmEventHandler();
    virtual void HandlerSlot1();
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
};

// Runs a list of actions for each event and lets the event pass on. The lists themselves are in
// versus_mgm_timeline_objects.cpp.
class MgmActionHandler : public MgmEventHandler {
public:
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

    void RunActions(INT Event);
};

// MgmActionHandler::OnSetFocus
bool MgmActionHandler::OnSetFocus(MgmWidget &)
{
    RunActions(MGMEVENT_SetFocus);
    return false;
}

// MgmActionHandler::OnKillFocus
bool MgmActionHandler::OnKillFocus(MgmWidget &)
{
    RunActions(MGMEVENT_KillFocus);
    return false;
}

// MgmActionHandler::OnActivate
bool MgmActionHandler::OnActivate(MgmWidget &)
{
    RunActions(MGMEVENT_Activate);
    return false;
}

// MgmActionHandler::OnEscape
bool MgmActionHandler::OnEscape(MgmWidget &)
{
    RunActions(MGMEVENT_Escape);
    return false;
}

// MgmActionHandler::OnKeyDown
bool MgmActionHandler::OnKeyDown(MgmWidget &, const MgmKeyEvent &)
{
    RunActions(MGMEVENT_KeyDown);
    return false;
}

// MgmActionHandler::OnKeyUp
bool MgmActionHandler::OnKeyUp(MgmWidget &, const MgmKeyEvent &)
{
    RunActions(MGMEVENT_KeyUp);
    return false;
}

// MgmActionHandler::OnMouseDown
bool MgmActionHandler::OnMouseDown(MgmWidget &, const MgmMouseEvent &)
{
    RunActions(MGMEVENT_MouseDown);
    return false;
}

// MgmActionHandler::OnMouseUp
bool MgmActionHandler::OnMouseUp(MgmWidget &, const MgmMouseEvent &)
{
    RunActions(MGMEVENT_MouseUp);
    return false;
}

// MgmActionHandler::OnMouseDblClick
bool MgmActionHandler::OnMouseDblClick(MgmWidget &, const MgmMouseEvent &)
{
    RunActions(MGMEVENT_MouseDblClick);
    return false;
}

// MgmActionHandler::OnMouseMove
bool MgmActionHandler::OnMouseMove(MgmWidget &, const MgmMouseEvent &)
{
    RunActions(MGMEVENT_MouseMove);
    return false;
}

// MgmActionHandler::OnMouseEnter
bool MgmActionHandler::OnMouseEnter(MgmWidget &)
{
    RunActions(MGMEVENT_MouseEnter);
    return false;
}

// MgmActionHandler::OnMouseLeave
bool MgmActionHandler::OnMouseLeave(MgmWidget &)
{
    RunActions(MGMEVENT_MouseLeave);
    return false;
}
