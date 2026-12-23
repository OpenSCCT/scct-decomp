// font.cpp -- functions at file offsets 0x7dfc0 to 0x7e180.

#include "../core/allocator_global.h"

// Constructor at VA 0x1097dfc0 of a class whose vtable is at VA 0x110c16b0: runs the base
// constructor at VA 0x10cd7930; clears the array member at 0x2c; and constructs the member at 0x38,
// an array with a hash table, cleared with the table size at 0x10 of it set to 8, by passing it to
// the method at VA 0x1097d240. The class, member and method names are invented; the offsets, the
// constant and the addresses are the binary's.

class UnkType_1097d240_07dfc0_Array
{
public:
    UnkType_1097d240_07dfc0_Array()
    : unk_00(0)
    , unk_04(0)
    , unk_08(0)
    {
    }

private:
    void* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_1097d240_07dfc0 : public UnkType_1097d240_07dfc0_Array
{
public:
    UnkType_1097d240_07dfc0()
    : unk_0c(0)
    , unk_10(8)
    {
        Unk_1097d240();
    }

    void Unk_1097d240();

private:
    int* unk_0c;
    int unk_10;
};

class UnkType_1097dfc0_Base
{
public:
    UnkType_1097dfc0_Base();
    virtual void VirtualSlot0();

private:
    unsigned char unk_04[0x28];
};

class UnkType_1097dfc0 : public UnkType_1097dfc0_Base
{
public:
    UnkType_1097dfc0();
    virtual void VirtualSlot0();

private:
    UnkType_1097d240_07dfc0_Array unk_2c;
    UnkType_1097d240_07dfc0 unk_38;
};

// UnkType_1097dfc0::UnkType_1097dfc0
UnkType_1097dfc0::UnkType_1097dfc0()
{
}

// Destructor at VA 0x1097e180 of a class whose vtable is at VA 0x110c16b0: calls the method at VA
// 0x10cd7a30; destroys the member at 0x38, an array of 8-byte elements with a hash table (frees the
// table at 0x0c of it and clears it and the value at 0x10, then removes the elements with the
// method at VA 0x1097d830), and the array member at 0x2c (removes its elements with the method at
// VA 0x1097de20), freeing each array's data through virtual slot 2 of the allocator the global at
// VA 0x111c88a0 points to and clearing it; then runs the base destructor at VA 0x10cdc460. The
// class, member and method names are invented; the offsets, the size and the addresses are the
// binary's.

class UnkType_1097de20_07e180
{
public:
    ~UnkType_1097de20_07e180()
    {
        Unk_1097de20(0, unk_04);
        if ( unk_00 )
        {
            GUnk_111c88a0->Free(unk_00);
        }
        unk_00 = 0;
        unk_04 = unk_08 = 0;
    }

    void Unk_1097de20(int Index, int Count);

private:
    void* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_1097d830_07e180
{
public:
    ~UnkType_1097d830_07e180()
    {
        Unk_1097d830(0, unk_04, 8);
        if ( unk_00 )
        {
            GUnk_111c88a0->Free(unk_00);
        }
        unk_00 = 0;
        unk_04 = unk_08 = 0;
    }

    void Unk_1097d830(int Index, int Count, int ElementSize);

private:
    void* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_1097d830_07e180_Map : public UnkType_1097d830_07e180
{
public:
    ~UnkType_1097d830_07e180_Map()
    {
        if ( unk_0c )
        {
            GUnk_111c88a0->Free(unk_0c);
        }
        unk_0c = 0;
        unk_10 = 0;
    }

private:
    int* unk_0c;
    int unk_10;
};

class UnkType_1097e180_Base
{
public:
    virtual ~UnkType_1097e180_Base();
    void Unk_10cd7a30();

private:
    unsigned char unk_04[0x28];
};

class UnkType_1097e180 : public UnkType_1097e180_Base
{
public:
    virtual ~UnkType_1097e180();

private:
    UnkType_1097de20_07e180 unk_2c;
    UnkType_1097d830_07e180_Map unk_38;
};

// UnkType_1097e180::~UnkType_1097e180
UnkType_1097e180::~UnkType_1097e180()
{
    Unk_10cd7a30();
}
