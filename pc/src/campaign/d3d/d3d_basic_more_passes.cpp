// d3d_basic_more_passes.cpp -- the second and the third pass of the basic material
#include "../actor/lights.h"
#include "../materials/color_conversion.h"
#include "../render/dynamic_light.h"
#include "d3d_basic_material.h"
#include "d3d_material_passes.h"
#include "shader_vectors.h"

// Blend: a value between two others. The name is invented.
static inline BYTE Blend(BYTE First, BYTE Second, FLOAT Alpha)
{
    return (BYTE)(First * (1.f - Alpha) + Second * Alpha);
}

// FD3DRenderInterface::SetSecondPass: a basic material writes its depth where its texture is not open.
bool FD3DRenderInterface::SetSecondPass(USCX_basic_material *Material, FMaterialPass *Pass)
{
    UD3DRenderDevice *Device = RenDev;
    BYTE Levels[3] = { Material->PunchThroughLevel, Material->StateWet.PunchThroughLevel,
                       Material->StateRain.PunchThroughLevel };
    BYTE AlphaRef = Blend(Levels[unk_160.First], Levels[unk_160.Second], unk_160.Alpha);
    Device->SetTextureTransform(0, Material->BaseTransform);
    FD3DDepthPassOptions Options(GetTexture(Material->Base ? Material->Base : GetSharedTexture(1))->Texture, AlphaRef);
    if (PassIndex == 1) {
        if (Device->HasShadowMaps) {
            Options.SetBias(4.f, 2.f);
            DrawDepthPass(this, Pass, Options);
        } else {
            FDynamicLight *Light = ShadowLight;
            ALight *Actor = Light->Actor;
            FLOAT Scale = 1.f / (Light->ShadowDistance + 1.1920929e-07f);
            Options.SlopeScale = Scale * Actor->ShadowBiasSlopeScale;
            Options.DepthBias = Actor->ShadowBiasOffset;
            DrawShadowMapPass(this, Pass, Options);
        }
    } else {
        DrawDepthPass(this, Pass, Options);
    }
    if (Material->BaseTransform)
        Device->ResetTextureTransform(0);
    return true;
}

// FD3DRenderInterface::SetThirdPass: draws the room behind a basic material, as one sees it through its holes.
void FD3DRenderInterface::SetThirdPass(USCX_basic_material *Material, FMaterialPass *Pass)
{
    UD3DRenderDevice *Device = RenDev;
    INT Mode = StencilMode;
    SetStencilMode(6);
    Device->SetVertexShader(90, Pass->Kind);
    if (UsesSecondTarget())
        RenDev->SetPixelShaderFamily(39);
    else
        RenDev->SetPlainPixelShader(46);
    IDirect3DBaseTexture9 *Interior =
        GetTexture(Material->Interior ? Material->Interior : GetSharedTexture(21))->Texture;
    IDirect3DBaseTexture9 *Normal =
        GetTexture(Material->InteriorNormal ? Material->InteriorNormal : GetSharedTexture(4))->Texture;
    Device->SetTexture(0, Interior);
    Device->SetTexture(1, Normal);
    Device->SetTextureTransform(0, Material->InteriorTransform);
    Device->SetTextureTransform(1, Material->InteriorNormalTransform);
    SetPixelColor(Device, 0, FGetHSV(Material->DiffuseHue, Material->DiffuseSaturation, Material->DiffuseBrightness));
    Pass->Draw(this);
    if (Material->InteriorNormalTransform)
        Device->ResetTextureTransform(1);
    if (Material->InteriorTransform)
        Device->ResetTextureTransform(0);
    SetStencilMode(Mode);
}
