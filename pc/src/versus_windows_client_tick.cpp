// versus_windows_client_tick.cpp -- UWindowsClient's per-frame update and emergency shutdown
#include "versus_windows_viewport.h"

// UWindowsClient::Tick: repaints every live viewport; the first one whose window is gone is
// deleted, which ends the pass.
void UWindowsClient::Tick()
{
    for (INT i = 0; i < Viewports.Num(); i++) {
        UWindowsViewport *Viewport = Viewports(i);
        if (!IsWindow(Viewport->Window->hWnd)) {
            delete Viewport;
            return;
        } else if ((Viewport->Actor || Viewport->unk_9c) && Viewport->SizeX && Viewport->SizeY) {
            Viewport->Repaint(Viewport->unk_9c != -1);
        }
    }
}
