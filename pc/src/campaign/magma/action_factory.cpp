// action_factory.cpp -- makes actions by their type
#include "factories.h"

namespace magma {

// ActionFactory::CreateAction
Action *ActionFactory::CreateAction(int type)
{
    switch (type) {
    case ACTION_GotoFrame:
        return CreateGotoFrameAction();
    case ACTION_Continue:
        return CreateContinueAction();
    case ACTION_Stop:
        return CreateStopAction();
    case ACTION_PushPage:
        return CreatePushPageAction();
    case ACTION_PopPage:
        return CreatePopPageAction();
    }
    return 0;
}

// ActionFactory::CreateGotoFrameAction
Action *ActionFactory::CreateGotoFrameAction()
{
    return new GotoFrameAction;
}

// ActionFactory::CreateContinueAction
Action *ActionFactory::CreateContinueAction()
{
    return new ContinueAction;
}

// ActionFactory::CreateStopAction
Action *ActionFactory::CreateStopAction()
{
    return new StopAction;
}

// ActionFactory::CreatePushPageAction
Action *ActionFactory::CreatePushPageAction()
{
    return new PushPageAction;
}

// ActionFactory::CreatePopPageAction
Action *ActionFactory::CreatePopPageAction()
{
    return new PopPageAction;
}

} // namespace magma
