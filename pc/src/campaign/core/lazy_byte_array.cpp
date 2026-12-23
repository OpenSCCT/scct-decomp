// lazy_byte_array.cpp -- functions at file offsets 0x671a0 to 0x67970.

#include "allocator_global.h"
#include "lazy_byte_array.h"

// Destructor at VA 0x109671a0 of a class whose vtable is at VA 0x110bec68: passes this object to
// virtual slot 18 (vtable offset 0x48) of the object at 0x04, if any; then destroys the byte array
// member at 0x0c (elements removed with the method at VA 0x10966210, data freed through virtual
// slot 2 of the allocator the global at VA 0x111c88a0 points to). The class, member and method
// names are invented; the offsets, the slot and the addresses are the binary's.

class UnkType_109671a0;

class UnkType_109671a0_Owner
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
    virtual void VirtualSlot18(UnkType_109671a0* Object);
};

class UnkType_10966210_0671a0
{
public:
    ~UnkType_10966210_0671a0()
    {
        Unk_10966210(0, unk_04, 1);
        if ( unk_00 )
        {
            GUnk_111c88a0->Free(unk_00);
        }
        unk_00 = 0;
        unk_04 = unk_08 = 0;
    }

    void Unk_10966210(int Index, int Count, int ElementSize);

private:
    void* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_109671a0
{
public:
    virtual ~UnkType_109671a0();

private:
    UnkType_109671a0_Owner* unk_04;
    int unk_08;
    UnkType_10966210_0671a0 unk_0c;
};

// UnkType_109671a0::~UnkType_109671a0
UnkType_109671a0::~UnkType_109671a0()
{
    if ( unk_04 )
    {
        unk_04->VirtualSlot18(this);
    }
}

// Method at VA 0x109671f0: if the value at 0x08 is negative, calls the method at VA 0x10967210 of
// the member at 0x0c with 0 and negates the value. The class, member and method names are invented;
// the offsets and the address are the binary's.

class UnkType_109671f0_0c
{
public:
    void Unk_10967210(int Value);
};

class UnkType_109671f0
{
public:
    void Unk_109671f0();

private:
    int unk_00;
    int unk_04;
    int unk_08;
    UnkType_109671f0_0c unk_0c;
};

// UnkType_109671f0::Unk_109671f0
void UnkType_109671f0::Unk_109671f0()
{
    if ( unk_08 < 0 )
    {
        unk_0c.Unk_10967210(0);
        unk_08 = -unk_08;
    }
}

// Constructor at VA 0x10967370 taking two bit counts and a count: clears the value at 0x00, stores
// 1 shifted left by each bit count at 0x04 and 0x08 and the bit counts in the bytes at 0x0c and
// 0x0d; constructs the member at 0x10, an object whose vtable is at VA 0x110bec68 and whose base
// class, at 0x04 of it, constructs its array member at 0x08 with its third argument as its count
// and capacity, its data allocated through virtual slot 1 of the allocator the global at VA
// 0x111c88a0 points to, tagged "FArray::BYTE", and then clears its values at 0x00 and 0x04. The
// class and member names are invented; the offsets, the tag and the addresses are the binary's.

class UnkType_10967370
{
public:
    UnkType_10967370(unsigned char WidthBits, unsigned char HeightBits, int Count);

private:
    int unk_00;
    int unk_04;
    int unk_08;
    unsigned char unk_0c;
    unsigned char unk_0d;
    UnkType_110bec68 unk_10;
};

// UnkType_10967370::UnkType_10967370
UnkType_10967370::UnkType_10967370(unsigned char WidthBits, unsigned char HeightBits, int Count)
: unk_00(0)
, unk_04(1 << WidthBits)
, unk_08(1 << HeightBits)
, unk_0c(WidthBits)
, unk_0d(HeightBits)
, unk_10(Count)
{
}

// Method at VA 0x10967970: empties an array of 0x28-byte elements (data at 0x00, count at 0x04,
// capacity at 0x08): destroys the member at 0x10 of each, an object whose vtable is at VA
// 0x110bec68 (passes it to virtual slot 18, vtable offset 0x48, of the object at 0x04 of it when
// that is set, then destroys its array member at 0x0c: removes its 1-byte elements with the method
// at VA 0x10966210, frees its data through virtual slot 2 of the allocator the global at VA
// 0x111c88a0 points to and clears it), sets the capacity to its argument and the count to 0, and
// reallocates the data through virtual slot 1 of the allocator, tagged "FArray". The class, member
// and method names are invented; the offsets, the slots, the sizes, the tag and the addresses are
// the binary's.

class UnkType_110bec68_067970_Item
{
private:
    unsigned char unk_00[0x10];
    UnkType_110bec68 unk_10;
};

class UnkType_10967970
{
public:
    void Unk_10967970(int Slack);

private:
    UnkType_110bec68_067970_Item* unk_00;
    int unk_04;
    int unk_08;
};

// UnkType_10967970::Unk_10967970
void UnkType_10967970::Unk_10967970(int Slack)
{
    for ( int i = 0; i < unk_04; i++ )
    {
        unk_00[i].~UnkType_110bec68_067970_Item();
    }
    unk_08 = Slack;
    unk_04 = 0;
    unk_00 = static_cast<UnkType_110bec68_067970_Item*>(GUnk_111c88a0->Realloc(
        unk_00, Slack * sizeof(UnkType_110bec68_067970_Item), L"FArray"));
}
