// d3d_material_passes.cpp -- the passes that all materials share, and the materials that only hand on to others
#include "../render/dynamic_light.h"
#include "../render/surface_constants.h"
#include "d3d_material_passes.h"

// FD3DRenderInterface::SetSecondPass: a reflection material only writes its depth.
bool FD3DRenderInterface::SetSecondPass(USCX_reflection_material *Material, FMaterialPass *Pass)
{
    FD3DDepthPassOptions Options;
    DrawDepthPass(this, Pass, Options);
    return true;
}

// FD3DRenderInterface::SetSecondPass: particles have no second pass.
bool FD3DRenderInterface::SetSecondPass(USCX_particle_material *Material, FMaterialPass *Pass)
{
    return false;
}

// Whether a material that has or lacks a property belongs to a pass that is or is not for it. The name is invented.
static inline bool MatchesPass(bool Property, INT PassType, INT Wanted)
{
    return Property == (PassType == Wanted);
}

// FD3DRenderInterface::SetMaterial: a combined material gives the pass to each of its parts that belongs to it.
void FD3DRenderInterface::SetMaterial(USCX_combine_material *Material, FMaterialPass *Pass)
{
    for (INT i = 0; i < 5; i++) {
        UMaterial *Part = Material->Materials[i];
        if (Part) {
            if ((PassKind != 0xb && (MatchesPass(Part->IsTranslucent(), PassType, 2) || MatchesPass(Part->WritesDepth(), PassType, 1)))
                || (PassKind == 0xb && Part->IsSelfLit())) {
                if (Part->CastsShadow() || PassIndex == 0)
                    Material->Materials[i]->SetupPass(this, Pass);
            }
        }
    }
}

// FD3DRenderInterface::SetMaterial: a state material gives the pass to the material of the state.
void FD3DRenderInterface::SetMaterial(USCX_state_material *Material, FMaterialPass *Pass)
{
    UMaterial *Part = Material->GetStateMaterial(Pass);
    if (Part) {
        if ((PassKind != 0xb && (MatchesPass(Part->IsTranslucent(), PassType, 2) || MatchesPass(Part->WritesDepth(), PassType, 1)))
            || (PassKind == 0xb && Part->IsSelfLit())) {
            if (Part->CastsShadow() || PassIndex == 0)
                Part->SetupPass(this, Pass);
        }
    }
}

// FD3DRenderInterface::SetMaterial: only the depth, for the passes that need nothing else of a material.
void FD3DRenderInterface::SetMaterial(USCX_depth_material *Material, FMaterialPass *Pass)
{
    INT Side = Pass->unk_10;
    RenDev->SetRenderState(D3DSI_CullMode, RenDev->RenderInterface.bMirrored ? GMirroredCullModes[Side] : GCullModes[Side]);
    if (PassKind == 1) {
        Material->OriginalMaterial->SetupSecondPass(this, Pass);
        return;
    }
    switch (PassIndex) {
    case 1:
        DrawShadowCaster(this, Pass, Material->OriginalMaterial);
        break;
    case 2:
        DrawReflectedDepth(this, Pass, Material->OriginalMaterial);
        break;
    }
}

// DrawShadowCaster: the material writes its depth as the light sees it. The name is invented.
void DrawShadowCaster(FD3DRenderInterface *RI, FMaterialPass *Pass, UMaterial *Material)
{
    UD3DRenderDevice *RenDev = RI->RenDev;
    const FMatrix &World = RI->State.Transforms[0];
    const FMatrix &Light = RI->unk_58;
    FPlane Position(World.M[0][0] * Light.M[0][2] + World.M[0][1] * Light.M[1][2] + World.M[0][2] * Light.M[2][2] + World.M[0][3] * Light.M[3][2],
                    World.M[1][0] * Light.M[0][2] + World.M[1][1] * Light.M[1][2] + World.M[1][2] * Light.M[2][2] + World.M[1][3] * Light.M[3][2],
                    World.M[2][0] * Light.M[0][2] + World.M[2][1] * Light.M[1][2] + World.M[2][2] * Light.M[2][2] + World.M[2][3] * Light.M[3][2],
                    World.M[3][0] * Light.M[0][2] + World.M[3][1] * Light.M[1][2] + World.M[3][2] * Light.M[2][2] + World.M[3][3] * Light.M[3][2]);
    RI->VirtualSlot64(Position);
    INT Side = Pass->unk_10;
    RenDev->SetRenderState(D3DSI_CullMode, RenDev->RenderInterface.bMirrored ? GMirroredCullModes[Side] : GCullModes[Side]);
    Material->SetupSecondPass(RI, Pass);
}

