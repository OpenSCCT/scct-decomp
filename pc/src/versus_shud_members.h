// versus_shud_members.h -- the SHud script class with the strings and arrays it owns
//
// Parent classes list the size the executable gives them, not their members.
#ifndef VERSUS_SHUD_MEMBERS_H
#define VERSUS_SHUD_MEMBERS_H

#include "versus_member_array_types.h"

// The array and string members of a script class. The class object gives them their values, so the
// original constructors leave the members alone. The ones declared here still clear them through
// the parent's constructor, which no unit of this header compiles. The destructor is the parent's.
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
    virtual ~AActor();
    BYTE unk_28[0x2f8 - 0x28];
};

class AHUD : public AActor {
public:
    virtual ~AHUD();
    BYTE unk_2f8[0x4ac - 0x2f8];
};

// An element of the Echos array. Its members are not recovered.
struct FEcho {
    ~FEcho();
    BYTE unk_0[0x1c];
};

struct FStackedMessage {
    FStringNoInit Message;
    FLOAT StartedTime;
    INT StayInStackTime;
    BYTE prio;
};

struct FObjectiveAndTriggerERState { BYTE unk_0[0x14]; };

class ASHud : public AHUD {
public:
    virtual ~ASHud();

    TArrayNoInit<FEcho> Echos;
    TArrayNoInit<FStackedMessage> MessageStack;
    TArrayNoInit<FStackedMessage> AuxiliaryMessageStack;
    TArrayNoInit<FStackedMessage> GameMessageQueue;
    TArrayNoInit<FStackedMessage> InfoMessageStack;
    FStackedMessage ReticuleMessage;
    TArrayNoInit<AActor *> ActorToDraw;
    TArrayNoInit<AActor *> TexRotObj;
    TArrayNoInit<AActor *> AlarmsList;
    TArrayNoInit<AActor *> ObjectivesList;
    TArrayNoInit<FVector> MalfunctionGamePlayObjects;
    TArrayNoInit<FObjectiveAndTriggerERState> ObjectivesAndTriggersList;
    BYTE unk_548[0x5b8 - 0x548];
    FStringNoInit sTutoMap;
    TArrayNoInit<FString> PunkBusterTypeMessages;
    FStringNoInit MyTargetName;
    FStringNoInit BinocularsAttLock;
    FStringNoInit BinocularAttLocked;
    FStringNoInit ObjectiveSecuredSpy;
    FStringNoInit ObjectiveHackingSpy;
    FStringNoInit TextIntrusion;
    FStringNoInit DropZone;
    FStringNoInit DetectedMessage;
    FStringNoInit AreaIsolatedMessage;
    FStringNoInit MineOppositeWall;
    FStringNoInit TextMineLaunched;
    FStringNoInit TextNoiseEmitterOn;
    FStringNoInit TextNoiseEmitterOff;
    FStringNoInit TextMalfunction;
    FStringNoInit TextRebooting;
    FStringNoInit TextSleeping;
    FStringNoInit MissionFailedOrSuccessful;
};

#endif
