// player_controller_view_natives.cpp -- script native APlayerController::execSetViewTarget.

#include "../script/script_frame.h"
#include "controllers.h"
#include "pawns.h"
#include "../object/class.h"
#include "../engine/viewport.h"
#include "../input/input.h"

// APlayerController::execSetViewTarget
void APlayerController::execSetViewTarget(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(AActor, NewViewTarget);
    P_FINISH;
    if (NewViewTarget)
        ViewTarget = NewViewTarget;
    else if (Pawn && !Pawn->bDeleteMe)
        ViewTarget = Pawn;
    else
        ViewTarget = this;
}

// APlayerController::execResetKeyboard
void APlayerController::execResetKeyboard(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    UViewport *Viewport = Cast<UViewport>(Player);
    if (Viewport && Viewport->Input)
        ResetConfig(Viewport->Input->GetClass(), L"", 1);
}
