// timeline.cpp -- timed keys and event action lists of the Magma library
#include "heap.h"
#include "contents.h"

class MgmFileNode;

// std::vector<T, MagmaAllocator<T> >: every member, among them _Insert_n and _Xlen.
template class std::vector<MgmPage *, MagmaAllocator<MgmPage *> >;

template class std::vector<MgmTimedKey *, MagmaAllocator<MgmTimedKey *> >;
template class std::vector<MgmFileNode *, MagmaAllocator<MgmFileNode *> >;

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

// MgmActionHandler::RunActions
void MgmActionHandler::RunActions(INT Event)
{
    MgmActionVector::const_iterator It;
    for (It = Actions[Event].begin(); It != Actions[Event].end(); ++It)
        (*It)->Execute();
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

// MgmActionHandler::AddAction
void MgmActionHandler::AddAction(MgmAction *Action, INT Event)
{
    Actions[Event].push_back(Action);
}
