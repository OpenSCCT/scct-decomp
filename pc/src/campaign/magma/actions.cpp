// actions.cpp -- what the actions of a timeline or an event do
#include "actions.h"
#include "page_stack.h"

namespace magma {

// GotoFrameAction::Execute
void GotoFrameAction::Execute()
{
    if (link.area)
        link.area->SetTime(link.area->millisecondsPerFrame * frame, true);
}

// StopAction::Execute
void StopAction::Execute()
{
    if (link.area)
        link.area->SetPlaying(false);
}

// ContinueAction::Execute
void ContinueAction::Execute()
{
    if (link.area)
        link.area->SetPlaying(true);
}

// PushPageAction::Execute
void PushPageAction::Execute()
{
    if (link.area) {
        Page *page = static_cast<Page *>(link.area);
        menuSystem->pages.PushPage(page, topLevel, priority);
        SelectDefaultWidget(static_cast<Page *>(link.area));
    }
}

// PushPageAction::Accept
void PushPageAction::Accept(Visitor &visitor)
{
    visitor.VisitPushPageAction(*this);
}

// PushPageAction::GetType
int PushPageAction::GetType() const
{
    return ACTION_PushPage;
}

// PopPageAction::PopPageAction
PopPageAction::PopPageAction()
    : maxPriority(0)
{
}

// PopPageAction::Execute
void PopPageAction::Execute()
{
    menuSystem->pages.PopPage(false, maxPriority);
}

// PopPageAction::Accept
void PopPageAction::Accept(Visitor &visitor)
{
    visitor.VisitPopPageAction(*this);
}

// PopPageAction::GetType
int PopPageAction::GetType() const
{
    return ACTION_PopPage;
}

// PushPageAction::PushPageAction
PushPageAction::PushPageAction()
    : topLevel(false), priority(0)
{
}

} // namespace magma
