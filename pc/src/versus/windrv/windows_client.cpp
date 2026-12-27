// windows_client.cpp -- UWindowsClient, the Windows driver's client
#include "viewport.h"
#include "../actor/controller.h"

#define SPI_SETSCREENSAVEACTIVE 0x0011
#define SPI_SETSTICKYKEYS 0x003b

// UWindowsClient::Destroy: restores the system settings Init changed and frees DirectInput and
// the hot keys.
void UWindowsClient::Destroy()
{
    SystemParametersInfoW(SPI_SETSTICKYKEYS, sizeof(StickyKeys), &StickyKeys, 0);
    SystemParametersInfoW(SPI_SETSCREENSAVEACTIVE, ScreenSaverActive, 0, 0);
    SetCapture(0);
    ClipCursor(0);
    UWindowsViewport::DirectInput->Release();
    UWindowsViewport::DirectInput = 0;
    GlobalDeleteAtom(HotKeyAltEsc);
    GlobalDeleteAtom(HotKeyAltTab);
    GlobalDeleteAtom(HotKeyCtrlEsc);
    GlobalDeleteAtom(HotKeyCtrlTab);
    GClient = 0;
    UObject::Destroy();
}

// UWindowsClient::NotifyDestroy: when the preferences window closes, the first viewport goes
// back to the full screen it left to show that window.
void UWindowsClient::NotifyDestroy(void *Source)
{
    if (Source == ConfigProperties) {
        ConfigProperties = 0;
        if (ConfigReturnFullscreen && Viewports.Num())
            Viewports(0)->Exec(L"ToggleFullscreen", *GLog);
    }
}

// UWindowsClient::ShowViewportWindows: shows or hides the viewports that have all of ShowFlags.
void UWindowsClient::ShowViewportWindows(DWORD ShowFlags, INT DoShow)
{
    for (INT i = 0; i < Viewports.Num(); i++) {
        UWindowsViewport *Viewport = Viewports(i);
        if ((((APlayerController *)Viewport->Actor)->ShowFlags & ShowFlags) == ShowFlags)
            Viewport->Window->Show(DoShow);
    }
}

// UWindowsClient::EnableViewportWindows: enables or disables the viewports that have all of
// ShowFlags.
void UWindowsClient::EnableViewportWindows(DWORD ShowFlags, INT DoEnable)
{
    for (INT i = 0; i < Viewports.Num(); i++) {
        UWindowsViewport *Viewport = Viewports(i);
        if ((((APlayerController *)Viewport->Actor)->ShowFlags & ShowFlags) == ShowFlags)
            EnableWindow(Viewport->Window->hWnd, DoEnable);
    }
}

// UWindowsClient::MakeCurrent: makes one viewport the current one and redraws both frames.
void UWindowsClient::MakeCurrent(UViewport *Viewport)
{
    for (INT i = 0; i < Viewports.Num(); i++) {
        UViewport *OldViewport = Viewports(i);
        if (OldViewport->bCurrent && OldViewport != Viewport) {
            OldViewport->bCurrent = 0;
            OldViewport->UpdateWindowFrame();
        }
    }
    if (Viewport) {
        CurrentViewport = Viewport;
        Viewport->bCurrent = 1;
        Viewport->UpdateWindowFrame();
    }
}

// UWindowsClient::GetCurrentViewport
UViewport *UWindowsClient::GetCurrentViewport()
{
    return CurrentViewport;
}
