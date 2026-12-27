// font_draw.cpp -- draws a run of characters of a Magma font

#include "font_draw.h"

// FMagmaFont::DrawText (0x1537e0). Every glyph is a quad of the canvas; a bold one is drawn twice.
// A backslash and the character after it stand for an icon of the button texture.
void FMagmaFont::DrawText(const TCHAR *Text, INT X, INT Y, const MgmTextStyle &Style,
                          FLOAT SpaceWidth, INT Length, bool bShadow)
{
    UViewport *Viewport = GMgmMenuSystem->Viewport;
    if (!Viewport->RI)
        return;

    bool bAlphaTest, bZWrite;
    INT Blending;
    INT Mode = GMgmRenderState->GetMode();
    switch (Mode) {
    case 0:
        bZWrite = false;
        bAlphaTest = false;
        Blending = 2;
        break;
    case 1:
        bZWrite = true;
        bAlphaTest = true;
        Blending = 7;
        break;
    default:
        bZWrite = false;
        bAlphaTest = false;
        Blending = 2;
        break;
    }

    FLOAT CurX = X;
    FLOAT CurY = Y;
    FLOAT ScreenScale = GMgmMenuSystem->ComputeAspectScale(GMgmRenderState->GetCanvasWidth(),
                                                           GMgmRenderState->GetCanvasHeight());
    _WORD Spaces = 0;
    FLOAT Slant;
    if (Style.bItalics) {
        FLOAT Scale = Style.Scale;
        Slant = Scale * Glyphs[' '].Width * 0.25f;
    } else {
        Slant = 0.0f;
    }

    FLOAT X1, Y1, X2, Y2;
    FLOAT U1, V1, U2, V2;
    FVector Points[4];
    Points[0].Z = Points[1].Z = Points[2].Z = Points[3].Z =
        (Mode >= 0 && Mode <= 1) ? GMgmRenderState->Depth : GMgmRenderState->SavedDepth;

    FColor Color = ScalePackedColor(Style.Color, 0.5f);
    FColor IconColor(128, 128, 128);
    IconColor.A = (BYTE)(Style.Color >> 24);

    for (INT i = 0; i < Length; i++) {
        if (Text[i] == '\\') {
            INT U, V;
            FLOAT XL, YL;
            if (!FindIcon(Text[i + 1], U, V, XL, YL))
                continue;
            UTexture *Texture = (UTexture *)UObject::StaticLoadObject(
                &UTexture::PrivateStaticClass, 0, NAME_SHudTextures, NAME_HUD_optimize,
                NAME_MN_boutons, 0, 2, 0);
            if (Texture) {
                if (!bShadow) {
                    FLOAT CenterY =
                        GMgmRenderState->GetCanvasHeight() - (Style.Scale * 10.0f + CurY);
                    X1 = (Slant + CurX) * ScreenScale - 0.5f;
                    FLOAT Height = YL * 0.5f;
                    FLOAT HalfHeight = Height * 0.5f;
                    Y1 = (CenterY - HalfHeight + 1.0f) * ScreenScale - 0.5f;
                    X2 = (XL * 0.5f + CurX) * ScreenScale - 0.5f;
                    Y2 = (HalfHeight + CenterY + 1.0f) * ScreenScale - 0.5f;
                    Points[0].X = X1;
                    Points[1].X = X2;
                    Points[2].X = X2;
                    Points[3].X = X1;
                    Points[0].Y = Y1;
                    Points[1].Y = Y2;
                    Points[2].Y = Y1;
                    Points[3].Y = Y2;
                    Viewport->Canvas->pCanvasUtil->DrawBlendedTile(
                        Points, (FLOAT)U / Texture->USize, (FLOAT)V / Texture->VSize,
                        (U + XL) / Texture->USize, (V + YL) / Texture->VSize, Texture, IconColor,
                        Blending, bZWrite, bAlphaTest);
                }
                CurX += XL * Style.Scale + Style.Spacing;
            }
            i++;
        } else {
            _WORD Index = Characters.GetGlyph(Text[i]);
            INT Page = (INT)Glyphs[Index].U1;
            X1 = (Slant + ((Glyphs[Index].OffsetX - 0.5f) * Style.Scale + CurX)) * ScreenScale
                - 0.5f;
            Y1 = (GMgmRenderState->GetCanvasHeight()
                  - ((Glyphs[Index].OffsetY + 0.5f) * Style.Scale + CurY)) * ScreenScale - 0.5f;
            X2 = ((Glyphs[Index].OffsetX + Glyphs[Index].Width + 0.5f) * Style.Scale + CurX)
                * ScreenScale - 0.5f;
            Y2 = (GMgmRenderState->GetCanvasHeight()
                  - ((Glyphs[Index].OffsetY - Glyphs[Index].Height - 0.5f) * Style.Scale + CurY))
                * ScreenScale - 0.5f;
            Points[0].X = X1;
            Points[1].X = X2;
            Points[2].X = X2;
            Points[3].X = X1;
            Points[0].Y = Y1;
            Points[1].Y = Y2;
            Points[2].Y = Y1;
            Points[3].Y = Y2;
            U1 = Glyphs[Index].U1;
            V1 = 1.0f - Glyphs[Index].V1;
            U2 = Glyphs[Index].U2;
            V2 = 1.0f - Glyphs[Index].V2;
            Viewport->Canvas->pCanvasUtil->DrawBlendedTile(
                Points, U1, V1, U2, V2, Textures[Page], Color, Blending, bZWrite, bAlphaTest);
            if (Style.bBold) {
                X1 = (Slant + ((Glyphs[Index].OffsetX + 0.5f) * Style.Scale + CurX)) * ScreenScale
                    - 0.5f;
                Y1 = (GMgmRenderState->GetCanvasHeight()
                      - ((Glyphs[Index].OffsetY + 0.5f) * Style.Scale + CurY)) * ScreenScale
                    - 0.5f;
                X2 = ((Glyphs[Index].OffsetX + Glyphs[Index].Width + 1.5f) * Style.Scale + CurX)
                    * ScreenScale - 0.5f;
                Y2 = (GMgmRenderState->GetCanvasHeight()
                      - ((Glyphs[Index].OffsetY - Glyphs[Index].Height - 0.5f) * Style.Scale
                         + CurY)) * ScreenScale - 0.5f;
                Points[0].X = X1;
                Points[1].X = X2;
                Points[2].X = X2;
                Points[3].X = X1;
                Points[0].Y = Y1;
                Points[1].Y = Y2;
                Points[2].Y = Y1;
                Points[3].Y = Y2;
                Viewport->Canvas->pCanvasUtil->DrawBlendedTile(
                    Points, U1, V1, U2, V2, Textures[Page], Color, Blending, bZWrite, bAlphaTest);
            }
            if (Text[i] == ' ') {
                Spaces++;
                CurX += Glyphs[Index].Advance * Style.Scale + Style.Spacing;
                CurX += SpaceWidth;
            } else {
                CurX += Glyphs[Index].Advance * Style.Scale + Style.Spacing;
            }
        }
    }

    CurX = X;
    CurY = Y;
    if (Style.bUnderlined) {
        _WORD Index = Characters.GetGlyph('_');
        U1 = Glyphs[Index].U1;
        V1 = 1.0f - Glyphs[Index].V1;
        U2 = Glyphs[Index].U2;
        V2 = 1.0f - Glyphs[Index].V2;
        FLOAT Left = Glyphs[Characters.GetGlyph(Text[0])].OffsetX - 0.5f;
        FLOAT Width =
            GetScaledWidth(Text, Style.Spacing, Style.Scale, Length, Spaces, SpaceWidth);
        X1 = (Left + CurX) * ScreenScale - 0.5f;
        Y1 = (GMgmRenderState->GetCanvasHeight() - CurY
              - ((UnderlineThickness * 0.5f + UnderlineOffset) * Style.Scale + 0.5f))
            * ScreenScale - 0.5f;
        X2 = (Width + CurX) * ScreenScale - 0.5f;
        Y2 = (GMgmRenderState->GetCanvasHeight() - CurY
              - ((UnderlineOffset - UnderlineThickness * 0.5f) * Style.Scale - 0.5f))
            * ScreenScale - 0.5f;
        Points[0].X = X1;
        Points[1].X = X2;
        Points[2].X = X2;
        Points[3].X = X1;
        Points[0].Y = Y1;
        Points[1].Y = Y2;
        Points[2].Y = Y1;
        Points[3].Y = Y2;
        Viewport->Canvas->pCanvasUtil->DrawBlendedTile(
            Points, U1, V1, U2, V2, Textures[(INT)Glyphs[Index].U1], Color, Blending, bZWrite,
            bAlphaTest);
    }
}

