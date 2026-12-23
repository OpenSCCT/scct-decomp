// volume_texture.cpp -- functions at file offsets 0x75c30 to 0x7c340.

#include "../core/allocator_global.h"

// Method at VA 0x10975c30: unless bit 5 of the value at 0x98 of the object at 0x0c is set, calls
// virtual slot 0 of the member at 0x10 of that object's object at 0xbc; returns the value at 0x1c
// of the object at 0xbc. The class, member and method names are invented; the offsets and the
// constant are the binary's.

class UnkType_10975c30_10
{
public:
    virtual void VirtualSlot0();
};

class UnkType_10975c30_bc
{
public:
    unsigned char unk_00[0x10];
    UnkType_10975c30_10 unk_10;
    unsigned char unk_14[0x1c - 0x14];
    int unk_1c;
};

class UnkType_10975c30_0c
{
public:
    unsigned char unk_00[0x98];
    unsigned int unk_98;
    unsigned char unk_9c[0xbc - 0x9c];
    UnkType_10975c30_bc* unk_bc;
};

class UnkType_10975c30
{
public:
    int Unk_10975c30();

private:
    unsigned char unk_00[0x0c];
    UnkType_10975c30_0c* unk_0c;
};

// UnkType_10975c30::Unk_10975c30
int UnkType_10975c30::Unk_10975c30()
{
    if ( !(unk_0c->unk_98 & 0x20) )
    {
        UnkType_10975c30_bc* Object = unk_0c->unk_bc;
        Object->unk_10.VirtualSlot0();
    }
    return unk_0c->unk_bc->unk_1c;
}

// Constructor at VA 0x1097c340 of a class whose vtable is at VA 0x110c1508: runs the base
// constructor at VA 0x1097b210, then stores at 0xe8 a new 0x14-byte object (allocated through slot
// 0 of the allocator the global at VA 0x111c88a0 points to, tagged "FStaticVolumeTexture"; vtable
// at VA 0x110c0e28) that points back to this one at 0x0c, holds 0x100 times the value at 0x04 of
// this object plus 0x34 as a 64-bit value at 0x04 and 1 at 0x10, or 0 when the allocation fails.
// The class and member names are invented; the offsets, the sizes, the constants, the tag and the
// addresses are the binary's.

inline void* operator new(unsigned int Size, const unsigned short* Tag)
{
    return GUnk_111c88a0->Malloc(Size, Tag);
}

class UnkType_1097c340_Base
{
public:
    UnkType_1097c340_Base();
    virtual ~UnkType_1097c340_Base();

    int unk_04;

private:
    unsigned char unk_08[0xe8 - 0x08];
};

#pragma pack(push, 4)

class UnkType_110c0e28_07c340_Base
{
public:
    UnkType_110c0e28_07c340_Base(UnkType_1097c340_Base* Owner)
    : unk_08(Owner)
    {
    }

    unsigned __int64 unk_00;
    UnkType_1097c340_Base* unk_08;
    int unk_0c;
};

class UnkType_110c0e28_07c340 : public UnkType_110c0e28_07c340_Base
{
public:
    UnkType_110c0e28_07c340(UnkType_1097c340_Base* Owner)
    : UnkType_110c0e28_07c340_Base(Owner)
    {
        unk_00 = (unsigned __int64)(unsigned int)Owner->unk_04 * 0x100 + 0x34;
        unk_0c = 1;
    }

    virtual ~UnkType_110c0e28_07c340();
};

#pragma pack(pop)

class UnkType_1097c340 : public UnkType_1097c340_Base
{
public:
    UnkType_1097c340();
    virtual ~UnkType_1097c340();

private:
    UnkType_110c0e28_07c340* unk_e8;
};

// UnkType_1097c340::UnkType_1097c340
UnkType_1097c340::UnkType_1097c340()
{
    unk_e8 = new(L"FStaticVolumeTexture") UnkType_110c0e28_07c340(this);
}
