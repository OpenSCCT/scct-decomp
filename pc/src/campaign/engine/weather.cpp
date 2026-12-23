// weather.cpp -- functions at file offsets 0x12d270 to 0x12e5f0.

#include "../core/allocator_global.h"
#include "../level/level_globals.h"

// Method at VA 0x10a2d270: calls the method at VA 0x10a2ce10 with its argument, the byte at 0x9c,
// the value at 0xa0 and the float at 0xa4 less the float at 0xcc. The class, member and method
// names are invented; the offsets and the address are the binary's.

class UnkType_10a2d270
{
public:
    void Unk_10a2ce10(int Value, unsigned char Flag, int Other, float Delta);
    void Unk_10a2d270(int Value);

private:
    char unk_0[0x9c];
    unsigned char unk_9c;
    char unk_9d[0xa0 - 0x9d];
    int unk_a0;
    float unk_a4;
    char unk_a8[0xcc - 0xa8];
    float unk_cc;
};

// UnkType_10a2d270::Unk_10a2d270
void UnkType_10a2d270::Unk_10a2d270(int Value)
{
    Unk_10a2ce10(Value, unk_9c, unk_a0, unk_a4 - unk_cc);
}

// File offset 0x12e460, VA 0x10a2e460: a destructor: it installs its class's virtual table, calls
// the base's method at VA 0x10cd7a30, destroys the array at offset 0x118 (its method at VA
// 0x10a2d0c0 removes every element), the array at offset 0x108 (its method at VA 0x10929a90 removes
// every element), the array at offset 0xd0 (its method at VA 0x10a2d150 removes every element), the
// array at offset 0x68 (its method at VA 0x10a2d1e0 removes every element), the array at offset
// 0x5c (its method at VA 0x10a2d150 removes every element), the array at offset 0x4c (its method at
// VA 0x10a2d0c0 removes every element), the array at offset 0x40 (its method at VA 0x10929a90
// removes every element), the array at offset 0x34 (its method at VA 0x10929a90 removes every
// element), freeing each block through the allocator at VA 0x111c88a0, and the base destructor at
// VA 0x10cdc460 runs last. The class and member names are invented; the offset and the bytes are
// the binary's.

class UnkType_10a2e460_Object
{
public:
    virtual ~UnkType_10a2e460_Object();

    void Unk_10cd7a30();

    unsigned char unk_4[0x28 - 0x4];
};

class UnkType_10a2e460_ArrayA
{
public:
    void* Data;
    int ArrayNum;
    int ArrayMax;

    void Unk_10929a90(int Index, int Count, int ElementSize);

    ~UnkType_10a2e460_ArrayA()
    {
        Unk_10929a90(0, ArrayNum, 4);
        if ( Data )
        {
            GUnk_111c88a0->Free(Data);
        }
        Data = 0;
        ArrayNum = ArrayMax = 0;
    }
};

class UnkType_10a2e460_ArrayB
{
public:
    void* Data;
    int ArrayNum;
    int ArrayMax;

    void Unk_10a2d0c0(int Index, int Count, int ElementSize);

    ~UnkType_10a2e460_ArrayB()
    {
        Unk_10a2d0c0(0, ArrayNum, 12);
        if ( Data )
        {
            GUnk_111c88a0->Free(Data);
        }
        Data = 0;
        ArrayNum = ArrayMax = 0;
    }
};

class UnkType_10a2e460_ArrayC
{
public:
    void* Data;
    int ArrayNum;
    int ArrayMax;

    void Unk_10a2d150(int Index, int Count, int ElementSize);

    ~UnkType_10a2e460_ArrayC()
    {
        Unk_10a2d150(0, ArrayNum, 4);
        if ( Data )
        {
            GUnk_111c88a0->Free(Data);
        }
        Data = 0;
        ArrayNum = ArrayMax = 0;
    }
};

class UnkType_10a2e460_ArrayD
{
public:
    void* Data;
    int ArrayNum;
    int ArrayMax;

    void Unk_10a2d1e0(int Index, int Count, int ElementSize);

