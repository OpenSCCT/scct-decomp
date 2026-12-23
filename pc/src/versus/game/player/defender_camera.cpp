// defender_camera.cpp -- turns the mercenary's camera
#define VERSUS_COORDS_SUBTRACT_POINT_CALLED   // retail calls the copy out of line
#include "splayer_geometry.h"

extern "C" int __cdecl abs(int);
#pragma intrinsic(abs)

// The level, as far as this native reads it.
class ALevelInfo : public AActor {
public:
    BYTE  unk_2fc[0x3b0 - sizeof(AActor)];
    FLOAT TimeSeconds;
};

// The quick turn of the camera. Names invented.
enum { TURN_None, TURN_Pushed, TURN_Released, TURN_Turning };

// The turn with each angle between -0x8000 and 0x7fff. Name invented.
__declspec(noinline) FRotator ASPlayerController::SignedTurn(FRotator Turn)
{
    FRotator Signed;
    Signed.Pitch = Turn.Pitch & 0xffff;
    if (Signed.Pitch > 0x7fff) {
        Signed.Pitch -= 0x10000;
    }
    Signed.Roll = Turn.Roll & 0xffff;
    if (Signed.Roll > 0x7fff) {
        Signed.Roll -= 0x10000;
    }
    Signed.Yaw = Turn.Yaw & 0xffff;
    if (Signed.Yaw > 0x7fff) {
        Signed.Yaw -= 0x10000;
    }
    return Signed;
}

