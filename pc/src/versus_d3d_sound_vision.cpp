// versus_d3d_sound_vision.cpp -- the screen effect that shows the picture through blurred light,
// noise and the sound vision background
//
// The names of the member function and of the inline helpers are invented. The script class
// LevelInfo names the background and the noise texture.
#include "versus_build.h"
#include "versus_d3d_sound_vision.h"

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

    D3DXVECTOR4() {}
};

extern "C" D3DXVECTOR4 *__stdcall D3DXVec2Transform(D3DXVECTOR4 *Out, const D3DXVECTOR2 *V,
    const FMatrix *M);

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

// Turns, scales and moves one corner of the noise texture.
__forceinline void TransformUV(const FMatrix &M, const FLOAT &InU, const FLOAT &InV, FLOAT &U,
    FLOAT &V)
{
    D3DXVECTOR2 In(InU, InV);
    D3DXVECTOR4 Transformed;
    D3DXVec2Transform(&Transformed, &In, &M);
    U = Transformed.x;
    V = Transformed.y;
}

// A corner of a screen-filling quad with three sets of texture coordinates.
struct FSoundVisionVertex {
    FLOAT X, Y, Z, RHW;
    FLOAT U0, V0;
    FLOAT U1, V1;
    FLOAT U2, V2;
};

