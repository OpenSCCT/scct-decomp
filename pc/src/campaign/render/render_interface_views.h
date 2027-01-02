// render_interface_views.h -- FRenderInterface with the type of its four numbers. Stands in for
// render_interface.h
#ifndef CAMPAIGN_RENDER_RENDER_INTERFACE_H      // the shared header with the same class
#define CAMPAIGN_RENDER_RENDER_INTERFACE_H

#include "../core/windows_types.h"
#include "../math/core_math.h"

class FRenderTarget;
struct FDynamicLight;
class FIndexBuffer;
class FVertexStream;
class USCX_ALL_unlit_material;
class USCX_BSP_basic_material;
class USCX_CHR_basic_material;
class USCX_STM_basic_material;
class USCX_basic_material;
class USCX_canvas_material;
class USCX_combine_material;
class USCX_decal_material;
class USCX_depth_material;
class USCX_eev_material;
class USCX_glass_material;
class USCX_glow_material;
class USCX_gui_material;
class USCX_particle_material;
class USCX_rain_material;
class USCX_reflection_material;
class USCX_skin_material;
class USCX_state_material;
class USCX_thermalvision_material;
class USCX_unlit_material;
class USCX_volumetric_material;
class USCX_water_material;

class FRenderInterface;

// One draw call as a material sees it. The derived classes know what to draw. All names are
// invented.
struct FMaterialPass {
    FMaterialPass(INT InKind, const void *InConstants, bool Option1, bool Option2);     // 0x1a4e00

    virtual ~FMaterialPass() {}
    virtual void VirtualSlot1(INT, INT) {}
    virtual void Draw(FRenderInterface *RI) = 0;

    INT Kind;                   // 0x4: 9 for the canvas
    const void *Constants;      // 0x8
    bool unk_c;
    bool unk_d;
    INT unk_10;                 // 1 at first
    INT unk_14;
    INT State;                  // 0x18: 0 the default look, 1 switched off, 2 damaged
};

// Two materials or numbers and how far the change from one to the other has come. The name is
// invented.
struct FRenderBlend {
    INT First;
    INT Second;
    FLOAT Alpha;
    FLOAT unk_c;
    FLOAT unk_10;

    FRenderBlend() : Alpha(0.f)
    {
        Second = First = 0;
        unk_10 = unk_c = 0;
    }
};

struct D3DXVECTOR4;

// Four numbers that are copied one by one, unlike an FPlane. The name is invented.
struct FFourNumbers {
    FLOAT X, Y, Z, W;
};

// VIEW: FRenderInterface, to be joined with render/render_interface.h Its functions carry the names
// of the Versus twin where the code agrees, the others are invented. 0x1a4 bytes (table
// 0x110cc3a8).
class FRenderInterface {
public:
    INT      unk_4;
    INT      unk_8;                 // 1 at first
    FMatrix  unk_c;
    INT      PassType;              // 0x4c: 1 at first
    INT      PassKind;  // 0x50: the FMaterialPass::Kind of the pass; 1 depth, 0xb state; unproved
    INT      PassIndex;             // 0x54
    FMatrix  unk_58;
    FMatrix  unk_98;
    FMatrix  unk_d8;
    FDynamicLight *ShadowLight;     // 0x118: whose shadow map the passes fill; the name is invented
    FFourNumbers unk_11c;
    INT      unk_12c;
    // 0x130: three for each quad of a gui material; the name is invented
    const D3DXVECTOR4 *QuadConstants;
    UINT     QuadCount;             // 0x134: the name is invented
    INT      unk_138;
    bool     bMirrored;             // 0x13c
    INT      unk_140;
    INT      unk_144;
    INT      unk_148;
    FRenderBlend unk_14c;
    FRenderBlend unk_160;
    FVector  unk_174;
    FVector  unk_180;
    FLOAT    unk_18c;
    INT      unk_190;
    INT      unk_194;
    INT      unk_198;
    INT      unk_19c;
    bool     unk_1a0;

    FRenderInterface();                                             // 0x1c4250