// SBase.SPlayerController.NativeRotationCameraDefenseur
void ASPlayerController::execNativeRotationCameraDefenseur(FFrame &Stack, RESULT_DECL)
{
    P_GET_FLOAT(DeltaTime);
    P_FINISH;

    if (FRStep == TURN_None) {
        if (aStrafe > 4000.0f) {
            FRDir = 0;
            FRStep = TURN_Pushed;
            FRStepTime = Level->TimeSeconds;
        } else if (aStrafe < -4000.0f) {
            FRDir = 1;
            FRStep = TURN_Pushed;
            FRStepTime = Level->TimeSeconds;
        }
    } else if (FRStep == TURN_Pushed) {
        if (FRDir == 0) {
            if (aStrafe < -500.0f) {
                FRStep = TURN_None;
            } else if (aStrafe < 400.0f) {
                FRStep = TURN_Released;
            }
        } else {
            if (aStrafe > 500.0f) {
                FRStep = TURN_None;
            } else if (aStrafe > -400.0f) {
                FRStep = TURN_Released;
            }
        }
    } else if (FRStep == TURN_Released) {
        if (bQuickTurn && Level->TimeSeconds - FRStepTime < fFastTurnBackDoubleTapSpeed) {
            if (FRDir == 0) {
                if (aStrafe > 4000.0f) {
                    FRTarget = MyDesiredRotation;
                    FRTarget.Yaw += 0x7ff8;
                    FRStep = TURN_Turning;
                    FRSide = 1;
                    FRTarget = SignedTurn(FRTarget);
                }
            } else {
                if (aStrafe < -4000.0f) {
                    FRTarget = MyDesiredRotation;
                    FRTarget.Yaw -= 0x7ff8;
                    FRStep = TURN_Turning;
                    FRSide = -1;
                    FRTarget = SignedTurn(FRTarget);
                }
            }
        } else {
            FRStep = TURN_None;
        }
    } else {
        if (FRDir == 0) {
            if (aStrafe < -4000.0f) {
                FRStep = TURN_None;
            }
        } else {
            if (aStrafe > 4000.0f) {
                FRStep = TURN_None;
            }
        }
    }

    if (bElbowBackward) {
        fTurnValue = 0.0f;
        fLookUpValue = 0.0f;
        bSnappedToTarget = 0;
    }

    FRotator View, Left, ToTarget;
    View = SignedTurn(Rotation);
    MyDesiredRotation = SignedTurn(MyDesiredRotation);
    Left = SignedTurn(MyDesiredRotation - View);

    if (!bBinocularVision && abs((INT)aForward) > 4100 && AutoCenterView) {
        if (abs(MyDesiredRotation.Pitch) > 4000) {
            bCenteringView = 1;
        }
    } else if (abs((INT)aForward) <= 4100) {
        bCenteringView = 0;
    }
    if (fNormePadCamSmoothee > 0.1) {
        bCenteringView = 0;
    }

    FLOAT PitchLeft, PitchMove;
    if (bCenteringView) {
        FLOAT Center = -View.Pitch * DeltaTime * 1.25;
        MyDesiredRotation.Pitch = (INT)(MyDesiredRotation.Pitch + Center);
        Left.Pitch = (INT)(Left.Pitch + Center);
        PitchLeft = Left.Pitch;
        PitchMove = PitchLeft * DeltaTime * 5.0;
    } else {
        if (bSnappedToTarget) {
            MyDesiredRotation.Pitch = (INT)(MyDesiredRotation.Pitch
                                            + DeltaTime * fSnapAngleY * 50.0f);
        }
        FLOAT Look = fPadAcceleration * fLookUpValue * DeltaTime * 20.0f * 0.5;
        INT Pitch = MyDesiredRotation.Pitch;
        FLOAT Damping;
        if (abs(Pitch) > 6000) {
            Damping = 1 - (abs(Pitch) - 6000) / 7000;
        } else {
            Damping = 1.0f;
        }
        if ((Pitch > 0 && fLookUpValue < 0.0f) || (Pitch < 0 && fLookUpValue > 0.0f)) {
            Damping = 1.0f;
        }
        MyDesiredRotation.Pitch = (INT)(Pitch + Damping * Look);
        Left = SignedTurn(MyDesiredRotation - View);
        PitchLeft = Left.Pitch;
        PitchMove = PitchLeft * fDefReticlePitchSpringFactor * DeltaTime;
    }
    if (Left.Pitch > 0) {
        if (PitchMove > PitchLeft) {
            PitchMove = PitchLeft;
        }
    } else {
        if (PitchMove < PitchLeft) {
            PitchMove = PitchLeft;
        }
    }
    View.Pitch = (INT)(View.Pitch + PitchMove);

    if (bIsCharging || bSnappedToTarget) {
        MyDesiredRotation.Yaw = (INT)(MyDesiredRotation.Yaw + DeltaTime * fSnapAngleX * 50.0f);
    }
    FLOAT YawTurn;
    if (FRStep == TURN_Turning) {
        FRTimeElapsed += DeltaTime;
        ToTarget = SignedTurn(MyDesiredRotation - FRTarget);
        FLOAT Ramp = FRTimeElapsed * (1.0f / fTimeToFullFastTurnBack);
        if (Ramp < 0.0f) {
            Ramp = 0.0f;
        } else if (Ramp > 1.0f) {
            Ramp = 1.0f;
        }
        YawTurn = FRSide * fMaxFastTurnBackSpeed * Ramp * DeltaTime;
        if (abs(ToTarget.Yaw) <= abs((INT)YawTurn)) {
            YawTurn = -ToTarget.Yaw;
            FRStep = TURN_None;
            iDontUpdatePadInput = 0;
        }
    } else {
        YawTurn = fPadAcceleration * fTurnValue * DeltaTime * 16.0f;
    }
    MyDesiredRotation.Yaw = (INT)(MyDesiredRotation.Yaw + YawTurn);

    Left = SignedTurn(MyDesiredRotation - View);
    FLOAT YawMove;
    if (FRStep == TURN_Turning) {
        YawMove = Left.Yaw / fFastTurnBackSpringFactor * DeltaTime;
    } else {
        YawMove = Left.Yaw * fDefReticleYawSpringFactor * DeltaTime;
        if (abs((INT)fTurnValue) > 850 && YawTurn * YawMove > 0.0f) {
            if (YawMove < 0.0f) {
                if (YawMove < YawTurn) {
                    YawMove = YawTurn;
                }
            } else {
                if (YawMove > YawTurn) {
                    YawMove = YawTurn;
                }
            }
        }
    }
    View.Yaw = (INT)(View.Yaw + YawMove);
    MyDesiredRotation.Roll = 0;
    LocalMyDesiredRotation.Roll = 0;
    View.Roll = 0;
    *(FRotator *)Result = View;
}

// Scaffolding for the link, not part of the unit.
typedef void (ASPlayerController::*PlayerNative)(FFrame &Stack, RESULT_DECL);
void EscapeNative(PlayerNative);
void Driver_defender_camera()
{
    EscapeNative(&ASPlayerController::execNativeRotationCameraDefenseur);
}
