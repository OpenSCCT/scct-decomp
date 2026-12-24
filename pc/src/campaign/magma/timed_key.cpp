// timed_key.cpp -- a keyframe at a frame, with the actions run there
#include "children.h"
#include <algorithm>

namespace magma {

// TimedKey::TimedKey
TimedKey::TimedKey(Keyframe *inValue)
    : value(inValue), actions(0), frame(0), interpolation(INTERPOLATION_None)
{
}

// TimedKey::Accept
void TimedKey::Accept(Visitor &visitor)
{
    visitor.VisitTimedKey(*this);
}

// TimedKey::ReserveActions
void TimedKey::ReserveActions(int count)
{
    if (count > 0) {
        if (!actions)
            actions = new ActionVector;
        actions->reserve(count);
    }
}

// TimedKey::AddAction
void TimedKey::AddAction(Action *action)
{
    if (!actions)
        actions = new ActionVector;
    actions->push_back(action);
}

// TimedKey::RemoveAction
bool TimedKey::RemoveAction(Action *action)
{
    if (!actions)
        return false;
    ActionVector::iterator it = std::find(actions->begin(), actions->end(), action);
    if (it == actions->end())
        return false;
    actions->erase(it);
    if (actions->empty()) {
        delete actions;
        actions = 0;
    }
    return true;
}

// TimedKey::~TimedKey
TimedKey::~TimedKey()
{
    if (actions) {
        ActionVector::iterator it;
        for (it = actions->begin(); it != actions->end(); ++it)
            delete *it;
        delete actions;
    }
    delete value;
}

} // namespace magma
