// w3_item_0384.cpp -- Versus RVA 0x11c880 (AActor vtable slot 46)
// Virtual method on AActor that dispatches the probe event for FName index 0x13b
// (probe bit 15) with one 4-byte actor/pointer parameter.

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/unknown.h"
#include "../core/name.h"
#include "../core/output_device.h"
#include "../object/object.h"
#include "../core/qword.h"
#include "actor.h"
#include "../script/frame.h"

struct FGuid;
class UStruct;
class UState;
class UFunction;

#pragma pack(push, 4)

// UObject::IsProbing
inline UBOOL UObject::IsProbing(FName ProbeName) const
{
    return ProbeName.GetIndex() < NAME_ProbeFirst
        || ProbeName.GetIndex() >= NAME_ProbeEnd
        || !StateFrame
        || (StateFrame->ProbeMask & ((QWORD)1 << (ProbeName.GetIndex() - NAME_ProbeFirst)));
}
#pragma pack(pop)

struct AActor_eventProbe13b_Parms
{
    class AActor *Other;
};

inline void AActor::eventBump(AActor *Other)
{
    if (IsProbing(NAME_Bump))
    {
        AActor_eventProbe13b_Parms Parms;
        Parms.Other = Other;
        ProcessEvent(FindFunctionChecked(NAME_Bump), &Parms);
    }
}

// AActor::NotifyProbe13b (RVA 0x11c880)
void AActor::NotifyBump(AActor *Other)
{
    eventBump(Other);
}
