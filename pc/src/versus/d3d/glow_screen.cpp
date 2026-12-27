// glow_screen.cpp -- the screen effect that adds the glow to the picture
#include "../build.h"
#include "glow_screen.h"

extern "C" double __cdecl cos(double);

#define PI 3.1415926535897932f
#define D3DFVF_TEX2 0x200

inline FLOAT appCos(FLOAT Value) { return (FLOAT)cos(Value); }

// A corner of the screen with the texture coordinates of the picture and of the glow.
struct FGlowScreenVertex {
    FLOAT X, Y, Z, RHW;
    FLOAT U0, V0;
    FLOAT U1, V1;
};

// A corner of the screen with the texture coordinates of two pictures and two glows.
struct FCrossEyedVertex {
    FLOAT X, Y, Z, RHW;
    FLOAT U0, V0;
    FLOAT U1, V1;
    FLOAT U2, V2;
    FLOAT U3, V3;
};

// FAKEMATCH: the original is FSphere(GMath_Zero, 0.f), whose constructors take the vector by value here.
// Those of versus/math/core_math.h take a reference, which other functions need for their bytes. The
// names of these two are invented.
inline FPlane PlaneAt(FVector V, FLOAT W)
{
    return FPlane(V, W);
}

inline FSphere SphereAt(FVector V, FLOAT W)
{
    return FSphere(PlaneAt(V, W));
}

