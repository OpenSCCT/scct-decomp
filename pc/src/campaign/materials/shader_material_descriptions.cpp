// shader_material_descriptions.cpp -- what the SCX materials call themselves in the editor
#include "shader_materials.h"

// VIEW: part of AActor, to be joined with actor/actor.h. Slot 57 of a material's owner, as the basic material calls
// it; the class and the method carry invented names.
class AActorLevelView : public UObject {
public:
#define EMPTY_SLOT(Number) virtual void VirtualSlot##Number();
    EMPTY_SLOT(24) EMPTY_SLOT(25) EMPTY_SLOT(26) EMPTY_SLOT(27) EMPTY_SLOT(28) EMPTY_SLOT(29)
    EMPTY_SLOT(30) EMPTY_SLOT(31) EMPTY_SLOT(32) EMPTY_SLOT(33) EMPTY_SLOT(34) EMPTY_SLOT(35)
    EMPTY_SLOT(36) EMPTY_SLOT(37) EMPTY_SLOT(38) EMPTY_SLOT(39) EMPTY_SLOT(40) EMPTY_SLOT(41)
    EMPTY_SLOT(42) EMPTY_SLOT(43) EMPTY_SLOT(44) EMPTY_SLOT(45) EMPTY_SLOT(46) EMPTY_SLOT(47)
    EMPTY_SLOT(48) EMPTY_SLOT(49) EMPTY_SLOT(50) EMPTY_SLOT(51) EMPTY_SLOT(52) EMPTY_SLOT(53)
    EMPTY_SLOT(54) EMPTY_SLOT(55) EMPTY_SLOT(56)
#undef EMPTY_SLOT
    virtual BYTE GetPunchThroughLevel(USCX_basic_material *Material);   // 57
};

// The level of a material: the one its actor gives, otherwise its own. It is slot 44 of the class.
BYTE USCX_basic_material::GetPunchThroughLevel(AActor *Owner)
{
    if (!Owner)
        return PunchThroughLevel;
    return ((AActorLevelView *)Owner)->GetPunchThroughLevel(this);
}

// USCX_decal_material::GetDescription: the name that the editor shows for the material, in double quotes
bool USCX_decal_material::GetDescription(FString &Text)
{
    Text = L"\"decal material\"";
    return true;
}

// USCX_eev_material::GetDescription: the name that the editor shows for the material, in double quotes
bool USCX_eev_material::GetDescription(FString &Text)
{
    Text = L"\"eev material\"";
    return true;
}

// USCX_glass_material::GetDescription: the name that the editor shows for the material, in double quotes
bool USCX_glass_material::GetDescription(FString &Text)
{
    Text = L"\"Glass material\"";
    return true;
}

// USCX_glow_material::GetDescription: the name that the editor shows for the material, in double quotes
bool USCX_glow_material::GetDescription(FString &Text)
{
    Text = L"\"Glow material\"";
    return true;
}

// USCX_gui_material::GetDescription: the name that the editor shows for the material, in double quotes
bool USCX_gui_material::GetDescription(FString &Text)
{
    Text = L"\"GUI material\"";
    return true;
}

// USCX_particle_material::GetDescription: the name that the editor shows for the material, in double quotes
bool USCX_particle_material::GetDescription(FString &Text)
{
    Text = L"\"Particle material\"";
    return true;
}

// USCX_skin_material::GetDescription: the name that the editor shows for the material, in double quotes
bool USCX_skin_material::GetDescription(FString &Text)
{
    Text = L"\"skin material\"";
    return true;
}

// USCX_rain_material::GetDescription: the name that the editor shows for the material, in double quotes
bool USCX_rain_material::GetDescription(FString &Text)
{
    Text = L"\"Rain material\"";
    return true;
}

// USCX_reflection_material::GetDescription: the name that the editor shows for the material, in double quotes
bool USCX_reflection_material::GetDescription(FString &Text)
{
    Text = L"\"Reflection material\"";
    return true;
}

// USCX_state_material::GetDescription: the name that the editor shows for the material, in double quotes
bool USCX_state_material::GetDescription(FString &Text)
{
    Text = L"\"State material\"";
    return true;
}

// USCX_thermalvision_material::GetDescription: the name that the editor shows for the material, in double quotes
bool USCX_thermalvision_material::GetDescription(FString &Text)
{
    Text = L"\"Thermalvision material\"";
    return true;
}

// USCX_unlit_material::GetDescription: the name that the editor shows for the material, in double quotes
bool USCX_unlit_material::GetDescription(FString &Text)
{
    Text = L"\"Unlit material\"";
    return true;
}

// USCX_volumetric_material::GetDescription: the name that the editor shows for the material, in double quotes
bool USCX_volumetric_material::GetDescription(FString &Text)
{
    Text = L"\"Volumetric material\"";
    return true;
}

// USCX_water_material::GetDescription: the name that the editor shows for the material, in double quotes
bool USCX_water_material::GetDescription(FString &Text)
{
    Text = L"\"Water material\"";
    return true;
}

// USCX_ALL_unlit_material::GetDescription: the name that the editor shows for the material, in double quotes
bool USCX_ALL_unlit_material::GetDescription(FString &Text)
{
    Text = L"\"Unlit material (deprecated)\"";
    return true;
}

// USCX_BSP_basic_material::GetDescription: the name that the editor shows for the material, in double quotes
bool USCX_BSP_basic_material::GetDescription(FString &Text)
{
    Text = L"\"Basic BSP material (deprecated)\"";
    return true;
}

// USCX_CHR_basic_material::GetDescription: the name that the editor shows for the material, in double quotes
bool USCX_CHR_basic_material::GetDescription(FString &Text)
{
    Text = L"\"Basic character material (deprecated)\"";
    return true;
}

// USCX_STM_basic_material::GetDescription: the name that the editor shows for the material, in double quotes
bool USCX_STM_basic_material::GetDescription(FString &Text)
{
    Text = L"\"Basic static mesh material (deprecated)\"";
    return true;
}

// USCX_basic_material::GetDescription: the name that the editor shows for the material, in double quotes
bool USCX_basic_material::GetDescription(FString &Text)
{
    Text = L"\"Basic material\"";
    return true;
}

// USCX_canvas_material::GetDescription: the name that the editor shows for the material, in double quotes
bool USCX_canvas_material::GetDescription(FString &Text)
{
    Text = L"\"Canvas material\"";
    return true;
}
