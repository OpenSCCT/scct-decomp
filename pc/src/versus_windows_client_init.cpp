// versus_windows_client_init.cpp -- UWindowsClient's start-up
#include "versus_windows_viewport.h"

#define SPI_GETSCREENSAVEACTIVE 0x0010
#define SPI_SETSCREENSAVEACTIVE 0x0011
#define SPI_GETSTICKYKEYS 0x003a
#define SPI_SETSTICKYKEYS 0x003b
#define CS_OWNDC 0x0020
#define DIRECTINPUT_VERSION 0x0800
#define FAILED(Result) ((LONG)(Result) < 0)

extern const TCHAR WindowClassFormat[];
const TCHAR *appPackage();
INT appSprintf(TCHAR *Dest, const TCHAR *Fmt, ...);
UBOOL ParseParam(const TCHAR *Stream, const TCHAR *Param);
extern "C" LONG __stdcall DirectInput8Create(HINSTANCE Instance, DWORD Version, const FGuid &Id,
    void **Result, void *Outer);
extern const FGuid IID_IDirectInput8W;

// Reports a failed DirectInput call; only the text's construction is left in this build.
inline void DirectInputError(FString Text, LONG Result)
{
}

// UWindowsClient::Init: registers the viewport's window class, opens DirectInput, reads the
// configuration and turns the sticky keys and the screen saver off.
void UWindowsClient::Init(UEngine *InEngine)
{
    Engine = InEngine;

    TCHAR ClassName[256];
    appSprintf(ClassName, WindowClassFormat, appPackage(), L"WWindowsViewportWindow");
    WWindow::RegisterWindowClass(ClassName, CS_OWNDC);

    LONG Result = DirectInput8Create(hInstanceWindow, DIRECTINPUT_VERSION, IID_IDirectInput8W,
        (void **)&UWindowsViewport::DirectInput, 0);
    if (FAILED(Result))
        DirectInputError(L"Couldn't create input device", Result);

    PostEditChange();

    if (ParseParam(GCmdLine, L"defaultres")) {
        WindowedViewportX = FullscreenViewportX = 640;
        WindowedViewportY = FullscreenViewportY = 480;
    }

    StickyKeys.Size = sizeof(FAccessibilityFlags);
    SystemParametersInfoW(SPI_GETSTICKYKEYS, sizeof(FAccessibilityFlags), &StickyKeys, 0);
    FAccessibilityFlags Off;
    Off.Size = sizeof(FAccessibilityFlags);
    Off.Flags = 0;
    SystemParametersInfoW(SPI_SETSTICKYKEYS, sizeof(FAccessibilityFlags), &Off, 0);
    SystemParametersInfoW(SPI_GETSCREENSAVEACTIVE, 0, &ScreenSaverActive, 0);
    SystemParametersInfoW(SPI_SETSCREENSAVEACTIVE, 0, 0, 0);
}
