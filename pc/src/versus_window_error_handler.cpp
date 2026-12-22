// versus_window_error_handler.cpp -- what the program does after a critical error
#define WINDOW_ERROR_HANDLER
#include "versus_window_controls.h"

struct HINSTANCE__;
extern int (__stdcall *pMessageBox)(void *Owner, const TCHAR *Text, const TCHAR *Caption,
    UINT Type);

class UObject {
public:
    static void StaticShutdownAfterError();
};
class FConfigCache;
class FOutputDevice;

extern UBOOL unk_10c96908;              // cleared with GIsRunning; not identified
extern UBOOL GIsRunning;
extern UBOOL GIsCriticalError;
extern UBOOL GIsClient;
extern UBOOL GIsStarted;
extern FConfigCache *GConfig;
extern FOutputDevice *GLogHook;
extern struct HINSTANCE__ *hInstanceWindow;
extern TCHAR GErrorHist[4096];

static const INT NAME_FriendlyError = 0x249;
static const UINT MB_ICONERROR_TASKMODAL = 0x2010;

// The class is not named in the program: an output device that keeps the error text.
class FOutputDeviceWindowsError {
public:
    virtual void Serialize(const TCHAR *Text, INT Event);
    virtual void HandleError();

    INT ErrorPos;
    INT ErrorType;
};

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
