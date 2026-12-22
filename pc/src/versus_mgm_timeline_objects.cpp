// versus_mgm_timeline_objects.cpp -- timed keys and event action lists of the Magma library

#include "versus_mgm_heap.h"
#include "versus_mgm_widgets.h"

// Something a timeline or an event runs.
class MgmAction {
public:
    virtual ~MgmAction();
    virtual void Accept(void *Visitor);
    virtual void Execute();
};

typedef std::vector<MgmAction *, MagmaAllocator<MgmAction *> > MgmActionVector;

// A keyframe at a frame, with the actions run there. 0x20 bytes; vtable at VA 0x10bf1530.
class MgmTimedKey : public MgmInterface {
public:
    MgmTimedKey(MgmKeyframe *InValue);
    virtual ~MgmTimedKey();

    MgmActionVector Actions;
    INT Frame;
    MgmKeyframe *Value;
    INT Interpolation;
};

class MgmReferenceCounted {
public:
    MgmReferenceCounted(BYTE bInActive) : References(0), bActive(bInActive) {}
    virtual ~MgmReferenceCounted() {}

    INT References;
    BYTE bActive;
};

// The base of the handlers: counted by its holders, and told of events by number.
class MgmHandlerBase : public MgmReferenceCounted, public MgmInterface {
public:
    MgmHandlerBase(BYTE bInActive) : MgmReferenceCounted(bInActive) {}
    virtual ~MgmHandlerBase() {}
};

enum { MGMEVENT_Count = 12 };

// Runs a list of actions for each event. 0xd0 bytes; vtables at VA 0x10bf1540 and 0x10bf1538.
class MgmActionHandler : public MgmHandlerBase {
public:
    MgmActionHandler(BYTE bInActive);
    virtual ~MgmActionHandler();
    void AddAction(MgmAction *Action, INT Event);
    void RunActions(INT Event);

    MgmActionVector Actions[MGMEVENT_Count];
};

// MgmTimedKey::MgmTimedKey
MgmTimedKey::MgmTimedKey(MgmKeyframe *InValue) : Frame(0), Value(InValue), Interpolation(0)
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
MgmActionHandler::MgmActionHandler(BYTE bInActive) : MgmHandlerBase(bInActive)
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