    void SetMirrored(bool Mirrored);                                // 0x1c4130
    // How far the rain has come in, 0 where it does not rain. The names are invented.
    FLOAT GetRainFade() const { return unk_198 ? unk_160.unk_c : 0.f; }
    FLOAT GetRainFade2() const { return unk_198 ? unk_160.unk_10 : 0.f; }

    // Draws with another blend for a while. The names are invented.
    void PushBlend(INT First, INT Second, FLOAT Alpha, FLOAT InUnkC, FLOAT InUnk10)  // 0x123240
    {
        unk_14c = unk_160;
        unk_160.First = First;
        unk_160.Second = Second;
        unk_160.Alpha = Alpha;
        unk_160.unk_c = InUnkC;
        unk_160.unk_10 = InUnk10;
    }
    void PopBlend() { unk_160 = unk_14c; }                          // 0x1232a0

    virtual void PushState() = 0;                                   // 0
    virtual void PopState() = 0;                                    // 1
    virtual void SetRenderTarget(FRenderTarget *RenderTarget) = 0;  // 2
    virtual void SetViewport(INT X, INT Y, INT Width, INT Height) = 0;          // 3
    virtual void GetViewport(INT &X, INT &Y, INT &Width, INT &Height) = 0;      // 4
    virtual void Clear(UBOOL UseColor, FColor Color, UBOOL UseDepth, FLOAT Depth, UBOOL UseStencil,
                       DWORD Stencil) = 0;                           // 5
    virtual void VirtualSlot6(INT, INT) = 0;
    virtual void VirtualSlot7(INT, INT) = 0;
    virtual void VirtualSlot8(INT, INT, INT) = 0;
    virtual bool VirtualSlot9(DWORD &Value) = 0;                    // 9
    virtual void SetCullMode(INT Mode) = 0;                         // 10
    // 11
    virtual void SetFog(UBOOL Enable, FLOAT Start, FLOAT End, BYTE unused_1, FColor Color,
        BYTE unused_2) = 0;
    // 12
    virtual void GetFog(UBOOL &Enable, FLOAT &Start, FLOAT &End, BYTE &unused_1, FColor &Color,
        BYTE &unused_2) = 0;
    virtual void SetTransform(INT Type, const FMatrix &Matrix, FLOAT, FLOAT) = 0;           // 13
    virtual void SetVertexStreams(FVertexStream **Streams, DWORD Count, FIndexBuffer *IndexBuffer,
                                  INT BaseVertexIndex) = 0;         // 14
    // 15: returns the first index, without an index buffer the first vertex
    virtual INT SetDynamicStream(FVertexStream *Stream, FIndexBuffer *IndexBuffer,
        bool bDynamicIndices) = 0;
    virtual void DrawPrimitive(INT Type, INT FirstVertex, INT Count) = 0;       // 16
    // 17
    virtual void DrawIndexedPrimitive(INT Type, INT FirstIndex, INT Count, INT MinIndex,
        INT MaxIndex) = 0;
    virtual void SetMirroredView(bool Mirrored) = 0;                // 18
    virtual void SetStencilMode(INT Mode) = 0;                      // 19

