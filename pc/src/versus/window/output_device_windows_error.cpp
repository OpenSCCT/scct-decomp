// output_device_windows_error.cpp -- what the program does after a critical error
#define WINDOW_ERROR_HANDLER
#include "controls.h"
#include "message_box.h"
#include "../core/core_globals.h"
#include "../core/config_cache.h"
#include "../core/app_instance.h"
#include "../input/input_globals.h"
#include "../classes/object_globals.h"
#include "error_device.h"
#include "../object/object.h"

struct HINSTANCE__;

class FConfigCache;
class FOutputDevice;

static const UINT MB_ICONERROR_TASKMODAL = 0x2010;

// FOutputDeviceWindowsError::HandleError: shuts the objects down and shows the error, in the
// crash dialog or, when that fails, in a message box.
void FOutputDeviceWindowsError::HandleError()
{
    try {
        unk_10c96908 = 0;
        GIsRunning = 0;
        GIsCriticalError = 1;
        GLogHook = 0;
        UObject::StaticShutdownAfterError();
        GErrorHist[ErrorType == NAME_FriendlyError ? ErrorPos : 4096 - 1] = 0;
        if (GIsClient || !GIsStarted) {
            try {
                WCrashBoxDialog Dialog(GConfig ? L"Critical Error" : L"Critical Error At Startup",
                                       GErrorHist);
                GIsCriticalError = 0;
                Dialog.VirtualSlot58(hInstanceWindow);
                GIsCriticalError = 1;
            } catch (...) {
                pMessageBox(0, GErrorHist,
                            GConfig ? L"Critical Error" : L"Critical Error At Startup",
                            MB_ICONERROR_TASKMODAL);
            }
        }
    } catch (...) {
    }
}
