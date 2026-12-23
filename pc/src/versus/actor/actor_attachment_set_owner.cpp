// Work item 0330: Versus RVA 0x91300, AActor::SetOwner (LTCG: this in ESI, NewOwner in EBX).
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/name.h"
#include "../object/object.h"

typedef unsigned __int64 QWORD;

class UFunction;

#pragma pack(push, 4)
struct FStateFrame {
    BYTE unk_0[0x1c];
    QWORD ProbeMask;         // 0x1c
};

// UObject::IsProbing
inline UBOOL UObject::IsProbing(FName ProbeName) const
{
    return !StateFrame
        || (StateFrame->ProbeMask & ((QWORD)1 << (ProbeName.GetIndex() - NAME_ProbeFirst)));
}
#pragma pack(pop)

class AActor : public UObject {
public:
    BYTE unk_28[0x104 - 0x28];
    AActor *Owner;           // 0x104
    BYTE unk_108[0x2ec - 0x108];
    DWORD Flags2ec;          // 0x2ec, bit 2 = bNetDirty

    void eventLostChild(AActor *Other)
    {
        if (IsProbing(NAME_LostChild)) {
            struct { AActor *Other; } Parms;
            Parms.Other = Other;
            ProcessEvent(FindFunctionChecked(NAME_LostChild), &Parms);
        }
    }
    void eventGainedChild(AActor *Other)
    {
        if (IsProbing(NAME_GainedChild)) {
            struct { AActor *Other; } Parms;
            Parms.Other = Other;
            ProcessEvent(FindFunctionChecked(NAME_GainedChild), &Parms);
        }
    }
    void SetOwner(AActor *NewOwner);
};

void AActor::SetOwner(AActor *NewOwner)
{
    if (Owner != 0)
        Owner->eventLostChild(this);
    Owner = NewOwner;
    if (Owner != 0)
        Owner->eventGainedChild(this);
    Flags2ec |= 4; // bNetDirty
}

// Scaffolding for the link, not part of the unit.
void Driver_91300(AActor *A, AActor *B) { A->SetOwner(B); }
