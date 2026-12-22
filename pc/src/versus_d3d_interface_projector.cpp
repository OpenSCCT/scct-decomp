// versus_d3d_interface_projector.cpp -- choosing the light that the Direct3D interface projects
//
// The structure names are those of versus_vd3_item_0300.cpp, where the projector is updated.
#include "versus_build.h"
#include "unreal_types.h"

struct UnnamedProjectorSource;

struct UnnamedRenderInterface2 {
    virtual void Slot9c(UnnamedProjectorSource *Source);

    BYTE unk_04[0x7c - 0x04];
    struct UnnamedProjector {
        void SetSource(UnnamedProjectorSource *NewSource, UnnamedRenderInterface2 *Owner);
    } Projector;                        // 0x7c
};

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
