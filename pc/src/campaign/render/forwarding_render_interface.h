// forwarding_render_interface.h -- a render interface that passes its calls on to another one
#ifndef CAMPAIGN_RENDER_FORWARDING_RENDER_INTERFACE_H
#define CAMPAIGN_RENDER_FORWARDING_RENDER_INTERFACE_H

#include "render_interface_views.h"

// Takes over the state of another render interface and passes the calls on to it. Going out of
// scope restores the state the other one had. 0x1a8 bytes (table 0x110cc590). The name is
// invented.
class FForwardingRenderInterface : public FRenderInterface {
public:
    FRenderInterface *RI;           // 0x1a4

    FForwardingRenderInterface(FRenderInterface *InRI);             // 0xa85b0
    ~FForwardingRenderInterface();                                  // 0xa8bd0

    virtual void PushState();
    virtual void PopState();
    virtual void SetRenderTarget(FRenderTarget *RenderTarget);
    virtual void SetViewport(INT X, INT Y, INT Width, INT Height);
    virtual void GetViewport(INT &X, INT &Y, INT &Width, INT &Height);
    virtual void Clear(UBOOL UseColor, FColor Color, UBOOL UseDepth, FLOAT Depth,
        UBOOL UseStencil, DWORD Stencil);
    virtual void VirtualSlot6(INT Value1, INT Value2);
    virtual void VirtualSlot7(INT Value1, INT Value2);
    virtual void VirtualSlot8(INT Value1, INT Value2, INT Value3);
    virtual bool VirtualSlot9(DWORD &Value);
    virtual void SetCullMode(INT Mode);
    virtual void SetFog(UBOOL Enable, FLOAT Start, FLOAT End, BYTE unused_1, FColor Color,
        BYTE unused_2);
    virtual void GetFog(UBOOL &Enable, FLOAT &Start, FLOAT &End, BYTE &unused_1, FColor &Color,
        BYTE &unused_2);
    virtual void SetTransform(INT Type, const FMatrix &Matrix, FLOAT Value3, FLOAT Value4);
    virtual void SetVertexStreams(FVertexStream **Streams, DWORD Count,
        FIndexBuffer *IndexBuffer, INT BaseVertexIndex);
    virtual INT SetDynamicStream(FVertexStream *Stream, FIndexBuffer *IndexBuffer,
        bool bDynamicIndices);
    virtual void DrawPrimitive(INT Type, INT FirstVertex, INT Count);
    virtual void DrawIndexedPrimitive(INT Type, INT FirstIndex, INT Count, INT MinIndex,
        INT MaxIndex);
    virtual void SetMirroredView(bool Mirrored);
    virtual void SetStencilMode(INT Mode);
    virtual void SetMaterial(USCX_STM_basic_material *Material, FMaterialPass *Pass);
    virtual void SetMaterial(USCX_CHR_basic_material *Material, FMaterialPass *Pass);
    virtual void SetMaterial(USCX_BSP_basic_material *Material, FMaterialPass *Pass);
    virtual void SetMaterial(USCX_ALL_unlit_material *Material, FMaterialPass *Pass);
    virtual void SetMaterial(USCX_volumetric_material *Material, FMaterialPass *Pass);
    virtual void SetMaterial(USCX_unlit_material *Material, FMaterialPass *Pass);
    virtual void SetMaterial(USCX_skin_material *Material, FMaterialPass *Pass);
    virtual void SetMaterial(USCX_reflection_material *Material, FMaterialPass *Pass);
    virtual void SetMaterial(USCX_gui_material *Material, FMaterialPass *Pass);
    virtual void SetMaterial(USCX_glow_material *Material, FMaterialPass *Pass);
    virtual void SetMaterial(USCX_glass_material *Material, FMaterialPass *Pass);
    virtual void SetMaterial(USCX_eev_material *Material, FMaterialPass *Pass);
    virtual void SetMaterial(USCX_depth_material *Material, FMaterialPass *Pass);
    virtual void SetMaterial(USCX_combine_material *Material, FMaterialPass *Pass);
    virtual void SetMaterial(USCX_basic_material *Material, FMaterialPass *Pass);
    virtual bool SetSecondPass(USCX_reflection_material *Material, FMaterialPass *Pass);
    virtual bool SetSecondPass(USCX_particle_material *Material, FMaterialPass *Pass);
    virtual bool SetSecondPass(USCX_glow_material *Material, FMaterialPass *Pass);
    virtual bool SetSecondPass(USCX_glass_material *Material, FMaterialPass *Pass);
    virtual bool SetSecondPass(USCX_basic_material *Material, FMaterialPass *Pass);
    virtual void VirtualSlot49(INT Value1, INT Value2);
    virtual void VirtualSlot50(INT Value1, INT Value2);
    virtual void VirtualSlot51(INT Value1, INT Value2);
    virtual void VirtualSlot52(INT Value1);
    virtual void VirtualSlot54(INT Value1, INT Value2);
    virtual void VirtualSlot55(INT Value1, INT Value2, INT Value3, INT Value4);
    virtual void SetVertexShaderMatrices(const FLOAT *Values, INT Count);
    virtual INT VirtualSlot57(INT Value1);
    virtual void SetPassIndex(INT Index);
    virtual void VirtualSlot59(const FMatrix &Matrix);
    virtual void VirtualSlot60(const FMatrix &Matrix);
    virtual void VirtualSlot61(const FMatrix &Matrix);
    virtual void SetShadowLight(FDynamicLight *Light);
    virtual void VirtualSlot63();
    virtual void VirtualSlot64(const FFourNumbers &Value);
    virtual void VirtualSlot66(INT Value1);
    virtual void VirtualSlot67();
    virtual void SetPassKind(INT Kind);
    virtual void SetPointSize(FLOAT Size);
    virtual void VirtualSlot70(INT Value);
    virtual INT VirtualSlot71();
};

#endif // CAMPAIGN_RENDER_FORWARDING_RENDER_INTERFACE_H
