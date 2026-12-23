// player_input.cpp -- turns the pad and the mouse into the player's axes
#define VERSUS_COORDS_SUBTRACT_POINT_CALLED   // retail calls the copy out of line
#include "splayer_geometry.h"

// The mouse travel the player holds, in the only members this native reads. Names invented.
class UPlayer : public UObject {
public:
    BYTE unk_28[0xa0 - 0x28];
    INT  MouseX;
    INT  MouseY;
};

extern "C" int __cdecl abs(int);
#pragma intrinsic(abs)

// The one event of the class that returns a number and takes nothing.

inline FLOAT ASPlayerController::eventGetSpeedMode()
{
    struct {
        FLOAT ReturnValue;
    } Parms;
    Parms.ReturnValue = 0.0f;
    ProcessEvent(FindFunctionChecked(NAME_GetSpeedMode, 0), &Parms, 0);
    return Parms.ReturnValue;
}

// SBase.SPlayerController.NativePlayerInput
void ASPlayerController::execNativePlayerInput(FFrame &Stack, RESULT_DECL)
{
    P_GET_FLOAT(DeltaTime);
    P_FINISH;
    ReadAxes(DeltaTime);
}

// Reads the axes of this frame. Name invented.
void ASPlayerController::ReadAxes(FLOAT DeltaTime)
{
    aTurn = Player->MouseX * aMouseX * 0.0015625f;
    aLookUp = Player->MouseY * aMouseY * (1.0f / 480.0f);
    FLOAT Scale = eventGetSpeedMode();
    INT Forward = BT_Up - BT_Down;
    aForward = Forward * 6000 * Scale;
    INT Sideways = BT_Right - BT_Left;
    aStrafe = Sideways * 6000 * Scale;
    fNormePadMove = (abs(Sideways) + abs(Forward)) * Scale;
    if (fNormePadMove > 1.0) {
        fNormePadMove = 1.0f;
    }
    fNormePadCam = (FLOAT)appSqrt(aTurn * aTurn + aLookUp * aLookUp) * (1.0f / 6000.0f);
    fTurnValue = aTurn * 0.75f;
    if (fTurnValue < -2000.0f) {
        fTurnValue = -2000.0f;
    } else if (fTurnValue > 2000.0f) {
        fTurnValue = 2000.0f;
    }
    fLookUpValue = aLookUp * 0.75f;
    if (fLookUpValue < -2000.0f) {
        fLookUpValue = -2000.0f;
    } else if (fLookUpValue > 2000.0f) {
        fLookUpValue = 2000.0f;
    }
    if (bInvertVerticalAxis) {
        fLookUpValue = -fLookUpValue;
    }
}

// Scaffolding for the link, not part of the unit.
typedef void (ASPlayerController::*PlayerNative)(FFrame &Stack, RESULT_DECL);
void EscapeNative(PlayerNative);
void Driver_player_input()
{
    EscapeNative(&ASPlayerController::execNativePlayerInput);
}
