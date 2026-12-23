// static_mesh_lazy_arrays.cpp -- functions at file offsets 0xbfea0 to 0xbfef0.

#include "../core/allocator_global.h"

// Virtual destructor at VA 0x109bfea0 (vtable at VA 0x110ce194): when the pointer at 0x04 is set,
// calls its virtual slot 18 (vtable offset 0x48) with this; then destroys the dynamic array at 0x0c
// (method at VA 0x109b8410 with 0, its count and the element size 0x4, then frees its data through
// virtual slot 2 of the allocator global at VA 0x111c88a0). The class, member and method names are
// invented; the offsets, the slots and the addresses are the binary's.

class UnkType_109bfea0;

class UnkType_109bfea0_Owner
{
public:
    virtual void Malloc();
    virtual void Realloc();
    virtual void Free();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18(UnkType_109bfea0* Object);
};

class UnkType_109bfea0_Array
{
public:
    ~UnkType_109bfea0_Array()
    {
        Unk_109b8410(0, unk_04, 4);
        if ( unk_00 )
        {
            GUnk_111c88a0->Free(unk_00);
        }
        unk_00 = 0;
        unk_04 = unk_08 = 0;
    }

    void Unk_109b8410(int Index, int Count, int ElementSize);

private:
    void* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_109bfea0
{
public:
    virtual ~UnkType_109bfea0();

private:
    UnkType_109bfea0_Owner* unk_04;
    int unk_08;
    UnkType_109bfea0_Array unk_0c;
};

// UnkType_109bfea0::~UnkType_109bfea0
UnkType_109bfea0::~UnkType_109bfea0()
{
    if ( unk_04 )
    {
        unk_04->VirtualSlot18(this);
    }
}

// Method at VA 0x109bfef0: if the value at 0x08 is negative, calls the method at VA 0x109bff10 of
// the member at 0x0c with 0 and negates the value. The class, member and method names are invented;
// the offsets and the address are the binary's.

class UnkType_109bfef0_0c
{
public:
    void Unk_109bff10(int Value);
};

class UnkType_109bfef0
{
public:
    void Unk_109bfef0();

private:
    int unk_00;
    int unk_04;
    int unk_08;
    UnkType_109bfef0_0c unk_0c;
};

// UnkType_109bfef0::Unk_109bfef0
void UnkType_109bfef0::Unk_109bfef0()
{
    if ( unk_08 < 0 )
    {
        unk_0c.Unk_109bff10(0);
        unk_08 = -unk_08;
    }
}
