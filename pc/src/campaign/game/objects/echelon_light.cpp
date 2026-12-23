// echelon_light.cpp -- functions at file offsets 0x316dd0 to 0x3180b0.

#include "../../core/allocator_global.h"

// A member function at VA 0x10c16dd0 that calls the member at VA 0x1098dc80 and then, when the
// pointer at 0x9c8 of the object the pointer at 0x78 refers to is not null, passes this to the
// member at VA 0x10bdee20 of that pointer's object. The class, method and member names are
// invented; the offsets and addresses are the binary's.

class UnkType_10c16dd0;

class UnkType_10bdee20
{
public:
    void Unk_10bdee20(UnkType_10c16dd0* Item);
};

class UnkType_10c16dd0_Owner
{
public:
    unsigned char unk_000[0x9c8];
    UnkType_10bdee20* unk_9c8;
};

class UnkType_10c16dd0
{
public:
    void Unk_1098dc80();
    void Unk_10c16dd0();

private:
    unsigned char unk_00[0x78];
    UnkType_10c16dd0_Owner* unk_78;
};

// UnkType_10c16dd0::Unk_10c16dd0
void UnkType_10c16dd0::Unk_10c16dd0()
{
    Unk_1098dc80();
    if ( unk_78->unk_9c8 )
    {
        unk_78->unk_9c8->Unk_10bdee20(this);
    }
}

// File offset 0x317180, VA 0x10c17180: it returns 1 when bit 0x1 of the byte at offset 0x360 is
// set, or when an 8-byte entry of the array at offset 0x368 (count at 0x36c) has a non-null object,
// bit 0x1 set in its own flag byte, and both bits 0x1 and 0x2 set in the object's word at offset
// 0x41c; otherwise 0. The class, method and member names are invented; the offset and the bytes are
// the binary's.

class UnkType_10c17180_Item
{
public:
    unsigned char unk_0[0x41c];
    int unk_41c;
};

struct UnkType_10c17180_Entry
{
    UnkType_10c17180_Item* unk_0;
    unsigned char unk_4;
    unsigned char unk_5[3];
};

class UnkType_10c17180
{
public:
    unsigned char unk_0[0x360];
    unsigned char unk_360;
    unsigned char unk_361[0x368 - 0x361];
    UnkType_10c17180_Entry* unk_368;
    int unk_36c;

    int Unk_10c17180();
};

// UnkType_10c17180::Unk_10c17180
int UnkType_10c17180::Unk_10c17180()
{
    if ( unk_360 & 1 )
    {
        return 1;
    }
    for ( int i = 0; i < unk_36c; i++ )
    {
        UnkType_10c17180_Item* Item = unk_368[i].unk_0;
        if ( Item && ( unk_368[i].unk_4 & 1 ) && ( Item->unk_41c & 1 ) && ( Item->unk_41c & 2 ) )
        {
            return 1;
        }
    }
    return 0;
}

// File offset 0x3180b0, VA 0x10c180b0: a destructor: it installs the vtable at 0x110f8110, calls
// the method at 0x10cd7a30, destroys the array at 0x368 (removing its 8-byte elements with the
// method at 0x10c17590 and freeing its data through the allocator at 0x111c88a0) and ends in the
// base destructor at 0x10996320. The class, method and member names are invented; the offsets and
// the bytes are the binary's.

class UnkType_10c180b0_Base
{
public:
    virtual ~UnkType_10c180b0_Base();

    unsigned char unk_4[0x364];
};

class UnkType_10c17590
{
public:
    ~UnkType_10c17590()
    {
        Unk_10c17590(0, unk_4, 8);
        if ( unk_0 != 0 )
        {
            GUnk_111c88a0->Free(unk_0);
        }
        unk_0 = 0;
        unk_8 = 0;
        unk_4 = 0;
    }

    void Unk_10c17590(int Index, int Count, int Size);

    void* unk_0;
    int unk_4;
    int unk_8;
};

class UnkType_10c180b0 : public UnkType_10c180b0_Base
{
public:
    virtual ~UnkType_10c180b0();
    void Unk_10cd7a30();

    UnkType_10c17590 unk_368;
};

// UnkType_10c180b0::~UnkType_10c180b0
UnkType_10c180b0::~UnkType_10c180b0()
{
    Unk_10cd7a30();
}
