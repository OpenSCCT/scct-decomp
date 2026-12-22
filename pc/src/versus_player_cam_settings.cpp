// versus_player_cam_settings.cpp -- ASPlayerCam::execInitCameraSettings
#include "versus_sbase_actor_layout.h"

enum { ECM_MAX = 35 };

extern "C" void *__cdecl memset(void *Dest, int Value, unsigned int Count);
#pragma intrinsic(memset)

extern UBOOL CameraLoaded[ECM_MAX];
extern UBOOL CameraLoading[ECM_MAX];

// ASPlayerCam::execInitCameraSettings: loads the parameters of every camera mode
void ASPlayerCam::execInitCameraSettings(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    memset(CameraLoaded, 0, sizeof(CameraLoaded));
    memset(CameraLoading, 0, sizeof(CameraLoading));
    for (INT Mode = 0; Mode < ECM_MAX; Mode++)
        LoadCameraParameters(Mode);
}
