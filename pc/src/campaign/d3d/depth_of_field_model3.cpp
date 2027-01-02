// depth_of_field_model3.cpp -- makes the far parts of a finished frame soft, with model 3 shaders
#include "../actor/controllers.h"
#include "d3d_globals.h"
#include "d3d_resources.h"
#include "depth_of_field.h"
#include "tone_mapping.h"

// FD3DDepthOfField::ShrinkScene3: draws a part of the scene into a smaller target, from four points
// for each pixel. The start in Y has no effect. The name is invented.
void FD3DDepthOfField::ShrinkScene3(UINT X, UINT Y, UINT Width, UINT Height, UINT TargetWidth,
                                    UINT TargetHeight, IDirect3DTexture9 *Source,
                                    IDirect3DSurface9 *Target)
{
    RenDev->SetQuadStreams();
    RenDev->SetVertexShader3(11, 5);
    RenDev->SetPlainPixelShader3(2);
    RenDev->SetRenderState(D3DSI_CullMode, D3DCULL_NONE);
    RenDev->SetRenderState(D3DSI_ZEnable, 0);
    RenDev->SetRenderState(D3DSI_StencilEnable, 0);
    SetTargets(Target, 0);
    SetViewport(0, 0, TargetWidth, TargetHeight);
    RenDev->SetTexture(0, Source);
    RenDev->SetSamplerState(0, D3DSI_AddressU, D3DTADDRESS_CLAMP);
    RenDev->SetSamplerState(0, D3DSI_AddressV, D3DTADDRESS_CLAMP);

    FLOAT ScaleX = Width / (FLOAT)RenDev->TargetWidth;
    FLOAT ScaleY = -(Height / (FLOAT)RenDev->TargetHeight);
    FLOAT Left = (X / (FLOAT)RenDev->TargetWidth) + (0.5f * (1.f / (FLOAT)RenDev->TargetWidth));
    FLOAT Top = (Height / (FLOAT)RenDev->TargetHeight) +
                (0.5f * (1.f / (FLOAT)RenDev->TargetHeight));
    FLOAT X0 = (-1.f * (1.f / (FLOAT)RenDev->TargetWidth));
    FLOAT X1 = (1.f * (1.f / (FLOAT)RenDev->TargetWidth));
    FLOAT Y0 = (-1.f * (1.f / (FLOAT)RenDev->TargetHeight));
    FLOAT Y1 = (1.f * (1.f / (FLOAT)RenDev->TargetHeight));
    FLOAT Offsets[4][4] = {
        { ScaleX, ScaleY, X0 + Left, Y0 + Top },
        { ScaleX, ScaleY, X1 + Left, Y0 + Top },
        { ScaleX, ScaleY, X0 + Left, Y1 + Top },
        { ScaleX, ScaleY, X1 + Left, Y1 + Top }
    };
    RenDev->SetVertexShaderConstants(20, Offsets[0], 4);
    FLOAT DepthRadius = Viewport->Actor->Level->SM3S_DepthRadius;
    if (RenDev->VirtualSlot91())
        SetPixelConstant(0, 0.25f / DepthRadius, 0.25f / DepthRadius, 0.f, 0.25f);
    else
        SetPixelConstant(0, 0.25f, 0.25f, 0.f, 0.25f);
    SetPixelConstant(1, 1.f, 1.f / 256.f, 0.f, 0.f);
    RenDev->DrawIndexedPrimitive(D3DPT_TRIANGLELIST, 0, 4, 0, 2);

    RenDev->SetTexture(0, 0);
    RenDev->SetRenderState(D3DSI_ZEnable, 1);
    RenDev->SetRenderState(D3DSI_StencilEnable, 1);
    RenDev->SetSamplerState(0, D3DSI_AddressU, D3DTADDRESS_WRAP);
    RenDev->SetSamplerState(0, D3DSI_AddressV, D3DTADDRESS_WRAP);
}

// One step of FD3DDepthOfField::DrawMask3. The names are invented.
struct FMaskPass {
    IDirect3DSurface9 *Target;
    UINT Size;
    IDirect3DTexture9 *Source;
    UINT SourceSize;
    FLOAT Near;                 // where the four points for each pixel are
    FLOAT Far;
    INT Shader;
};

