// versus_d3d_interface_values.cpp -- values the Direct3D render interface keeps for later
#include "versus_build.h"
#include "unreal_types.h"

class FRenderInterface;

// One way of drawing; the slots are those of versus_d3d_setup_classes.h.
class FD3DMaterialSetup {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
    virtual void VirtualSlot10(FRenderInterface *RI);
};

// Only the functions of this file are declared; the number of each is its offset in the vtable.
class FRenderInterface {
public:
    virtual void Slota4();

    BYTE unk_04[0x14 - 0x04];
    FD3DMaterialSetup *Setup;           // 0x14
};

class FD3DRenderInterface : public FRenderInterface {
public:
    virtual void Slot3c(FLOAT Value);
    virtual void Slot54(INT Value);
    virtual void Slota0(BYTE Value);

    BYTE unk_18[0x38 - 0x18];
    FLOAT unk_38;                       // 0x38: a member of the setup at 0x34
    BYTE unk_3c[0x104 - 0x3c];
    BYTE unk_104;                       // 0x104
    BYTE unk_105[0x2b354 - 0x105];
    INT unk_2b354;                      // 0x2b354
};

// Slot 0x54
void FD3DRenderInterface::Slot54(INT Value)
{
    unk_2b354 = Value;
}

// Slot 0x3c
void FD3DRenderInterface::Slot3c(FLOAT Value)
{
    unk_38 = Value;
}

// Slot 0xa4: hands the interface to the current setup. The interface's base class has it as well.
void FRenderInterface::Slota4()
{
    Setup->VirtualSlot10(this);
}

// Slot 0xa0
void FD3DRenderInterface::Slota0(BYTE Value)
{
    unk_104 = Value;
}
