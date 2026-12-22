// versus_d3d_night_vision.cpp -- the screen effect that adds blurred light and noise to the picture
#include "versus_build.h"
#include "versus_d3d_screen_effects.h"

extern "C" __declspec(dllimport) int __cdecl rand();
extern "C" double __cdecl cos(double);
extern "C" double __cdecl sqrt(double);
extern "C" double __cdecl fabs(double);
#pragma intrinsic(cos, sqrt, fabs)

struct D3DXVECTOR2 {
    FLOAT x, y;

    D3DXVECTOR2(FLOAT InX, FLOAT InY) : x(InX), y(InY) {}
};

struct D3DXVECTOR4 {
    FLOAT x, y, z, w;
};

extern "C" D3DXVECTOR4 *__stdcall D3DXVec2Transform(D3DXVECTOR4 *Out, const D3DXVECTOR2 *V,
    const FMatrix *M);

inline void TransformCorner(FScreenVertex &Corner, FLOAT U, FLOAT V, const FMatrix &M)
{
    D3DXVECTOR4 Out;
    D3DXVec2Transform(&Out, &D3DXVECTOR2(U, V), &M);
    Corner.U1 = Out.x;
    Corner.V1 = Out.y;
}

#define PI 3.1415926535897932f

extern const FLOAT InvRandMax_41260;    // 1 / 32768, kept in a variable
extern INT dat_10c78ba8;
extern INT dat_10c78bc0;

inline FLOAT appFrand() { return rand() * InvRandMax_41260; }

inline FLOAT Sign(FLOAT X)
{
    return X < 0.f ? -1.f : X > 0.f ? 1.f : 0.f;
}

inline FLOAT appSqrt(FLOAT Value) { return (FLOAT)sqrt(Value); }

inline FLOAT appAbs(FLOAT Value) { return (FLOAT)fabs(Value); }

// Gets the sine from the cosine. The sign comes from the half turn that the angle is in.
__forceinline void SinCos(FLOAT Angle, FLOAT *Sin, FLOAT *Cos)
{
    FLOAT Reduced = Angle - (INT)(Angle * (1.f / (2.f * PI))) * (2.f * PI);
    *Cos = (FLOAT)cos(Angle);
    FLOAT Side = appAbs(Reduced) < PI ? Sign(Reduced) : -Sign(Reduced);
    FLOAT Size = appSqrt(1.f - *Cos * *Cos);
    *Sin = Size * Side;
}

