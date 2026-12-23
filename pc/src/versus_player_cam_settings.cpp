// versus_player_cam_settings.cpp -- ASPlayerCam::execInitCameraSettings
#include "versus_sbase_actor_layout.h"
#include "versus_sbase_globals.h"

enum { ECM_MAX = 35 };

extern "C" void *__cdecl memset(void *Dest, int Value, unsigned int Count);
#pragma intrinsic(memset)

// ASPlayerCam::execInitCameraSettings: loads the parameters of every camera mode
void ASPlayerCam::execInitCameraSettings(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    memset(CameraLoaded, 0, sizeof(CameraLoaded));
    memset(CameraLoading, 0, sizeof(CameraLoading));
    for (INT Mode = 0; Mode < ECM_MAX; Mode++)
        LoadCameraParameters(Mode);
}

// ASPlayerCam::execSetMode: changes the camera mode and keeps a distance for the way back
void ASPlayerCam::execSetMode(FFrame &Stack, RESULT_DECL)
{
    P_GET_BYTE(Mode);
    P_FINISH;
    if (m_camMode == Mode)
        return;
    if (m_camMode == ECM_MAX - 1)
        m_SmoothDisplacement = 1;
    if (!((m_camMode == 0 && Mode == 2) || (m_camMode == 1 && Mode == 3))) {
        if (m_camParam[m_camMode].useColl && !m_camParam[Mode].useColl)
            m_prevIdealDistance = m_prevDistance;
        else
            m_prevIdealDistance = m_camParam[Mode].Distance[m_volSize];
    }
    m_camMode = Mode;
}
