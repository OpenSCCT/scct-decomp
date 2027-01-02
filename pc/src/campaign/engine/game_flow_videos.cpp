// game_flow_videos.cpp -- FGameFlow: films and pictures that fill the screen
#include "../materials/texture_object.h"
#include "game_flow_screens.h"
#include "../canvas/ucanvas.h"
#include "../core/platform_windows.h"
#include "../input/input.h"
#include "../render/canvas_batches.h"

// FGameFlow::PlayVideo: plays a film until it ends, the window can no longer draw, or the player ends it. Returns 1
// when the film ran to its end, 2 when it was stopped and 0 when it could not be opened. The name is invented.
INT FGameFlow::PlayVideo(const TCHAR *Name, UBOOL bCanSkip, BYTE Option3, INT Option4, UBOOL bCentered, BYTE bStop)
{
    UBOOL bStopped = 0;
    UBOOL bPlayed = 0;
    if (Viewport) {
        UCanvas *Canvas = Viewport->Canvas;
        Canvas->VideoClose();
        UBOOL bOldCanStop = Engine->bCanStopVideo;
        Engine->bCanStopVideo = 0;
        {
            FString FileName(Name);
            Canvas->VideoOpen(FileName, 0, bStop, Option3, 0);
        }
        if (Canvas->m_hBink) {
            bPlayed = 1;
            ClearKeys();
            Canvas->VideoPlay(0, 0, 1);
            while (Canvas->m_hBink) {
                if (!Viewport->Lock(0, 0)) {
                    bStopped = 1;
                    break;
                }
                RenDev->DrawVideo(Canvas, (INT)Canvas->m_hBink);
                Viewport->Unlock();
                Viewport->Present(0);
                if (bCanSkip && IsSkipKeyDown()) {
                    bStopped = 1;
                    break;
                }
            }
            Viewport->VirtualSlot31(0);
            Viewport->Input->ResetInput(0);
            ClearKeys();
            Canvas->VideoStop(0);
            Engine->FramePresentPending = 0;
        }
        Canvas->VideoClose();
        Engine->bCanStopVideo = bOldCanStop;
        if (bStopped)
            return 2;
    }
    return bPlayed != 0;
}

// FGameFlow::ShowPicture: shows a picture of 640 by 480 pixels for three seconds. The name is invented.
INT FGameFlow::ShowPicture(const TCHAR *Name, INT Option2, INT Option3, INT Option4)
{
    UViewport *Window = GetViewport();
    UTexture *Picture = 0;
    if (!Window)
        return 0;
    UCanvas *Canvas = Window->Canvas;
    if (!Canvas)
        return 0;
    UBOOL bLoaded = LoadPicture(&Picture, FString(Name), 1024, 512, 0, 0, 640, 480);
    if (!bLoaded)
        return 0;
    FRenderInterface *RI = RenDev->Lock(Window, 0, 0);
    if (!RI)
        return 0;
    Canvas->Style = 1;
    Canvas->DrawTile(Picture, 0.f, 0.f, 640.f, 480.f, 0.f, 0.f, 640.f, 480.f, 0.f,
                     FColor(255, 255, 255, 255).Plane(), FPlane(0.f, 0.f, 0.f, 0.f));
    Canvas->CanvasUtil->Flush(0);
    RenDev->Unlock(RI);
    RenDev->Present(Window, 0);
    appSleep(3.f);
    return 1;
}
