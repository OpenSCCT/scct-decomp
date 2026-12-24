// latent_natives.cpp -- script native AActor::execSleep.

#include "../script/script_frame.h"
#include "actor.h"
#include "latent_actions.h"

// AActor::execSleep
void AActor::execSleep(FFrame &Stack, RESULT_DECL)
{
    P_GET_FLOAT(Seconds);
    P_FINISH;
    GetStateFrame()->LatentAction = LATENT_Sleep;
    LatentFloat = Seconds;
}

// AActor::execFinishAnim
void AActor::execFinishAnim(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Channel);
    P_FINISH;
    LatentFloat = Channel;
    VirtualSlot71();
}

// AActor::execFinishInterpolation
void AActor::execFinishInterpolation(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    GetStateFrame()->LatentAction = LATENT_FinishInterpolation;
}

// AActor::execPollFinishSequence
void AActor::execPollFinishSequence(FFrame &Stack, RESULT_DECL)
{
    GetStateFrame()->LatentAction = 0;
}

// AActor::execPollSleep
// Latent poll: Result carries the frame's delta time in seconds.
void AActor::execPollSleep(FFrame &Stack, RESULT_DECL)
{
    FLOAT DeltaSeconds = *(FLOAT *)Result;
    if ((LatentFloat -= DeltaSeconds) < 0.5 * DeltaSeconds)
        GetStateFrame()->LatentAction = 0;
}
