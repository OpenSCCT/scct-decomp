// actor_animation_natives.cpp -- Campaign script natives: animation, physics and console commands
#include "../script/script_frame.h"
#include "../math/core_math.h"
#include "../core/containers.h"
#include "../core/output_device.h"
#include "actor.h"
#include "controllers.h"
#include "pawns.h"
#include "../input/interactions.h"
#include "../object/commandlet.h"
#include "../engine/engine.h"
#include "../level/level.h"

// AActor::execSetRelativeRotation
void AActor::execSetRelativeRotation(FFrame &Stack, RESULT_DECL)
{
    P_GET_ROTATOR(NewRotation);
    P_FINISH;
    *(DWORD *)Result = SetRelativeRotation(NewRotation);
}

// AActor::execStopAllSoundsActor
void AActor::execStopAllSoundsActor(FFrame &Stack, RESULT_DECL)
{
    P_GET_UBOOL(bExceptAmbient);
    P_GET_FLOAT(Fade);
    P_GET_BYTE(FadeType);
    P_FINISH;
    StopAllSoundsActor(bExceptAmbient, Fade, FadeType);
}

// AActor::execInterpolateRotator
void AActor::execInterpolateRotator(FFrame &Stack, RESULT_DECL)
{
    P_GET_FLOAT(Alpha);
    P_GET_ROTATOR(A);
    P_GET_ROTATOR(B);
    P_FINISH;
    *(FRotator *)Result = InterpolateRotator(Alpha, A, B);
}

// AActor::execSetPhysics
void AActor::execSetPhysics(FFrame &Stack, RESULT_DECL)
{
    P_GET_BYTE(NewPhysics);
    P_GET_UBOOL(bExtra);
    P_FINISH;
    SetPhysics(NewPhysics, 0, FVector(0.0f, 0.0f, 1.0f), bExtra);
}

// AActor::execTweenAnim
void AActor::execTweenAnim(FFrame &Stack, RESULT_DECL)
{
    P_GET_NAME(Sequence);
    P_GET_FLOAT(Time);
    P_GET_INT(Channel);
    P_FINISH;
    PlayAnim(Channel, Sequence, 0.0f, Time, 0, 0, 0, 0);
}

// AActor::execPlayAnim
void AActor::execPlayAnim(FFrame &Stack, RESULT_DECL)
{
    P_GET_NAME(Sequence);
    P_GET_FLOAT_OPTX(Rate, 1.0f);
    P_GET_FLOAT(TweenTime);
    P_GET_INT(Channel);
    P_GET_INT(Param5);
    P_GET_INT(Param6);
    P_FINISH;
    PlayAnim(Channel, Sequence, Rate, TweenTime, 0, Param5, Param6, 0);
}

// AActor::execLoopAnim
void AActor::execLoopAnim(FFrame &Stack, RESULT_DECL)
{
    P_GET_NAME(Sequence);
    P_GET_FLOAT_OPTX(Rate, 1.0f);
    P_GET_FLOAT(TweenTime);
    P_GET_INT(Channel);
    P_GET_INT(Param5);
    P_GET_INT(Param6);
    P_FINISH;
    PlayAnim(Channel, Sequence, Rate, TweenTime, 1, Param5, Param6, 0);
}

// APlayerController::execCopyToClipboard
void APlayerController::execCopyToClipboard(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(Text);
    P_FINISH;
    appClipboardCopy(*Text);
}

// UInteraction::execConsoleCommand
void UInteraction::execConsoleCommand(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(S);
    P_FINISH;
    *(DWORD *)Result = ConsoleCommand(S);
}

// UCommandlet::execMain
void UCommandlet::execMain(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(Parms);
    P_FINISH;
    *(INT *)Result = Main(*Parms);
}

// AActor::execConsoleCommand
void AActor::execConsoleCommand(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(Command);
    P_FINISH;
    FStringOutputDevice StrOut;
    GetLevel()->Engine->Exec(*Command, StrOut);
    *(FString *)Result = *StrOut;
}
