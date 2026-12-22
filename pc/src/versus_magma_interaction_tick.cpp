// versus_magma_interaction_tick.cpp -- how the menus' interaction passes the frame time on
//
// UInteraction's slots are named in versus_interaction_types.h. Tick (slot 29) is invented.
#include "versus_texture_layout.h"
#include "versus_interaction_types.h"

// The menu system from its page stack on. Declared here with the stack type that has Tick.
class MgmPageDrawStack {
public:
    void Tick(FLOAT DeltaSeconds);      // 0x29f7b0
};
struct MgmMenuSystem {
    BYTE unk_00[0x10];
    MgmPageDrawStack PageStack;         // +0x10
};
extern MgmMenuSystem *GMgmMenuSystem;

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
    GMgmMenuSystem->PageStack.Tick(DeltaTime);
}
