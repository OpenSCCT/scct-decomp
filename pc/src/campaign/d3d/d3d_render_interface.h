// d3d_render_interface.h -- FD3DRenderInterface, the render interface of the Direct3D 9 device
//
// The functions of the base class carry its names. Functions and members that only this class has are named by
// their slot or offset until something names them.
#ifndef CAMPAIGN_D3D_D3D_RENDER_INTERFACE_H
#define CAMPAIGN_D3D_D3D_RENDER_INTERFACE_H

#include "../engine/editor_globals.h"
#include "../lib/directx/d3d9_device.h"
#include "../materials/textures.h"
#include "../render/render_interface.h"
#include "../render/render_textures.h"
#include "../render/vertex_streams.h"

class FD3DTexture;
class UD3DRenderDevice;
class UViewport;

// What PushState keeps: 0x178 bytes. The names are from Versus or invented.
struct FD3DRenderState {
    IDirect3DSurface9 *RenderTarget;        // 0x0
    IDirect3DSurface9 *DepthBuffer;         // 0x4
    INT ViewportX, ViewportY;               // 0x8
    INT ViewportWidth, ViewportHeight;      // 0x10
    FMatrix Transforms[5];                  // 0x18: by the type that SetTransform gets
    FLOAT unk_158;                          // 0x158: 0 at first
    FLOAT unk_15c;                          // 0x15c: 1 at first
    UBOOL FogEnabled;                       // 0x160
    FLOAT FogStart;                         // 0x164
    FLOAT FogEnd;                           // 0x168
    BYTE unk_16c;                           // 0xff at first
    FColor FogColor;                        // 0x170
    BYTE unk_174;                           // 0xff at first

    FD3DRenderState();                                              // 0x38e260
};

// How VirtualSlot122 draws a texture. The name is invented.
struct FD3DDrawOptions {
    INT unk_0;
    INT unk_4, unk_8, unk_c, unk_10;

    FD3DDrawOptions() : unk_0(0), unk_4(1), unk_8(1), unk_c(1), unk_10(1) {}
};

// 0x4b4 bytes (table 0x11110d98).
class FD3DRenderInterface : public FRenderInterface {
public:
    UD3DRenderDevice *RenDev;               // 0x1a4
    UViewport *Viewport;                    // 0x1a8
    TArray<FD3DRenderState> StateStack;     // 0x1ac
    FD3DRenderState State;                  // 0x1b8
    TArray<BYTE> HitStack;                  // 0x330; the element type is unproved
    BYTE *HitData;                          // 0x33c
    INT *HitSize;                           // 0x340
    INT HitCount;                           // 0x344
    BYTE unk_348[0x448 - 0x348];
    INT unk_448;
    BYTE unk_44c[0x484 - 0x44c];
    INT unk_484;
    INT unk_488;
    INT unk_48c;
    INT StencilMode;                        // 0x490
    bool unk_494;
    INT StencilBit;                         // 0x498
    INT ResourceRevision;                   // 0x49c: of all resources; the cached pointers are good while it stays
    bool unk_4a0;
    FLOAT unk_4a4;                          // 1 at first, the next too
    FLOAT unk_4a8;
    FLOAT unk_4ac;                          // 0 at first
    bool unk_4b0;                           // whether the second render target is in use

    FD3DRenderInterface(UD3DRenderDevice *InRenDev);                // 0x3a3260

