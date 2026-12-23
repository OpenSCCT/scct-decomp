// versus_player_cam_update.cpp -- ASPlayerCam::UpdateView and its native
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#include "versus_player_cam_level.h"

// FAKEMATCH: the original is FInterpConstantTo (0x532c0). This copy stands at the calls that the
// link expands.
inline FLOAT InterpConstantTo(FLOAT Current, FLOAT Target, FLOAT Speed, FLOAT DeltaTime)
{
    FLOAT Step = Speed * DeltaTime;
    return Clamp(Target - Current, -Step, Step) + Current;
}

// ASPlayerCam::UpdateView: turns the controller to Rot with the camera's hit roll, shake and tilt
// added. The hit roll fades out; a shake or tilt that has reached its target swings back to the
// other side by less.
void ASPlayerCam::UpdateView(FRotator Rot)
{
    if (m_hitRoll) {
        Rot.Roll = m_hitRoll;
        m_hitRoll = (INT)InterpConstantTo(m_hitRoll, 0, m_hitFadeOut, Level->m_dT);
    }
    if (m_shakeRoll || m_shakeTargetRoll) {
        Rot.Roll = m_shakeRoll;
        if (m_shakeRoll == m_shakeTargetRoll)
            m_shakeTargetRoll = (INT)-FInterpConstantTo(m_shakeTargetRoll, 0, m_shakeFadeOut, Level->m_dT);
        m_shakeRoll = (INT)InterpConstantTo(m_shakeRoll, m_shakeTargetRoll, m_shakeSpeed,
                                             Level->m_dT);
    }
    if (m_tiltPitch || m_tiltTargetPitch) {
        Rot.Pitch += m_tiltPitch;
        if (m_tiltPitch == m_tiltTargetPitch)
            m_tiltTargetPitch = (INT)-FInterpConstantTo(m_tiltTargetPitch, 0, m_tiltFadeOut, Level->m_dT);
        m_tiltPitch = (INT)InterpConstantTo(m_tiltPitch, m_tiltTargetPitch, m_tiltSpeed,
                                             Level->m_dT);
    }
    FCheckResult Hit(1.0f);
    GetLevel()->MoveActor(m_EPC, GMath_Zero, Rot, Hit, 0, 0, 0, 0, 0);
}

// ASPlayerCam::execUpdateView
void ASPlayerCam::execUpdateView(FFrame &Stack, RESULT_DECL)
{
    P_GET_ROTATOR(Rot);
    P_FINISH;
    UpdateView(Rot);
}

// Scaffolding for the link, not part of the unit.
Native Driver_UpdateView() { return (Native)&ASPlayerCam::execUpdateView; }
void Driver_UpdateView2(ASPlayerCam *Camera, FRotator Rot, FRotator Other)
{
    Camera->UpdateView(Rot);
    Camera->UpdateView(Other);
}