// DrawShadowMapPass: writes the distance to the light into a shadow map of colors, for devices that have no depth
// textures. The name is invented.
void DrawShadowMapPass(FD3DRenderInterface *RI, FMaterialPass *Pass, const FD3DDepthPassOptions &Options)
{
    UD3DRenderDevice *RenDev = RI->RenDev;
    FLOAT Range = *(FLOAT *)&RI->unk_12c;
    RenDev->SetVertexShader(85, Pass->Kind);
    RenDev->SetVertexShaderConstants(0x14, &RI->unk_11c.X, 1);
    RenDev->SetVertexShaderConstant(0x15, Range, 0.f, Options.SlopeScale * (1.f / 256.f),
                                    Options.DepthBias * (1.f / 256.f));
    RenDev->SetTexture(3, RI->GetTexture(RI->GetSharedTexture(5))->Texture);
    RenDev->SetSamplerState(3, D3DSI_MinFilter, D3DTEXF_POINT);
    RenDev->SetSamplerState(3, D3DSI_MagFilter, D3DTEXF_POINT);
    if (Options.AlphaRef > 0 && Options.Mask) {
        RenDev->SetPixelShader(RenDev->PlainPixelShaders[70]);
        RenDev->SetTexture(0, Options.Mask);
        RenDev->SetRenderState(D3DSI_AlphaTestEnable, 1);
        RenDev->SetRenderState(D3DSI_AlphaRef, Options.AlphaRef);
        RenDev->SetRenderState(D3DSI_AlphaFunc, D3DCMP_GREATEREQUAL);
    } else {
        RenDev->SetPixelShader(RenDev->PlainPixelShaders[69]);
    }
    Pass->Draw(RI);
    RenDev->SetSamplerState(3, D3DSI_MinFilter, D3DTEXF_LINEAR);
    RenDev->SetSamplerState(3, D3DSI_MagFilter, D3DTEXF_LINEAR);
    RenDev->SetRenderState(D3DSI_AlphaTestEnable, 0);
}

// DrawDepthPass: writes the depth, for a depth texture with the bias of the light. The name is invented.
void DrawDepthPass(FD3DRenderInterface *RI, FMaterialPass *Pass, const FD3DDepthPassOptions &Options)
{
    UD3DRenderDevice *RenDev = RI->RenDev;
    FLOAT Depth[4];
    bool Masked = false;
    if (Options.AlphaRef && Options.Mask) {
        RenDev->SetTexture(0, Options.Mask);
        RenDev->SetRenderState(D3DSI_AlphaTestEnable, 1);
        RenDev->SetRenderState(D3DSI_AlphaRef, Options.AlphaRef);
        RenDev->SetRenderState(D3DSI_AlphaFunc, D3DCMP_GREATEREQUAL);
        Masked = true;
    }
    switch (RI->PassKind) {
    default: {
        bool Biased = Options.DepthBias != 0.f || Options.SlopeScale != 0.f;
        if (Biased) {
            FLOAT Scale = RenDev->unk_4cbc * (1.f / 512.f);
            RenDev->SetRenderState(D3DSI_DepthBias, FloatBits(Options.DepthBias / RenDev->ShadowDepthScale));
            RenDev->SetRenderState(D3DSI_SlopeScaleDepthBias, FloatBits(Scale * Options.SlopeScale));
        }
        RenDev->SetVertexShader(93, Pass->Kind);
        RenDev->SetPixelShader(RenDev->PlainPixelShaders[Masked ? 46 : 42]);
        RenDev->SetPixelShaderConstant(0, 0.f, 0.f, 0.f, 1.f);
        RenDev->SetRenderState(D3DSI_ColorWriteEnable, 0);
        Pass->Draw(RI);
        RenDev->SetRenderState(D3DSI_ColorWriteEnable, 0xf);
        if (Biased) {
            RenDev->SetRenderState(D3DSI_DepthBias, FloatBits(0.f));
            RenDev->SetRenderState(D3DSI_SlopeScaleDepthBias, FloatBits(0.f));
        }
        break;
    }
    case 1: {
        const FMatrix &World = RI->State.Transforms[0];
        const FMatrix &View = RI->State.Transforms[2];
        FLOAT X = View.M[0][2], Y = View.M[1][2], Z = View.M[2][2], W = View.M[3][2];
        IDirect3DDevice9 *Device = RenDev->Device;
        Depth[0] = (World.M[0][0] * X + World.M[0][1] * Y + World.M[0][2] * Z + World.M[0][3] * W) * 0.0010001f;
        Depth[1] = (World.M[1][0] * X + World.M[1][1] * Y + World.M[1][2] * Z + World.M[1][3] * W) * 0.0010001f;
        Depth[2] = (World.M[2][0] * X + World.M[2][1] * Y + World.M[2][2] * Z + World.M[2][3] * W) * 0.0010001f;
        Depth[3] = (World.M[3][0] * X + World.M[3][1] * Y + World.M[3][2] * Z + World.M[3][3] * W) * 0.0010001f - 0.00010001f;
        Device->SetVertexShaderConstantF(0x14, Depth, 1);
        RenDev->SetVertexShader(93, Pass->Kind);
        RenDev->SetPixelShader(RenDev->PlainPixelShaders[Masked ? 70 : 69]);
        RenDev->SetTexture(3, RI->GetTexture(RI->GetSharedTexture(16))->Texture);
        RenDev->SetRenderState(D3DSI_ColorWriteEnable, RI->VirtualSlot99() ? 0 : 7);
        Pass->Draw(RI);
        RenDev->SetRenderState(D3DSI_ColorWriteEnable, 0xf);
        break;
    }
    }
    RenDev->SetRenderState(D3DSI_AlphaTestEnable, 0);
}
