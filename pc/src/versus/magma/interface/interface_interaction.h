// interface_interaction.h -- Engine.MagmaInteraction, what hands the engine's events to the menus
//
// Only a declaration: the file that includes this has read engine/interaction_types.h before. The
// names of the methods are invented; the bit names are the script's.
#ifndef VERSUS_MAGMA_INTERFACE_INTERFACE_INTERACTION_H
#define VERSUS_MAGMA_INTERFACE_INTERFACE_INTERACTION_H

class FArchive;

// Engine.MagmaInteraction: 0x38 bytes, 34 virtual functions
class UMagmaInteraction : public UInteraction {
public:
    virtual ~UMagmaInteraction();
    virtual void Serialize(FArchive &Ar);                               // slot 10
    virtual void NativeTick(FLOAT DeltaTime);                           // slot 25
    virtual void NativePostRender(UCanvas *Canvas);                     // slot 27
    virtual void DrawPages(UCanvas *Canvas);
    virtual void Tick(FLOAT DeltaTime);
    virtual UBOOL InputEvent(INT Key, INT Action, FLOAT Delta);         // slot 30
    virtual UBOOL KeyPressed(INT Key, FLOAT Delta);
    virtual UBOOL KeyHeld(INT Key, FLOAT Delta);
    virtual UBOOL KeyReleased(INT Key, FLOAT Delta);

    void SetInHud(BYTE bNewInHud);
    BYTE IsInMenus() const;

    DWORD bInHud : 1;
    DWORD bInInventory : 1;
    DWORD bInMenus : 1;
};

#endif