    virtual void PushState();
    virtual void PopState();
    virtual void SetRenderTarget(FRenderTarget *RenderTarget);
    virtual void SetViewport(INT X, INT Y, INT Width, INT Height);
    virtual void GetViewport(INT &X, INT &Y, INT &Width, INT &Height);
    virtual void Clear(UBOOL UseColor, FColor Color, UBOOL UseDepth, FLOAT Depth, UBOOL UseStencil,
                       DWORD Stencil);
    virtual void VirtualSlot6(INT, INT);
    virtual void VirtualSlot7(INT, INT);
    virtual void VirtualSlot8(INT, INT, INT);
    virtual bool VirtualSlot9(DWORD &Value);
    virtual void SetCullMode(INT Mode);
    virtual void SetFog(UBOOL Enable, FLOAT Start, FLOAT End, BYTE unused_1, FColor Color, BYTE unused_2);
    virtual void GetFog(UBOOL &Enable, FLOAT &Start, FLOAT &End, BYTE &unused_1, FColor &Color, BYTE &unused_2);
    virtual void SetTransform(INT Type, const FMatrix &Matrix, FLOAT, FLOAT);
    virtual void SetVertexStreams(FVertexStream **Streams, DWORD Count, FIndexBuffer *IndexBuffer,
                                  INT BaseVertexIndex);
    virtual INT SetDynamicStream(FVertexStream *Stream, FIndexBuffer *IndexBuffer, bool bDynamicIndices);
    virtual void DrawPrimitive(INT Type, INT FirstVertex, INT Count);
    virtual void DrawIndexedPrimitive(INT Type, INT FirstIndex, INT Count, INT MinIndex, INT MaxIndex);
    virtual void SetMirroredView(bool Mirrored);
    virtual void SetStencilMode(INT Mode);
    virtual void SetMaterial(USCX_basic_material *Material, FMaterialPass *Pass);
    virtual void SetMaterial(USCX_canvas_material *Material, FMaterialPass *Pass);
    virtual void SetMaterial(USCX_combine_material *Material, FMaterialPass *Pass);
    virtual void SetMaterial(USCX_depth_material *Material, FMaterialPass *Pass);
    virtual void SetMaterial(USCX_decal_material *Material, FMaterialPass *Pass);
    virtual void SetMaterial(USCX_eev_material *Material, FMaterialPass *Pass);
    virtual void SetMaterial(USCX_glass_material *Material, FMaterialPass *Pass);
    virtual void SetMaterial(USCX_glow_material *Material, FMaterialPass *Pass);
    virtual void SetMaterial(USCX_gui_material *Material, FMaterialPass *Pass);
    virtual void SetMaterial(USCX_particle_material *Material, FMaterialPass *Pass);
    virtual void SetMaterial(USCX_rain_material *Material, FMaterialPass *Pass);
    virtual void SetMaterial(USCX_reflection_material *Material, FMaterialPass *Pass);
    virtual void SetMaterial(USCX_skin_material *Material, FMaterialPass *Pass);
    virtual void SetMaterial(USCX_state_material *Material, FMaterialPass *Pass);
    virtual void SetMaterial(USCX_thermalvision_material *Material, FMaterialPass *Pass);
    virtual void SetMaterial(USCX_unlit_material *Material, FMaterialPass *Pass);
    virtual void SetMaterial(USCX_volumetric_material *Material, FMaterialPass *Pass);
    virtual void SetMaterial(USCX_water_material *Material, FMaterialPass *Pass);
    virtual void SetMaterial(USCX_ALL_unlit_material *Material, FMaterialPass *Pass);
    virtual void SetMaterial(USCX_BSP_basic_material *Material, FMaterialPass *Pass);
    virtual void SetMaterial(USCX_CHR_basic_material *Material, FMaterialPass *Pass);
    virtual void SetMaterial(USCX_STM_basic_material *Material, FMaterialPass *Pass);
    virtual bool SetSecondPass(USCX_basic_material *Material, FMaterialPass *Pass);
    virtual bool SetSecondPass(USCX_glass_material *Material, FMaterialPass *Pass);
    virtual bool SetSecondPass(USCX_glow_material *Material, FMaterialPass *Pass);
    virtual bool SetSecondPass(USCX_particle_material *Material, FMaterialPass *Pass);
    virtual bool SetSecondPass(USCX_reflection_material *Material, FMaterialPass *Pass);
    virtual void SetThirdPass(USCX_basic_material *Material, FMaterialPass *Pass);
    virtual void VirtualSlot49(INT, INT);
    virtual void VirtualSlot50(INT, INT);
    virtual void VirtualSlot51(INT, INT);
    virtual void VirtualSlot52(INT);
    virtual void VirtualSlot53(INT);
    virtual void VirtualSlot54(INT, INT);
    virtual void VirtualSlot55(INT, INT, INT, INT);
    virtual void SetVertexShaderMatrices(const FLOAT *Values, INT Count);
    virtual INT VirtualSlot57(INT);
    virtual void VirtualSlot63();
    virtual void VirtualSlot66(INT);
    virtual void VirtualSlot67();
    virtual void SetPointSize(FLOAT Size);
    virtual void VirtualSlot70(INT Value);
    virtual INT VirtualSlot71();

