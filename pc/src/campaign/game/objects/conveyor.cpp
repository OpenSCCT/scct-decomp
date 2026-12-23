// conveyor.cpp -- functions at file offsets 0x341bc0 to 0x342a10.

#include "../../core/allocator_global.h"

// File offset 0x341bc0, VA 0x10c41bc0: it searches the four key-value pairs at offset 0x414 for its
// first argument; when found it stores the value through its second argument and returns 1, else
// returns 0. The class, method and member names are invented; the offset and the bytes are the
// binary's.

struct UnkType_10c41bc0_Pair
{
    int unk_0;
    int unk_4;
};

class UnkType_10c41bc0
{
public:
    unsigned char unk_0[0x414];
    UnkType_10c41bc0_Pair unk_414[4];

    int Unk_10c41bc0(int Key, int* Out);
};

// UnkType_10c41bc0::Unk_10c41bc0
int UnkType_10c41bc0::Unk_10c41bc0(int Key, int* Out)
{
    for ( int i = 0; i < 4; i++ )
    {
        if ( unk_414[i].unk_0 == Key )
        {
            *Out = unk_414[i].unk_4;
            return 1;
        }
    }
    return 0;
}

// File offset 0x341c00, VA 0x10c41c00: it stores its two arguments as the key-value pair at offset
// 0x414 selected by the index at offset 0x40c, advances that index, wrapping to 0 at 4, and returns
// 1. The class, method and member names are invented; the offset and the bytes are the binary's.

struct UnkType_10c41c00_Pair
{
    int unk_0;
    int unk_4;
};

class UnkType_10c41c00
{
public:
    unsigned char unk_0[0x40c];
    int unk_40c;
    unsigned char unk_410[0x414 - 0x410];
    UnkType_10c41c00_Pair unk_414[4];

    int Unk_10c41c00(int Key, int Value);
};

// UnkType_10c41c00::Unk_10c41c00
int UnkType_10c41c00::Unk_10c41c00(int Key, int Value)
{
    unk_414[unk_40c].unk_0 = Key;
    unk_414[unk_40c].unk_4 = Value;
    unk_40c++;
    if ( unk_40c >= 4 )
    {
        unk_40c = 0;
    }
    return 1;
}

// File offset 0x341d70, VA 0x10c41d70: when its first argument is not -1 and its second is
// non-null, it takes the 0x3c-byte entry it selects in the array at offset 0x68 of the object
// reached through offsets 0x400 and 0x34c, stores the first of that entry's three words at offset
// 0xc that is not -1 through the second argument and returns 1; otherwise it returns 0. The class,
// method and member names are invented; the offset and the bytes are the binary's.

struct UnkType_10c41d70_Entry
{
    unsigned char unk_0[0xc];
    int unk_c[3];
    unsigned char unk_18[0x3c - 0x18];
};

class UnkType_10c41d70_Table
{
public:
    unsigned char unk_0[0x68];
    UnkType_10c41d70_Entry* unk_68;
};

class UnkType_10c41d70_Owner
{
public:
    unsigned char unk_0[0x34c];
    UnkType_10c41d70_Table* unk_34c;
};

class UnkType_10c41d70
{
public:
    unsigned char unk_0[0x400];
    UnkType_10c41d70_Owner* unk_400;

    int Unk_10c41d70(int Index, int* Out);
};

// UnkType_10c41d70::Unk_10c41d70
int UnkType_10c41d70::Unk_10c41d70(int Index, int* Out)
{
    if ( Index != -1 && Out )
    {
        for ( int i = 0; i < 3; i++ )
        {
            if ( unk_400->unk_34c->unk_68[Index].unk_c[i] != -1 )
            {
                *Out = unk_400->unk_34c->unk_68[Index].unk_c[i];
                return 1;
            }
        }
        return 0;
    }
    return 0;
}

// File offset 0x342040, VA 0x10c42040: when Id is not -1 and Out is set, it asks the method at
// 0x10c41d70 for the id of each index below the count at 0x6c of the object at 0x34c of the object
// at 0x400; at the first index whose id is Id it stores the index in Out and returns 1. Otherwise
// it returns 0. The class, method, member, local and parameter names are invented; the offsets, the
// constants and the bytes are the binary's.

class UnkType_10c42040_Table
{
public:
    unsigned char unk_0[0x6c];
    int unk_6c;
};

class UnkType_10c42040_Owner
{
public:
    unsigned char unk_0[0x34c];
    UnkType_10c42040_Table* unk_34c;
};

class UnkType_10c42040
{
public:
    void Unk_10c41d70(int Index, int* Id);
    int Unk_10c42040(int Id, int* Out);

    unsigned char unk_0[0x400];
    UnkType_10c42040_Owner* unk_400;
};

// UnkType_10c42040::Unk_10c42040
int UnkType_10c42040::Unk_10c42040(int Id, int* Out)
{
    int Count;
    int Index;

    if ( Id == -1 || Out == 0 )
    {
        return 0;
    }
    Count = unk_400->unk_34c->unk_6c;
    for ( Index = 0; Index < Count; Index++ )
    {
        int Found;

        Unk_10c41d70(Index, &Found);
        if ( Found == Id )
        {
            *Out = Index;
            return 1;
        }
    }
    return 0;
}

// File offset 0x342a10, VA 0x10c42a10: a destructor: it installs the vtable at 0x110ff550, calls
// the method at 0x10cd7a30, destroys the arrays at 0x458 (removing its 4-byte elements with the
// method at 0x10bd7270) and 0x44c (removing its 4-byte elements with the method at 0x10bd7270) and
// 0x440 (removing its 4-byte elements with the method at 0x10929a90), freeing their data through
// the allocator at 0x111c88a0, and ends in the base destructor at 0x10bee4f0. The class, method and
// member names are invented; the offsets and the bytes are the binary's.

class UnkType_10c42a10_Base
{
public:
    virtual ~UnkType_10c42a10_Base();

    unsigned char unk_4[0x43c];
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

class UnkType_10bd7270
{
public:
    ~UnkType_10bd7270()
    {
        Unk_10bd7270(0, unk_4, 4);
        if ( unk_0 != 0 )
        {
            GUnk_111c88a0->Free(unk_0);
        }
        unk_0 = 0;
        unk_8 = 0;
        unk_4 = 0;
    }

    void Unk_10bd7270(int Index, int Count, int Size);

    void* unk_0;
    int unk_4;
    int unk_8;
};

class UnkType_10c42a10 : public UnkType_10c42a10_Base
{
public:
    virtual ~UnkType_10c42a10();
    void Unk_10cd7a30();

    UnkType_10929a90 unk_440;
    UnkType_10bd7270 unk_44c;
    UnkType_10bd7270 unk_458;
};

// UnkType_10c42a10::~UnkType_10c42a10
UnkType_10c42a10::~UnkType_10c42a10()
{
    Unk_10cd7a30();
}
