// versus_mgm_action_events.cpp -- what a Magma action handler does for each event of a widget
//
// The event names are the ones the library's own name table lists for a menu file (table 17 at
// VA 0x10c40008). The slot of each method is the one the widget's dispatcher calls. The class
// and method names are invented.

#include "unreal_types.h"
#include "versus_mgm_contents.h"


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
