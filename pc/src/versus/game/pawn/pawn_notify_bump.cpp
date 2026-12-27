// pawn_notify_bump.cpp -- APawn::NotifyBump

#include "../../build.h"
#include "../../../unreal_types.h"
#include "../../core/unknown.h"
#include "../../core/name.h"
#include "../../object/object.h"
#include "../../core/qword.h"
#include "../../actor/controller.h"
#include "../../actor/pawn.h"
#include "../../script/frame.h"

struct FGuid;
class UFunction;

#pragma pack(push, 4)

// UObject::IsProbing
inline UBOOL UObject::IsProbing(FName ProbeName) const
{
    return (ProbeName.GetIndex() < NAME_ProbeFirst ||
            ProbeName.GetIndex() >= NAME_ProbeEnd ||
            !StateFrame ||
            (StateFrame->ProbeMask & ((QWORD)1 << (ProbeName.GetIndex() - NAME_ProbeFirst))));
}
#pragma pack(pop)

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
