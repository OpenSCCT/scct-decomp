// versus_d3d_interface_glow_screen.cpp -- the function of the Direct3D render interface that makes
// the shared effect texture glow and darkens the screen's texture by the result
#include "versus_build.h"
#include "versus_d3d_interface.h"

extern INT dat_10c78b5c;
extern INT dat_10c78ba8;
extern INT dat_10c78bc0;

// A corner of a rectangle with one set of texture coordinates.
struct FGlowVertex {
    FLOAT X, Y, Z, RHW;
    FLOAT U, V;
};

// Fills the effect texture from the bright parts of the screen's texture, adds a glow to it and
// darkens the screen's texture by it. The name is ours. The caller passes the size of the screen,
// which this does not read.
void FD3DRenderInterface::GlowHeat(INT SizeX, INT SizeY)
{
    FScreenRect Screen(0, 0, RenDev->BackBufferWidth, RenDev->BackBufferHeight);
    GlowPass(RenDev->unk_30fb8, RenDev->unk_30e5c, RenDev->unk_30e24, 0.8941f, 0, &Screen, 0,
        &Screen);
    FScreenRect BlurRect(0, 0, dat_10c78b5c, dat_10c78ba8);
    Blur(RenDev->GlowTextures[1], RenDev->unk_30e5c, RenDev->GlowTextures[2], &BlurRect,
        &FScreenRect(0, 0, dat_10c78bc0, dat_10c78ba8), &Screen);
    Blur(RenDev->GlowTextures[3], RenDev->GlowTextures[2], RenDev->GlowTextures[4], 0, 0, 0);
    Blur(RenDev->GlowTextures[5], RenDev->GlowTextures[4], RenDev->GlowTextures[6], 0, 0, 0);
    Blur(RenDev->GlowTextures[7], RenDev->GlowTextures[6], RenDev->GlowTextures[8], 0, 0, 0);

    if (RenDev->unk_30e8c) {
        FScreenRect Rect(0, 0, dat_10c78bc0, dat_10c78bc0);
        DrawToTexture(RenDev->unk_30e8c, RenDev->unk_30e5c);
        CombineGlow(RenDev->unk_30e8c, RenDev->GlowTextures[2], RenDev->GlowTextures[4],
            RenDev->GlowTextures[6], RenDev->GlowTextures[8], &Rect, 0, 0, 0, 0, 1);
    } else {
        CombineGlow(RenDev->unk_30e5c, RenDev->GlowTextures[2], RenDev->GlowTextures[4],
            RenDev->GlowTextures[6], RenDev->GlowTextures[8], &Screen, 0, 0, 0, 0, 1);
    }

    FGlowVertex Verts[4];
    Verts[0].Z = Verts[1].Z = Verts[2].Z = Verts[3].Z = 0.0f;
    Verts[0].RHW = Verts[1].RHW = Verts[2].RHW = Verts[3].RHW = 0.9f;
    Verts[0].X = Verts[2].X = -0.5f;
    Verts[1].X = Verts[3].X = (FLOAT)RenDev->BackBufferWidth - 0.5f;
    Verts[0].Y = Verts[1].Y = -0.5f;
    Verts[2].Y = Verts[3].Y = (FLOAT)RenDev->BackBufferHeight - 0.5f;
    Verts[0].U = Verts[2].U = 0.0f;
    Verts[1].U = Verts[3].U = 1.0f;
    Verts[0].V = Verts[1].V = 0.0f;
    Verts[2].V = Verts[3].V = 1.0f;

    RenDev->DeferredState.PixelShader = 0;
    if (RenDev->unk_30e8c) {
        RenDev->DeferredState.Textures[0] = RenDev->unk_30e8c;
    } else {
        RenDev->DeferredState.Textures[0] = RenDev->unk_30e5c;
    }
    RenDev->DeferredState.Textures[1] = 0;
    RenDev->DeferredState.Textures[2] = 0;
    RenDev->DeferredState.Textures[3] = 0;
    for (INT i = 0; i < 4; i++) {
        RenDev->DeferredState.Stages[0].AddressU = D3DTADDRESS_CLAMP;
        RenDev->DeferredState.Stages[0].AddressV = D3DTADDRESS_CLAMP;
        RenDev->Direct3DDevice8->SetTextureStageState(0, D3DTSS_MINFILTER, D3DTEXF_LINEAR);
        RenDev->Direct3DDevice8->SetTextureStageState(0, D3DTSS_MAGFILTER, D3DTEXF_LINEAR);
        RenDev->Direct3DDevice8->SetTextureStageState(0, D3DTSS_MIPFILTER, D3DTEXF_NONE);
    }
    RenDev->DeferredState.Stages[0].ColorOp = D3DTOP_SELECTARG1;
    RenDev->DeferredState.Stages[0].ColorArg1 = D3DTA_TEXTURE;
    RenDev->DeferredState.Stages[0].AlphaOp = D3DTOP_DISABLE;
    RenDev->DeferredState.Stages[1].ColorOp = D3DTOP_DISABLE;
    RenDev->DeferredState.Stages[1].AlphaOp = D3DTOP_DISABLE;
    RenDev->Direct3DDevice8->SetRenderState(D3DRS_ZENABLE, 0);
    RenDev->DeferredState.AlphaTestEnable = 0;
    RenDev->DeferredState.AlphaBlendEnable = 1;
    RenDev->DeferredState.SrcBlend = D3DBLEND_ZERO;
    RenDev->DeferredState.DestBlend = D3DBLEND_INVSRCCOLOR;
    RenDev->Direct3DDevice8->SetRenderTarget(RenDev->unk_30e28, 0);
    RenDev->DeferredState.VertexShader = D3DFVF_XYZRHW | D3DFVF_TEX1;
    RenDev->DeferredState.SetStream(0, 0, 0);
    RenDev->DeferredState.Commit();
    RenDev->Direct3DDevice8->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, Verts, sizeof(FGlowVertex));
    RenDev->Direct3DDevice8->SetRenderState(D3DRS_ZENABLE, 1);
}

