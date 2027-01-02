// open_window.cpp -- UWindowsViewport::OpenWindow: the window that a player looks into
#include "driver_client.h"
#include "../core/app_exit.h"
#include "../core/app_memory.h"
#include "../core/align.h"
#include "../core/compiled_out_check.h"
#include "../core/app_text.h"
#include "../render/render_device.h"
#include "../window/window_resources.h"

extern "C" __declspec(dllimport) int __stdcall MessageBoxW(HWND Window, const TCHAR *Text, const TCHAR *Caption,
                                                            UINT Type);

// UWindowsViewport::OpenWindow (0x3c6ce0): opens the window of the size and at the place asked for, inside the window
// that the command line or the caller names, or sets up drawing to memory without one
void UWindowsViewport::OpenWindow(DWORD InParentWindow, UBOOL bTemporary, INT NewX, INT NewY, INT OpenX, INT OpenY)
{
    HDC DesktopDC = GetDC(GetDesktopWindow());
    if (GetDeviceCaps(DesktopDC, BITSPIXEL) != 32) {
        MessageBoxW(0, Localize(L"MessageWindow", L"DirectXNo32BitDesktop", L"Localization\\PreGame_PC", 0, 0, 1),
                    L"Tom Clancy's Splinter Cell Chaos Theory", 0);
        appRequestExit(1);
    }

    UBOOL bNewWindow = 0;
    UBOOL bActivate = 0;
    UWindowsClient *Client = GetClient();
    if (NewX != -1)
        NewX = Align(NewX, 2);
    Client->StartupFullscreen = 1;
    if (GIsEditor)
        Client->StartupFullscreen = 0;
    if (!InParentWindow)
        Parse(appCmdLine(), L"HWND=", InParentWindow);

    if (bTemporary) {
        BlitFlags = BLIT_Temporary;
        ColorBytes = 2;
        SizeX = NewX;
        SizeY = NewY;
        ScreenPointer = (BYTE *)GMalloc->Malloc(NewX * NewY * 2, L"TemporaryViewportData");
        Window->hWnd = 0;
    } else {
        FRect Area(100, 100, 100 + (NewX != -1 ? NewX : Client->WindowedViewportX),
                   100 + (NewY != -1 ? NewY : Client->WindowedViewportY));
        DWORD Style;
        if (InParentWindow && (Actor->ShowFlags & SHOW_ChildWindow)) {
            Style = WS_VISIBLE | WS_CHILD | WS_CLIPSIBLINGS;
            AdjustWindowRect((RECT *)&Area, Style, 0);
        } else {
            Style = WS_CAPTION | WS_SYSMENU | WS_THICKFRAME;
            AdjustWindowRect((RECT *)&Area, Style, 0);
        }
        if (OpenX == -1)
            OpenX = CW_USEDEFAULT;
        if (OpenY == -1)
            OpenY = CW_USEDEFAULT;
        INT Width = Area.Max.X - Area.Min.X;
        INT Height = Area.Max.Y - Area.Min.Y;
        if (!Window->hWnd) {
            ParentWindow = (HWND)InParentWindow;
            Window->PerformCreateWindowEx(WS_EX_APPWINDOW, L"", Style, OpenX, OpenY, Width, Height,
                                          (HWND)InParentWindow, 0, hInstance);
            if (ParentWindow && (Actor->ShowFlags & SHOW_ChildWindow))
                SetWindowLongX(Window->hWnd, GWL_STYLE, WS_POPUP | WS_VISIBLE);
            bNewWindow = 1;
            bActivate = 1;
        } else {
            SetWindowPos(Window->hWnd, 0, OpenX, OpenY, Width, Height, SWP_NOACTIVATE);
        }
        ShowWindow(Window->hWnd, Client->StartupFullscreen ? SW_HIDE : SW_SHOW);
        if (bNewWindow)
            UpdateWindow(Window->hWnd);
    }

    if (!RenDev && appStrcmp(GetName(), L"VisibiltyViewport") == 0)
        TryRenderDevice(L"Editor.VisibilityRenderDevice", NewX, NewY, 0);
    if (!RenDev && (BlitFlags & BLIT_Temporary))
        TryRenderDevice(L"D3DDrv.D3DRenderDevice", NewX, NewY, 0);
    if (!RenDev && !GIsEditor && !ParseParam(appCmdLine(), L"nohard"))
        TryRenderDevice(L"ini:Engine.Engine.GameRenderDevice", NewX, NewY, Client->StartupFullscreen);
    if (!RenDev && !GIsEditor && GetClient()->StartupFullscreen)
        TryRenderDevice(L"ini:Engine.Engine.WindowedRenderDevice", NewX, NewY, 1);
    if (!RenDev && !GIsEditor && GetClient()->StartupFullscreen)
        TryRenderDevice(L"ini:Engine.Engine.WindowedRenderDevice", 640, 480, 1);
    if (!RenDev)
        TryRenderDevice(L"ini:Engine.Engine.WindowedRenderDevice", NewX, NewY, 0);

    DWORD CooperativeFlags;
    if (BlitFlags & BLIT_Fullscreen)
        CooperativeFlags = INPUT_EXCLUSIVE | INPUT_FOREGROUND;
    else
        CooperativeFlags = INPUT_NONEXCLUSIVE | INPUT_FOREGROUND;
    if (GMouseDevice) {
        GMouseDevice->Unacquire();
        HRESULT Result = GMouseDevice->SetCooperativeLevel(Window->hWnd, CooperativeFlags);
        if (FAILED(Result))
            DirectInputError(L"Couldn't set cooperative level", Result, 1);
        GMouseDevice->Acquire();
    }
    if (GKeyboardDevice) {
        DWORD KeyboardFlags = INPUT_NONEXCLUSIVE | INPUT_FOREGROUND;
        if (BlitFlags & BLIT_Fullscreen)
            KeyboardFlags |= INPUT_NO_WINDOWS_KEY;
        GKeyboardDevice->Unacquire();
        HRESULT Result = GKeyboardDevice->SetCooperativeLevel(Window->hWnd, KeyboardFlags);
        if (FAILED(Result))
            DirectInputError(L"Couldn't set cooperative level", Result, 1);
        GKeyboardDevice->Acquire();
    }
    StartJoysticks(CooperativeFlags);
    GetClient()->JoystickMgr->Acquire();
    RenDev->SetGamma(this, 0, 0);
    UpdateWindowFrame();
    if (bActivate)
        SetActiveWindow(Window->hWnd);
}
