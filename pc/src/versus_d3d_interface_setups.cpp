// versus_d3d_interface_setups.cpp -- the functions of the Direct3D render interface that pass a
// change on to one of its setups
#include "versus_build.h"
#include "versus_d3d_interface.h"

// Lights particles with the shades of green that the mode asks for.
void FD3DRenderInterface::SetGreenLight(INT Mode, UBOOL Lit, FLOAT Level)
{
    SetHeatLight(&Setup2c, this, Mode, Lit, Level);
}

// Makes one pass for every light of the list.
void FD3DRenderInterface::SetHeatPasses(FDynamicLightList *Lights)
{
    Setup30.SetHeatPasses(this, Lights);
}

// Fades by the distance between two places.
void FD3DRenderInterface::SetFade(BYTE Alpha, const FPlane &Location, const FVector &ViewLocation)
{
    Setup58.SetFade(this, Alpha, Location, ViewLocation);
}

// Sets the grey of the setup at 0x68.
void FD3DRenderInterface::SetGrey68(bool Enabled, FLOAT Level, BYTE Flag)
{
    Setup68.SetGrey(this, Level, Enabled, Flag);
}

// Sets the grey of the setup at 0x70.
void FD3DRenderInterface::SetGrey70(BYTE Enabled, FLOAT Level, BYTE Flag)
{
    Setup70.SetGrey(Flag, this, Enabled, Level);
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
inline void *operator new(unsigned int, void *Place) { return Place; }
void Driver_62180(void *Memory)
{
    Escape(new(Memory) FD3DRenderInterface);
}
