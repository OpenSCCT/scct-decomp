// versus_d3d_interface_glow.cpp -- the functions of the Direct3D render interface that make the
// glow around bright parts of the picture
#include "versus_build.h"
#include "versus_d3d_interface.h"

// A corner of a rectangle with one set of texture coordinates.
struct FGlowVertex {
    FLOAT X, Y, Z, RHW;
    FLOAT U, V;
};

// Draws Source into Dest through one pixel shader. Constant 5 of the shader takes Alpha and the
// first constant takes Color.
void FD3DRenderInterface::GlowPass(DWORD Shader, IDirect3DTexture8 *Dest,
    IDirect3DTexture8 *Source, FLOAT Alpha, BYTE Smooth, const FScreenRect *DestRect,
    const FPlane *Color, const FScreenRect *SourceRect)
{
    IDirect3DSurface8 *Surface = 0;
    Dest->GetSurfaceLevel(0, &Surface);
    RenDev->Direct3DDevice8->SetRenderTarget(Surface, 0);
    Surface->Release();

    D3DSURFACE_DESC SourceDesc;
    Source->GetLevelDesc(0, &SourceDesc);
    D3DSURFACE_DESC DestDesc;
    Dest->GetLevelDesc(0, &DestDesc);

    FScreenRect FullSource(0, 0, SourceDesc.Width, SourceDesc.Height);
    if (!SourceRect) {
        SourceRect = &FullSource;
    }
    FScreenRect FullDest(0, 0, DestDesc.Width, DestDesc.Height);
    if (!DestRect) {
        DestRect = &FullDest;
    }

    RenDev->DeferredState.Lighting = 0;
    RenDev->DeferredState.FillMode = D3DFILL_SOLID;
    RenDev->DeferredState.AlphaTestEnable = 0;
    RenDev->Direct3DDevice8->SetRenderState(D3DRS_ZENABLE, 0);
    RenDev->Direct3DDevice8->SetRenderState(D3DRS_STENCILENABLE, 0);
    RenDev->DeferredState.FogEnable = 0;
    RenDev->DeferredState.AlphaBlendEnable = 0;
    RenDev->DeferredState.SrcBlend = D3DBLEND_ONE;
    RenDev->DeferredState.DestBlend = D3DBLEND_ONE;

    RenDev->DeferredState.Textures[0] = Source;
    RenDev->DeferredState.Stages[0].ColorOp = D3DTOP_SELECTARG1;
    RenDev->DeferredState.Stages[0].ColorArg1 = D3DTA_TEXTURE;
    RenDev->DeferredState.Stages[0].AlphaOp = D3DTOP_DISABLE;
    RenDev->DeferredState.Stages[0].TextureTransformFlags = 0;
    RenDev->DeferredState.Stages[0].TexCoordIndex = 0;
    RenDev->DeferredState.Stages[0].AddressU = D3DTADDRESS_CLAMP;
    RenDev->DeferredState.Stages[0].AddressV = D3DTADDRESS_CLAMP;
    RenDev->Direct3DDevice8->SetTextureStageState(0, D3DTSS_MIPFILTER, D3DTEXF_NONE);
    if (Smooth) {
        RenDev->Direct3DDevice8->SetTextureStageState(0, D3DTSS_MINFILTER, D3DTEXF_GAUSSIANCUBIC);
        RenDev->Direct3DDevice8->SetTextureStageState(0, D3DTSS_MAGFILTER, D3DTEXF_GAUSSIANCUBIC);
    } else {
        RenDev->Direct3DDevice8->SetTextureStageState(0, D3DTSS_MINFILTER, D3DTEXF_POINT);
        RenDev->Direct3DDevice8->SetTextureStageState(0, D3DTSS_MAGFILTER, D3DTEXF_POINT);
    }
    RenDev->DeferredState.Stages[1].ColorOp = D3DTOP_DISABLE;
    RenDev->DeferredState.PixelShader = Shader;
    if (Color) {
        RenDev->DeferredState.SetPixelShaderConstants(Color);
    }
    RenDev->DeferredState.VertexShader = D3DFVF_XYZRHW | D3DFVF_TEX1;

    FLOAT Left = DestRect->X1;
    FLOAT Top = DestRect->Y1;
    FLOAT Right = DestRect->X2;
    FLOAT Bottom = DestRect->Y2;
    FGlowVertex Vertices[4] = {
        { Left - 0.5f, Top - 0.5f, 0.0f, 0.9f },
        { Right - 0.5f, Top - 0.5f, 0.0f, 0.9f },
        { Left - 0.5f, Bottom - 0.5f, 0.0f, 0.9f },
        { Right - 0.5f, Bottom - 0.5f, 0.0f, 0.9f }
    };

    FLOAT TexelU = 1.0f / SourceDesc.Width;
    FLOAT TexelV = 1.0f / SourceDesc.Height;
    FLOAT U0 = SourceRect->X1 * TexelU;
    FLOAT V0 = SourceRect->Y1 * TexelV;
    FLOAT U1 = SourceRect->X2 * TexelU;
    FLOAT V1 = SourceRect->Y2 * TexelV;
    Vertices[0].U = U0;
    Vertices[0].V = V0;
    Vertices[1].U = U1;
    Vertices[1].V = V0;
    Vertices[2].U = U0;
    Vertices[2].V = V1;
    Vertices[3].U = U1;
    Vertices[3].V = V1;

    RenDev->DeferredState.SetStream(0, 0, 0);
    RenDev->DeferredState.Commit();
    RenDev->Direct3DDevice8->SetPixelShaderConstant(5, &FPlane(0.0f, 0.0f, 0.0f, Alpha), 1);
    RenDev->Direct3DDevice8->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, Vertices, sizeof(FGlowVertex));

    RenDev->DeferredState.Textures[0] = 0;
    RenDev->Direct3DDevice8->SetRenderState(D3DRS_ZENABLE, 1);
    RenDev->Direct3DDevice8->SetRenderState(D3DRS_STENCILENABLE, RenDev->UseStencil != 0);
    RenDev->Direct3DDevice8->SetTextureStageState(0, D3DTSS_MIPFILTER,
        RenDev->unk_40d0 ? (RenDev->UseTrilinear ? D3DTEXF_LINEAR : D3DTEXF_POINT) : D3DTEXF_NONE);
}

