// image.cpp -- finds the engine texture of an image of a Magma page
//
// Class and member names of the Magma library are invented; they follow their roles.

#include "../../build.h"
#include "interface_text.h"
#include "image_load.h"
#include "blending.h"
#include "image_draw.h"
#include "image.h"
#include "../../menus/mgm_menu_system.h"

TCHAR *appFromAnsi(const ANSICHAR *Str, TCHAR *UCh = 0);

// Gives a vertex its color for the canvas.
inline void SetScaledColor(FColor &Vertex, FMagmaColor Color, FLOAT Scale)
{
    Vertex = ScalePackedColor(Color, Scale);
}

// Stands for the factory of contents.
MgmContent *CreateImageItem()
{
    return new FMagmaImageItem;
}

// FMagmaImage::Load
// The texture is in the package "<page>_mgm"; its group is made from the folders of the path and
// its name from the file name.
void FMagmaImage::Load(MgmPackage *Page, const char *Directory, const char *FileName)
{
    MagmaStringStream Package;
    Package << Page->Name << "_mgm";

    MagmaString Text(FileName);
    INT i = Text.size() - 1;
    while (i > 0 && Text[i] != '\\') {
        if (Text[i] == '.')
            Text[i] = 0;
        i--;
    }
    MagmaString Name(Text.begin() + i + 1, Text.end());

    Text[i] = 0;
    INT End = i;
    while (i > 0) {
        if (Text[i] == '\\')
            Text[i] = '_';
        i--;
    }
    MagmaString Group(Text.begin() + i + 1, Text.begin() + End);

    MagmaStringStream Full;
    if (Group.empty())
        Full << Package.str() << '.' << Name;
    else
        Full << Package.str() << '.' << Group << '.' << Name;

    UTexture *Texture = Cast<UTexture>(UObject::StaticLoadObject(UTexture::StaticClass(), 0,
        appFromAnsi(Full.str().c_str()), 0, 2, 0));
    if (Texture)
        SetMaterial(Texture);
}

// FMagmaManager::ComputeAspectScale
FLOAT FMagmaManager::ComputeAspectScale(INT Width, INT Height)
{
    if ((FLOAT)CanvasWidth > (FLOAT)CanvasHeight * (4.0f / 3.0f))
        return (1.0f / (FLOAT)Width) * (FLOAT)CanvasHeight * (4.0f / 3.0f);
    return (1.0f / (FLOAT)Height) * (FLOAT)CanvasWidth * (3.0f / 4.0f);
}

// GetMagmaBlending (invented name)
// Turns the blend mode of a menu image into the blending of the canvas and the scale of its colors.
void GetMagmaBlending(INT BlendMode, INT &Blending, FLOAT &ColorScale)
{
    switch (BlendMode) {
    case 0:
        Blending = 2;
        ColorScale = 0.5f;
        break;
    case 1:
        Blending = 2;
        ColorScale = 0.5f;
        break;
    case 2:
        Blending = 0;
        ColorScale = 0.5f;
        break;
    case 3:
        Blending = 2;
        ColorScale = 0.5f;
        break;
    case 4:
        Blending = 2;
        ColorScale = 0.5f;
        break;
    case 5:
        Blending = 2;
        ColorScale = 0.5f;
        break;
    case 6:
        Blending = 2;
        ColorScale = 1.0f;
        break;
    case 7:
        Blending = 2;
        ColorScale = 2.0f;
        break;
    case 8:
        Blending = 8;
        ColorScale = 0.5f;
        break;
    case 9:
        Blending = 8;
        ColorScale = 1.0f;
        break;
    case 10:
        Blending = 8;
        ColorScale = 2.0f;
        break;
    case 11:
        Blending = 5;
        ColorScale = 0.5f;
        break;
    case 12:
        Blending = 5;
        ColorScale = 1.0f;
        break;
    case 13:
        Blending = 5;
        ColorScale = 2.0f;
        break;
    case 14:
        Blending = 4;
        ColorScale = 0.5f;
        break;
    case 15:
        Blending = 4;
        ColorScale = 1.0f;
        break;
    case 16:
        Blending = 4;
        ColorScale = 2.0f;
        break;
    case 17:
        Blending = 2;
        ColorScale = 0.5f;
        break;
    case 18:
        Blending = 2;
        ColorScale = 0.5f;
        break;
    case 19:
        Blending = 2;
        ColorScale = 0.5f;
        break;
    case 20:
        Blending = 2;
        ColorScale = 0.5f;
        break;
    case 21:
        Blending = 1;
        ColorScale = 0.5f;
        break;
    case 22:
        Blending = 2;
        ColorScale = 0.5f;
        break;
    case 23:
        Blending = 2;
        ColorScale = 0.5f;
        break;
    case 24:
        Blending = 2;
        ColorScale = 0.5f;
        break;
    case 25:
        Blending = 2;
        ColorScale = 0.5f;
        break;
    default:
        Blending = 2;
        ColorScale = 0.5f;
        break;
    }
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

// Link scaffolding, not part of any unit.
// Driver_GetImageColorScale
FLOAT Driver_GetImageColorScale(INT BlendMode, INT *Result)
{
    INT Blending;
    FLOAT ColorScale;
    GetMagmaBlending(BlendMode, Blending, ColorScale);
    *Result = Blending;
    return ColorScale;
}

// Scaffolding for the link, not part of the unit.

#pragma inline_depth(0)

FLOAT Driver_152560(INT Width, INT Height)
{
    return GMgmMenuSystem->ComputeAspectScale(Width, Height);
}

#pragma inline_depth()

// The link reads the functions below as context. Other sources record them.

template <class T> inline T Min(const T A, const T B) { return (A < B) ? A : B; }

// a packed color with its three components scaled
__declspec(noinline) FColor ScalePackedColor(DWORD Color, FLOAT Scale)
{
    INT R = (INT)Min((FLOAT)(Color & 0xFF) * Scale, 255.0f);
    INT G = (INT)Min((FLOAT)((Color >> 8) & 0xFF) * Scale, 255.0f);
    INT B = (INT)Min((FLOAT)((Color >> 16) & 0xFF) * Scale, 255.0f);
    BYTE A = (BYTE)(Color >> 24);
    return FColor((BYTE)R, (BYTE)G, (BYTE)B, A);
}

// the product of two colors
__declspec(noinline) FMagmaColor FMagmaColor::operator*(const FMagmaColor &Other) const
{
    return FMagmaColor(B * Other.B, G * Other.G, R * Other.R, A * Other.A);
}

// FMagmaImage::SetMaterial
__declspec(noinline) void FMagmaImage::SetMaterial(UMaterial *InMaterial)
{
    Material = InMaterial;
    if (InMaterial)
        Region = MgmImageRegion(0, Material->MaterialUSize(), 0, Material->MaterialVSize());
    else
        Region = MgmImageRegion(0, 0, 0, 0);
}
