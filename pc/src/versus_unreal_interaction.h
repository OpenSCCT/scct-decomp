// versus_unreal_interaction.h -- UInteractions and UInteraction
#ifndef VERSUS_UNREAL_INTERACTION_H
#define VERSUS_UNREAL_INTERACTION_H

#include "versus_unreal_object.h"

// Engine.Interactions: 0x28 bytes, 22 virtual functions
class UInteractions : public UObject {
public:
    virtual ~UInteractions();
};

// Engine.Interaction: 0x34 bytes, 28 virtual functions
class UInteraction : public UInteractions {
public:
    virtual ~UInteraction();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();

    BYTE unk_28[0xc];
};

#endif // VERSUS_UNREAL_INTERACTION_H