    // The functions behind those of the base class
    virtual UTexture *GetSharedTexture(INT Index);      // slot 72, the name is invented
    virtual void VirtualSlot73();
    virtual void VirtualSlot74(INT, INT);
    virtual void VirtualSlot75(INT Width, INT Height);
    virtual void VirtualSlot76(INT Width, INT Height);
    virtual void VirtualSlot77(INT Width, INT Height);
    virtual void VirtualSlot78();
    virtual void VirtualSlot79(INT Width, INT Height);
    virtual void VirtualSlot80();
    virtual void VirtualSlot81(INT, INT);
    virtual void VirtualSlot82(INT, INT, INT, INT);
    virtual void VirtualSlot83(INT, INT);
    virtual bool VirtualSlot84();
    virtual void VirtualSlot85(bool Value);
    virtual void VirtualSlot86(INT, INT);
    virtual void VirtualSlot87(INT, INT);
    virtual void VirtualSlot88();
    virtual void VirtualSlot89();
    virtual void VirtualSlot90();
    virtual void VirtualSlot91();
    virtual void VirtualSlot92(INT, INT);
    virtual void VirtualSlot93(INT, INT);
    virtual void VirtualSlot94(INT, INT, INT);
    virtual void VirtualSlot95(bool Value);
    virtual void VirtualSlot96(const FMatrix &Matrix);
    virtual void VirtualSlot97(INT Value);
    virtual void VirtualSlot98(INT Value);
    virtual bool VirtualSlot99();
    virtual UBOOL VirtualSlot100();
    virtual INT VirtualSlot101();
    virtual void VirtualSlot102(INT, INT, INT, INT);
    virtual void VirtualSlot103(INT, INT, INT, INT);
    virtual void VirtualSlot104(UBitmapMaterial *Texture);
    virtual void VirtualSlot105(UBOOL ClearTarget);
    virtual void VirtualSlot106(INT, INT);
    virtual void VirtualSlot107(INT, INT);
    virtual void VirtualSlot108(INT Width, INT Height);
    virtual void VirtualSlot109(INT);
    virtual void VirtualSlot110();
    virtual void VirtualSlot111(FBaseTexture *Texture);
    virtual void VirtualSlot112(FBaseTexture *Texture);
    virtual void VirtualSlot113(FRenderResource *Resource);
    virtual INT VirtualSlot114(FBaseTexture *Texture, INT, INT);
    virtual INT VirtualSlot115();
    virtual INT VirtualSlot116(INT);
    virtual void VirtualSlot117(INT);
    virtual INT VirtualSlot118();
    virtual INT VirtualSlot119();
    virtual void VirtualSlot120();
    virtual void VirtualSlot121(INT, INT, INT, INT);
    virtual void VirtualSlot122(IDirect3DBaseTexture9 *Texture, INT Width, INT Height, const FD3DDrawOptions &Options, INT, INT);
    virtual void VirtualSlot123(INT, INT, INT, INT, INT, INT, INT, INT);
    virtual void VirtualSlot124(INT, INT);
    virtual void VirtualSlot125(IDirect3DTexture9 *Texture, IDirect3DSurface9 *Target, INT Width, INT Height);

    FD3DTexture *CacheTexture(FBaseTexture *Texture);               // 0x38ea70
    FD3DTexture *CacheTexture(UBitmapMaterial *Texture);            // 0x38eaf0
    // The device's copy of a bitmap. The editor asks each time.
    FD3DTexture *GetTexture(UBitmapMaterial *Texture)
    {
        if (!GIsEditor && Texture->LastCachedFrame == ResourceRevision)
            return (FD3DTexture *)Texture->Resource;
        return CacheTexture(Texture);
    }
    void SetTargets(IDirect3DSurface9 *Target, IDirect3DSurface9 *Depth);       // 0x391680
    void Unlocked();                                                // 0x38d800
    // The names of these three are invented.
    bool UsesSecondTarget();                                        // 0x391660
    void SetSideConstant(FLOAT Side, FLOAT Back, FLOAT Offset);
    void DrawSides(FMaterialPass *Pass, FLOAT Back, FLOAT Offset);  // 0x393620
    void Unk_3974b0();
    void Unk_398460();
    void Unk_398e50();
};

#endif // CAMPAIGN_D3D_D3D_RENDER_INTERFACE_H
