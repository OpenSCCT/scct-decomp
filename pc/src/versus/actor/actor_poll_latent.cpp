// actor_poll_latent.cpp -- AActor's polls for a finished sleep and a finished interpolation
//
// Member names and offsets come from the retail script packages. The function names follow
// execPollFinishAnim beside them (0x1234a0): the actions 384 and 302 are what Sleep and
// FinishInterpolation leave in the state frame.
#include "../../unreal_types.h"
#include "../object/object.h"
#include "actor.h"
#include "../script/frame.h"

struct FFrame;

// AActor::execPollSleep: takes the frame's time, which Result holds, off the time left to sleep and
// ends the sleep when the next frame would be too late.
void AActor::execPollSleep(FFrame &Stack, void *const Result)
{
    FLOAT DeltaSeconds = *(FLOAT *)Result;
    LatentFloat -= DeltaSeconds;
    if (LatentFloat < 0.5 * DeltaSeconds)
        GetStateFrame()->LatentAction = 0;
}

// AActor::execPollFinishInterpolation
void AActor::execPollFinishInterpolation(FFrame &Stack, void *const Result)
{
    if (!bInterpolating)
        GetStateFrame()->LatentAction = 0;
}
