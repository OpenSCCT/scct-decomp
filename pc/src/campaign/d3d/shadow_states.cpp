// shadow_states.cpp -- the states of the device while the shadow of a light is added to the scene
#include "../actor/lights.h"
#include "../render/dynamic_light.h"
#include "d3d_render_device.h"
#include "d3d_resources.h"
#include "shader_vectors.h"

// VIEW: part of FD3DRenderInterface, to be joined with d3d/d3d_render_interface.h. The names are invented.
class FD3DShadowDrawer : public FD3DRenderInterface {
public:
    void StartShadow(FDynamicLight *Light);
    void EndShadow();
};

// FD3DRenderInterface::VirtualSlot67: gives the textures and the states back that VirtualSlot66 changed.
void FD3DShadowDrawer::EndShadow()
{
    if (!RenDev->HasShadowMaps) {
        RenDev->SetSamplerState(0, D3DSI_MinFilter, D3DTEXF_LINEAR);
        RenDev->SetSamplerState(0, D3DSI_MagFilter, D3DTEXF_LINEAR);
        RenDev->SetSamplerState(0, D3DSI_AddressU, D3DTADDRESS_WRAP);
        RenDev->SetSamplerState(0, D3DSI_AddressV, D3DTADDRESS_WRAP);
        RenDev->SetSamplerState(3, D3DSI_MinFilter, D3DTEXF_LINEAR);
        RenDev->SetSamplerState(3, D3DSI_MagFilter, D3DTEXF_LINEAR);
    }
    RenDev->SetSamplerState(0, D3DSI_MinFilter, D3DTEXF_LINEAR);
    RenDev->SetSamplerState(0, D3DSI_MagFilter, D3DTEXF_LINEAR);
    RenDev->SetSamplerState(0, D3DSI_AddressU, D3DTADDRESS_WRAP);
    RenDev->SetSamplerState(0, D3DSI_AddressV, D3DTADDRESS_WRAP);
    RenDev->SetSamplerState(1, D3DSI_MinFilter, D3DTEXF_LINEAR);
    RenDev->SetSamplerState(1, D3DSI_MagFilter, D3DTEXF_LINEAR);
    RenDev->SetSamplerState(1, D3DSI_AddressU, D3DTADDRESS_WRAP);
    RenDev->SetSamplerState(1, D3DSI_AddressV, D3DTADDRESS_WRAP);
    RenDev->SetSamplerState(2, D3DSI_AddressU, D3DTADDRESS_WRAP);
    RenDev->SetSamplerState(2, D3DSI_AddressV, D3DTADDRESS_WRAP);
    RenDev->SetStageState(1, D3DSI_TextureTransformFlags, 0);
    RenDev->SetStageState(2, D3DSI_TextureTransformFlags, 0);
    RenDev->SetRenderState(D3DSI_AlphaBlendEnable, 0);
    RenDev->SetRenderState(D3DSI_ZWriteEnable, 1);
    if (VirtualSlot99())
        RenDev->SetRenderState(D3DSI_SeparateAlphaBlendEnable, 0);
    else
        RenDev->SetRenderState(D3DSI_ColorWriteEnable, 15);
}

// FD3DRenderInterface::VirtualSlot66: hands the shadow map of a light to the device and chooses the shader that
// compares the depths.
void FD3DShadowDrawer::StartShadow(FDynamicLight *Light)
{
    ALight *Actor = Light->Actor;
    UTexture *Ramp = GetSharedTexture(1);
    UTexture *Spot = Actor->SpotTexture ? Actor->SpotTexture : Ramp;
    RenDev->SetTexture(0, GetTexture(Ramp)->Texture);
    RenDev->SetSamplerState(0, D3DSI_MinFilter, D3DTEXF_POINT);
    RenDev->SetSamplerState(0, D3DSI_MagFilter, D3DTEXF_POINT);
    RenDev->SetSamplerState(0, D3DSI_AddressU, D3DTADDRESS_BORDER);
    RenDev->SetTexture(2, GetTexture(Spot)->Texture);
    RenDev->SetSamplerState(2, D3DSI_AddressU, D3DTADDRESS_BORDER);
    RenDev->SetSamplerState(2, D3DSI_AddressV, D3DTADDRESS_BORDER);
    RenDev->SetStageState(2, D3DSI_TextureTransformFlags, D3DTTFF_PROJECTED);
    if (RenDev->HasShadowMaps) {
        if (VirtualSlot99()) {
            if (RenDev->ShaderLevel >= 4) {
                if (RenDev->HasFetch4)
                    RenDev->SetPlainPixelShader3(18);
                else
                    RenDev->SetPlainPixelShader3(17);
            } else {
                if (RenDev->HasFetch4)
                    RenDev->SetPixelShaderFamily(32);
                else
                    RenDev->SetPixelShaderFamily(33);
            }
        } else {
            if (RenDev->HasFetch4)
                RenDev->SetPixelShaderFamily(31);
            else
                RenDev->SetPlainPixelShader(38);
        }
        SetPixelVector(RenDev, 2, D3DXVECTOR4(1.f, 1.f, 1.f, Actor->ShadowsTurnOffDistance > 0.f ? Light->unk_90 : 0.f));
        RenDev->SetTexture(1, RenDev->ShadowMap);
    } else {
        if (VirtualSlot99()) {
            if (RenDev->ShaderLevel >= 4)
                RenDev->SetPlainPixelShader3(16);
            else
                RenDev->SetPixelShaderFamily(30);
        } else {
            RenDev->SetPlainPixelShader(36);
        }
        SetPixelVector(RenDev, 2, D3DXVECTOR4(0.f, 0.f, 0.f, Actor->ShadowsTurnOffDistance > 0.f ? Light->unk_90 : 0.f));
        RenDev->SetTexture(1, RenDev->ShadowMapColorTexture);
        RenDev->SetTexture(3, GetTexture(GetSharedTexture(5))->Texture);
        RenDev->SetSamplerState(3, D3DSI_MinFilter, D3DTEXF_POINT);
        RenDev->SetSamplerState(3, D3DSI_MagFilter, D3DTEXF_POINT);
    }
    if (!VirtualSlot99() || !RenDev->HasShadowMaps) {
        RenDev->SetSamplerState(1, D3DSI_MinFilter, D3DTEXF_POINT);
        RenDev->SetSamplerState(1, D3DSI_MagFilter, D3DTEXF_POINT);
    }
    RenDev->SetSamplerState(1, D3DSI_AddressU, D3DTADDRESS_BORDER);
    RenDev->SetSamplerState(1, D3DSI_AddressV, D3DTADDRESS_BORDER);
    RenDev->SetStageState(1, D3DSI_TextureTransformFlags, D3DTTFF_PROJECTED);
    if (VirtualSlot99()) {
        RenDev->SetRenderState(D3DSI_SrcBlend, D3DBLEND_ONE);
        RenDev->SetRenderState(D3DSI_DestBlend, D3DBLEND_ZERO);
        RenDev->SetRenderState(D3DSI_SeparateAlphaBlendEnable, 1);
        RenDev->SetRenderState(D3DSI_SrcBlendAlpha, D3DBLEND_ONE);
        RenDev->SetRenderState(D3DSI_DestBlendAlpha, D3DBLEND_ONE);
    } else {
        RenDev->SetRenderState(D3DSI_ColorWriteEnable, 8);
        RenDev->SetRenderState(D3DSI_SrcBlend, D3DBLEND_ONE);
        RenDev->SetRenderState(D3DSI_DestBlend, D3DBLEND_ONE);
    }
    RenDev->SetRenderState(D3DSI_ZWriteEnable, 0);
}
