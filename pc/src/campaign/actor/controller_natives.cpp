// controller_natives.cpp -- script native AController::execStopWaiting.

#include "../script/script_frame_partial.h"
#include "pawn.h"
#include "level_info.h"

// AController::execStopWaiting
void AController::execStopWaiting(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    if (StateFrame->LatentAction == EPOLL_Sleep)
        LatentFloat = -1.0f;
}

// AController::execAddController
void AController::execAddController(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    NextController = Level->ControllerList;
    Level->ControllerList = this;
}

// AController::execRemoveController
void AController::execRemoveController(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    AController *Next = Level->ControllerList;
    if (Next == this)
        Level->ControllerList = Next->NextController;
    else
    {
        while (Next)
        {
            if (Next->NextController == this)
            {
                Next->NextController = NextController;
                break;
            }
            Next = Next->NextController;
        }
    }
}

// AController::execWaitForLanding
void AController::execWaitForLanding(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    LatentFloat = 4.0f;
    if (Pawn && Pawn->unk_4c == 2)
        StateFrame->LatentAction = EPOLL_528;
}

// AController::execClearPaths
void AController::execClearPaths(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    if (Pawn)
        Pawn->ClearPaths();
}

// AController::execFinishRotation
void AController::execFinishRotation(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    StateFrame->LatentAction = EPOLL_509;
}

// AController::execCanSee
void AController::execCanSee(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(APawn, Other);
    P_FINISH;
    *(DWORD *)Result = CanSee(Other, 0);
}