    // 41 down to 20: the shader for the first pass of a material
    virtual void SetMaterial(USCX_basic_material *Material, FMaterialPass *Pass) {}
    virtual void SetMaterial(USCX_canvas_material *Material, FMaterialPass *Pass) {}
    virtual void SetMaterial(USCX_combine_material *Material, FMaterialPass *Pass) {}
    virtual void SetMaterial(USCX_depth_material *Material, FMaterialPass *Pass) {}
    virtual void SetMaterial(USCX_decal_material *Material, FMaterialPass *Pass) {}
    virtual void SetMaterial(USCX_eev_material *Material, FMaterialPass *Pass) {}
    virtual void SetMaterial(USCX_glass_material *Material, FMaterialPass *Pass) {}
    virtual void SetMaterial(USCX_glow_material *Material, FMaterialPass *Pass) {}
    virtual void SetMaterial(USCX_gui_material *Material, FMaterialPass *Pass) {}
    virtual void SetMaterial(USCX_particle_material *Material, FMaterialPass *Pass) {}
    virtual void SetMaterial(USCX_rain_material *Material, FMaterialPass *Pass) {}
    virtual void SetMaterial(USCX_reflection_material *Material, FMaterialPass *Pass) {}
    virtual void SetMaterial(USCX_skin_material *Material, FMaterialPass *Pass) {}
    virtual void SetMaterial(USCX_state_material *Material, FMaterialPass *Pass) {}
    virtual void SetMaterial(USCX_thermalvision_material *Material, FMaterialPass *Pass) {}
    virtual void SetMaterial(USCX_unlit_material *Material, FMaterialPass *Pass) {}
    virtual void SetMaterial(USCX_volumetric_material *Material, FMaterialPass *Pass) {}
    virtual void SetMaterial(USCX_water_material *Material, FMaterialPass *Pass) {}
    virtual void SetMaterial(USCX_ALL_unlit_material *Material, FMaterialPass *Pass) {}
    virtual void SetMaterial(USCX_BSP_basic_material *Material, FMaterialPass *Pass) {}
    virtual void SetMaterial(USCX_CHR_basic_material *Material, FMaterialPass *Pass) {}
    virtual void SetMaterial(USCX_STM_basic_material *Material, FMaterialPass *Pass) {}

    // 46 down to 42: the second pass, for the materials that have one
    virtual bool SetSecondPass(USCX_basic_material *Material, FMaterialPass *Pass) = 0;
    virtual bool SetSecondPass(USCX_glass_material *Material, FMaterialPass *Pass) = 0;
    virtual bool SetSecondPass(USCX_glow_material *Material, FMaterialPass *Pass) = 0;
    // class unproved
    virtual bool SetSecondPass(USCX_particle_material *Material, FMaterialPass *Pass) = 0;
    virtual bool SetSecondPass(USCX_reflection_material *Material, FMaterialPass *Pass) = 0;
    virtual void SetThirdPass(USCX_basic_material *Material, FMaterialPass *Pass) {}      // 47

    virtual void VirtualSlot48(INT, INT, INT, INT, INT, INT);       // 0x1c4420
    virtual void VirtualSlot49(INT, INT) {}
    virtual void VirtualSlot50(INT, INT) {}
    virtual void VirtualSlot51(INT, INT) {}
    virtual void VirtualSlot52(INT) {}
    virtual void VirtualSlot53(INT) {}
    virtual void VirtualSlot54(INT, INT) {}
    virtual void VirtualSlot55(INT, INT, INT, INT) {}
    // 56: from constant 0x24, three rows each
    virtual void SetVertexShaderMatrices(const FLOAT *Values, INT Count) = 0;
    virtual INT VirtualSlot57(INT) { return 0; }
    virtual void SetPassIndex(INT Index) { PassIndex = Index; }                 // 58
    virtual void VirtualSlot59(const FMatrix &Matrix) { unk_58 = Matrix; }
    virtual void VirtualSlot60(const FMatrix &Matrix) { unk_d8 = Matrix; }
    virtual void VirtualSlot61(const FMatrix &Matrix) { unk_98 = Matrix; }
    virtual void SetShadowLight(FDynamicLight *Light) { ShadowLight = Light; }     // 62
    virtual void VirtualSlot63() {}
    virtual void VirtualSlot64(const FFourNumbers &Value) { unk_11c = Value; }
    virtual void VirtualSlot65(INT Value) { unk_12c = Value; }
    virtual void VirtualSlot66(INT) = 0;
    virtual void VirtualSlot67() = 0;
    virtual void SetPassKind(INT Kind) { PassKind = Kind; }                     // 68
    virtual void SetPointSize(FLOAT Size) = 0;                                  // 69
    virtual void VirtualSlot70(INT Value) = 0;
    virtual INT VirtualSlot71() = 0;
};

#endif // CAMPAIGN_RENDER_RENDER_INTERFACE_H
