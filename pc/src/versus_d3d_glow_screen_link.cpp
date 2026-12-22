// versus_d3d_glow_screen_link.cpp -- the glow function that the screen effect in
// versus_d3d_glow_screen.cpp calls, linked in for its register convention, never recorded from here.
// It rebuilds 0x67740 exactly, whose recorded unit is versus-vd-67740. The parameter order here is
// the one the calls at 0x66010 show.
#include "versus_build.h"
#include "versus_d3d_glow_screen.h"

// Blurs the bright parts of Source at four sizes and mixes the four. OutTexture is the result.
void FD3DRenderInterface::Glow(INT Mode, IDirect3DTexture8 **OutTexture, IDirect3DTexture8 *Source,
    FTextureRect *OutRect, FLOAT Alpha, const FPlane *Color)
{
    if (Mode == 1) {
        GlowPass(RenDev->GlowShader, RenDev->GlowTextures[0], Source, Alpha, 1, 0, 0, 0);
    } else if (Mode == 2) {
        GlowPass(RenDev->GlowScaledShader, RenDev->GlowTextures[0], Source, Alpha, 1, 0, Color, 0);
    } else {
        GlowPass(RenDev->GlowBlendShader, RenDev->GlowTextures[0], Source, Alpha, 1, 0, 0, 0);
    }
    Blur(RenDev->GlowTextures[1], RenDev->GlowTextures[0], RenDev->GlowTextures[2], 0, 0, 0);
    Blur(RenDev->GlowTextures[3], RenDev->GlowTextures[2], RenDev->GlowTextures[4], 0, 0, 0);
    Blur(RenDev->GlowTextures[5], RenDev->GlowTextures[4], RenDev->GlowTextures[6], 0, 0, 0);
    Blur(RenDev->GlowTextures[7], RenDev->GlowTextures[6], RenDev->GlowTextures[8], 0, 0, 0);
    CombineGlow(RenDev->GlowTextures[0], RenDev->GlowTextures[2], RenDev->GlowTextures[4],
        RenDev->GlowTextures[6], RenDev->GlowTextures[8], 0, 0, 0, 0, 0, 0);
    *OutTexture = RenDev->GlowTextures[0];
    if (OutRect) {
        OutRect->U1 = 0.0f;
        OutRect->V1 = 0.0f;
        OutRect->U2 = 1.0f;
        OutRect->V2 = 1.0f;
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_67740(FD3DRenderInterface *RI, IDirect3DTexture8 *A, IDirect3DTexture8 *B,
    FTextureRect *Rect, const FPlane *Color, FLOAT Alpha, INT Mode)
{
    RI->Glow(Mode, &B, A, Rect, Alpha, Color);
    RI->Glow(Mode, &A, B, 0, Alpha, 0);
}
