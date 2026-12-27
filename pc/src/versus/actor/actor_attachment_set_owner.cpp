// Work item 0330: Versus RVA 0x91300, AActor::SetOwner (LTCG: this in ESI, NewOwner in EBX).
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/name.h"
#include "../object/object.h"
#include "../core/qword.h"
#include "actor.h"
#include "actor_child_events.h"
#include "../script/frame.h"

class UFunction;

#pragma pack(push, 4)

// UObject::IsProbing
inline UBOOL UObject::IsProbing(FName ProbeName) const
{
    return !StateFrame
        || (StateFrame->ProbeMask & ((QWORD)1 << (ProbeName.GetIndex() - NAME_ProbeFirst)));
}
#pragma pack(pop)

void AActor::SetOwner(AActor *NewOwner)
{
    if (Owner != 0)
        Owner->eventLostChild(this);
    Owner = NewOwner;
    if (Owner != 0)
        Owner->eventGainedChild(this);
    bNetDirty = 1; // bNetDirty
}

// Scaffolding for the link, not part of the unit.
void Driver_91300(AActor *A, AActor *B) { A->SetOwner(B); }
