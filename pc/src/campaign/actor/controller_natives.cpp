// controller_natives.cpp -- script native AController::execStopWaiting.

#include "../script/script_frame.h"
#include "controllers.h"
#include "pawns.h"
#include "level_infos.h"
#include "latent_actions.h"

// AController::execStopWaiting
void AController::execStopWaiting(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    if (GetStateFrame()->LatentAction == LATENT_Sleep)
        LatentFloat = -1.0f;
}

// AController::execAddController
void AController::execAddController(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    nextController = Level->ControllerList;
    Level->ControllerList = this;
}

// AController::execRemoveController
void AController::execRemoveController(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    AController *Next = Level->ControllerList;
    if (Next == this)
        Level->ControllerList = Next->nextController;
    else
    {
        while (Next)
        {
            if (Next->nextController == this)
            {
                Next->nextController = nextController;
                break;
            }
            Next = Next->nextController;
        }
    }
}

// AController::execWaitForLanding
void AController::execWaitForLanding(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    LatentFloat = 4.0f;
    if (Pawn && Pawn->Physics == PHYS_Falling)
        GetStateFrame()->LatentAction = LATENT_WaitForLanding;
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
    GetStateFrame()->LatentAction = LATENT_FinishRotation;
}

// AController::execCanSee
void AController::execCanSee(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(APawn, Other);
    P_FINISH;
    *(DWORD *)Result = CanSee(Other, 0);
}
