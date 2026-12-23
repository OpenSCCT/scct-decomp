// static_mesh_records.cpp -- functions at file offsets 0xb6b40 to 0xc0f00.

#include "../core/allocator_global.h"

// File offset 0xb6b40, VA 0x109b6b40: it sets the words at offsets 0, 4, 8 and 0xc to zero, the
// half-words at 0x10, 0x12, 0x14 to zero, the half-words at 0x16 and 0x18 to 0xffff, and returns
// this object. The class and method names are invented; the offset and the bytes are the binary's.

class UnkType_109b6b40
{
public:
    UnkType_109b6b40 *UnkReset();

private:
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0c;
    unsigned short unk_10;
    unsigned short unk_12;
    unsigned short unk_14;
    unsigned short unk_16;
    unsigned short unk_18;
};

// UnkType_109b6b40::UnkReset
UnkType_109b6b40 *UnkType_109b6b40::UnkReset()
{
    unk_00 = 0;
    unk_04 = 0;
    unk_08 = 0;
    unk_0c = 0;
    unk_12 = 0;
    unk_10 = 0;
    unk_14 = 0;
    unk_18 = 0xffff;
    unk_16 = 0xffff;
    return this;
}

// File offset 0xb81b0, VA 0x109b81b0: it returns the word at offset 0 of the row, selected by the
// index in its argument, of the table at offset 0x11c of the object at offset 0x80, when that word
// is nonzero; otherwise the word that the pointer at offset 0x28 designates. Rows are 0x80 bytes.
// The class and method names are invented; the offset and the bytes are the binary's.

struct UnkType_109b81b0_Row
{
    int unk_00;
    unsigned char unk_04[0x7c];     // not read by this function
};

struct UnkType_109b81b0_Mid
{
    unsigned char unk_00[0x11c];    // not read by this function
    UnkType_109b81b0_Row *unk_11c;
};

class UnkType_109b81b0
{
public:
    int UnkGetRowValue(int Index) const;

private:
    unsigned char unk_00[0x28];     // not read by this function
    int *unk_28;
    unsigned char unk_2c[0x54];     // not read by this function
    UnkType_109b81b0_Mid *unk_80;
};

// UnkType_109b81b0::UnkGetRowValue
int UnkType_109b81b0::UnkGetRowValue(int Index) const
{
    if ( unk_80->unk_11c != 0 )
    {
        int Value = unk_80->unk_11c[Index].unk_00;
        if ( Value != 0 )
        {
            return Value;
        }
    }
    return *unk_28;
}

// Destructor at VA 0x109c0f00 of a two-member array (data pointer at 0x00, count at 0x04): calls
// the method at VA 0x109bffa0 with 0 and the count, frees the data (when set) through virtual slot
// 2 of the allocator global at VA 0x111c88a0, then zeroes both members. The class, member and
// method names are invented; the offsets and the addresses are the binary's.

class UnkType_109c0f00
{
public:
    ~UnkType_109c0f00();
    void Unk_109bffa0(int Index, int Count);

private:
    void* unk_00;
    int unk_04;
};

// UnkType_109c0f00::~UnkType_109c0f00
UnkType_109c0f00::~UnkType_109c0f00()
{
    Unk_109bffa0(0, unk_04);
    if ( unk_00 )
    {
        GUnk_111c88a0->Free(unk_00);
    }
    unk_00 = 0;
    unk_04 = 0;
}
