// versus_splayercontroller_eax.cpp -- the player controller asks the audio subsystem about EAX
#include "versus_splayer_moves.h"

// SBase.SPlayerController.SetEAXStatus
void ASPlayerController::execSetEAXStatus(FFrame &Stack, RESULT_DECL)
{
    P_GET_UBOOL(Status);
    P_FINISH;
    if (GetLevel() && GetLevel()->Engine && GetLevel()->Engine->Audio) {
        if (Status)
            GetLevel()->Engine->Audio->Exec(L"SETEAXSTATUS TRUE", *GLog);
        else
            GetLevel()->Engine->Audio->Exec(L"SETEAXSTATUS FALSE", *GLog);
    }
}

// SBase.SPlayerController.GetEAXStatus
void ASPlayerController::execGetEAXStatus(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    if (GetLevel() && GetLevel()->Engine && GetLevel()->Engine->Audio)
        *(UBOOL *)Result = GetLevel()->Engine->Audio->Exec(L"GETEAXSTATUS", *GLog);
}

// Scaffolding for the link, not part of the unit.
typedef void (ASPlayerController::*PlayerNative)(FFrame &Stack, RESULT_DECL);
void EscapeNative(PlayerNative);
void Driver_EAX()
{
    EscapeNative(&ASPlayerController::execSetEAXStatus);
    EscapeNative(&ASPlayerController::execGetEAXStatus);
}