// The link reads the functions below as context. Other sources record them.

template <class T> inline T Min(const T A, const T B) { return (A < B) ? A : B; }

// FAKEMATCH: the original is FMagmaManager::ComputeAspectScale, 0x152560, which reads
// both sizes from the object. The two locals only make the caller give up edx over the call.
// The scale that fits a 4:3 page into the screen
__declspec(noinline) FLOAT FMagmaManager::ComputeAspectScale(INT Width, INT Height)
{
    INT ScreenX = CanvasWidth;
    INT ScreenY = CanvasHeight;
    if ((FLOAT)ScreenX > (FLOAT)ScreenY * (4.0f / 3.0f))
        return (1.0f / (FLOAT)Width) * (FLOAT)ScreenY * (4.0f / 3.0f);
    return (1.0f / (FLOAT)Height) * (FLOAT)ScreenX * (3.0f / 4.0f);
}

// a packed color with its three components scaled
__declspec(noinline) FColor ScalePackedColor(DWORD Color, FLOAT Scale)
{
    INT R = (INT)Min((FLOAT)(Color & 0xFF) * Scale, 255.0f);
    INT G = (INT)Min((FLOAT)((Color >> 8) & 0xFF) * Scale, 255.0f);
    INT B = (INT)Min((FLOAT)((Color >> 16) & 0xFF) * Scale, 255.0f);
    BYTE A = (BYTE)(Color >> 24);
    return FColor((BYTE)R, (BYTE)G, (BYTE)B, A);
}