/*
================
FD3DRenderInterface::DrawNightVision
================
*/
void FD3DRenderInterface::DrawNightVision(INT SizeX, INT SizeY)
{
    SizeX = (INT)(SizeX * Viewport->ScaleX);
    SizeY = (INT)(SizeY * Viewport->ScaleY);

    PushState();
    ReleasePasses();
    CurrentState->Passes[0] = MaterialStates.Get(&DefaultMaterialState);
    CurrentState->Passes[0]->TwoSided = 1;
    CurrentState->Passes[0]->ZTest = 0;
    CurrentState->Passes[0]->ZWrite = 0;
    SetMaterialState(CurrentState->Passes[0], CurrentState->CullMode);
    CurrentState->NumPasses = 1;

    FD3DMaterialState *Pass = CurrentState->Passes[0];
    FScreenVertex Verts[4];
    Verts[0].RHW = Verts[1].RHW = Verts[2].RHW = Verts[3].RHW = 1.f;
    Verts[0].X = Verts[2].X = -0.5f;
    Verts[1].X = Verts[3].X = (FLOAT)SizeX - 0.5f;
    Verts[0].Y = Verts[1].Y = -0.5f;
    Verts[2].Y = Verts[3].Y = (FLOAT)SizeY - 0.5f;

    Pass->ZTest = 0;
    Pass->ZWrite = 0;
    Pass->AlphaBlending = 0;
    Pass->AlphaTest = 0;
    Pass->Stages[0].Texture = 0;
    Pass->Stages[1].Texture = 0;
    Pass->Stages[2].Texture = 0;
    Pass->Stages[3].Texture = 0;
    Pass->Stages[0].TexCoordIndex = 0;
    Pass->Stages[1].TexCoordIndex = 1;
    Pass->Stages[2].TexCoordIndex = 2;
    Pass->Stages[3].TexCoordIndex = 3;
    Pass->Stages[0].UseMatrix = 0;
    Pass->Stages[1].UseMatrix = 0;
    Pass->Stages[2].UseMatrix = 0;
    Pass->Stages[3].UseMatrix = 0;
    Pass->Stages[0].ColorOp = D3DTOP_SELECTARG1;
    Pass->Stages[0].AlphaOp = D3DTOP_SELECTARG1;
    Pass->Stages[0].ColorArg1 = D3DTA_TFACTOR;
    Pass->Stages[0].AlphaArg1 = D3DTA_TFACTOR;
    Pass->TextureFactor = FColor(255, 255, 255, 255);
    EnableLighting(0, 0, 0, 0, 0, FSphere(GMath_Zero, 0.f));
    Pass->StagesUsed = 1;
    CurrentState->NumPasses = 1;
    RestoreRenderTarget();
    CurrentState->CommittedPass = 0;
    SetMaterialState(CurrentState->Passes[0], CurrentState->CullMode);
    RenDev->DeferredState.SetStream(0, 0, 0);
    RenDev->DeferredState.VertexShader = D3DFVF_XYZRHW | D3DFVF_TEX4;
    RenDev->DeferredState.Commit();
    EnableColorWrite(1, 0, 0, 0);

    Verts[0].Z = Verts[1].Z = Verts[2].Z = Verts[3].Z = 0.f;
    RenDev->Direct3DDevice8->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, Verts, sizeof(FScreenVertex));

    Pass->TextureFactor = FColor(127, 127, 127, 127);
    Pass->ZTest = 1;
    CurrentState->CommittedPass = 0;
    SetMaterialState(CurrentState->Passes[0], CurrentState->CullMode);
    RenDev->DeferredState.Commit();
    Verts[0].Z = Verts[1].Z = Verts[2].Z = Verts[3].Z = 0.9974f;
    RenDev->Direct3DDevice8->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, Verts, sizeof(FScreenVertex));

    Pass->TextureFactor = FColor(0, 0, 0, 0);
    CurrentState->CommittedPass = 0;
    SetMaterialState(CurrentState->Passes[0], CurrentState->CullMode);
    RenDev->DeferredState.Commit();
    Verts[0].Z = Verts[1].Z = Verts[2].Z = Verts[3].Z = 0.9982f;
    RenDev->Direct3DDevice8->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, Verts, sizeof(FScreenVertex));
    EnableColorWrite(1, 1, 1, 1);

    if (RenDev->unk_30e8c) {
        DrawToTexture(RenDev->unk_30e8c, RenDev->unk_30e24);
    }

    IDirect3DTexture8 *GlowTexture = 0;
    FTextureRect GlowRect;
    if (Viewport->Actor->DoGlow & 3) {
        Glow(1, &GlowTexture, RenDev->unk_30e24, &GlowRect, 0.f, 0);
    } else {
        GlowTexture = RenDev->GlowTextures[2];
        GlowRect.U1 = 0.f;
        GlowRect.V1 = 0.f;
        GlowRect.U2 = 1.f;
        GlowRect.V2 = 1.f;
        IDirect3DSurface8 *Surface = 0;
        GlowTexture->GetSurfaceLevel(0, &Surface);
        RenDev->Direct3DDevice8->SetRenderTarget(Surface, 0);
        Surface->Release();
        RenDev->Direct3DDevice8->Clear(0, 0, D3DCLEAR_TARGET, 0, 0.f, 0);
    }

    Blur(RenDev->GlowTextures[1], RenDev->unk_30e24, RenDev->GlowTextures[2], 0,
        &FScreenRect(0, 0, dat_10c78bc0, dat_10c78ba8), 0);

    Pass->ZTest = 0;
    Pass->ZWrite = 0;
    Pass->AlphaBlending = 0;
    Pass->AlphaTest = 0;
    Pass->Stages[0].Texture = 0;
    Pass->Stages[1].Texture = 0;
    Pass->Stages[2].Texture = 0;
    Pass->Stages[3].Texture = 0;
    Pass->Stages[0].AddressU = D3DTADDRESS_CLAMP;
    Pass->Stages[0].AddressV = D3DTADDRESS_CLAMP;
    Pass->Stages[1].AddressU = D3DTADDRESS_WRAP;
    Pass->Stages[1].AddressV = D3DTADDRESS_WRAP;
    Pass->Stages[2].AddressU = D3DTADDRESS_CLAMP;
    Pass->Stages[2].AddressV = D3DTADDRESS_CLAMP;
    Pass->Stages[3].AddressU = D3DTADDRESS_CLAMP;
    Pass->Stages[3].AddressV = D3DTADDRESS_CLAMP;
    Pass->Stages[0].TexCoordIndex = 0;
    Pass->Stages[1].TexCoordIndex = 1;
    Pass->Stages[2].TexCoordIndex = 2;
    Pass->Stages[3].TexCoordIndex = 3;
    Pass->Stages[0].UseMatrix = 0;
    Pass->Stages[1].UseMatrix = 0;
    Pass->Stages[2].UseMatrix = 0;
    Pass->Stages[3].UseMatrix = 0;
    Pass->Stages[0].ColorOp = D3DTOP_MODULATE;
    Pass->Stages[0].ColorArg1 = D3DTA_TEXTURE;
    Pass->Stages[0].ColorArg2 = D3DTA_DIFFUSE;
    Pass->Stages[1].ColorOp = D3DTOP_MODULATE;
    Pass->Stages[1].ColorArg1 = D3DTA_TEXTURE;
    Pass->Stages[2].ColorOp = D3DTOP_MODULATE;
    Pass->Stages[2].ColorArg1 = D3DTA_TEXTURE;
    EnableLighting(0, 0, 0, 0, 0, FSphere(GMath_Zero, 0.f));
    Pass->StagesUsed = 4;
    CurrentState->NumPasses = 1;
    CurrentState->CommittedPass = 0;
    SetMaterialState(CurrentState->Passes[0], CurrentState->CullMode);

    UBitmapMaterial *Noise = Viewport->Actor->Level->pNoise0Gauss;
    RenDev->DeferredState.Textures[1] =
        CacheTexture(Noise->Get(Viewport->CurrentTime, Viewport)->GetRenderInterface())->Texture;
    RenDev->Direct3DDevice8->SetRenderTarget(RenDev->unk_30e1c, RenDev->unk_30e20);
    if (RenDev->unk_30e8c) {
        RenDev->DeferredState.Textures[0] = RenDev->unk_30e8c;
    } else {
        RenDev->DeferredState.Textures[0] = RenDev->unk_30e24;
    }
    RenDev->DeferredState.Textures[2] = GlowTexture;
    RenDev->DeferredState.Textures[3] = RenDev->GlowTextures[2];
    RenDev->DeferredState.PixelShader = RenDev->unk_30f34;

    FLOAT TileU = (FLOAT)SizeX / Noise->MaterialUSize();
    FLOAT TileV = (FLOAT)SizeY / Noise->MaterialVSize();
    FLOAT S, C;
    SinCos(appFrand(), &S, &C);
    FMatrix NoiseMatrix(
        C * TileU, S * TileV, 0.f, 0.f,
        -S * TileU, C * TileV, 0.f, 0.f,
        0.f, 0.f, 1.f, 0.f,
        appFrand(), appFrand(), 0.f, 1.f);

    Verts[0].Z = Verts[1].Z = Verts[2].Z = Verts[3].Z = 0.f;
    Verts[0].RHW = Verts[1].RHW = Verts[2].RHW = Verts[3].RHW = 0.9f;
    Verts[0].X = Verts[2].X = -0.5f;
    Verts[1].X = Verts[3].X = (FLOAT)SizeX - 0.5f;
    Verts[0].Y = Verts[1].Y = -0.5f;
    Verts[2].Y = Verts[3].Y = (FLOAT)SizeY - 0.5f;
    Verts[0].U0 = Verts[2].U0 = 0.f;
    Verts[1].U0 = Verts[3].U0 = 1.f;
    Verts[0].V0 = Verts[1].V0 = 0.f;
    Verts[2].V0 = Verts[3].V0 = 1.f;

    TransformCorner(Verts[0], 0.f, 0.f, NoiseMatrix);
    TransformCorner(Verts[1], 1.f, 0.f, NoiseMatrix);
    TransformCorner(Verts[2], 0.f, 1.f, NoiseMatrix);
    TransformCorner(Verts[3], 1.f, 1.f, NoiseMatrix);

    Verts[0].U2 = Verts[2].U2 = GlowRect.U1;
    Verts[1].U2 = Verts[3].U2 = GlowRect.U2;
    Verts[0].V2 = Verts[1].V2 = GlowRect.V1;
    Verts[2].V2 = Verts[3].V2 = GlowRect.V2;
    Verts[0].U3 = Verts[2].U3 = GlowRect.U1;
    Verts[1].U3 = Verts[3].U3 = GlowRect.U2;
    Verts[0].V3 = Verts[1].V3 = GlowRect.V1;
    Verts[2].V3 = Verts[3].V3 = GlowRect.V2;

    RenDev->DeferredState.SetStream(0, 0, 0);
    RenDev->DeferredState.VertexShader = D3DFVF_XYZRHW | D3DFVF_TEX4;
    RenDev->DeferredState.Commit();
    for (INT i = 0; i < 4; i++) {
        RenDev->Direct3DDevice8->SetTextureStageState(i, D3DTSS_MAGFILTER, D3DTEXF_LINEAR);
        RenDev->Direct3DDevice8->SetTextureStageState(i, D3DTSS_MINFILTER, D3DTEXF_LINEAR);
    }
    RenDev->Direct3DDevice8->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, Verts, sizeof(FScreenVertex));
    if (RenDev->LevelOfAnisotropy > 1) {
        for (INT i = 0; i < 4; i++) {
            RenDev->Direct3DDevice8->SetTextureStageState(i, D3DTSS_MAGFILTER,
                D3DTEXF_ANISOTROPIC);
            RenDev->Direct3DDevice8->SetTextureStageState(i, D3DTSS_MINFILTER,
                D3DTEXF_ANISOTROPIC);
        }
    }
    PopState();
}

// Scaffolding for the link, not part of the unit.
void Escape(const void *Pointer);

void Driver_63090(FD3DRenderInterface *RI, INT SizeX, INT SizeY)
{
    Escape(&GMalloc);
    RI->FD3DRenderInterface::DrawNightVision(SizeX, SizeY);
}
