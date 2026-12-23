// lightning.cpp -- functions at file offsets 0x305a50 to 0x306cf0.

#include "../../core/allocator_global.h"

// File offset 0x305a50, VA 0x10c05a50: for every non-null entry of the pointer array at offset
// 0x34c (count at 0x350) it sets the byte at offset 0x2e4 to that entry's byte at offset 0x354 when
// its argument is nonzero, else to 0. The class, method and member names are invented; the offset
// and the bytes are the binary's.

class UnkType_10c05a50_Item
{
public:
    unsigned char unk_0[0x2e4];
    unsigned char unk_2e4;
    unsigned char unk_2e5[0x354 - 0x2e5];
    unsigned char unk_354;
};

class UnkType_10c05a50
{
public:
    unsigned char unk_0[0x34c];
    UnkType_10c05a50_Item** unk_34c;
    int unk_350;

    void Unk_10c05a50(int Enable);
};

// UnkType_10c05a50::Unk_10c05a50
void UnkType_10c05a50::Unk_10c05a50(int Enable)
{
    for ( int i = 0; i < unk_350; i++ )
    {
        UnkType_10c05a50_Item* Item = unk_34c[i];
        if ( Item )
        {
            Item->unk_2e4 = Enable ? Item->unk_354 : 0;
        }
    }
}

// A member function at VA 0x10c05b70: when bit 0 of the flags at 0x358 is set, it calls the member
// at VA 0x10c05a50 with the argument 1. The class, method and member names are invented; the
// offsets and addresses are the binary's.

class UnkType_10c05b70
{
public:
    void Unk_10c05a50(int Value);
    void Unk_10c05b70();

private:
    unsigned char unk_000[0x358];
    unsigned int unk_358;
};

// UnkType_10c05b70::Unk_10c05b70
void UnkType_10c05b70::Unk_10c05b70()
{
    if ( unk_358 & 1 )
    {
        Unk_10c05a50(1);
    }
}

// File offset 0x305b90, VA 0x10c05b90: when bit 0x1 of the byte at offset 0x358 is set, it clears
// the byte at offset 0x2e4 of every non-null entry of the pointer array at offset 0x34c (count at
// 0x350). The class, method and member names are invented; the offset and the bytes are the
// binary's.

class UnkType_10c05b90_Item
{
public:
    unsigned char unk_0[0x2e4];
    unsigned char unk_2e4;
};

class UnkType_10c05b90
{
public:
    unsigned char unk_0[0x34c];
    UnkType_10c05b90_Item** unk_34c;
    int unk_350;
    unsigned char unk_354[0x358 - 0x354];
    unsigned char unk_358;

    void Unk_10c05b90();
};

// UnkType_10c05b90::Unk_10c05b90
void UnkType_10c05b90::Unk_10c05b90()
{
    if ( unk_358 & 1 )
    {
        for ( int i = 0; i < unk_350; i++ )
        {
            if ( unk_34c[i] )
            {
                unk_34c[i]->unk_2e4 = 0;
            }
        }
    }
}

// File offset 0x3060b0, VA 0x10c060b0: when its argument is non-null it finds the 0x34-byte entry
// of the array at offset 0x378 (count at 0x37c) whose first word equals the argument's word at
// offset 0x4, stores the entry's index at offset 0x374 and copies the entry's word at offset 0xc to
// offset 0x35c. The class, method and member names are invented; the offset and the bytes are the
// binary's.

struct UnkType_10c060b0_Entry
{
    int unk_0;
    unsigned char unk_4[0xc - 0x4];
    int unk_c;
    unsigned char unk_10[0x34 - 0x10];
};

class UnkType_10c060b0_Item
{
public:
    int unk_0;
    int unk_4;
};

class UnkType_10c060b0
{
public:
    unsigned char unk_0[0x35c];
    int unk_35c;
    unsigned char unk_360[0x374 - 0x360];
    int unk_374;
    UnkType_10c060b0_Entry* unk_378;
    int unk_37c;

    UnkType_10c060b0_Entry* GetUnk378(int Index)
    {
        return ( Index >= 0 && Index < unk_37c ) ? &unk_378[Index] : 0;
    }

    void Unk_10c060b0(const UnkType_10c060b0_Item* Item);
};

// UnkType_10c060b0::Unk_10c060b0
void UnkType_10c060b0::Unk_10c060b0(const UnkType_10c060b0_Item* Item)
{
    if ( Item )
    {
        for ( int i = 0; i < unk_37c; i++ )
        {
            if ( unk_378[i].unk_0 == Item->unk_4 )
            {
                unk_374 = i;
                UnkType_10c060b0_Entry* Entry = GetUnk378(i);
                if ( Entry )
                {
                    unk_35c = Entry->unk_c;
                }
                return;
            }
        }
    }
}

// File offset 0x306cf0, VA 0x10c06cf0: a destructor: it installs the vtable at 0x110f5980, calls
// the method at 0x10cd7a30, destroys the arrays at 0x384 (removing its 8-byte elements with the
// method at 0x10c05f00) and 0x378 (emptying it with the method at 0x10c06b80) and 0x34c (removing
// its 4-byte elements with the method at 0x10bdb330), freeing their data through the allocator at
// 0x111c88a0, and ends in the base destructor at 0x10c068f0. The class, method and member names are
// invented; the offsets and the bytes are the binary's.

class UnkType_10c06cf0_Base
{
public:
    virtual ~UnkType_10c06cf0_Base();

    unsigned char unk_4[0x348];
};

class UnkType_10bdb330
{
public:
    ~UnkType_10bdb330()
    {
        Unk_10bdb330(0, unk_4, 4);
        if ( unk_0 != 0 )
        {
            GUnk_111c88a0->Free(unk_0);
        }
        unk_0 = 0;
        unk_8 = 0;
        unk_4 = 0;
    }

    void Unk_10bdb330(int Index, int Count, int Size);

    void* unk_0;
    int unk_4;
    int unk_8;
};

class UnkType_10c06b80
{
public:
    ~UnkType_10c06b80()
    {
        Unk_10c06b80(0, unk_4);
        if ( unk_0 != 0 )
        {
            GUnk_111c88a0->Free(unk_0);
        }
        unk_0 = 0;
        unk_8 = 0;
        unk_4 = 0;
    }

    void Unk_10c05e70(int Index, int Count, int Size);
    void Unk_10c06b80(int Index, int Count);

    void* unk_0;
    int unk_4;
    int unk_8;
};

class UnkType_10c05f00
{
public:
    ~UnkType_10c05f00()
    {
        Unk_10c05f00(0, unk_4, 8);
        if ( unk_0 != 0 )
        {
            GUnk_111c88a0->Free(unk_0);
        }
        unk_0 = 0;
        unk_8 = 0;
        unk_4 = 0;
    }

    void Unk_10c05f00(int Index, int Count, int Size);

    void* unk_0;
    int unk_4;
    int unk_8;
};

class UnkType_10c06cf0 : public UnkType_10c06cf0_Base
{
public:
    virtual ~UnkType_10c06cf0();
    void Unk_10cd7a30();

    UnkType_10bdb330 unk_34c;
    unsigned char unk_358[0x20];
    UnkType_10c06b80 unk_378;
    UnkType_10c05f00 unk_384;
};

// UnkType_10c06cf0::~UnkType_10c06cf0
UnkType_10c06cf0::~UnkType_10c06cf0()
{
    Unk_10cd7a30();
}
