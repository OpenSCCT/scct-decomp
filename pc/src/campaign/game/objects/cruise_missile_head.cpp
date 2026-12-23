// cruise_missile_head.cpp -- functions at file offsets 0x345940 to 0x345a30.

#include "../../core/allocator_global.h"

// File offset 0x345940, VA 0x10c45940: a destructor: it installs the vtable at 0x11100180, calls
// the method at 0x10cd7a30, destroys the arrays at 0x410 (removing its 4-byte elements with the
// method at 0x109beb60) and 0x404 (removing its 4-byte elements with the method at 0x10bec6b0),
// freeing their data through the allocator at 0x111c88a0, and ends in the base destructor at
// 0x10bee4f0. The class, method and member names are invented; the offsets and the bytes are the
// binary's.

class UnkType_10c45940_Base
{
public:
    virtual ~UnkType_10c45940_Base();

    unsigned char unk_4[0x400];
};

class UnkType_10bec6b0
{
public:
    ~UnkType_10bec6b0()
    {
        Unk_10bec6b0(0, unk_4, 4);
        if ( unk_0 != 0 )
        {
            GUnk_111c88a0->Free(unk_0);
        }
        unk_0 = 0;
        unk_8 = 0;
        unk_4 = 0;
    }

    void Unk_10bec6b0(int Index, int Count, int Size);

    void* unk_0;
    int unk_4;
    int unk_8;
};

class UnkType_109beb60
{
public:
    ~UnkType_109beb60()
    {
        Unk_109beb60(0, unk_4, 4);
        if ( unk_0 != 0 )
        {
            GUnk_111c88a0->Free(unk_0);
        }
        unk_0 = 0;
        unk_8 = 0;
        unk_4 = 0;
    }

    void Unk_109beb60(int Index, int Count, int Size);

    void* unk_0;
    int unk_4;
    int unk_8;
};

class UnkType_10c45940 : public UnkType_10c45940_Base
{
public:
    virtual ~UnkType_10c45940();
    void Unk_10cd7a30();

    UnkType_10bec6b0 unk_404;
    UnkType_109beb60 unk_410;
};

// UnkType_10c45940::~UnkType_10c45940
UnkType_10c45940::~UnkType_10c45940()
{
    Unk_10cd7a30();
}

// File offset 0x345a30, VA 0x10c45a30: it returns 0 when the method at 0x10bee910 fails for (Ar,
// Second); otherwise it passes every set object of the pointer array at 0x410 (count at 0x414)
// whose word at 0x1d0 is set to the method at 0x10993620 of Ar and returns 1. The class, method,
// member, local and parameter names are invented; the offsets and the bytes are the binary's.

class UnkType_10c45a30_Object
{
};

class UnkType_10c45a30_Item : public UnkType_10c45a30_Object
{
public:
    unsigned char unk_0[0x1d0];
    int unk_1d0;
};

class UnkType_10c45a30_Archive
{
public:
    void Unk_10993620(UnkType_10c45a30_Object* const& Object);
};

class UnkType_10c45a30
{
public:
    int Unk_10bee910(UnkType_10c45a30_Archive& Ar, int Second);
    int Unk_10c45a30(UnkType_10c45a30_Archive& Ar, int Second);

    unsigned char unk_0[0x410];
    UnkType_10c45a30_Item** unk_410;
    int unk_414;
};

// UnkType_10c45a30::Unk_10c45a30
int UnkType_10c45a30::Unk_10c45a30(UnkType_10c45a30_Archive& Ar, int Second)
{
    int Index;

    if ( Unk_10bee910(Ar, Second) )
    {
        for ( Index = 0; Index < unk_414; Index++ )
        {
            UnkType_10c45a30_Item* Item = unk_410[Index];

            if ( Item != 0 && Item->unk_1d0 != 0 )
            {
                Ar.Unk_10993620(Item);
            }
        }
        return 1;
    }
    return 0;
}
