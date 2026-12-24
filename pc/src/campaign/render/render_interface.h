// render_interface.h -- FRenderInterface, the drawing commands that the engine gives to a render device
#ifndef CAMPAIGN_RENDER_RENDER_INTERFACE_H
#define CAMPAIGN_RENDER_RENDER_INTERFACE_H

#include "../math/core_math.h"

class FRenderTarget;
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

// One draw call as a material sees it. The derived classes know what to draw. All names are invented.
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

// Its functions carry the names of the Versus twin where the code agrees, the others are invented.
class FRenderInterface {
public:
    virtual void PushState();                                       // 0
    virtual void PopState();                                        // 1
    virtual UBOOL SetRenderTarget(FRenderTarget *RenderTarget);     // 2
    virtual void SetViewport(INT X, INT Y, INT Width, INT Height);  // 3
    virtual void VirtualSlot4(INT, INT, INT, INT);                  // 4
    virtual void VirtualSlot5(INT, INT, INT, INT, INT, INT);        // 5
    virtual void VirtualSlot6(INT, INT);
    virtual void VirtualSlot7(INT, INT);
    virtual void VirtualSlot8(INT, INT, INT);
    virtual void VirtualSlot9(INT);
    virtual void VirtualSlot10(INT);
    virtual void VirtualSlot11(INT, INT, INT, INT, INT, INT);
    virtual void VirtualSlot12(INT, INT, INT, INT, INT, INT);
    virtual void SetTransform(INT Type, const FMatrix &Matrix, FLOAT, FLOAT);   // 13
    virtual void VirtualSlot14(INT, INT, INT, INT);
    virtual INT SetDynamicStream(FVertexStream *Stream, INT, INT);  // 15: returns the first vertex
    virtual void DrawPrimitive(INT Type, INT FirstVertex, INT Count);   // 16
    virtual void VirtualSlot17(INT, INT, INT, INT, INT);
    virtual void VirtualSlot18(INT);
    virtual void VirtualSlot19(INT);

    // 41 down to 20: the shader for the first pass of a material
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

    // 46 down to 42: the second pass, for the materials that have one
    virtual bool SetSecondPass(USCX_basic_material *Material, FMaterialPass *Pass);
    virtual bool SetSecondPass(USCX_glass_material *Material, FMaterialPass *Pass);
    virtual bool SetSecondPass(USCX_glow_material *Material, FMaterialPass *Pass);
    virtual bool SetSecondPass(USCX_particle_material *Material, FMaterialPass *Pass);  // class unproved
    virtual bool SetSecondPass(USCX_reflection_material *Material, FMaterialPass *Pass);
    virtual void SetThirdPass(USCX_basic_material *Material, FMaterialPass *Pass);      // 47
};

#endif // CAMPAIGN_RENDER_RENDER_INTERFACE_H
