// sensor.cpp -- functions at file offsets 0x358120 to 0x358410.

#include "../../core/allocator_global.h"

// File offset 0x358120, VA 0x10c58120: it looks for the object at 0x488 in the array of 8-byte
// entries at 0x4bc (count at 0x4c0); when it is missing it adds a zeroed entry through the array's
// method at 0x10c57700 and stores the object in it. Either way it copies the object's byte at 0x235
// to the entry's byte at 0x4 and returns 0. The class, method, structure, member and local names
// are invented; the offsets and the bytes are the binary's.

class UnkType_10c58120_Object
{
public:
    unsigned char unk_0[0x235];
    unsigned char unk_235;
};

struct UnkType_10c58120_Entry
{
    UnkType_10c58120_Object* unk_0;
    unsigned char unk_4;
};

class UnkType_10c58120_Array
{
public:
    int Unk_10c57700(int ElementSize, int Count);

    UnkType_10c58120_Entry* unk_0;
    int unk_4;
    int unk_8;
};

class UnkType_10c58120
{
public:
    int Unk_10c58120();

    unsigned char unk_0[0x488];
    UnkType_10c58120_Object* unk_488;
    unsigned char unk_48c[0x30];
    UnkType_10c58120_Array unk_4bc;
};

// UnkType_10c58120::Unk_10c58120
int UnkType_10c58120::Unk_10c58120()
{
    int Index;

    for ( Index = 0; Index < unk_4bc.unk_4; Index++ )
    {
        UnkType_10c58120_Entry& Entry = unk_4bc.unk_0[Index];

        if ( Entry.unk_0 == unk_488 )
        {
            Entry.unk_4 = unk_488->unk_235;
            return 0;
        }
    }
    UnkType_10c58120_Entry& Added = unk_4bc.unk_0[unk_4bc.Unk_10c57700(8, 1)];

    Added.unk_0 = unk_488;
    Added.unk_4 = unk_488->unk_235;
    return 0;
}

// File offset 0x358410, VA 0x10c58410: a destructor: it installs the vtable at 0x111069b0, calls
// the method at 0x10cd7a30, destroys the arrays at 0x4bc (removing its 8-byte elements with the
// method at 0x10c57610) and 0x48c (removing its 4-byte elements with the method at 0x10929a90),
// freeing their data through the allocator at 0x111c88a0, and ends in the base destructor at
// 0x10bee4f0. The class, method and member names are invented; the offsets and the bytes are the
// binary's.

class UnkType_10c58410_Base
{
public:
    virtual ~UnkType_10c58410_Base();

    unsigned char unk_4[0x488];
};

class UnkType_10929a90
{
public:
    ~UnkType_10929a90()
    {
        Unk_10929a90(0, unk_4, 4);
        if ( unk_0 != 0 )
        {
            GUnk_111c88a0->Free(unk_0);
        }
        unk_0 = 0;
        unk_8 = 0;
        unk_4 = 0;
    }

    void Unk_10929a90(int Index, int Count, int Size);

    void* unk_0;
    int unk_4;
    int unk_8;
};

class UnkType_10c57610
{
public:
    ~UnkType_10c57610()
    {
        Unk_10c57610(0, unk_4, 8);
        if ( unk_0 != 0 )
        {
            GUnk_111c88a0->Free(unk_0);
        }
        unk_0 = 0;
        unk_8 = 0;
        unk_4 = 0;
    }

    void Unk_10c57610(int Index, int Count, int Size);

    void* unk_0;
    int unk_4;
    int unk_8;
};

class UnkType_10c58410 : public UnkType_10c58410_Base
{
public:
    virtual ~UnkType_10c58410();
    void Unk_10cd7a30();

    UnkType_10929a90 unk_48c;
    unsigned char unk_498[0x24];
    UnkType_10c57610 unk_4bc;
};

// UnkType_10c58410::~UnkType_10c58410
UnkType_10c58410::~UnkType_10c58410()
{
    Unk_10cd7a30();
}
