// versus_windows_client_shutdown.cpp -- UWindowsClient's emergency shutdown
#include "versus_windows_viewport.h"

// UWindowsClient::ShutdownAfterError: gives the mouse back, silences the audio and closes
// every viewport's window.
void UWindowsClient::ShutdownAfterError()
{
    SetCapture(0);
    ClipCursor(0);
    while (ShowCursor(1) < 0)
        ;
    if (Engine && Engine->Audio)
        Engine->Audio->ConditionalShutdownAfterError();
    for (INT i = Viewports.Num() - 1; i >= 0; i--)
        Viewports(i)->ConditionalShutdownAfterError();
}