// Context for the link, not part of the unit: 0x62e50, as the recorded unit versus-vd-62e50 has it.
void FD3DRenderInterface::DrawToTexture(IDirect3DTexture8 *Dest, IDirect3DTexture8 *Source)
{
    IDirect3DSurface8 *Surface;
    D3DSURFACE_DESC Desc;
    Dest->GetSurfaceLevel(0, &Surface);
    Dest->GetLevelDesc(0, &Desc);

    FGlowVertex Verts[4];
    Verts[0].Z = Verts[1].Z = Verts[2].Z = Verts[3].Z = 0.0f;
    Verts[0].RHW = Verts[1].RHW = Verts[2].RHW = Verts[3].RHW = 0.9f;
    Verts[0].X = Verts[2].X = -0.5f;
    Verts[1].X = Verts[3].X = (FLOAT)Desc.Width - 0.5f;
    Verts[0].Y = Verts[1].Y = -0.5f;
    Verts[2].Y = Verts[3].Y = (FLOAT)Desc.Height - 0.5f;
    Verts[0].U = Verts[2].U = 0.0f;
    Verts[1].U = Verts[3].U = 1.0f;
    Verts[0].V = Verts[1].V = 0.0f;
    Verts[2].V = Verts[3].V = 1.0f;

    RenDev->DeferredState.PixelShader = 0;
    RenDev->DeferredState.Textures[0] = Source;
    RenDev->Direct3DDevice8->SetRenderTarget(Surface, 0);
    SetViewport(0, 0, Desc.Width, Desc.Height);
    Surface->Release();

    RenDev->DeferredState.Stages[0].ColorOp = D3DTOP_SELECTARG1;
    RenDev->DeferredState.Stages[0].ColorArg1 = D3DTA_TEXTURE;
    RenDev->DeferredState.Stages[0].AlphaOp = D3DTOP_DISABLE;
    RenDev->DeferredState.Stages[1].ColorOp = D3DTOP_DISABLE;
    RenDev->DeferredState.Stages[1].AlphaOp = D3DTOP_DISABLE;
    RenDev->DeferredState.AlphaTestEnable = 0;
    RenDev->DeferredState.AlphaBlendEnable = 0;
    RenDev->DeferredState.VertexShader = D3DFVF_XYZRHW | D3DFVF_TEX1;
    RenDev->DeferredState.SetStream(0, 0, 0);
    RenDev->DeferredState.Commit();

    RenDev->Direct3DDevice8->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, Verts, sizeof(FGlowVertex));
    RenDev->Direct3DDevice8->SetRenderState(D3DRS_ZENABLE, 1);
}

// Scaffolding for the link, not part of the unit.
void Driver_678b0(FD3DRenderInterface *RI, INT SizeX, INT SizeY, IDirect3DTexture8 *A,
    IDirect3DTexture8 *B)
{
    RI->DrawToTexture(A, B);
    RI->GlowHeat(SizeX, SizeY);
    RI->DrawToTexture(B, A);
    RI->GlowHeat(SizeY, SizeX);
}
