// versus_mgm_timeline_objects.cpp -- timed keys and event action lists of the Magma library

#include "versus_mgm_heap.h"
#include "versus_mgm_contents.h"


// MgmTimedKey::MgmTimedKey
MgmTimedKey::MgmTimedKey(MgmKeyframe *InValue) : Frame(0), Value(InValue), Interpolation(MGMINTERP_None)
{
}

// MgmTimedKey::~MgmTimedKey
MgmTimedKey::~MgmTimedKey()
{
    MgmActionVector::iterator It;
    for (It = Actions.begin(); It != Actions.end(); ++It)
        delete *It;
    Actions.clear();
    delete Value;
}

// MgmActionHandler::MgmActionHandler
MgmActionHandler::MgmActionHandler(bool bInActive) : MgmWidgetHandler(bInActive)
{
}

// MgmActionHandler::~MgmActionHandler
MgmActionHandler::~MgmActionHandler()
{
    for (INT i = 0; i < MGMEVENT_Count; i++) {
        MgmActionVector::const_iterator It;
        for (It = Actions[i].begin(); It != Actions[i].end(); ++It)
            delete *It;
        Actions[i].clear();
    }
}

// MgmActionHandler::RunActions
void MgmActionHandler::RunActions(INT Event)
{
    MgmActionVector::const_iterator It;
    for (It = Actions[Event].begin(); It != Actions[Event].end(); ++It)
        (*It)->Execute();
}

// MgmActionHandler::AddAction
void MgmActionHandler::AddAction(MgmAction *Action, INT Event)
{
    Actions[Event].push_back(Action);
}
