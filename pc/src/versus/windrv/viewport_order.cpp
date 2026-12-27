// viewport_order.cpp -- viewport helpers the linker gave register arguments
#include "viewport.h"
#include "../actor/controller.h"

#define HWND_TOPMOST ((HWND)-1)
#define HWND_NOTOPMOST ((HWND)-2)
#define SWP_ORDER_ONLY 0x0053
#define IDM_ALWAYS_ON_TOP 0x8031
#define MF_CHECKED 0x0008

// UWindowsViewport::SetTopness: keeps the window above the others while its menu item is set.
void UWindowsViewport::SetTopness()
{
    HWND After = HWND_NOTOPMOST;
    if (GetMenu(Window->hWnd)
        && GetMenuState(GetMenu(Window->hWnd), IDM_ALWAYS_ON_TOP, 0) & MF_CHECKED)
        After = HWND_TOPMOST;
    SetWindowPos(Window->hWnd, After, 0, 0, 0, 0, SWP_ORDER_ONLY);
}

// UWindowsViewport::CauseInputEvent: hands one key event to the engine.
UBOOL UWindowsViewport::CauseInputEvent(INT Key, INT Action, FLOAT Delta)
{
    return GetOuterUClient()->Engine->InputEvent(this, Key, Action, Delta);
}

// UWindowsViewport::SetDisplaySize: brings the render device back to the viewport's size after
// a change of the window.
void UWindowsViewport::SetDisplaySize()
{
    UClient *Client = GetOuterUClient();
    if (RenDev && (BlitFlags & 0x90) && !bFullscreenOnly)
        RenDev->SetRes(this, Client->WindowedViewportX, Client->WindowedViewportY, 0, 0, 1);
    else if (RenDev && (BlitFlags & 0x80))
        RenDev->SetRes(this, -1, -1, bFullscreenOnly, 0, 1);
    UpdateWindowFrame();
}

// UWindowsViewport::ToggleFullscreen: changes between the window and the full screen; a call
// made while one is running does nothing.
void UWindowsViewport::ToggleFullscreen()
{
    static UBOOL Running = 0;
    if (Running)
        return;
    Running = 1;
    if (BlitFlags & 1) {
        SetDisplaySize();
        SetMouseCapture(1, 1, 0);
    } else if (!(((APlayerController *)Actor)->ShowFlags & 0x200)) {
        TryRenderDevice((EName)0xbf, (EName)0xc8, -1, -1, 1);
    }
    Running = 0;
}

// Scaffolding for the link, not part of the unit.
void Driver_ViewportOrder(UWindowsViewport **Viewports, INT *Values)
{
    Viewports[0]->SetTopness();
    Values[0] = Viewports[1]->CauseInputEvent(Values[1], Values[2], 1.0f);
    Viewports[2]->SetDisplaySize();
    Viewports[3]->ToggleFullscreen();
    Viewports[4]->SetTopness();
    Values[3] = Viewports[5]->CauseInputEvent(Values[4], Values[5], 2.0f);
    Viewports[6]->SetDisplaySize();
    Viewports[7]->ToggleFullscreen();
}
