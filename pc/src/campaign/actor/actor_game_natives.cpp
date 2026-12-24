// actor_game_natives.cpp -- script native AActor::execPlayerCanSeeMe.

#include "../script/script_frame_partial.h"
#include "actor_partial.h"
#include "../engine/engine_classes.h"

// AActor::execPlayerCanSeeMe: whether the time at 0x50 is less than a second behind the level's
void AActor::execPlayerCanSeeMe(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(DWORD *)Result = XLevel->TimeSeconds - unk_50 < 1.0;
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
