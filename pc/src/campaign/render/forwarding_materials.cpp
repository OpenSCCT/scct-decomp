// forwarding_materials.cpp -- a render interface that passes its calls on to another one: the
// materials. The names of the functions are those of FRenderInterface.
#include "forwarding_render_interface.h"

// FForwardingRenderInterface::SetMaterial: passes the call on
void FForwardingRenderInterface::SetMaterial(USCX_STM_basic_material *Material, FMaterialPass *Pass)
{
    RI->SetMaterial(Material, Pass);
}

// FForwardingRenderInterface::SetMaterial: passes the call on
void FForwardingRenderInterface::SetMaterial(USCX_CHR_basic_material *Material, FMaterialPass *Pass)
{
    RI->SetMaterial(Material, Pass);
}

// FForwardingRenderInterface::SetMaterial: passes the call on
void FForwardingRenderInterface::SetMaterial(USCX_BSP_basic_material *Material, FMaterialPass *Pass)
{
    RI->SetMaterial(Material, Pass);
}

// FForwardingRenderInterface::SetMaterial: passes the call on
void FForwardingRenderInterface::SetMaterial(USCX_ALL_unlit_material *Material, FMaterialPass *Pass)
{
    RI->SetMaterial(Material, Pass);
}

// FForwardingRenderInterface::SetMaterial: passes the call on
void FForwardingRenderInterface::SetMaterial(USCX_volumetric_material *Material,
    FMaterialPass *Pass)
{
    RI->SetMaterial(Material, Pass);
}

// FForwardingRenderInterface::SetMaterial: passes the call on
void FForwardingRenderInterface::SetMaterial(USCX_unlit_material *Material, FMaterialPass *Pass)
{
    RI->SetMaterial(Material, Pass);
}

// FForwardingRenderInterface::SetMaterial: passes the call on
void FForwardingRenderInterface::SetMaterial(USCX_skin_material *Material, FMaterialPass *Pass)
{
    RI->SetMaterial(Material, Pass);
}

// FForwardingRenderInterface::SetMaterial: passes the call on
void FForwardingRenderInterface::SetMaterial(USCX_reflection_material *Material,
    FMaterialPass *Pass)
{
    RI->SetMaterial(Material, Pass);
}

// FForwardingRenderInterface::SetMaterial: passes the call on
void FForwardingRenderInterface::SetMaterial(USCX_gui_material *Material, FMaterialPass *Pass)
{
    RI->SetMaterial(Material, Pass);
}

// FForwardingRenderInterface::SetMaterial: passes the call on
void FForwardingRenderInterface::SetMaterial(USCX_glow_material *Material, FMaterialPass *Pass)
{
    RI->SetMaterial(Material, Pass);
}

// FForwardingRenderInterface::SetMaterial: passes the call on
void FForwardingRenderInterface::SetMaterial(USCX_glass_material *Material, FMaterialPass *Pass)
{
    RI->SetMaterial(Material, Pass);
}

// FForwardingRenderInterface::SetMaterial: passes the call on
void FForwardingRenderInterface::SetMaterial(USCX_eev_material *Material, FMaterialPass *Pass)
{
    RI->SetMaterial(Material, Pass);
}

// FForwardingRenderInterface::SetMaterial: passes the call on
void FForwardingRenderInterface::SetMaterial(USCX_depth_material *Material, FMaterialPass *Pass)
{
    RI->SetMaterial(Material, Pass);
}

// FForwardingRenderInterface::SetMaterial: passes the call on
void FForwardingRenderInterface::SetMaterial(USCX_combine_material *Material, FMaterialPass *Pass)
{
    RI->SetMaterial(Material, Pass);
}

// FForwardingRenderInterface::SetMaterial: passes the call on
void FForwardingRenderInterface::SetMaterial(USCX_basic_material *Material, FMaterialPass *Pass)
{
    RI->SetMaterial(Material, Pass);
}

// FForwardingRenderInterface::SetSecondPass: passes the call on
bool FForwardingRenderInterface::SetSecondPass(USCX_reflection_material *Material,
    FMaterialPass *Pass)
{
    return RI->SetSecondPass(Material, Pass);
}

// FForwardingRenderInterface::SetSecondPass: passes the call on
bool FForwardingRenderInterface::SetSecondPass(USCX_particle_material *Material,
    FMaterialPass *Pass)
{
    return RI->SetSecondPass(Material, Pass);
}

// FForwardingRenderInterface::SetSecondPass: passes the call on
bool FForwardingRenderInterface::SetSecondPass(USCX_glow_material *Material, FMaterialPass *Pass)
{
    return RI->SetSecondPass(Material, Pass);
}

// FForwardingRenderInterface::SetSecondPass: passes the call on
bool FForwardingRenderInterface::SetSecondPass(USCX_glass_material *Material, FMaterialPass *Pass)
{
    return RI->SetSecondPass(Material, Pass);
}

// FForwardingRenderInterface::SetSecondPass: passes the call on
bool FForwardingRenderInterface::SetSecondPass(USCX_basic_material *Material, FMaterialPass *Pass)
{
    return RI->SetSecondPass(Material, Pass);
}