// A corner of a rectangle with four sets of texture coordinates.
struct FBlendVertex {
    FPlane Position;                    // X, Y, Z and RHW
    FFilterOffset UV[4];
};

// The part of a texture that each corner of the rectangle shows.
__forceinline void SetTextureRect(FBlendVertex *Vertices, INT Stage, const FScreenRect *Rect,
    const D3DSURFACE_DESC &Desc)
{
    FLOAT TexelU = 1.0f / Desc.Width;
    FLOAT TexelV = 1.0f / Desc.Height;
    FLOAT U0 = Rect->X1 * TexelU;
    FLOAT V0 = Rect->Y1 * TexelV;
    FLOAT U1 = Rect->X2 * TexelU;
    FLOAT V1 = Rect->Y2 * TexelV;
    Vertices[0].UV[Stage].X = U0;
    Vertices[0].UV[Stage].Y = V0;
    Vertices[1].UV[Stage].X = U1;
    Vertices[1].UV[Stage].Y = V0;
    Vertices[2].UV[Stage].X = U0;
    Vertices[2].UV[Stage].Y = V1;
    Vertices[3].UV[Stage].X = U1;
    Vertices[3].UV[Stage].Y = V1;
}

extern const FLOAT GlowWeights[4];      // 0x10bff1b8, one for each of the mixed textures

