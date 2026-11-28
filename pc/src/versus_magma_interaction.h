#ifndef VERSUS_MAGMA_INTERACTION_H
#define VERSUS_MAGMA_INTERACTION_H

// Engine.MagmaInteraction: 0x38 bytes, 34 virtual functions
class UMagmaInteraction : public UInteraction {
public:
    virtual ~UMagmaInteraction();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();

    bool IsInMenus() const;

    DWORD bInHud : 1, bInInventory : 1, bInMenus : 1;
};

#endif
