// versus_windows_viewport.cpp -- UWindowsViewport, the Windows driver's viewport
#include "versus_windows_viewport.h"

#define BLIT_Fullscreen 0x0001
#define BLIT_Temporary 0x0002

// UWindowsViewport::Destroy: frees the input devices, the temporary picture and the window.
void UWindowsViewport::Destroy()
{
    UViewport::Destroy();
    if (Mouse) {
        Mouse->Release();
        Mouse = 0;
    }
    if (Joystick) {
        Joystick->Release();
        Joystick = 0;
    }
    if (BlitFlags & BLIT_Temporary)
        GMalloc->Free(ScreenPointer);
    Window->MaybeDestroy();
    delete Window;
    Window = 0;
}

// UWindowsViewport::ShutdownAfterError: closes the window at once.
void UWindowsViewport::ShutdownAfterError()
{
    if (Window->hWnd)
        DestroyWindow(Window->hWnd);
}

// UWindowsViewport::Repaint: has the engine draw this viewport.
void UWindowsViewport::Repaint(UBOOL bBlit)
{
    GetOuterUClient()->Engine->Draw(this, bBlit, 0, 0);
}

// UWindowsViewport::IsFullscreen
UBOOL UWindowsViewport::IsFullscreen()
{
    return BlitFlags & BLIT_Fullscreen;
}

// UWindowsViewport::GetWindow
HWND UWindowsViewport::GetWindow()
{
    return Window->hWnd;
}

// UWindowsViewport::ReadInput: polls the devices of the foreground window's viewport, then
// passes the held keys to the script.
void UWindowsViewport::ReadInput(FLOAT DeltaSeconds)
{
    if (Window->hWnd == GetForegroundWindow()) {
        if (DeltaSeconds != -1.0f)
            UpdateInput(0, DeltaSeconds);
        Input->ReadInput(DeltaSeconds, *GLog);
    }
}

// UWindowsViewport::Lock: refuses to draw while the window is gone, held or has no size.
UBOOL UWindowsViewport::Lock(BYTE *HitData, INT *HitSize)
{
    if ((Window->hWnd && !IsWindow(Window->hWnd)) || HoldCount || !SizeX || !SizeY || !RenDev)
        return 0;
    ScreenStride = SizeX;
    return UViewport::Lock(HitData, HitSize);
}
