// convex_volume.cpp -- functions at file offsets 0x74020 to 0x74110.

#include "../core/allocator_global.h"

// Constructor at VA 0x10974020 of a class whose vtable is at VA 0x110c0c30: runs the base
// constructor at VA 0x109732b0 and clears the array members at 0x54 and 0x60. The class and member
// names are invented; the offsets and the addresses are the binary's.

class UnkType_10974020_Base
{
public:
    UnkType_10974020_Base();
    virtual void VirtualSlot0();

private:
    unsigned char unk_04[0x50];
};

class UnkType_109732b0_074020
{
public:
    UnkType_109732b0_074020()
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

class UnkType_10974020 : public UnkType_10974020_Base
{
public:
    UnkType_10974020();
    virtual void VirtualSlot0();

private:
    UnkType_109732b0_074020 unk_54;
    UnkType_109732b0_074020 unk_60;
};

// UnkType_10974020::UnkType_10974020
UnkType_10974020::UnkType_10974020()
{
}

// File offset 0x74050, VA 0x10974050: it copies the seven words at offset 0x6c of this object to
// the block its first argument points to, and returns that block. Its second argument is not used.
// The class, struct, method and parameter names are invented; the offset and the bytes are the
// binary's.

struct UnkType_10974050_Block
{
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0c;
    int unk_10;
    int unk_14;
    int unk_18;
};

class UnkType_10974050
{
public:
    UnkType_10974050_Block *UnkCopyBlock(UnkType_10974050_Block *Out, int Unused) const;

private:
    unsigned char unk_00[0x6c];     // not read by this function
    UnkType_10974050_Block unk_6c;
};

// UnkType_10974050::UnkCopyBlock
UnkType_10974050_Block *
UnkType_10974050::UnkCopyBlock(UnkType_10974050_Block *Out, int Unused) const
{
    *Out = unk_6c;
    return Out;
}

// Method at VA 0x10974070: passes its archive argument to the method at VA 0x10972710 of its base
// class, then serialises the members at 0x54, 0x60 and 0x6c through the free functions at VA
// 0x10973f10, 0x10973d10 and 0x109724f0, each on the archive the previous one returns. The class,
// member and function names are invented; the offsets and the addresses are the binary's.

class UnkType_10974070_Archive
{
public:
    virtual ~UnkType_10974070_Archive();
};

class UnkType_10974070_54
{
public:
    void* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_10974070_60
{
public:
    void* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_10974070_6c
{
public:
    void* unk_00;
    int unk_04;
    int unk_08;
};

UnkType_10974070_Archive& Unk_10973f10(UnkType_10974070_Archive& Archive,
                                       UnkType_10974070_54& Value);

UnkType_10974070_Archive& Unk_10973d10(UnkType_10974070_Archive& Archive,
                                       UnkType_10974070_60& Value);

UnkType_10974070_Archive& Unk_109724f0(UnkType_10974070_Archive& Archive,
                                       UnkType_10974070_6c& Value);

class UnkType_10974070_Base
{
public:
    void Unk_10972710(UnkType_10974070_Archive& Archive);

private:
    unsigned char unk_00[0x54];
};

class UnkType_10974070 : public UnkType_10974070_Base
{
public:
    void Unk_10974070(UnkType_10974070_Archive& Archive);

private:
    UnkType_10974070_54 unk_54;
    UnkType_10974070_60 unk_60;
    UnkType_10974070_6c unk_6c;
};

// UnkType_10974070::Unk_10974070
void UnkType_10974070::Unk_10974070(UnkType_10974070_Archive& Archive)
{
    Unk_10972710(Archive);
    Unk_109724f0(Unk_10973d10(Unk_10973f10(Archive, unk_54), unk_60), unk_6c);
}

// Destructor at VA 0x10974110 of a class whose vtable is at VA 0x110c0c30: calls the method at VA
// 0x10cd7a30; destroys the array members at 0x60 (removes its 16-byte elements with the method at
// VA 0x10973ad0) and 0x54 (removes its elements with the method at VA 0x10973e90), freeing each
// one's data through virtual slot 2 of the allocator the global at VA 0x111c88a0 points to and
// clearing it; then runs the destructor of the base class whose vtable is at VA 0x110c0b98, which
// calls the method at VA 0x10cd7a30 again before the base destructor at VA 0x10cdc460. The class,
// member and method names are invented; the offsets, the size and the addresses are the binary's.

class UnkType_10973ad0_074110
{
public:
    ~UnkType_10973ad0_074110()
    {
        Unk_10973ad0(0, unk_04, 16);
        if ( unk_00 )
        {
            GUnk_111c88a0->Free(unk_00);
        }
        unk_00 = 0;
        unk_04 = unk_08 = 0;
    }

    void Unk_10973ad0(int Index, int Count, int ElementSize);

private:
    void* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_10973e90_074110
{
public:
    ~UnkType_10973e90_074110()
    {
        Unk_10973e90(0, unk_04);
        if ( unk_00 )
        {
            GUnk_111c88a0->Free(unk_00);
        }
        unk_00 = 0;
        unk_04 = unk_08 = 0;
    }

    void Unk_10973e90(int Index, int Count);

private:
    void* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_10974110_Base
{
public:
    virtual ~UnkType_10974110_Base();
    void Unk_10cd7a30();

private:
    unsigned char unk_04[0x2c];
};

class UnkType_110c0b98 : public UnkType_10974110_Base
{
public:
    virtual ~UnkType_110c0b98()
    {
        Unk_10cd7a30();
    }

private:
    unsigned char unk_30[0x24];
};

class UnkType_10974110 : public UnkType_110c0b98
{
public:
    virtual ~UnkType_10974110();

private:
    UnkType_10973e90_074110 unk_54;
    UnkType_10973ad0_074110 unk_60;
};

// UnkType_10974110::~UnkType_10974110
UnkType_10974110::~UnkType_10974110()
{
    Unk_10cd7a30();
}
