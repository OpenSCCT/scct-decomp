// versus_magma_interaction_tick.cpp -- how the menus' interaction passes the frame time on
//
// UInteraction's slots are named in versus_interaction_types.h. Tick (slot 29) is invented.
#include "versus_texture_layout.h"
#include "versus_interaction_types.h"
#include "versus_mgm_menu_system.h"

class UMagmaInteraction : public UInteraction {
public:
    virtual void NativeTick(FLOAT DeltaTime);
    virtual void VirtualSlot28();
    virtual void Tick(FLOAT DeltaTime);             // slot 29
};

// UMagmaInteraction::NativeTick
void UMagmaInteraction::NativeTick(FLOAT DeltaTime)
{
    Tick(DeltaTime);
}

// UMagmaInteraction::Tick
void UMagmaInteraction::Tick(FLOAT DeltaTime)
{
    GMgmMenuSystem->Pages.Tick(DeltaTime);
}
