// simple_passes.cpp -- passes that show all surfaces in one way, whatever their material is
#include "d3d_material_passes.h"
#include "shader_vectors.h"

// The cull mode of a pass. The name is invented.
static __forceinline D3DCULL GetCullMode(UD3DRenderDevice *RenDev, INT Side)
{
    return RenDev->RenderInterface.bMirrored ? GMirroredCullModes[Side] : GCullModes[Side];
}

// FD3DRenderInterface::UsesSecondTarget, here in line. The name is invented.
static __forceinline bool HasSecondTarget(FD3DRenderInterface *RI)
{
    return RI->RenDev->ShaderLevel >= 2 && RI->RenDev->ShaderLevel < 4 && RI->unk_4b0;
}

// VIEW: part of FD3DRenderInterface, to be joined with d3d/d3d_render_interface.h. The names are invented.
class FD3DPassDrawer : public FD3DRenderInterface {
public:
    void DrawWires(FMaterialPass *Pass, const FColor &Color);
    void DrawLayers(FMaterialPass *Pass);
    void DrawDepth(FMaterialPass *Pass, bool UseDepth);
    void DrawColor(FMaterialPass *Pass, const FColor &Color);
    void DrawTexture(FMaterialPass *Pass, UBitmapMaterial *Texture, bool Masked, INT AlphaRef);
};

// FD3DRenderInterface::VirtualSlot51: draws the edges of the triangles in one color.
void FD3DPassDrawer::DrawWires(FMaterialPass *Pass, const FColor &Color)
{
    if (PassIndex)
        return;
    UD3DRenderDevice *RenDev = this->RenDev;
    RenDev->SetRenderState(D3DSI_FillMode, D3DFILL_WIREFRAME);
    RenDev->SetVertexShader(35, Pass->Kind);
    RenDev->SetPlainPixelShader(42);
    D3DXVECTOR4 Value(Color.R * (1.f / 255.f), Color.G * (1.f / 255.f), Color.B * (1.f / 255.f),
                      Color.A * (1.f / 255.f));
    RenDev->SetPixelShaderConstants(0, &Value.x, 1);
    RenDev->SetRenderState(D3DSI_CullMode, GetCullMode(RenDev, Pass->unk_10));
    RenDev->SetRenderState(D3DSI_ColorWriteEnable, 7);
    Pass->Draw(this);
    RenDev->SetRenderState(D3DSI_ColorWriteEnable, 15);
    RenDev->SetRenderState(D3DSI_FillMode, D3DFILL_SOLID);
    RenDev->SetRenderState(D3DSI_ZFunc, D3DCMP_LESSEQUAL);
}

// FD3DRenderInterface::VirtualSlot53: adds a dark gray for each surface, so that places with many layers become bright.
void FD3DPassDrawer::DrawLayers(FMaterialPass *Pass)
{
    if (PassIndex)
        return;
    UD3DRenderDevice *RenDev = this->RenDev;
    RenDev->SetRenderState(D3DSI_ZWriteEnable, 0);
    RenDev->SetRenderState(D3DSI_AlphaBlendEnable, 1);
    RenDev->SetRenderState(D3DSI_SrcBlend, D3DBLEND_ONE);
    RenDev->SetRenderState(D3DSI_DestBlend, D3DBLEND_ONE);
    RenDev->SetRenderState(D3DSI_CullMode, GetCullMode(RenDev, Pass->unk_10));
    RenDev->SetVertexShader(35, Pass->Kind);
    RenDev->SetPlainPixelShader(42);
    RenDev->SetPixelShaderConstant(0, 15.f / 255.f, 15.f / 255.f, 15.f / 255.f, 1.f);
    Pass->Draw(this);
    RenDev->SetRenderState(D3DSI_ZWriteEnable, 1);
    RenDev->SetRenderState(D3DSI_AlphaBlendEnable, 0);
}

// FD3DRenderInterface::VirtualSlot54: draws a surface in white, with or without the depth buffer.
void FD3DPassDrawer::DrawDepth(FMaterialPass *Pass, bool UseDepth)
{
    if (PassIndex)
        return;
    UD3DRenderDevice *RenDev = this->RenDev;
    RenDev->SetVertexShader(34, Pass->Kind);
    SetVertexVector(this->RenDev, 0x14, D3DXVECTOR4(1.f, 1.f, 1.f, 1.f));
    RenDev->SetPlainPixelShader(48);
    if (!UseDepth)
        RenDev->SetRenderState(D3DSI_ZEnable, 0);
    RenDev->SetRenderState(D3DSI_ColorWriteEnable, 7);
    Pass->Draw(this);
    RenDev->SetRenderState(D3DSI_ColorWriteEnable, 15);
    if (!UseDepth)
        RenDev->SetRenderState(D3DSI_ZEnable, 1);
}

