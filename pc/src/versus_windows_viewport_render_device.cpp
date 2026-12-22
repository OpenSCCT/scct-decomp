// versus_windows_viewport_render_device.cpp -- gives a viewport the device that draws it
#include "versus_windows_viewport.h"

extern "C" __declspec(dllimport) HWND __stdcall SetActiveWindow(HWND Window);

UObject *ConstructObject(UClass *Class, UObject *Outer, FName Name, DWORD SetFlags);

class ULevel : public UObject {
public:
    void SetLevelSetting(BYTE NewValue);
};

enum { SW_MINIMIZE = 6 };

// UWindowsViewport::TryRenderDevice: uses the engine's device or makes a new one of the class,
// at the size asked for or the configured one. Without a full-screen device in front the window
// goes to the task bar.
void UWindowsViewport::TryRenderDevice(FName PackageName, FName ClassName, INT NewX, INT NewY,
    UBOOL bFullscreen)
{
    if (RenDev && RenDev != GetOuterUClient()->Engine->RenDev) {
        RenDev->Exit(this);
        delete RenDev;
        RenDev = 0;
    }
    HWND Foreground = GetForegroundWindow();
    UBOOL bAttach = Foreground == Window->hWnd;
    UBOOL bInFront = 1;
    if (bAttach)
        AttachThreadInput(GetWindowThreadProcessId(Foreground, 0), GetCurrentThreadId(), 1);
    if (!SetForegroundWindow(Window->hWnd) && !bAttach)
        bInFront = 0;
    if (!SetActiveWindow(Window->hWnd))
        bInFront = 0;
    if (bAttach)
        AttachThreadInput(GetWindowThreadProcessId(Foreground, 0), GetCurrentThreadId(), 0);
    UClient *Client = GetOuterUClient();
    if (NewX == -1)
        NewX = (bFullscreen && bInFront) || bFullscreenOnly ? Client->FullscreenViewportX
                                                               : Client->WindowedViewportX;
    if (NewY == -1)
        NewY = (bFullscreen && bInFront) || bFullscreenOnly ? Client->FullscreenViewportY
                                                               : Client->WindowedViewportY;
    UClass *DeviceClass = StaticLoadClass(&URenderDevice::PrivateStaticClass, 0, PackageName,
        NAME_None, ClassName, 0, 0, 0);
    if (DeviceClass) {
        HoldCount++;
        if (DeviceClass == GetOuterUClient()->Engine->RenDev->Class) {
            RenDev = GetOuterUClient()->Engine->RenDev;
        } else {
            RenDev = (URenderDevice *)ConstructObject(DeviceClass, this, NAME_None, 0);
            RenDev->Init();
        }
        bFullscreenOnly = 1;
        if (RenDev->SetRes(this, NewX, NewY, bFullscreenOnly && bInFront, 0, 1)) {
            if (GIsRunning)
                Actor->XLevel->SetLevelSetting(RenDev->unk_48 ? 2 : RenDev->unk_44 != 0);
        } else {
            if (RenDev != GetOuterUClient()->Engine->RenDev)
                delete RenDev;
            RenDev = 0;
        }
        if (bFullscreenOnly) {
            if (GetForegroundWindow() != Window->hWnd)
                bInFront = 0;
            if (GetActiveWindow() != Window->hWnd || !bInFront) {
                SetMouseCapture(0, 0, 0);
                ShowWindow(Window->hWnd, SW_MINIMIZE);
            }
        }
        HoldCount--;
    }
}