/*
================
FD3DRenderInterface::DrawSoundVision

Shows the picture with its hot parts and blurred copies of it, under noise that turns at random and
the sound vision background.
================
*/
void FD3DRenderInterface::DrawSoundVision(INT SizeX, INT SizeY, UTexture *Texture)
{
    PushState();
    SizeX = (INT)(SizeX * Viewport->ScaleX);
    SizeY = (INT)(SizeY * Viewport->ScaleY);

    ReleasePasses();
    CurrentState->Passes[0] = MaterialStates.Get(&DefaultMaterialState);
    CurrentState->Passes[0]->TwoSided = 1;
    SetMaterialState(CurrentState->Passes[0], CurrentState->CullMode);
    CurrentState->NumPasses = 1;
    GlowHeat(SizeX, SizeY);
    CurrentState->CommittedPass = 0;
    SetMaterialState(CurrentState->Passes[0], CurrentState->CullMode);

    Blur(RenDev->GlowTextures[1], RenDev->unk_30e24, RenDev->GlowTextures[2], 0,
        &FScreenRect(0, 0, dat_10c78bc0, dat_10c78ba8), 0);
    Blur(RenDev->GlowTextures[3], RenDev->GlowTextures[2], RenDev->GlowTextures[4], 0, 0, 0);
    BlendTextures(0, 0, RenDev->unk_30e24, RenDev->GlowTextures[2], RenDev->GlowTextures[4], 200,
        128, 0);
    if (RenDev->unk_30e8c) {
        DrawToTexture(RenDev->unk_30e8c, RenDev->unk_30e24);
    }

    FD3DMaterialState *Pass = CurrentState->Passes[0];
    Pass->ZTest = 0;
    Pass->ZWrite = 0;
    Pass->AlphaBlending = 0;
    Pass->AlphaTest = 0;
    Pass->TwoSided = 1;
    Pass->Stages[0].AddressU = D3DTADDRESS_CLAMP;
    Pass->Stages[0].AddressV = D3DTADDRESS_CLAMP;
    Pass->Stages[1].AddressU = D3DTADDRESS_WRAP;
    Pass->Stages[1].AddressV = D3DTADDRESS_WRAP;
    Pass->Stages[2].AddressU = D3DTADDRESS_WRAP;
    Pass->Stages[2].AddressV = D3DTADDRESS_WRAP;
    Pass->Stages[3].AddressU = D3DTADDRESS_CLAMP;
    Pass->Stages[3].AddressV = D3DTADDRESS_CLAMP;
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
    Pass->Stages[0].ColorOp = D3DTOP_MODULATE;
    Pass->Stages[0].ColorArg1 = D3DTA_TEXTURE;
    Pass->Stages[0].ColorArg2 = D3DTA_DIFFUSE;
    Pass->Stages[1].ColorOp = D3DTOP_MODULATE;
    Pass->Stages[1].ColorArg1 = D3DTA_TEXTURE;
    Pass->Stages[2].ColorOp = D3DTOP_MODULATE;
    Pass->Stages[2].ColorArg1 = D3DTA_TEXTURE;
    EnableLighting(0, 1, 0, 0, 0, FSphere(GMath_Zero, 0.f));
    Pass->StagesUsed = 3;
    CurrentState->NumPasses = 1;
    CurrentState->CommittedPass = 0;
    SetMaterialState(CurrentState->Passes[0], CurrentState->CullMode);

    UBitmapMaterial *Noise = Viewport->Actor->Level->pNoise0Gauss;
    FD3DTexture *NoiseTexture =
        CacheTexture(Noise->Get(Viewport->CurrentTime, Viewport)->GetRenderInterface());
    RenDev->DeferredState.SetTexture(1, NoiseTexture->Texture);
    FD3DTexture *BackgroundTexture =
        CacheTexture(Viewport->Actor->Level->pSoundVisionBackground->Get(Viewport->CurrentTime,
            Viewport)->GetRenderInterface());
    RenDev->DeferredState.SetTexture(2, BackgroundTexture->Texture);
    RenDev->DeferredState.SetAlphaBlendEnable(0);
    if (RenDev->unk_30e8c) {
        RenDev->DeferredState.SetTexture(0, RenDev->unk_30e8c);
    } else {
        RenDev->DeferredState.SetTexture(0, RenDev->unk_30e24);
    }
    RenDev->DeferredState.SetPixelShader(RenDev->unk_30fb4);
    RenDev->Direct3DDevice8->SetRenderTarget(RenDev->unk_30e1c, RenDev->unk_30e20);

    FLOAT TileU = (FLOAT)SizeX / Noise->MaterialUSize();
    FLOAT TileV = (FLOAT)SizeY / Noise->MaterialVSize();
    FLOAT S, C;
    SinCos(appFrand(), &S, &C);
    FMatrix NoiseMatrix(
        C * TileU, S * TileV, 0.f, 0.f,
        -S * TileU, C * TileV, 0.f, 0.f,
        0.f, 0.f, 1.f, 0.f,
        appFrand(), appFrand(), 0.f, 1.f);

    FSoundVisionVertex Verts[4];
    Verts[0].Z = Verts[1].Z = Verts[2].Z = Verts[3].Z = 0.f;
    Verts[0].RHW = Verts[1].RHW = Verts[2].RHW = Verts[3].RHW = 0.9f;
    Verts[0].X = Verts[2].X = 0.f;
    Verts[1].X = Verts[3].X = (FLOAT)SizeX;
    Verts[0].Y = Verts[1].Y = 0.f;
    Verts[2].Y = Verts[3].Y = (FLOAT)SizeY;
    Verts[0].U0 = Verts[2].U0 = 0.f;
    Verts[1].U0 = Verts[3].U0 = 1.f;
    Verts[0].V0 = Verts[1].V0 = 0.f;
    Verts[2].V0 = Verts[3].V0 = 1.f;

    TransformUV(NoiseMatrix, 0.f, 0.f, Verts[0].U1, Verts[0].V1);
    TransformUV(NoiseMatrix, 1.f, 0.f, Verts[1].U1, Verts[1].V1);
    TransformUV(NoiseMatrix, 0.f, 1.f, Verts[2].U1, Verts[2].V1);
    TransformUV(NoiseMatrix, 1.f, 1.f, Verts[3].U1, Verts[3].V1);

    Verts[0].U2 = Verts[2].U2 = 0.f;
    Verts[1].U2 = Verts[3].U2 = 80.f;
    Verts[0].V2 = Verts[1].V2 = 0.f;
    Verts[2].V2 = Verts[3].V2 = 60.f;

    RenDev->DeferredState.SetStream(0, 0, 0);
    RenDev->DeferredState.SetVertexShader(D3DFVF_XYZRHW | D3DFVF_TEX3);
    RenDev->DeferredState.Commit();
    for (INT i = 0; i < 4; i++) {
        RenDev->Direct3DDevice8->SetTextureStageState(i, D3DTSS_MAGFILTER, D3DTEXF_LINEAR);
        RenDev->Direct3DDevice8->SetTextureStageState(i, D3DTSS_MINFILTER, D3DTEXF_LINEAR);
    }
    RenDev->Direct3DDevice8->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, Verts,
        sizeof(FSoundVisionVertex));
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

void Driver_65680(FD3DRenderInterface *RI, INT SizeX, INT SizeY, UTexture *Texture)
{
    Escape(&GMalloc);
    RI->FD3DRenderInterface::DrawSoundVision(SizeX, SizeY, Texture);
}
