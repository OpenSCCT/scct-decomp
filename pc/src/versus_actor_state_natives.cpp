// versus_actor_state_natives.cpp -- latent natives, the timer and small virtual functions of actors
#include "versus_sbase_actor_layout.h"


enum { PHYS_Falling = 2 };

enum { EPOLL_Sleep = 384, EPOLL_WaitForLanding = 528 };

// AActor::GetViewpoint: where a view from this actor stands and looks to
void AActor::GetViewpoint(FVector &OutLocation, FRotator &OutRotation)
{
    OutLocation = Location;
    OutRotation = Rotation;
}

// AActor::WorldLightRadius
FLOAT AActor::WorldLightRadius()
{
    return (LightRadius + 1.0f) * 25.0f;
}

// AController::execInLatentExecution: whether the state waits for this native
void AController::execInLatentExecution(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(LatentActionNumber);
    P_FINISH;
    *(UBOOL *)Result = StateFrame->LatentAction == LatentActionNumber;
}

// AController::execWaitForLanding: waits up to four seconds for the pawn to land
void AController::execWaitForLanding(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    LatentFloat = 4.0f;
    if (Pawn && Pawn->Physics == PHYS_Falling)
        StateFrame->LatentAction = EPOLL_WaitForLanding;
}

// APlayerController::WantsLedgeCheck: a pawn that walks or crouches stays on its ledge
UBOOL APlayerController::WantsLedgeCheck()
{
    return Pawn && (Pawn->bIsWalking || Pawn->bIsCrouched);
}

// AActor::execSleep
void AActor::execSleep(FFrame &Stack, RESULT_DECL)
{
    P_GET_FLOAT(Seconds);
    P_FINISH;
    StateFrame->LatentAction = EPOLL_Sleep;
    LatentFloat = Seconds;
}

// AActor::execSetTimer
void AActor::execSetTimer(FFrame &Stack, RESULT_DECL)
{
    P_GET_FLOAT(NewTimerRate);
    P_GET_UBOOL(bLoop);
    P_FINISH;
    TimerCounter = 0.0f;
    TimerRate = NewTimerRate;
    bTimerLoop = bLoop;
}
