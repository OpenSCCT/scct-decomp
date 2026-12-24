// canvas_video.cpp -- UCanvas: the sizes of its viewport, shapes of tiles and the video of the screen
#include "../actor/controllers.h"
#include "ucanvas.h"

// UCanvas::VideoClose: ends the loop of the video and closes it. Named after its native.
void UCanvas::VideoClose()
{
    m_bLoopVideo = 0;
    if (Viewport && Viewport->RenDev)
        Viewport->RenDev->CloseVideo(this);
}

// UCanvas::VideoGotoFrame: shows a frame of the video. Named after its native.
void UCanvas::VideoGotoFrame(INT Frame)
{
    Viewport->RenDev->GotoVideoFrame(this, Frame);
}

// UCanvas::VideoPlay: stops the player's input and starts the video. Named after its native.
void UCanvas::VideoPlay(INT PosX, INT PosY, UBOOL Centered)
{
    Viewport->Actor->bStopInput = 1;
    Viewport->RenDev->StartVideo(this, PosX, PosY, Centered);
}

// UCanvas::VideoStop: stops the video and gives the input back to the player. Named after its native.
void UCanvas::VideoStop(INT Option)
{
    if (Viewport) {
        if (Viewport->RenDev)
            Viewport->RenDev->StopVideo(this, Option);
        if (Viewport->Actor)
            Viewport->Actor->bStopInput = 0;
    }
}

// UCanvas::DrawPattern: fills a tile with repeated copies of a material. The name is from the script function.
void UCanvas::DrawPattern(UMaterial *Material, FLOAT X, FLOAT Y, FLOAT XL, FLOAT YL, FLOAT Scale, FLOAT OrgX,
                          FLOAT OrgY, FLOAT Z, FPlane Color, FPlane Fog)
{
    while (Material) {
        if (!Material->IsShaderMaterial()) {
            DrawTile(Material, X, Y, XL, YL, (X - OrgX) * Scale + Material->MaterialUSize(),
                     (Y - OrgY) * Scale + Material->MaterialVSize(), XL * Scale, YL * Scale, Z, Color, Fog);
            return;
        }
        Material = Material->GetBaseMaterial();
    }
}

// UCanvas::DrawIcon: draws a whole material into a tile. The name is from the script function.
void UCanvas::DrawIcon(UMaterial *Material, FLOAT X, FLOAT Y, FLOAT XSize, FLOAT YSize, FLOAT Z, FPlane Color,
                       FPlane Fog)
{
    while (Material) {
        if (!Material->IsShaderMaterial()) {
            DrawTile(Material, X, Y, XSize, YSize, 0.f, 0.f, Material->MaterialUSize(), Material->MaterialVSize(),
                     Z, Color, Fog);
            return;
        }
        Material = Material->GetBaseMaterial();
    }
}

// UCanvas::execVideoOpen: closes the video and opens another one.
void UCanvas::execVideoOpen(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(Name);
    P_GET_INT(Option1);
    P_GET_INT(Option2);
    P_GET_INT(Option3);
    P_FINISH;

    VideoClose();
    VideoOpen(Name, Option1, Option2, Option3, 0);
}
