// player_controller_view_natives.cpp -- script native APlayerController::execSetViewTarget.

#include "../script/script_frame_partial.h"
#include "pawn.h"
#include "../object/class_partial.h"
#include "../engine/player.h"

// APlayerController::execSetViewTarget
void APlayerController::execSetViewTarget(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(AActor, NewViewTarget);
    P_FINISH;
    if (NewViewTarget)
        ViewTarget = NewViewTarget;
    else if (Pawn && !(Pawn->unk_28 & 4))
        ViewTarget = Pawn;
    else
        ViewTarget = this;
}

// APlayerController::execResetKeyboard
void APlayerController::execResetKeyboard(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    UViewport *Viewport = Cast<UViewport>(Player);
    if (Viewport && Viewport->unk_5c)
        ResetConfig(Viewport->unk_5c->GetClass(), L"", 1);
}
