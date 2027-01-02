// player_cam_modes.cpp -- AEPlayerCam: its kinds and its effects
// The names come from the C++ block of the class in the scripts.

#include "player_cam.h"

// AEPlayerCam::ResetEffects (0x3078c0) -- ends the effects that turn the view: a hit, a tilt and a shake.
void AEPlayerCam::ResetEffects()
{
    m_hitRoll = 0;
    m_tiltPitch = 0;
    m_tiltTargetPitch = 0;
    m_shakeRoll = 0;
    m_shakeTargetRoll = 0;
}

// AEPlayerCam::SetMode (0x3078f0) -- changes the kind of camera. It starts with the distance that belongs to the new kind,
// or keeps the present one when only the old kind looks for walls.
void AEPlayerCam::SetMode(ECamMode newMode)
{
    if (m_camMode != newMode) {
        if (m_camMode == 11)
            m_skipInterpole = 1;
        if (m_camParam[m_camMode].useColl && !m_camParam[newMode].useColl)
            m_prevIdealDistance = m_prevDistance;
        else
            m_prevIdealDistance = m_camParam[newMode].Distance[m_volSize];
        m_camMode = newMode;
    }
}