// FD3DDepthOfField::DrawMask3: finds the parts of the small scene that must be soft and spreads
// them a little. The result is the second of the second set of blur textures. The name is invented.
void FD3DDepthOfField::DrawMask3(UINT Size, IDirect3DTexture9 *Source)
{
    RenDev->SetQuadStreams();
    RenDev->SetVertexShader3(11, 5);
    RenDev->SetRenderState(D3DSI_CullMode, D3DCULL_NONE);
    RenDev->SetRenderState(D3DSI_ZEnable, 0);
    RenDev->SetRenderState(D3DSI_StencilEnable, 0);
    RenDev->SetSamplerState(0, D3DSI_AddressU, D3DTADDRESS_CLAMP);
    RenDev->SetSamplerState(0, D3DSI_AddressV, D3DTADDRESS_CLAMP);
    UD3DRenderDevice *Render = RenDev;
    FMaskPass Passes[2] = {
        { Render->BlurSurfaces[1], 128, Source, Size, 1.f / Size, 1.f / Size, 1 },
        { Render->BlurSurfaces2[1], 128, Render->BlurTextures[1], 128, 0.f, 1.f / 128.f, 3 }
    };
    SetPixelConstant(1, 0.2f / 255.f, 254.8f / 255.f, 0.f, 0.f);
    for (INT i = 0; i < 2; i++) {
        RenDev->SetTexture(0, 0);
        RenDev->SetPlainPixelShader3(Passes[i].Shader);
        SetTargets(Passes[i].Target, 0);
        SetViewport(0, 0, Passes[i].Size, Passes[i].Size);
        RenDev->SetTexture(0, Passes[i].Source);
        FLOAT Offsets[4][4] = {
            { 1.f, -1.f, Passes[i].Near, 1.f + Passes[i].Near },
            { 1.f, -1.f, Passes[i].Far, 1.f + Passes[i].Near },
            { 1.f, -1.f, Passes[i].Near, 1.f + Passes[i].Far },
            { 1.f, -1.f, Passes[i].Far, 1.f + Passes[i].Far }
        };
        RenDev->SetVertexShaderConstants(20, Offsets[0], 4);
        RenDev->DrawIndexedPrimitive(D3DPT_TRIANGLELIST, 0, 4, 0, 2);
    }
    RenDev->SetTexture(0, 0);
    RenDev->SetRenderState(D3DSI_ZEnable, 1);
    RenDev->SetRenderState(D3DSI_StencilEnable, 1);
    RenDev->SetSamplerState(0, D3DSI_AddressU, D3DTADDRESS_WRAP);
    RenDev->SetSamplerState(0, D3DSI_AddressV, D3DTADDRESS_WRAP);
}

