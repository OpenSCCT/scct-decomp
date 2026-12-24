// player_cam_methods.cpp -- AEPlayerCam: the camera behind the player
#include "../../core/app_memory.h"
#include "../../level/level.h"
#include "../../script/script_frame.h"
#include "../../actor/controllers.h"
#include "../../actor/level_infos.h"
#include "../../actor/pawns.h"
#include "../../math/core_math.h"
#include "../mission/echelon_level_info.h"
#include "../pawn/echelon_pawn.h"
#include "../player/echelon_player_controller.h"
#include "player_cam.h"

// Which kinds of camera have their settings, and which are being loaded. The names are invented.
extern UBOOL GCamModeLoaded[34];   // 0x1122f1d8
extern UBOOL GCamModeLoading[34];  // 0x1122f150

// AEPlayerCam::execSetMode: script native. Changes the kind of camera.
void AEPlayerCam::execSetMode(FFrame &Stack, void *const Result)
{
    P_GET_BYTE(Mode);
    P_FINISH;

    SetMode((ECamMode)Mode);
}

// AEPlayerCam::execUpdateView: script native. Turns the view.
void AEPlayerCam::execUpdateView(FFrame &Stack, void *const Result)
{
    P_GET_ROTATOR(Rot);
    P_GET_UBOOL(relative);
    P_FINISH;

    UpdateView(Rot, relative);
}

// AEPlayerCam::execFollowingRotation: script native. Turns the camera after the actor that it
// follows.
void AEPlayerCam::execFollowingRotation(FFrame &Stack, void *const Result)
{
    P_GET_OBJECT(AActor, ViewActor);
    P_FINISH;

    if ((!Level->Pauser || ((AEchelonLevelInfo *)Level)->stepOneFrame) && !m_freeCam && !m_fixeCam && m_EPC) {
        AActor *Sam = m_EPC->EPawn;
        if (Sam == ViewActor && Sam->Mesh && Sam->MeshInstance) {
            m_sam = (AEPawn *)Sam;
            UpdateRotationForSam();
            m_rotatedSam = 1;
        } else {
            UpdateRotationForOther(ViewActor);
            m_rotatedSam = 0;
        }
    }
}

// AEPlayerCam::Shake: shakes the view and the controller. The C++ block of the script class declares it.
void AEPlayerCam::Shake(INT strenght, INT speed, INT fadeOut, UBOOL noRumble)
{
    if (!Level)
        return;
    if (!noRumble)
        ((APlayerController *)Owner)->eventRumbleShake(0.3f, 0.75f, 0.0f);
    m_shakeRoll = strenght;
    m_shakeTargetRoll = strenght;
    m_shakeSpeed = speed;
    m_shakeFadeOut = fadeOut;
}

// AEPlayerCam::execShake: script native. Shakes the view and the controller.
void AEPlayerCam::execShake(FFrame &Stack, void *const Result)
{
    P_GET_INT(strenght);
    P_GET_INT(speed);
    P_GET_INT(FadeOut);
    P_GET_UBOOL(noRumble);
    P_FINISH;

    Shake(strenght, speed, FadeOut, noRumble);
}

// AEPlayerCam::execInitCameraSettings: script native. Loads the settings of all kinds of camera.
void AEPlayerCam::execInitCameraSettings(FFrame &Stack, void *const Result)
{
    P_FINISH;

    appMemset(GCamModeLoaded, 0, sizeof(GCamModeLoaded));
    appMemset(GCamModeLoading, 0, sizeof(GCamModeLoading));
    for (INT Mode = 0; Mode < 34; Mode++)
        LoadCamMode((ECamMode)Mode);
}

// AEPlayerCam::UpdateRotationForOther: turns the player's view by hand while the camera follows another actor.
// The C++ block of the script class declares it.
void AEPlayerCam::UpdateRotationForOther(AActor *Actor)
{
    FRotator View = m_EPC->Rotation;
    View.Yaw += m_EPC->aTurn * m_yawSpeed * ((AEchelonLevelInfo *)Level)->m_dT;
    View.Pitch -= m_EPC->aLookUp * m_pitchSpeed * ((AEchelonLevelInfo *)Level)->m_dT;
    View.Pitch &= 65535;
    if (View.Pitch > 32767)
        View.Pitch -= 65536;
    View.Pitch = Max(m_minPitch, View.Pitch);
    View.Pitch = Min(m_maxPitch, View.Pitch);
    View.Roll = 0;
    FCheckResult Hit(1.0f);
    XLevel->MoveActor(m_EPC, FVector(0, 0, 0), View, Hit);
}

// NormalizeAngle: the same angle between -32768 and 32767. The name is invented.
static inline INT NormalizeAngle(INT Angle)
{
    Angle &= 65535;
    if (Angle > 32767)
        Angle -= 65536;
    return Angle;
}

// AEPlayerCam::execFollowingCalcView: script native. The view of the player: free, fixed or behind an actor.
void AEPlayerCam::execFollowingCalcView(FFrame &Stack, void *const Result)
{
    P_GET_OBJECT(AActor, ViewActor);
    P_GET_VECTOR_REF(CameraLocation);
    P_GET_ROTATOR_REF(CameraRotation);
    P_FINISH;

    if (m_EPC) {
        UBOOL bSam = m_EPC->EPawn == ViewActor;
        UBOOL bPaused = Level->Pauser && !((AEchelonLevelInfo *)Level)->stepOneFrame;
        if (!m_fixeCam) {
            if (m_freeCam) {
                FRotator View = m_EPC->Rotation;
                INT Pitch = m_EPC->aLookUp * ((AEchelonLevelInfo *)Level)->m_dT * -20000.0f;
                INT Yaw = m_EPC->aTurn * ((AEchelonLevelInfo *)Level)->m_dT * 20000.0f;
                View.Yaw += Yaw;
                View.Pitch += Pitch;
                View.Yaw = NormalizeAngle(View.Yaw);
                View.Pitch = NormalizeAngle(View.Pitch);
                if (View.Pitch > 15000)
                    View.Pitch = 15000;
                else if (View.Pitch < -15000)
                    View.Pitch = -15000;
                m_EPC->SetRotation(View);
                m_EPC->SetLocation(m_EPC->ToWorld(
                    FVector(m_EPC->aForward, m_EPC->aStrafe, 0) * (((AEchelonLevelInfo *)Level)->m_dT * 600.0f)));
            } else if (!bSam) {
                m_sam = 0;
                UpdateLocationForOther(ViewActor);
            } else if (!bPaused || !m_sam || m_rotatedSam) {
                if (m_EPC->EPawn->Mesh && m_EPC->EPawn->MeshInstance) {
                    m_sam = m_EPC->EPawn;
                    UpdateLocationForSam();
                    m_rotatedSam = 0;
                }
            }
        }
        *CameraLocation = m_EPC->Location;
        *CameraRotation = m_EPC->Rotation;
    }
}