    ~UnkType_10a2e460_ArrayD()
    {
        Unk_10a2d1e0(0, ArrayNum, 64);
        if ( Data )
        {
            GUnk_111c88a0->Free(Data);
        }
        Data = 0;
        ArrayNum = ArrayMax = 0;
    }
};

class UnkType_10a2e460 : public UnkType_10a2e460_Object
{
public:
    unsigned char unk_28[0x34 - 0x28];
    UnkType_10a2e460_ArrayA unk_34;
    UnkType_10a2e460_ArrayA unk_40;
    UnkType_10a2e460_ArrayB unk_4c;
    unsigned char unk_58[0x5c - 0x58];
    UnkType_10a2e460_ArrayC unk_5c;
    UnkType_10a2e460_ArrayD unk_68;
    unsigned char unk_74[0xd0 - 0x74];
    UnkType_10a2e460_ArrayC unk_d0;
    unsigned char unk_dc[0x108 - 0xdc];
    UnkType_10a2e460_ArrayA unk_108;
    unsigned char unk_114[0x118 - 0x114];
    UnkType_10a2e460_ArrayB unk_118;

    virtual ~UnkType_10a2e460();
};

// UnkType_10a2e460::~UnkType_10a2e460
UnkType_10a2e460::~UnkType_10a2e460()
{
    Unk_10cd7a30();
}

// File offset 0x12e5f0, VA 0x10a2e5f0: guess: attaches the object to its owner: stores the owner at
// offset 0xe0 and the flag at bit 0 of 0x74; while the global at VA 0x11232794 is set it passes its
// value at 0x4c to its member at 0x118 (method at VA 0x10a2d970) and adds itself to the list at
// 0x39e4 of the owner's member at 0x7c (method at VA 0x10a2e0b0). It then calls its method at VA
// 0x10a2dbf0 with its member at 0x28 and true. The class, member, parameter and callee names are
// invented; the offset and the bytes are the binary's.

class UnkType_10a2e5f0;

class UnkType_10a2e5f0_List
{
public:
    void Unk_10a2e0b0(UnkType_10a2e5f0* const& Item);
};

class UnkType_10a2e5f0_Level
{
public:
    unsigned char unk_0[0x39e4];
    UnkType_10a2e5f0_List unk_39e4;
};

class UnkType_10a2e5f0_Owner
{
public:
    unsigned char unk_0[0x7c];
    UnkType_10a2e5f0_Level* unk_7c;
};

class UnkType_10a2e5f0_Value
{
public:
    int unk_0;
};

class UnkType_10a2e5f0_Member
{
public:
    void Unk_10a2d970(UnkType_10a2e5f0_Value& Value);
};

class UnkType_10a2e5f0
{
public:
    unsigned char unk_0[0x28];
    void* unk_28;
    unsigned char unk_2c[0x4c - 0x2c];
    UnkType_10a2e5f0_Value unk_4c;
    unsigned char unk_50[0x74 - 0x50];
    unsigned int unk_74_0 : 1;
    unsigned char unk_78[0xe0 - 0x78];
    UnkType_10a2e5f0_Owner* unk_e0;
    unsigned char unk_e4[0x118 - 0xe4];
    UnkType_10a2e5f0_Member unk_118;

    void Unk_10a2e5f0(UnkType_10a2e5f0_Owner* Owner, int bFlag);
    void Unk_10a2dbf0(void* Value, int bFlag);
};

// UnkType_10a2e5f0::Unk_10a2e5f0
void UnkType_10a2e5f0::Unk_10a2e5f0(UnkType_10a2e5f0_Owner* Owner, int bFlag)
{
    unk_e0 = Owner;
    unk_74_0 = bFlag;
    if ( GUnk_11232794 )
    {
        unk_118.Unk_10a2d970(unk_4c);
        UnkType_10a2e5f0_Level* Level = unk_e0->unk_7c;
        if ( Level )
        {
            UnkType_10a2e5f0* Self = this;
            Level->unk_39e4.Unk_10a2e0b0(Self);
        }
    }
    Unk_10a2dbf0(unk_28, 1);
}
