// actor_game_natives.cpp -- script native AActor::execPlayerCanSeeMe.

#include "../script/script_frame.h"
#include "actor.h"
#include "../engine/engine.h"
#include "../level/level.h"
#include "../sound/audio_subsystem.h"

// AActor::execPlayerCanSeeMe: whether the actor was drawn less than a second ago
void AActor::execPlayerCanSeeMe(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(DWORD *)Result = XLevel->TimeSeconds - LastRenderTime < 1.0;
}

// AActor::execDestroy
void AActor::execDestroy(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(DWORD *)Result = XLevel->DestroyActor(this);
}

// AActor::execStartFadeOut
// The parameter is named by position; the script declaration is not decoded yet.
void AActor::execStartFadeOut(FFrame &Stack, RESULT_DECL)
{
    P_GET_FLOAT(Option1);
    P_FINISH;
    UAudioSubsystem *Audio = XLevel->Engine->Audio;
    if (Audio)
        Audio->StartFadeOut(Option1);
}

// AActor::execIsGameOver
void AActor::execIsGameOver(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    UAudioSubsystem *Audio = XLevel->Engine->Audio;
    if (Audio)
        *(DWORD *)Result = Audio->IsGameOver();
    else
        *(DWORD *)Result = 0;
}
