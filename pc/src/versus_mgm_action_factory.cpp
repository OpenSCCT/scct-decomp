// versus_mgm_action_factory.cpp -- makes the actions a Magma menu file names by kind

#include "versus_mgm_heap.h"
#include "versus_mgm_factory.h"

// MgmActionFactory::CreateAction
MgmAction *MgmActionFactory::CreateAction(INT Kind)
{
    switch (Kind) {
    case MGMACTION_GotoFrame:
        return CreateFrameAction();
    case MGMACTION_Continue:
        return CreateContinueAction();
    case MGMACTION_Stop:
        return CreateStopAction();
    case MGMACTION_PushPage:
        return CreatePushPageAction();
    case MGMACTION_PopPage:
        return CreatePopPageAction();
    case MGMACTION_PlaySound:
        return CreateSoundAction();
    }
    return 0;
}

// MgmActionFactory::CreatePushPageAction
MgmAction *MgmActionFactory::CreatePushPageAction()
{
    return new MgmPushPageAction;
}

// MgmActionFactory::CreatePopPageAction
MgmAction *MgmActionFactory::CreatePopPageAction()
{
    return new MgmPopPageAction;
}

// MgmActionFactory::CreateSoundAction
MgmAction *MgmActionFactory::CreateSoundAction()
{
    return new MgmSoundAction;
}

// MgmActionFactory::CreateFrameAction
MgmAction *MgmActionFactory::CreateFrameAction()
{
    return new MgmFrameAction;
}

// MgmActionFactory::CreateContinueAction
MgmAction *MgmActionFactory::CreateContinueAction()
{
    return new MgmContinueAction;
}

// MgmActionFactory::CreateStopAction
MgmAction *MgmActionFactory::CreateStopAction()
{
    return new MgmStopAction;
}