// Mixes four textures into Dest. The pixel shader multiplies each with its weight.
void FD3DRenderInterface::CombineGlow(IDirect3DTexture8 *Dest, IDirect3DTexture8 *Source0,
    IDirect3DTexture8 *Source1, IDirect3DTexture8 *Source2, IDirect3DTexture8 *Source3,
    const FScreenRect *DestRect, const FScreenRect *Rect0, const FScreenRect *Rect1,
    const FScreenRect *Rect2, const FScreenRect *Rect3, BYTE Additive)
{
    IDirect3DSurface8 *Surface = 0;
    Dest->GetSurfaceLevel(0, &Surface);
    RenDev->Direct3DDevice8->SetRenderTarget(Surface, 0);
    Surface->Release();

    D3DSURFACE_DESC SourceDescs[4];
    Source0->GetLevelDesc(0, &SourceDescs[0]);
    Source1->GetLevelDesc(0, &SourceDescs[1]);
    Source2->GetLevelDesc(0, &SourceDescs[2]);
    Source3->GetLevelDesc(0, &SourceDescs[3]);
    D3DSURFACE_DESC DestDesc;
    Dest->GetLevelDesc(0, &DestDesc);

    FScreenRect FullSources[4];
    const FScreenRect *SourceRects[4];
    INT i;
    for (i = 0; i < 4; i++) {
        FullSources[i].X1 = 0;
        FullSources[i].Y1 = 0;
        FullSources[i].X2 = SourceDescs[i].Width;
        FullSources[i].Y2 = SourceDescs[i].Height;
        SourceRects[i] = &FullSources[i];
    }
    if (Rect0) {
        SourceRects[0] = Rect0;
    }
    if (Rect1) {
        SourceRects[1] = Rect1;
    }
    if (Rect2) {
        SourceRects[2] = Rect2;
    }
    if (Rect3) {
        SourceRects[3] = Rect3;
    }
    FScreenRect FullDest(0, 0, DestDesc.Width, DestDesc.Height);
    const FScreenRect *Target = DestRect ? DestRect : &FullDest;

    FBlendVertex Vertices[4];
    Vertices[0].Position = FPlane(Target->X1 - 0.5f, Target->Y1 - 0.5f, 0.0f, 0.9f);
    Vertices[1].Position = FPlane(Target->X2 - 0.5f, Target->Y1 - 0.5f, 0.0f, 0.9f);
    Vertices[2].Position = FPlane(Target->X1 - 0.5f, Target->Y2 - 0.5f, 0.0f, 0.9f);
    Vertices[3].Position = FPlane(Target->X2 - 0.5f, Target->Y2 - 0.5f, 0.0f, 0.9f);
    for (i = 0; i < 4; i++) {
        SetTextureRect(Vertices, i, SourceRects[i], SourceDescs[i]);
    }

    RenDev->DeferredState.PixelShader = RenDev->GlowCombineShader;
    RenDev->DeferredState.Textures[0] = Source0;
    RenDev->DeferredState.Textures[1] = Source1;
    RenDev->DeferredState.Textures[2] = Source2;
    RenDev->DeferredState.Textures[3] = Source3;
    for (i = 0; i < 4; i++) {
        RenDev->DeferredState.Stages[i].AddressU = D3DTADDRESS_CLAMP;
        RenDev->DeferredState.Stages[i].AddressV = D3DTADDRESS_CLAMP;
        RenDev->Direct3DDevice8->SetTextureStageState(i, D3DTSS_MINFILTER, D3DTEXF_LINEAR);
        RenDev->Direct3DDevice8->SetTextureStageState(i, D3DTSS_MAGFILTER, D3DTEXF_LINEAR);
        RenDev->Direct3DDevice8->SetTextureStageState(i, D3DTSS_MIPFILTER, D3DTEXF_NONE);
    }
    RenDev->Direct3DDevice8->SetRenderState(D3DRS_ZENABLE, 0);
    RenDev->DeferredState.AlphaTestEnable = 0;
    if (Additive) {
        RenDev->DeferredState.AlphaBlendEnable = 1;
        RenDev->DeferredState.SrcBlend = D3DBLEND_INVDESTCOLOR;
        RenDev->DeferredState.DestBlend = D3DBLEND_ZERO;
    } else {
        RenDev->DeferredState.AlphaBlendEnable = 0;
        RenDev->DeferredState.SrcBlend = D3DBLEND_ONE;
        RenDev->DeferredState.DestBlend = D3DBLEND_ZERO;
    }
    RenDev->DeferredState.VertexShader = D3DFVF_XYZRHW | D3DFVF_TEX4;
    RenDev->DeferredState.SetStream(0, 0, 0);
    RenDev->DeferredState.Commit();

    FPlane Weights[4] = {
        FPlane(GlowWeights[0], GlowWeights[0], GlowWeights[0], GlowWeights[0]),
        FPlane(GlowWeights[1], GlowWeights[1], GlowWeights[1], GlowWeights[1]),
        FPlane(GlowWeights[2], GlowWeights[2], GlowWeights[2], GlowWeights[2]),
        FPlane(GlowWeights[3], GlowWeights[3], GlowWeights[3], GlowWeights[3])
    };
    RenDev->Direct3DDevice8->SetPixelShaderConstant(0, Weights, 4);
    RenDev->Direct3DDevice8->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, Vertices,
        sizeof(FBlendVertex));

    RenDev->Direct3DDevice8->SetRenderState(D3DRS_ZENABLE, 1);
    for (i = 0; i < 4; i++) {
        RenDev->Direct3DDevice8->SetTextureStageState(i, D3DTSS_MIPFILTER,
            RenDev->unk_40d0 ? (RenDev->UseTrilinear ? D3DTEXF_LINEAR : D3DTEXF_POINT) :
                D3DTEXF_NONE);
    }
}

// Blurs the bright parts of Source at four sizes and mixes the four. OutTexture is the result.
void FD3DRenderInterface::Glow(INT Mode, IDirect3DTexture8 *Source, IDirect3DTexture8 **OutTexture,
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
void Driver_67200(FD3DRenderInterface *RI, IDirect3DTexture8 *A, IDirect3DTexture8 *B,
    const FScreenRect *Rects, const FPlane *Colors, FLOAT Alpha, BYTE Smooth, DWORD Shader)
{
    RI->GlowPass(Shader, A, B, Alpha, Smooth, Rects, Colors, Rects + 1);
    RI->GlowPass(Shader + 1, B, A, Alpha, 1, Rects + 2, Colors + 1, 0);
    RI->CombineGlow(A, B, A, B, A, Rects, Rects + 1, Rects + 2, Rects + 3, Rects + 4, Smooth);
    RI->Glow(Shader, A, &B, (FTextureRect *)Rects, Alpha, Colors);
    RI->Glow(Shader, B, &A, 0, Alpha, 0);
}