// FD3DRenderInterface::VirtualSlot49: draws a surface in one color, in black while only the depth counts.
void FD3DPassDrawer::DrawColor(FMaterialPass *Pass, const FColor &Color)
{
    if (PassIndex)
        return;
    UD3DRenderDevice *RenDev = this->RenDev;
    bool OnlyDepth = PassKind == 1;
    RenDev->SetVertexShader(35, Pass->Kind);
    if (HasSecondTarget(this))
        RenDev->SetPixelShaderFamily(36);
    else
        RenDev->SetPlainPixelShader(42);
    RenDev->SetRenderState(D3DSI_CullMode, GetCullMode(RenDev, Pass->unk_10));
    if (Color.A < 255 && !OnlyDepth) {
        RenDev->SetRenderState(D3DSI_ZWriteEnable, 0);
        RenDev->SetRenderState(D3DSI_AlphaBlendEnable, 1);
        RenDev->SetRenderState(D3DSI_SrcBlend, D3DBLEND_INVSRCALPHA);
        RenDev->SetRenderState(D3DSI_DestBlend, D3DBLEND_SRCALPHA);
    } else if (HasSecondTarget(this)) {
        RenDev->SetRenderState(D3DSI_AlphaBlendEnable, 1);
        RenDev->SetRenderState(D3DSI_SrcBlend, D3DBLEND_ONE);
        RenDev->SetRenderState(D3DSI_DestBlend, D3DBLEND_ZERO);
    }
    D3DXVECTOR4 Value(Color.R * (1.f / 255.f), Color.G * (1.f / 255.f), Color.B * (1.f / 255.f),
                      Color.A * (1.f / 255.f));
    if (OnlyDepth)
        SetVector(Value, 0.f, 0.f, 0.f, 0.f);
    RenDev->SetPixelShaderConstants(0, &Value.x, 1);
    if (HasSecondTarget(this)) {
        ScaleVector(Value, 0.25f);
        RenDev->SetPixelShaderConstants(1, &Value.x, 1);
    }
    if (HasSecondTarget(this)) {
        RenDev->SetRenderState(D3DSI_SeparateAlphaBlendEnable, 1);
        RenDev->SetRenderState(D3DSI_SrcBlendAlpha, D3DBLEND_ZERO);
        RenDev->SetRenderState(D3DSI_DestBlendAlpha, D3DBLEND_ONE);
    } else {
        RenDev->SetRenderState(D3DSI_ColorWriteEnable, 7);
    }
    Pass->Draw(this);
    if (HasSecondTarget(this))
        RenDev->SetRenderState(D3DSI_SeparateAlphaBlendEnable, 0);
    else
        RenDev->SetRenderState(D3DSI_ColorWriteEnable, 15);
    RenDev->SetRenderState(D3DSI_ZWriteEnable, 1);
    RenDev->SetRenderState(D3DSI_AlphaBlendEnable, 0);
}

// FD3DRenderInterface::VirtualSlot55: draws a surface with one texture, with holes where the texture is clear.
void FD3DPassDrawer::DrawTexture(FMaterialPass *Pass, UBitmapMaterial *Texture, bool Masked, INT AlphaRef)
{
    RenDev->SetRenderState(D3DSI_CullMode, D3DCULL_NONE);
    if (Masked) {
        RenDev->SetRenderState(D3DSI_AlphaTestEnable, 1);
        RenDev->SetRenderState(D3DSI_AlphaFunc, D3DCMP_GREATER);
        RenDev->SetRenderState(D3DSI_AlphaRef, AlphaRef);
    }
    if (VirtualSlot100()) {
        RenDev->SetRenderState(D3DSI_AlphaBlendEnable, 1);
        RenDev->SetRenderState(D3DSI_SrcBlend, D3DBLEND_ONE);
        RenDev->SetRenderState(D3DSI_DestBlend, D3DBLEND_ZERO);
        RenDev->SetRenderState(D3DSI_SeparateAlphaBlendEnable, 1);
        RenDev->SetRenderState(D3DSI_SrcBlendAlpha, D3DBLEND_ZERO);
        RenDev->SetRenderState(D3DSI_DestBlendAlpha, D3DBLEND_ZERO);
    }
    RenDev->SetTexture(0, GetTexture(Texture)->Texture);
    RenDev->SetVertexShader(36, 11);
    SetVertexVector(RenDev, 0x14, D3DXVECTOR4(1.f, 1.f, 1.f, 1.f));
    RenDev->SetVertexShaderConstants(12, GIdentityTransform.M[0], 2);
    if (HasSecondTarget(this))
        RenDev->SetPixelShaderFamily(42);
    else
        RenDev->SetPlainPixelShader(49);
    Pass->Draw(this);
    RenDev->SetTexture(0, 0);
    RenDev->SetVertexShaderConstants(12, RenDev->TextureTransforms[0], 2);
    if (Masked)
        RenDev->SetRenderState(D3DSI_AlphaTestEnable, 0);
    if (VirtualSlot100()) {
        RenDev->SetRenderState(D3DSI_AlphaBlendEnable, 0);
        RenDev->SetRenderState(D3DSI_SeparateAlphaBlendEnable, 0);
    }
}
