// magic_event_destructor.cpp -- the destructor of SBase.SMagicEvent and of its event groups
#include "../../classes/sbase_array_owners.h"
#include "../../object/object_destroy.h"

struct FSuperEvent { BYTE unk_0[0xc]; };

struct FEventGroup {
    TArray<FSuperEvent> EventGroup;
    BYTE unk_c[0x18 - 0xc];
};

struct FWaitingEvent {
    FSuperEvent Event;
    AActor *Other;
    APawn *EventInstigator;
    FLOAT Time;
};

class ASMagicEvent : public AActor {
public:
    virtual ~ASMagicEvent();

    TArrayNoInit<FEventGroup> Groups;
    TArrayNoInit<FWaitingEvent> EventQueue;
    AActor *StopActor;
    INT i;
};

// ASMagicEvent::~ASMagicEvent
ASMagicEvent::~ASMagicEvent()
{
    ConditionalDestroy();
}

// Scaffolding for the link, not part of the unit.
void Driver_MagicEvent(ASMagicEvent *First, ASMagicEvent *Second)
{
    First->ASMagicEvent::~ASMagicEvent();
    Second->ASMagicEvent::~ASMagicEvent();
}
