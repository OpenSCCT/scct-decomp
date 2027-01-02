// ik_chain_activation.cpp -- how a chain of bones for inverse kinematics is switched on and off
#include "skeletal_views.h"

// FIKBoneChain::BlendTo: lets the weight of the chain go to Value within Time
void FIKBoneChain::BlendTo(FLOAT Value, FLOAT Time, bool bForceReset)
{
    if ((BlendTime == 0.f && BlendVal != Value) || bForceReset) {
        BlendStart = BlendVal;
        BlendTarget = Value;
        BlendTime = Time;
        BlendElapsed = 0.f;
    }
}

// FIKBoneChain::Activate: whether the chain is wanted, and how long it takes to come or to go
void FIKBoneChain::Activate(USkeletalMeshInstance *Instance, UBOOL bActivate, INT Chain, FLOAT Time)
{
    Flags |= IKF_Changed;
    if (bActivate)
        Flags |= IKF_Active;
    else if (Flags & IKF_Active)
        Flags--;
    ActivationTime = Time;
    ChainID = Chain;
}
