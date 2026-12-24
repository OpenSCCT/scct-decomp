// soft_body_actor_natives.cpp -- script natives of AESoftBodyActor
#include "../actor/level_infos.h"
#include "../script/script_frame.h"
#include "../script/script_params.h"
#include "soft_body.h"
#include "soft_body_actor.h"

// AESoftBodyActor::execSBSlash: a knife cuts the body. The name comes from the native table.
void AESoftBodyActor::execSBSlash(FFrame &Stack, RESULT_DECL)
{
    P_GET_VECTOR_OPTX(HitLocation, GDefaultVector);
    P_FINISH;

    if (SoftBody)
        SoftBody->Slash(HitLocation);
    for (INT i = 0; i < NotifyWhenCut.Num(); i++) {
        if (NotifyWhenCut(i))
            NotifyWhenCut(i)->VirtualSlot144();
    }
    if (DynamicEventName != NAME_None)
        Level->TriggerDynamicEvent(DynamicEventName);
    if (SoftBody && !SoftBody->ExtraTwins.Num() && !SoftBody->Twins.Num())
        slashed = 1;
}

// AESoftBodyActor::execRemoveAttach: takes an actor off the body. The name comes from the native
// table.
void AESoftBodyActor::execRemoveAttach(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(AActor, Attach);
    P_FINISH;

    for (INT i = 0; i < this->Attach.Num(); i++) {
        if (this->Attach(i).AttachedActor == Attach) {
            this->Attach.Remove(i);
            break;
        }
    }
    if (SoftBody)
        SoftBody->RemoveAttach(Attach);
}
