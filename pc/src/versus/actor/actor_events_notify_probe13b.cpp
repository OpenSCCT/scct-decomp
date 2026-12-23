// w3_item_0384.cpp -- Versus RVA 0x11c880 (AActor vtable slot 46)
// Virtual method on AActor that dispatches the probe event for FName index 0x13b
// (probe bit 15) with one 4-byte actor/pointer parameter.

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/unknown.h"
#include "../core/name.h"
#include "../core/output_device.h"
#include "../object/object.h"

typedef unsigned __int64 QWORD;

struct FGuid;
class UStruct;
class UState;
class UFunction;

#pragma pack(push, 4)
struct FFrame : public FOutputDevice
{
    UStruct *Node;          // +0x04
    UObject *Object;        // +0x08
    BYTE    *Code;          // +0x0c
    BYTE    *Locals;        // +0x10
};

struct FStateFrame : public FFrame
{
    BYTE     unk_14[0x4];
    UState  *StateNode;     // +0x18
    QWORD    ProbeMask;     // +0x1c
};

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

class AActor : public UObject
{
public:
    void eventProbe13b(AActor *Other)
    {
        if (IsProbing(NAME_Bump))
        {
            AActor_eventProbe13b_Parms Parms;
            Parms.Other = Other;
            ProcessEvent(FindFunctionChecked(NAME_Bump), &Parms);
        }
    }

    // Virtual slot 46 on AActor (exact original method name not recovered).
    virtual void NotifyProbe13b(AActor *Other);
};

// AActor::NotifyProbe13b (RVA 0x11c880)
void AActor::NotifyProbe13b(AActor *Other)
{
    eventProbe13b(Other);
}
