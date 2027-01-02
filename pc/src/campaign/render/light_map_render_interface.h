// light_map_render_interface.h -- the render interface through which the shadows of a light map are drawn
#ifndef CAMPAIGN_RENDER_LIGHT_MAP_RENDER_INTERFACE_H
#define CAMPAIGN_RENDER_LIGHT_MAP_RENDER_INTERFACE_H

#include "render_interface_views.h"

class FBaseTexture;
class FRenderResource;
class UBitmapMaterial;
class UTexture;

// VIEW: the functions 72 to 120 of FRenderInterface, to be joined with render/render_interface.h. The name of the
// class is invented, those of the functions are as in d3d/d3d_render_interface.h.
class FDeviceRenderInterface : public FRenderInterface {
public:
    virtual UTexture *GetSharedTexture(INT Index) = 0;
    virtual void VirtualSlot73() {}
    virtual void VirtualSlot74(INT, INT) {}
    virtual void VirtualSlot75(INT Width, INT Height) {}
    virtual void VirtualSlot76(INT Width, INT Height) {}
    virtual void VirtualSlot77(INT Width, INT Height) {}
    virtual void VirtualSlot78() {}
    virtual void VirtualSlot79(INT Width, INT Height) {}
    virtual void VirtualSlot80() {}
    virtual void VirtualSlot81(INT, INT) {}
    virtual void VirtualSlot82(INT, INT, INT, INT) {}
    virtual void VirtualSlot83(INT, INT) {}
    virtual bool VirtualSlot84() { return false; }
    virtual void VirtualSlot85(bool) {}
    virtual void VirtualSlot86(INT, INT) {}
    virtual void VirtualSlot87(INT, INT) {}
    virtual void VirtualSlot88() = 0;
    virtual void VirtualSlot89() = 0;
    virtual void VirtualSlot90() = 0;
    virtual void VirtualSlot91() = 0;
    virtual void VirtualSlot92(INT Value1, INT Value2) = 0;
    virtual void VirtualSlot93(INT Value1, INT Value2) = 0;
    virtual void VirtualSlot94(INT Value1, INT Value2, INT Value3) = 0;
    virtual void VirtualSlot95(bool) {}
    virtual void VirtualSlot96(const FMatrix &) {}
    virtual void VirtualSlot97(INT) {}
    virtual void VirtualSlot98(INT) {}
    virtual bool VirtualSlot99() = 0;
    virtual UBOOL VirtualSlot100() { return 0; }
    virtual INT VirtualSlot101() { return 0; }
    virtual void VirtualSlot102(INT, INT, INT, INT) {}
    virtual void VirtualSlot103(INT, INT, INT, INT) {}
    virtual void VirtualSlot104(UBitmapMaterial *Texture) = 0;
    virtual void VirtualSlot105(UBOOL) {}
    virtual void VirtualSlot106(INT, INT) {}
    virtual void VirtualSlot107(INT, INT) {}
    virtual void VirtualSlot108(INT Width, INT Height) {}
    virtual void VirtualSlot109(INT) {}
    virtual void VirtualSlot110() {}
    virtual void VirtualSlot111(FBaseTexture *) {}
    virtual void VirtualSlot112(FBaseTexture *) {}
    virtual void VirtualSlot113(FRenderResource *) {}
    virtual INT VirtualSlot114(FBaseTexture *, INT, INT) { return 0; }
    virtual INT VirtualSlot115() { return 0; }
    virtual INT VirtualSlot116(INT) { return 0; }
    virtual void VirtualSlot117(INT) {}
    virtual INT VirtualSlot118() = 0;
    virtual INT VirtualSlot119() = 0;
    virtual void VirtualSlot120() {}
};

// Takes over the state of another render interface and passes the calls on to it, but for the materials: everything is
// drawn in one colour. The other one gets its state back at the end. 0x1a8 bytes (table 0x110da2c8). The name is
// invented.
class FLightMapRenderInterface : public FDeviceRenderInterface {
public:
    FRenderInterface *RI;           // 0x1a4

    FLightMapRenderInterface(FRenderInterface *InRI);               // 0x1b4360
    ~FLightMapRenderInterface();                                    // 0x1b47b0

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
    virtual bool SetSecondPass(USCX_reflection_material *Material,
        FMaterialPass *Pass) { return false; }
    virtual bool SetSecondPass(USCX_particle_material *Material,
        FMaterialPass *Pass) { return false; }
    virtual bool SetSecondPass(USCX_glow_material *Material, FMaterialPass *Pass) { return false; }
    virtual bool SetSecondPass(USCX_glass_material *Material, FMaterialPass *Pass) { return false; }
    virtual bool SetSecondPass(USCX_basic_material *Material, FMaterialPass *Pass) { return false; }
    virtual void VirtualSlot50(INT Value1, INT Value2);
    virtual void SetVertexShaderMatrices(const FLOAT *Values, INT Count);
    virtual void SetPassIndex(INT Index);
    virtual void VirtualSlot59(const FMatrix &Matrix);
    virtual void VirtualSlot60(const FMatrix &Matrix);
    virtual void VirtualSlot61(const FMatrix &Matrix);
    virtual void SetShadowLight(FDynamicLight *Light);
    virtual void VirtualSlot63();
    virtual void VirtualSlot64(const FFourNumbers &Value);
    virtual void VirtualSlot66(INT Value);
    virtual void VirtualSlot67();
    virtual void SetPassKind(INT Kind);
    virtual void SetPointSize(FLOAT Size);
    virtual void VirtualSlot70(INT Value);
    virtual INT VirtualSlot71();
    virtual UTexture *GetSharedTexture(INT Index);
    virtual void VirtualSlot88();
    virtual void VirtualSlot89();
    virtual void VirtualSlot90();
    virtual void VirtualSlot91();
    virtual void VirtualSlot92(INT Value1, INT Value2);
    virtual void VirtualSlot93(INT Value1, INT Value2);
    virtual void VirtualSlot94(INT Value1, INT Value2, INT Value3);
    virtual bool VirtualSlot99();
    virtual void VirtualSlot104(UBitmapMaterial *Texture);
    virtual INT VirtualSlot118();
    virtual INT VirtualSlot119();
};

#endif // CAMPAIGN_RENDER_LIGHT_MAP_RENDER_INTERFACE_H
