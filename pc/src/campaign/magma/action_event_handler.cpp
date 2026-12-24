// action_event_handler.cpp -- runs the actions a menu file gives for the events of a widget
#include "handlers.h"
#include <algorithm>

namespace magma {

// ActionEventHandler::ActionEventHandler
ActionEventHandler::ActionEventHandler(bool inActive)
    : WidgetHandler(inActive)
{
    for (int i = 0; i < EVENT_Count; ++i)
        actions[i] = 0;
}

// ActionEventHandler::Accept
void ActionEventHandler::Accept(Visitor &visitor)
{
    visitor.VisitActionEventHandler(*this);
}

// ActionEventHandler::RunActions
void ActionEventHandler::RunActions(int event)
{
    if (actions[event]) {
        ActionVector::const_iterator it;
        for (it = actions[event]->begin(); it != actions[event]->end(); ++it)
            (*it)->Execute();
    }
}

// ActionEventHandler::OnSetFocus
bool ActionEventHandler::OnSetFocus(Widget &widget)
{
    RunActions(EVENT_SetFocus);
    return false;
}

// ActionEventHandler::OnKillFocus
bool ActionEventHandler::OnKillFocus(Widget &widget)
{
    RunActions(EVENT_KillFocus);
    return false;
}

// ActionEventHandler::OnActivate
bool ActionEventHandler::OnActivate(Widget &widget)
{
    RunActions(EVENT_Activate);
    return false;
}

// ActionEventHandler::OnEscape
bool ActionEventHandler::OnEscape(Widget &widget)
{
    RunActions(EVENT_Escape);
    return false;
}

// ActionEventHandler::OnKeyDown
bool ActionEventHandler::OnKeyDown(Widget &widget, const KeyEvent &event)
{
    RunActions(EVENT_KeyDown);
    return false;
}

// ActionEventHandler::OnKeyUp
bool ActionEventHandler::OnKeyUp(Widget &widget, const KeyEvent &event)
{
    RunActions(EVENT_KeyUp);
    return false;
}

// ActionEventHandler::OnMouseDown
bool ActionEventHandler::OnMouseDown(Widget &widget, const MouseEvent &event)
{
    RunActions(EVENT_MouseDown);
    return false;
}

// ActionEventHandler::OnMouseUp
bool ActionEventHandler::OnMouseUp(Widget &widget, const MouseEvent &event)
{
    RunActions(EVENT_MouseUp);
    return false;
}

// ActionEventHandler::OnMouseDblClick
bool ActionEventHandler::OnMouseDblClick(Widget &widget, const MouseEvent &event)
{
    RunActions(EVENT_MouseDblClick);
    return false;
}

// ActionEventHandler::OnMouseMove
bool ActionEventHandler::OnMouseMove(Widget &widget, const MouseEvent &event)
{
    RunActions(EVENT_MouseMove);
    return false;
}

// ActionEventHandler::OnMouseEnter
bool ActionEventHandler::OnMouseEnter(Widget &widget)
{
    RunActions(EVENT_MouseEnter);
    return false;
}

// ActionEventHandler::OnMouseLeave
bool ActionEventHandler::OnMouseLeave(Widget &widget)
{
    RunActions(EVENT_MouseLeave);
    return false;
}

// ActionEventHandler::ReserveActions
void ActionEventHandler::ReserveActions(int count, int event)
{
    if (count > 0) {
        if (!actions[event])
            actions[event] = new ActionVector;
        actions[event]->reserve(count);
    }
}

// ActionEventHandler::AddAction
void ActionEventHandler::AddAction(Action *action, int event)
{
    if (!actions[event])
        actions[event] = new ActionVector;
    actions[event]->push_back(action);
}

// ActionEventHandler::RemoveAction
Action *ActionEventHandler::RemoveAction(Action *action, int event)
{
    if (actions[event]) {
        ActionVector::iterator it = std::find(actions[event]->begin(), actions[event]->end(), action);
        if (it != actions[event]->end()) {
            actions[event]->erase(it);
            if (actions[event]->empty()) {
                delete actions[event];
                actions[event] = 0;
            }
            return action;
        }
    }
    return 0;
}

// ActionEventHandler::RemoveAction
Action *ActionEventHandler::RemoveAction(int index, int event)
{
    ActionVector::iterator it = actions[event]->begin() + index;
    Action *action = *it;
    actions[event]->erase(it);
    if (actions[event]->empty()) {
        delete actions[event];
        actions[event] = 0;
    }
    return action;
}

// ActionEventHandler::~ActionEventHandler
ActionEventHandler::~ActionEventHandler()
{
    for (int i = 0; i < EVENT_Count; ++i) {
        if (actions[i]) {
            ActionVector::iterator it;
            for (it = actions[i]->begin(); it != actions[i]->end(); ++it)
                delete *it;
            delete actions[i];
        }
    }
}

} // namespace magma
