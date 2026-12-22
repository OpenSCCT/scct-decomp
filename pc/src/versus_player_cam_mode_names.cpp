// versus_player_cam_mode_names.cpp -- ASPlayerCam::GetCamModeStringFromEnum and its native
#include "versus_sbase_actor_layout.h"

enum ECamMode {
    ECM_Walking,
    ECM_WalkingCr,
    ECM_Running,
    ECM_RunningCr,
    ECM_SecondPerson,
    ECM_SecondPersonCr,
    ECM_Grab,
    ECM_GrabFP,
    ECM_Carry,
    ECM_CarryCr,
    ECM_Throw,
    ECM_ThrowCr,
    ECM_Sniping,
    ECM_HSphere,
    ECM_FSphere,
    ECM_HOH,
    ECM_HOHFU,
    ECM_HOHFP,
    ECM_BTW,
    ECM_BTWPeakLeft,
    ECM_BTWPeakRight,
    ECM_BTWLeftFP,
    ECM_BTWRightFP,
    ECM_Rapel,
    ECM_RapelFP,
    ECM_DoorPeekRight,
    ECM_DoorPeekLeft,
    ECM_SplitJump,
    ECM_SplitJumpFP,
    ECM_FirstPerson,
    ECM_OnLedge,
    ECM_HOHFPHanged,
    ECM_OnLadder,
    ECM_NoTargetCol,
    ECM_SmoothTransitionCentered
};

extern const TCHAR EmptyText[];     // L""; its own copy in the retail data

// ASPlayerCam::GetCamModeStringFromEnum: the name of a camera mode
FString ASPlayerCam::GetCamModeStringFromEnum(INT Mode)
{
    if (Mode == ECM_Walking)
        return FString(L"ECM_Walking");
    if (Mode == ECM_WalkingCr)
        return FString(L"ECM_WalkingCr");
    if (Mode == ECM_Running)
        return FString(L"ECM_Running");
    if (Mode == ECM_RunningCr)
        return FString(L"ECM_RunningCr");
    if (Mode == ECM_SecondPerson)
        return FString(L"ECM_SecondPerson");
    if (Mode == ECM_SecondPersonCr)
        return FString(L"ECM_SecondPersonCr");
    if (Mode == ECM_Grab)
        return FString(L"ECM_Grab");
    if (Mode == ECM_GrabFP)
        return FString(L"ECM_GrabFP");
    if (Mode == ECM_Carry)
        return FString(L"ECM_Carry");
    if (Mode == ECM_CarryCr)
        return FString(L"ECM_CarryCr");
    if (Mode == ECM_Throw)
        return FString(L"ECM_Throw");
    if (Mode == ECM_ThrowCr)
        return FString(L"ECM_ThrowCr");
    if (Mode == ECM_Sniping)
        return FString(L"ECM_Sniping");
    if (Mode == ECM_HSphere)
        return FString(L"ECM_HSphere");
    if (Mode == ECM_FSphere)
        return FString(L"ECM_FSphere");
    if (Mode == ECM_HOH)
        return FString(L"ECM_HOH");
    if (Mode == ECM_HOHFU)
        return FString(L"ECM_HOHFU");
    if (Mode == ECM_HOHFP)
        return FString(L"ECM_HOHFP");
    if (Mode == ECM_BTW)
        return FString(L"ECM_BTW");
    if (Mode == ECM_BTWPeakLeft)
        return FString(L"ECM_BTWPeakLeft");
    if (Mode == ECM_BTWPeakRight)
        return FString(L"ECM_BTWPeakRight");
    if (Mode == ECM_BTWLeftFP)
        return FString(L"ECM_BTWLeftFP");
    if (Mode == ECM_BTWRightFP)
        return FString(L"ECM_BTWRightFP");
    if (Mode == ECM_Rapel)
        return FString(L"ECM_Rapel");
    if (Mode == ECM_RapelFP)
        return FString(L"ECM_RapelFP");
    if (Mode == ECM_DoorPeekRight)
        return FString(L"ECM_DoorPeekRight");
    if (Mode == ECM_DoorPeekLeft)
        return FString(L"ECM_DoorPeekLeft");
    if (Mode == ECM_SplitJump)
        return FString(L"ECM_SplitJump");
    if (Mode == ECM_SplitJumpFP)
        return FString(L"ECM_SplitJumpFP");
    if (Mode == ECM_FirstPerson)
        return FString(L"ECM_FirstPerson");
    if (Mode == ECM_OnLedge)
        return FString(L"ECM_OnLedge");
    if (Mode == ECM_HOHFPHanged)
        return FString(L"ECM_HOHFPHanged");
    if (Mode == ECM_OnLadder)
        return FString(L"ECM_OnLadder");
    if (Mode == ECM_NoTargetCol)
        return FString(L"ECM_NoTargetCol");
    if (Mode == ECM_SmoothTransitionCentered)
        return FString(L"ECM_SmoothTransitionCentered");
    return FString(EmptyText);
}

// ASPlayerCam::execSGetCamModeStringFromEnum
void ASPlayerCam::execSGetCamModeStringFromEnum(FFrame &Stack, RESULT_DECL)
{
    P_GET_BYTE(Mode);
    P_FINISH;
    *(FString *)Result = GetCamModeStringFromEnum(Mode);
}

// Scaffolding for the link, not part of the unit.
Native Driver_ModeNames()
{
    return (Native)&ASPlayerCam::execSGetCamModeStringFromEnum;
}
