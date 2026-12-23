// pawn_notify_bump.cpp -- APawn::NotifyBump

#include "../../build.h"
#include "../../../unreal_types.h"
#include "../../core/unknown.h"
#include "../../core/name.h"
#include "../../object/object.h"

typedef unsigned __int64 QWORD;

struct FGuid;
class UFunction;

#pragma pack(push, 4)
struct FStateFrame {
    BYTE  unk_0[0x1c];
    QWORD ProbeMask;
    INT   LatentAction;
};

// UObject::IsProbing
inline UBOOL UObject::IsProbing(FName ProbeName) const
{
    return (ProbeName.GetIndex() < NAME_ProbeFirst ||
            ProbeName.GetIndex() >= NAME_ProbeEnd ||
            !StateFrame ||
            (StateFrame->ProbeMask & ((QWORD)1 << (ProbeName.GetIndex() - NAME_ProbeFirst))));
}
#pragma pack(pop)

class AActor : public UObject {
public:
    BYTE    unk_28[0xe0];
    AActor *Owner;

    void eventBump(AActor *Other);
};

class AController : public AActor {
public:
    BITFIELD eventNotifyBump(AActor *Other);
};

class APawn : public AActor {
public:
    BYTE         unk_10c[0x280];
    AController *Controller;

    void NotifyBump(AActor *Other);
};

struct AActor_eventBump_Parms {
    AActor *Other;
};

// AActor::eventBump
inline void AActor::eventBump(AActor *Other)
{
    AActor_eventBump_Parms Parms;
    if (IsProbing(NAME_Bump)) {
        Parms.Other = Other;
        ProcessEvent(FindFunctionChecked(NAME_Bump), &Parms);
    }
}

// APawn::NotifyBump
void APawn::NotifyBump(AActor *Other)
{
    if (!Controller || !Controller->eventNotifyBump(Other)) {
        eventBump(Other);
    }
}
