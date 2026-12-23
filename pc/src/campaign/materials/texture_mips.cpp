// texture_mips.cpp -- functions at file offsets 0x78110 to 0x78890.

#include "../core/lazy_byte_array.h"

// Constructor at VA 0x10978110: constructs the member at 0x10, an object whose vtable is at VA
// 0x110bec68: clears its values at 0x04 and 0x08 and constructs its array member at 0x0c cleared,
// with its data allocated for its capacity of 0 through virtual slot 1 of the allocator the global
// at VA 0x111c88a0 points to, tagged "FArray::BYTE". The class and member names are invented; the
// offsets, the tag and the addresses are the binary's.

class UnkType_10978110
{
public:
    UnkType_10978110();

private:
    unsigned char unk_00[0x10];
    UnkType_110bec68 unk_10;
};

// UnkType_10978110::UnkType_10978110
UnkType_10978110::UnkType_10978110()
{
}

// Constructor at VA 0x10978150 taking two bit counts: clears the value at 0x00, stores 1 shifted
// left by each bit count at 0x04 and 0x08 and the bit counts in the bytes at 0x0c and 0x0d;
// constructs the member at 0x10, an object whose vtable is at VA 0x110bec68 and whose base class,
// at 0x04 of it, constructs its array member at 0x08 with the product of the two as its count and
// capacity, its data allocated through virtual slot 1 of the allocator the global at VA 0x111c88a0
// points to, tagged "FArray::BYTE", and then clears its values at 0x00 and 0x04. The class and
// member names are invented; the offsets, the tag and the addresses are the binary's.

class UnkType_10978150
{
public:
    UnkType_10978150(unsigned char WidthBits, unsigned char HeightBits);

private:
    int unk_00;
    int unk_04;
    int unk_08;
    unsigned char unk_0c;
    unsigned char unk_0d;
    UnkType_110bec68 unk_10;
};

// UnkType_10978150::UnkType_10978150
UnkType_10978150::UnkType_10978150(unsigned char WidthBits, unsigned char HeightBits)
: unk_00(0)
, unk_04(1 << WidthBits)
, unk_08(1 << HeightBits)
, unk_0c(WidthBits)
, unk_0d(HeightBits)
, unk_10(unk_04 * unk_08)
{
}

// Destructor of the class at VA 0x10978350, which destroys two 12-byte members at 0x00 and 0x0c.
// The class names are invented; the offsets and the member destructor's address (VA 0x1090ba70) are
// the binary's.

class UnkType_10978350_1090ba70
{
public:
    ~UnkType_10978350_1090ba70();

private:
    int unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_10978350
{
public:
    ~UnkType_10978350();

private:
    UnkType_10978350_1090ba70 unk_00;
    UnkType_10978350_1090ba70 unk_0c;
};

// UnkType_10978350::~UnkType_10978350
UnkType_10978350::~UnkType_10978350()
{
}

// Free function at VA 0x10978890: serialises the object its second argument refers to into the
// object its first argument refers to: the member at 0x10 through the free function at VA
// 0x109781c0, then the values at 0x04 and 0x08 (four bytes each) and the bytes at 0x0c and 0x0d
// through virtual slot 1 (vtable offset 0x04); returns the first argument. The class, member and
// function names are invented; the offsets, the sizes and the address are the binary's.

class UnkType_10978890_Archive
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1(void* Data, int Size);
};

class UnkType_10978890_10
{
public:
    int unk_00;
};

UnkType_10978890_Archive& Unk_109781c0(UnkType_10978890_Archive& Archive,
                                       UnkType_10978890_10& Value);

class UnkType_10978890
{
public:
    int unk_00;
    int unk_04;
    int unk_08;
    unsigned char unk_0c;
    unsigned char unk_0d;
    unsigned char unk_0e[2];
    UnkType_10978890_10 unk_10;
};

// Unk_10978890
UnkType_10978890_Archive& Unk_10978890(UnkType_10978890_Archive& Archive, UnkType_10978890& Value)
{
    Unk_109781c0(Archive, Value.unk_10);
    Archive.VirtualSlot1(&Value.unk_04, 4);
    Archive.VirtualSlot1(&Value.unk_08, 4);
    Archive.VirtualSlot1(&Value.unk_0c, 1);
    Archive.VirtualSlot1(&Value.unk_0d, 1);
    return Archive;
}
