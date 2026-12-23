// versus_d3d_device_effect_detail.cpp -- a detail setting the Direct3D device only stores
#include "versus_build.h"
#include "unreal_types.h"
#include "versus_d3d_shadow_globals.h"

class UViewport;

// Only the function at slot 22 of the vtable 0x10c0c1fc is declared. It follows SetShadowDetail and
// takes the same arguments.
class UD3DRenderDevice {
public:
    virtual void VirtualSlot22(UViewport *Viewport, INT Detail);
};

// UD3DRenderDevice's slot 22: guess: sets the detail of another effect.
void UD3DRenderDevice::VirtualSlot22(UViewport *Viewport, INT Detail)
{
    unk_10c78b98 = Detail;
}
