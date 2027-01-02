// skeletal_body_turn.cpp -- USkeletalMeshInstance: the body that turns against the legs
#include "skeletal_views.h"

// USkeletalMeshInstance::UpdateBodyTurn: lets BodyTurn follow its target. The name is invented.
void USkeletalMeshInstance::UpdateBodyTurn(FLOAT DeltaTime)
{
    if (BodyTurn != BodyTurnTarget)
        BodyTurn = DampFloat(BodyTurn, BodyTurnTarget, 5.f, DeltaTime);
    if (BodyTurnTarget == 0.f && unk_17c.Num() > 0 && BodyTurn < 0.001f)
        unk_17c.Reset();
}
