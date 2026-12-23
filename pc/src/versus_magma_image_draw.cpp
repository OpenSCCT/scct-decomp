// versus_magma_image_draw.cpp -- draws an image of a Magma page
#include "versus_magma_image_draw.h"

// Gives a vertex its color for the canvas.
inline void SetScaledColor(FColor &Vertex, FMagmaColor Color, FLOAT Scale)
{
    Vertex = ScalePackedColor(Color, Scale);
}

// FMagmaImageItem::Draw
void FMagmaImageItem::Draw()
{
    UViewport *Viewport = GMgmMenuSystem->Viewport;
    if (!Viewport->RI)
        return;

    FMagmaImage *DrawnImage = static_cast<FMagmaImage *>(GMgmRenderState->GetMaterial());
    if (!DrawnImage)
        DrawnImage = GetImage();
    if (!DrawnImage || !DrawnImage->Material)
        return;

    MgmImageKeyframe Frame;
    GMgmRenderState->Combine(Frame, *GetKeyframe());
    FLOAT U = DrawnImage->MapLeft(Frame.Offset.X);
    FLOAT V = DrawnImage->MapTop(Frame.Offset.Y);
    FLOAT UL = DrawnImage->MapWidth(Frame.Tiling.X);
    FLOAT VL = DrawnImage->MapHeight(Frame.Tiling.Y);
    FLOAT ScaleX = (FLOAT)Viewport->SizeX / GMgmRenderState->CanvasWidth;
    FLOAT ScaleY = (FLOAT)Viewport->SizeY / GMgmRenderState->CanvasHeight;

    INT Blending;
    FLOAT ColorScale;
    GetMagmaBlending(this->Blending, Blending, ColorScale);
    FColor Colors[4];
    MgmRenderState *State = GMgmRenderState;
    for (INT i = 0; i < 4; i++) {
        SetScaledColor(Colors[i], FMagmaColor(Frame.Color[i]) * State->GetColor(), ColorScale);
    }

    bool bAlphaTest, bZWrite;
    INT Mode = State->GetMode();
    switch (Mode) {
    case 0:
    case 2:
        bZWrite = false;
        bAlphaTest = false;
        break;
    case 1:
        bZWrite = true;
        bAlphaTest = true;
        Blending = 7;
        break;
    default:
        bZWrite = false;
        bAlphaTest = false;
        break;
    }

    FLOAT X1 = Frame.Region.Left * ScaleX;
    FLOAT Y1 = Frame.Region.Top * ScaleY;
    FLOAT X2 = Frame.Region.Right * ScaleX;
    FLOAT Y2 = Frame.Region.Bottom * ScaleY;
    FLOAT Z = (Mode >= 0 && Mode <= 1) ? State->Depth : State->SavedDepth;
    FVector Points[4];
    if (Frame.Rotation == 0.0f) {
        Points[0].X = X1;
        Points[0].Y = Y1;
        Points[0].Z = Z;
        Points[1].X = X2;
        Points[1].Y = Y2;
        Points[1].Z = Z;
        Points[2].X = X2;
        Points[2].Y = Y1;
        Points[2].Z = Z;
        Points[3].X = X1;
        Points[3].Y = Y2;
        Points[3].Z = Z;
    } else {
        FLOAT Angle = Frame.Rotation * (3.1415926535897932f / 180.0f);
        FLOAT CenterX = (X1 + X2) * 0.5f;
        FLOAT CenterY = (Y1 + Y2) * 0.5f;
        FLOAT Cos = appCos(Angle);
        FLOAT Sin = appSin(Angle);
        Points[0].X = (X1 - CenterX) * Cos - (Y1 - CenterY) * Sin + CenterX;
        Points[0].Y = (X1 - CenterX) * Sin + (Y1 - CenterY) * Cos + CenterY;
        Points[0].Z = Z;
        Points[1].X = (X2 - CenterX) * Cos - (Y2 - CenterY) * Sin + CenterX;
        Points[1].Y = (X2 - CenterX) * Sin + (Y2 - CenterY) * Cos + CenterY;
        Points[1].Z = Z;
        Points[2].X = (X2 - CenterX) * Cos - (Y1 - CenterY) * Sin + CenterX;
        Points[2].Y = (X2 - CenterX) * Sin + (Y1 - CenterY) * Cos + CenterY;
        Points[2].Z = Z;
        Points[3].X = (X1 - CenterX) * Cos - (Y2 - CenterY) * Sin + CenterX;
        Points[3].Y = (X1 - CenterX) * Sin + (Y2 - CenterY) * Cos + CenterY;
        Points[3].Z = Z;
    }

    Viewport->Canvas->pCanvasUtil->DrawBlendedQuad(
        Points, U, V, U + UL, V + VL, DrawnImage->Material, Colors[0], Colors[1], Colors[2],
        Colors[3], Blending, bZWrite, bAlphaTest);
}