// FD3DRenderInterface::Unk_398e50: makes the far parts of the frame soft, in one pass with a mask.
void FD3DRenderInterface::Unk_398e50()
{
    FD3DDepthOfField *This = (FD3DDepthOfField *)this;
    IDirect3DTexture9 *Scene = RenDev->SceneCopy;
    IDirect3DTexture9 *SmallScene = RenDev->unk_4c04;
    IDirect3DSurface9 *SmallSurface = RenDev->unk_4c08;
    IDirect3DTexture9 *Mask = RenDev->BlurTextures2[1];
    UINT X = GUnk_11230370;
    UINT Width = Viewport->SizeX;
    UINT Height = Viewport->SizeY;
    UINT Y = GUnk_1123036c;
    VirtualSlot75(Width, Height);
    This->ShrinkScene3(X, Y, Width, Height, 256, 256, Scene, SmallSurface);
    This->DrawMask3(256, SmallScene);
    VirtualSlot79(Width, Height);
    RenDev->SetRenderState(D3DSI_CullMode, D3DCULL_NONE);
    RenDev->SetRenderState(D3DSI_ZEnable, 0);
    RenDev->SetRenderState(D3DSI_StencilEnable, 0);
    RenDev->SetQuadStreams();
    RenDev->SetVertexShader3(11, 5);
    This->SetVertexConstant(20, Width / (FLOAT)RenDev->TargetWidth,
                            -(Height / (FLOAT)RenDev->TargetHeight),
                            (X / (FLOAT)RenDev->TargetWidth) + (0.5f / (FLOAT)RenDev->TargetWidth),
                            (Height / (FLOAT)RenDev->TargetHeight) +
                                (0.5f / (FLOAT)RenDev->TargetHeight));
    D3DXVECTOR4 Small;
    RenDev->SetVertexShaderConstants(21, &GetQuadTransform(&Small, 256, 256, 0, 0)->x, 1);
    RenDev->SetVertexShaderConstants(22, &GetQuadTransform(&Small, 128, 128, 0, 0)->x, 1);

    // The points around a pixel, on a disk, and how much each of them counts
    ALevelInfo *Level = Viewport->Actor->Level;
    FLOAT Radius = Level->SM3S_DiskRadius * (1.f / 256.f);
    FLOAT DiskDepthScale = Level->SM3S_DiskDepthScale;
    FLOAT DiskDepthBias = Level->SM3S_DiskDepthBias;
    FLOAT Points[4][4];
    FLOAT Weights[2][4];
    SetPoint(Points[0], Weights[0], 0, Radius, 0.f, 0.f);
    SetPoint(Points[0], Weights[0], 1, Radius, 0.527837f, -0.085868f);
    SetPoint(Points[0], Weights[0], 2, Radius, -0.040088f, 0.536087f);
    SetPoint(Points[0], Weights[0], 3, Radius, -0.670445f, -0.179949f);
    SetPoint(Points[0], Weights[0], 4, Radius, -0.419418f, -0.616039f);
    SetPoint(Points[0], Weights[0], 5, Radius, 0.440453f, -0.639399f);
    SetPoint(Points[0], Weights[0], 6, Radius, -0.757088f, 0.349334f);
    SetPoint(Points[0], Weights[0], 7, Radius, 0.574619f, 0.685879f);
    RenDev->SetPixelShaderConstants(0, Points[0], 4);
    RenDev->SetPixelShaderConstants(4, Weights[0], 2);
    if (RenDev->VirtualSlot91()) {
        This->SetPixelConstant(7, Level->SM3S_DepthRadius, 0.1f, 0.f, 0.f);
        This->SetPixelConstant(9, 1.f / Level->SM3S_DepthRadius,
                               1.f / (Level->SM3S_DepthRadius * 256.f), 0.f, 0.f);
    } else {
        This->SetPixelConstant(7, 1.f, 0.1f, 1.f / Level->SM3S_DepthRadius, 0.f);
        This->SetPixelConstant(9, 1.f, 1.f / 256.f, 0.f, 0.f);
    }
    This->SetPixelConstant(6, 0.001f, 0.f, 0.f, 0.f);
    This->SetPixelConstant(8, DiskDepthScale, DiskDepthBias, Level->SM3S_BlendDepthScale,
                           Level->SM3S_BlendDepthBias);
    RenDev->SetTexture(0, Scene);
    RenDev->SetTexture(1, SmallScene);
    RenDev->SetTexture(2, Mask);
    RenDev->SetSamplerState(0, D3DSI_MinFilter, D3DTEXF_POINT);
    RenDev->SetSamplerState(0, D3DSI_MagFilter, D3DTEXF_POINT);
    RenDev->SetSamplerState(2, D3DSI_MinFilter, D3DTEXF_POINT);
    RenDev->SetSamplerState(2, D3DSI_MagFilter, D3DTEXF_POINT);
    RenDev->SetSamplerState(0, D3DSI_AddressU, D3DTADDRESS_CLAMP);
    RenDev->SetSamplerState(0, D3DSI_AddressV, D3DTADDRESS_CLAMP);
    RenDev->SetSamplerState(1, D3DSI_AddressU, D3DTADDRESS_CLAMP);
    RenDev->SetSamplerState(1, D3DSI_AddressV, D3DTADDRESS_CLAMP);
    RenDev->SetSamplerState(2, D3DSI_AddressU, D3DTADDRESS_CLAMP);
    RenDev->SetSamplerState(2, D3DSI_AddressV, D3DTADDRESS_CLAMP);
    if (RenDev->VirtualSlot91())
        RenDev->SetPlainPixelShader3(23);
    else
        RenDev->SetPlainPixelShader3(24);
    This->DrawQuad();

    RenDev->SetRenderState(D3DSI_ZEnable, 1);
    RenDev->SetRenderState(D3DSI_StencilEnable, 1);
    RenDev->SetRenderState(D3DSI_ColorWriteEnable, 0xf);
    RenDev->SetSamplerState(0, D3DSI_MinFilter, D3DTEXF_LINEAR);
    RenDev->SetSamplerState(0, D3DSI_MagFilter, D3DTEXF_LINEAR);
    RenDev->SetSamplerState(2, D3DSI_MinFilter, D3DTEXF_LINEAR);
    RenDev->SetSamplerState(2, D3DSI_MagFilter, D3DTEXF_LINEAR);
    RenDev->SetSamplerState(0, D3DSI_AddressU, D3DTADDRESS_WRAP);
    RenDev->SetSamplerState(0, D3DSI_AddressV, D3DTADDRESS_WRAP);
    RenDev->SetSamplerState(1, D3DSI_AddressU, D3DTADDRESS_WRAP);
    RenDev->SetSamplerState(1, D3DSI_AddressV, D3DTADDRESS_WRAP);
    RenDev->SetSamplerState(2, D3DSI_AddressU, D3DTADDRESS_WRAP);
    RenDev->SetSamplerState(2, D3DSI_AddressV, D3DTADDRESS_WRAP);
}
