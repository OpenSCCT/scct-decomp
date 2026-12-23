// interface_projector.cpp -- choosing the light that the Direct3D interface projects
#include "../build.h"
#include "../../unreal_types.h"
#include "../math/core_math.h"

#include "unnamed_render_interface.h"

// The interface's function at 0x9c of the vtable 0x10c0bfb0
void UnnamedRenderInterface2::Slot9c(UnnamedProjectorSource *Source)
{
    Projector.SetSource(Source, this);
}

// Scaffolding for the link, not part of the unit: an object, so that the vtable is written.
void KeepInterface(UnnamedRenderInterface2 *Interface);
void Driver_Slot9c()
{
    UnnamedRenderInterface2 Interface;
    KeepInterface(&Interface);
}
