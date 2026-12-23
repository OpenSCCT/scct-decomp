// actions.cpp -- what a Magma action handler does for each event of a widget
//
// The slot of each method is the one the widget's dispatcher calls. The class and method names are
// invented.
#include "../../unreal_types.h"
#include "contents.h"
#include "heap.h"
#include "children.h"
#include "magma_globals.h"

// MgmActionHandler::Accept
void MgmActionHandler::Accept(MgmVisitor &Visitor)
{
    Visitor.VisitActionHandler(*this);
}

// MgmActionHandler::GetNumActions
INT MgmActionHandler::GetNumActions(INT Event) const
{
    return Actions[Event].size();
}

// MgmActionHandler::GetAction
MgmAction *MgmActionHandler::GetAction(INT Index, INT Event) const
{
    MgmActionVector::const_iterator It = Actions[Event].begin();
    It += Index;
    return *It;
}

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

// MgmFrameAction::Execute
void MgmFrameAction::Execute()
{
    if (Link.Area)
        Link.Area->SetTime(Link.Area->MillisecondsPerFrame * Frame * 0.001f, 1);
}

// MgmStopAction::Execute
void MgmStopAction::Execute()
{
    if (Link.Area)
        Link.Area->SetPlaying(false);
}

// MgmContinueAction::Execute
void MgmContinueAction::Execute()
{
    if (Link.Area)
        Link.Area->SetPlaying(true);
}

// MgmPushPageAction::Execute
void MgmPushPageAction::Execute()
{
    if (Link.Area) {
        GMgmMenuSystem->Pages.PushPage((MgmPage *)Link.Area, bTopLevel, Priority);
        SelectDefaultWidget((MgmPage *)Link.Area);
    }
}

// MgmPopPageAction::MgmPopPageAction
MgmPopPageAction::MgmPopPageAction()
    : MaxPriority(0)
{
}

// MgmPopPageAction::Execute
void MgmPopPageAction::Execute()
{
    GMgmMenuSystem->Pages.PopPage(false, MaxPriority);
}

// MgmSoundAction::Execute
void MgmSoundAction::Execute()
{
    if (GMgmSoundPlayer)
        GMgmSoundPlayer->PlaySound(Sound);
}