/*
================
FD3DRenderInterface::DrawGlow
================
*/
void FD3DRenderInterface::DrawGlow()
{
    PushState();
    ReleasePasses();
    CurrentState->Passes[0] = MaterialStates.Get(&DefaultMaterialState);
    CurrentState->Passes[0]->TwoSided = 1;
    CurrentState->Passes[0]->StagesUsed = 4;
    CurrentState->Passes[0]->ZTest = 0;
    CurrentState->Passes[0]->ZWrite = 0;
    SetMaterialState(CurrentState->Passes[0], CurrentState->CullMode);
    CurrentState->NumPasses = 1;

    IDirect3DTexture8 *GlowTexture = 0;
    FTextureRect GlowRect;
    FPlane Color;
    if (Viewport->Actor->DoGlow & 3) {
        if (Viewport->Actor->FlashColor.A == 0) {
            Glow(0, &GlowTexture, RenDev->unk_30e24, &GlowRect,
                Viewport->Actor->Level->GlowThreshold / 255.f, 0);
        } else {
            FLOAT Alpha = Viewport->Actor->FlashColor.A / 255.f;
            Color = FPlane(Viewport->Actor->FlashColor.R / 255.f,
                Viewport->Actor->FlashColor.G / 255.f, Viewport->Actor->FlashColor.B / 255.f, 1.f);
            FPlane Scaled;
            if (Viewport->Actor->FlashColor.A < 128) {
                Scaled.Set(Color.X * Alpha, Color.Y * Alpha, Color.Z * Alpha, Color.W * Alpha);
                Color = Scaled;
                Color.W = 1.f - Alpha;
            } else {
                FLOAT White = Alpha - 0.5f;
                FLOAT Scale = (1.5f - Alpha) * 0.5f;
                Scaled.Set(Color.X * Scale, Color.Y * Scale, Color.Z * Scale, Color.W * Scale);
                Color = FPlane(White * 1.3f, White * 1.3f, White * 1.3f, 1.f) + Scaled;
                Color.W = Scale;
            }
            Glow(2, &GlowTexture, RenDev->unk_30e24, &GlowRect,
                Viewport->Actor->Level->GlowThreshold / 255.f, &Color);
        }
    }

    FD3DMaterialState *Pass = CurrentState->Passes[0];
    Pass->ZTest = 0;
    Pass->ZWrite = 0;
    Pass->TwoSided = 1;
    Pass->AlphaBlending = 0;
    Pass->AlphaTest = 0;
    Pass->SrcBlend = 2;
    Pass->DestBlend = 1;
    Pass->Stages[0].Texture = 0;
    Pass->Stages[1].Texture = 0;
    Pass->Stages[2].Texture = 0;
    Pass->Stages[3].Texture = 0;
    Pass->Stages[0].AddressU = D3DTADDRESS_CLAMP;
    Pass->Stages[0].AddressV = D3DTADDRESS_CLAMP;
    Pass->Stages[1].AddressU = D3DTADDRESS_CLAMP;
    Pass->Stages[1].AddressV = D3DTADDRESS_CLAMP;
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
    Setup->EnableLighting(this, 0, 1, 0, 0, SphereAt(GMath_Zero, 0.f));
    if (Viewport->Actor->DoGlow & 3) {
        Pass->StagesUsed = 2;
    } else {
        Pass->StagesUsed = 4;
    }
    CurrentState->NumPasses = 1;
    CurrentState->CommittedPass = 0;
    SetMaterialState(CurrentState->Passes[0], CurrentState->CullMode);

    RenDev->Direct3DDevice8->SetRenderTarget(RenDev->unk_30e1c, RenDev->unk_30e20);
    RenDev->DeferredState.AlphaBlendEnable = 0;

    if (Viewport->Actor->CrossEyedFactor == 0.f) {
        RenDev->DeferredState.Textures[0] = RenDev->unk_30e24;
        if (Viewport->Actor->DoGlow & 3) {
            RenDev->DeferredState.Textures[1] = GlowTexture;
        }

        FGlowScreenVertex Verts[4];
        Verts[0].Z = Verts[1].Z = Verts[2].Z = Verts[3].Z = 0.f;
        Verts[0].RHW = Verts[1].RHW = Verts[2].RHW = Verts[3].RHW = 0.9f;
        Verts[0].X = Verts[2].X = -0.5f;
        Verts[1].X = Verts[3].X = Viewport->SizeX * Viewport->ScaleX - 0.5f;
        Verts[0].Y = Verts[1].Y = -0.5f;
        Verts[2].Y = Verts[3].Y = Viewport->SizeY * Viewport->ScaleY - 0.5f;
        Verts[0].U0 = Verts[2].U0 = 0.f;
        Verts[1].U0 = Verts[3].U0 = 1.f;
        Verts[0].V0 = Verts[1].V0 = 0.f;
        Verts[2].V0 = Verts[3].V0 = 1.f;
        if (Viewport->Actor->DoGlow & 3) {
            Verts[0].U1 = Verts[2].U1 = GlowRect.U1;
            Verts[1].U1 = Verts[3].U1 = GlowRect.U2;
            Verts[0].V1 = Verts[1].V1 = GlowRect.V1;
            Verts[2].V1 = Verts[3].V1 = GlowRect.V2;
            if (Viewport->Actor->DoGlow & 2) {
                RenDev->DeferredState.PixelShader = RenDev->unk_30f88;
            } else if (Viewport->Actor->FlashColor.A == 0) {
                RenDev->DeferredState.PixelShader = RenDev->unk_30f80;
            } else {
                RenDev->DeferredState.PixelShader = RenDev->unk_30f84;
                RenDev->DeferredState.SetPixelShaderConstants(&Color);
            }
        } else {
            RenDev->DeferredState.PixelShader = RenDev->unk_30f7c;
        }

        RenDev->DeferredState.SetStream(0, 0, 0);
        RenDev->DeferredState.VertexShader = D3DFVF_XYZRHW | D3DFVF_TEX2;
        RenDev->DeferredState.Commit();
        for (INT i = 0; i < 4; i++) {
            RenDev->Direct3DDevice8->SetTextureStageState(i, D3DTSS_MAGFILTER, D3DTEXF_LINEAR);
            RenDev->Direct3DDevice8->SetTextureStageState(i, D3DTSS_MINFILTER, D3DTEXF_LINEAR);
        }
        RenDev->Direct3DDevice8->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, Verts,
            sizeof(FGlowScreenVertex));
    } else {
        RenDev->DeferredState.Textures[0] = RenDev->unk_30e24;
        RenDev->DeferredState.Textures[1] = RenDev->unk_30e24;
        if (Viewport->Actor->DoGlow & 3) {
            RenDev->DeferredState.Textures[2] = GlowTexture;
            RenDev->DeferredState.Textures[3] = GlowTexture;
        }

        FCrossEyedVertex Verts[4];
        Verts[0].Z = Verts[1].Z = Verts[2].Z = Verts[3].Z = 0.f;
        Verts[0].RHW = Verts[1].RHW = Verts[2].RHW = Verts[3].RHW = 0.9f;
        Verts[0].X = Verts[2].X = -0.5f;
        Verts[1].X = Verts[3].X = Viewport->SizeX * Viewport->ScaleX - 0.5f;
        Verts[0].Y = Verts[1].Y = -0.5f;
        Verts[2].Y = Verts[3].Y = Viewport->SizeY * Viewport->ScaleY - 0.5f;

        FLOAT Shift = (20.f * appCos(Viewport->CurrentTime * 0.6f * PI) +
            5.f * appCos(Viewport->CurrentTime * 1.5364f * PI) + 50.f) *
            Viewport->Actor->CrossEyedFactor * (1.f / 640.f);
        FLOAT GlowWidth = 0.f;
        if (Viewport->Actor->DoGlow & 3) {
            GlowWidth = GlowRect.U2 - GlowRect.U1;
        }
        Verts[0].U0 = Verts[2].U0 = 0.f;
        Verts[1].U0 = Verts[3].U0 = 1.f - Shift;
        Verts[0].V0 = Verts[1].V0 = 0.f;
        Verts[2].V0 = Verts[3].V0 = 1.f;
        if (Viewport->Actor->DoGlow & 3) {
            Verts[0].U2 = Verts[2].U2 = GlowRect.U1;
            Verts[1].U2 = Verts[3].U2 = GlowRect.U2 - GlowWidth * Shift;
            Verts[0].V2 = Verts[1].V2 = GlowRect.V1;
            Verts[2].V2 = Verts[3].V2 = GlowRect.V2;
        }

        Shift = (20.f * appCos(Viewport->CurrentTime * 0.3f * 3.f * PI) +
            5.f * appCos((Viewport->CurrentTime + 0.13f) * 1.5364f * PI) + 50.f) *
            Viewport->Actor->CrossEyedFactor * (1.f / 640.f);
        Verts[0].U1 = Verts[2].U1 = Shift;
        Verts[1].U1 = Verts[3].U1 = 1.f;
        Verts[0].V1 = Verts[1].V1 = 0.f;
        Verts[2].V1 = Verts[3].V1 = 1.f;
        if (Viewport->Actor->DoGlow & 3) {
            Verts[0].U3 = Verts[2].U3 = GlowRect.U1 + GlowWidth * Shift;
            Verts[1].U3 = Verts[3].U3 = GlowRect.U2;
            Verts[0].V3 = Verts[1].V3 = GlowRect.V1;
            Verts[2].V3 = Verts[3].V3 = GlowRect.V2;
            if (Viewport->Actor->DoGlow & 2) {
                RenDev->DeferredState.PixelShader = RenDev->unk_30f94;
            } else {
                RenDev->DeferredState.PixelShader = RenDev->unk_30f90;
            }
        } else {
            RenDev->DeferredState.PixelShader = RenDev->unk_30f8c;
        }

        RenDev->DeferredState.SetStream(0, 0, 0);
        RenDev->DeferredState.VertexShader = D3DFVF_XYZRHW | D3DFVF_TEX4;
        RenDev->DeferredState.Commit();
        for (INT i = 0; i < 4; i++) {
            RenDev->Direct3DDevice8->SetTextureStageState(i, D3DTSS_MAGFILTER, D3DTEXF_LINEAR);
            RenDev->Direct3DDevice8->SetTextureStageState(i, D3DTSS_MINFILTER, D3DTEXF_LINEAR);
        }
        RenDev->Direct3DDevice8->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, Verts,
            sizeof(FCrossEyedVertex));
    }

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

void Driver_66010(FD3DRenderInterface *RI)
{
    Escape(&GMalloc);
    RI->FD3DRenderInterface::DrawGlow();
}
