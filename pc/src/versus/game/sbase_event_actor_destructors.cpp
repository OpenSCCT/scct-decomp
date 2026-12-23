// sbase_event_actor_destructors.cpp -- destructors of the SBase alarm, objective, event and
// animated mesh actors
//
// Each destructor runs UObject::ConditionalDestroy before the members and the parent class are
// destroyed. Names, element types and offsets come from the script packages; a range named
// unk_<offset> holds members the destructors do not touch.
#include "../core/member_array_types.h"
#include "../core/memory_operators.h"
#include "../object/object_destroy.h"

// The array and string members of a script class. The class object gives them their values, so the
// C++ types have no constructor work of their own; the destructor is the parent's.
template<class T> class TArrayNoInit : public TArray<T> {
public:
    TArrayNoInit() {}
};

class FStringNoInit : public FString {
public:
    FStringNoInit() {}
};

class AActor : public UObject {
public:
    virtual ~AActor();                                      // RVA 0x925d0
    BYTE unk_28[0x2f8 - 0x28];
};

class ASObjectiveTrigger;
class AZoneInfo;

// SBase.SAlarm
struct FMoverLockInfo {
    class AMover *MoverToLock;
    BYTE          ActionBeforeLock;
};

class ASAlarm : public AActor {
public:
    virtual ~ASAlarm();

    TArrayNoInit<FName>                Events;
    TArrayNoInit<ASObjectiveTrigger *> ObjectiveTriggersToLock;
    TArrayNoInit<FMoverLockInfo>       MoversToLock;
    FStringNoInit                      AlarmName;
    FStringNoInit                      AlarmDescription;
    FStringNoInit                      AlarmDescriptionSpy;
    BYTE                               unk_340[0x360 - 0x340];
};

// SBase.SObjective
class ASObjective : public AActor {
public:
    virtual ~ASObjective();

    TArrayNoInit<ASObjectiveTrigger *> Triggers;
    TArrayNoInit<AZoneInfo *>          TriggersERVisibilityZones;
    BYTE                               unk_310[0x314 - 0x310];
    FStringNoInit                      ObjectiveName;
    FStringNoInit                      Description;
    FStringNoInit                      DescriptionDEF;
    BYTE                               unk_338[0x35c - 0x338];
};

// SBase.SMagicEvent
struct FSuperEvent {
    FName Event;
    FLOAT Delay;
    BYTE  Type;
    BYTE  ValidOn;
};

struct FEventGroup {
    TArrayNoInit<FSuperEvent> EventGroup;
    INT                       Repeat;
    INT                       SequenceIndex;
    BITFIELD                  Sequence : 1;
};

struct FWaitingEvent {
    FSuperEvent  Event;
    AActor      *Other;
    class APawn *EventInstigator;
    FLOAT        Time;
};

class ASMagicEvent : public AActor {
public:
    virtual ~ASMagicEvent();

    TArrayNoInit<FEventGroup>   Groups;
    TArrayNoInit<FWaitingEvent> EventQueue;
    BYTE                        unk_310[0x318 - 0x310];
};

// SBase.SAnimatedMesh
struct FAttachActor {
    FName   BoneName;
    AActor *ActorName;
};

class ASAnimatedMesh : public AActor {
public:
    virtual ~ASAnimatedMesh();

    BYTE                       unk_2f8[0x304 - 0x2f8];
    TArrayNoInit<FName>        Animations;
    TArrayNoInit<INT>          LoopStatus_0forInfinite;
    TArrayNoInit<FAttachActor> ActorsToAttach;
    BYTE                       unk_328[0x32c - 0x328];
};

// ASAnimatedMesh::~ASAnimatedMesh
ASAnimatedMesh::~ASAnimatedMesh()
{
    ConditionalDestroy();
}

// ASMagicEvent::~ASMagicEvent
ASMagicEvent::~ASMagicEvent()
{
    ConditionalDestroy();
}

// ASObjective::~ASObjective
ASObjective::~ASObjective()
{
    ConditionalDestroy();
}

// ASAlarm::~ASAlarm
ASAlarm::~ASAlarm()
{
    ConditionalDestroy();
}
