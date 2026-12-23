// weapon.cpp -- constructor or destructor of AEWeapon.

#include "../../core/allocator_global.h"

// Destructor at VA 0x10bf7c70 of a class with a vtable (VA 0x110effb0): calls the method at VA
// 0x10cd7a30 and destroys the dynamic array at 0x428 (contents removed through the method at VA
// 0x10bf7710 with 0x0c as the element size, data freed through virtual slot 2 of the allocator at
// VA 0x111c88a0, three words cleared); then runs its base class's destructor inline (vtable VA
// 0x110ef9a8: the method at VA 0x10cd7a30 again and the member at 0x3fc, destructor at VA
// 0x1090ba70) and finally the next base destructor at VA 0x10bee4f0. The class, member and method
// names are invented; the offsets and the addresses are the binary's.

class UnkType_10bf7c70_Root
{
public:
    virtual ~UnkType_10bf7c70_Root();

    void Unk_10cd7a30();

private:
    unsigned char unk_04[0x3fc - 0x04];
};

class UnkType_10bf7c70_3fc
{
public:
    ~UnkType_10bf7c70_3fc();

private:
    int unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_10bf7c70_Base : public UnkType_10bf7c70_Root
{
public:
    virtual ~UnkType_10bf7c70_Base()
    {
        Unk_10cd7a30();
    }

private:
    UnkType_10bf7c70_3fc unk_3fc;
    unsigned char unk_408[0x428 - 0x408];
};

class UnkType_10bf7c70_428
{
public:
    ~UnkType_10bf7c70_428()
    {
        Unk_10bf7710(0, unk_04, 0x0c);
        if ( unk_00 )
        {
            GUnk_111c88a0->Free(unk_00);
        }
        unk_00 = 0;
        unk_04 = unk_08 = 0;
    }

    void Unk_10bf7710(int Index, int Count, int ElementSize);

    void* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_10bf7c70 : public UnkType_10bf7c70_Base
{
public:
    virtual ~UnkType_10bf7c70();

private:
    UnkType_10bf7c70_428 unk_428;
};

// UnkType_10bf7c70::~UnkType_10bf7c70
UnkType_10bf7c70::~UnkType_10bf7c70()
{
    Unk_10cd7a30();
}

// A member function at VA 0x10bf8b50 that returns, by value, the 12-byte result of the member at VA
// 0x10bf8a30 of the object the pointer at 0x420 refers to. The class, method and member names are
// invented; the offsets and addresses are the binary's.

struct UnkType_10bf8a30_Result
{
    float unk_00;
    float unk_04;
    float unk_08;
};

class UnkType_10bf8a30
{
public:
    UnkType_10bf8a30_Result Unk_10bf8a30();
};

class UnkType_10bf8b50
{
public:
    UnkType_10bf8a30_Result Unk_10bf8b50();

private:
    unsigned char unk_000[0x420];
    UnkType_10bf8a30* unk_420;
};

// UnkType_10bf8b50::Unk_10bf8b50
UnkType_10bf8a30_Result UnkType_10bf8b50::Unk_10bf8b50()
{
    return unk_420->Unk_10bf8a30();
}

// A member function at VA 0x10bf8ea0 that calls the member at VA 0x10bf8d90 and then, when the
// pointer at 0x48c is not null, stores 0.5 in the float at 0x2b8 of its object. The class, method
// and member names are invented; the offsets, addresses and constant are the binary's.

class UnkType_10bf8ea0_Item
{
public:
    unsigned char unk_000[0x2b8];
    float unk_2b8;
};

class UnkType_10bf8ea0
{
public:
    void Unk_10bf8d90();
    void Unk_10bf8ea0();

private:
    unsigned char unk_000[0x48c];
    UnkType_10bf8ea0_Item* unk_48c;
};

// UnkType_10bf8ea0::Unk_10bf8ea0
void UnkType_10bf8ea0::Unk_10bf8ea0()
{
    Unk_10bf8d90();
    if ( unk_48c )
    {
        unk_48c->unk_2b8 = 0.5f;
    }
}
