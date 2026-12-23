// hk_penetration_depth.cpp -- functions at file offsets 0x54e030 to 0x54f4d0.

#include "memory_global.h"

// Destructor at VA 0x10e4e030: destroys the arrays at 0x2100, 0x1b0, 0x08, each freeing its storage
// through the allocator (sixth virtual method) unless the top bit of its capacity word is set. The
// class names are invented; the addresses are the binary's.

struct UnkType_10e4e030_Array4
{
    int* unk_00;
    int unk_04;
    int unk_08;

    // UnkType_10e4e030_Array4::~UnkType_10e4e030_Array4
    // guess: frees the storage unless the top bit of the capacity word marks it as not owned.
    ~UnkType_10e4e030_Array4()
    {
        if ( ( unk_08 & 0x80000000 ) == 0 )
        {
            GUnk_1131b3d8->VirtualSlot5(unk_00, ( unk_08 & 0x7fffffff ) * sizeof(int), 0x12);
        }
    }
};

struct UnkType_10e4e030_Element20
{
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0c;
    int unk_10;
    int unk_14;
    int unk_18;
    int unk_1c;
};

struct UnkType_10e4e030_Array20
{
    UnkType_10e4e030_Element20* unk_00;
    int unk_04;
    int unk_08;

    // UnkType_10e4e030_Array20::~UnkType_10e4e030_Array20
    // guess: frees the storage unless the top bit of the capacity word marks it as not owned.
    ~UnkType_10e4e030_Array20()
    {
        if ( ( unk_08 & 0x80000000 ) == 0 )
        {
            GUnk_1131b3d8->VirtualSlot5(
                unk_00, ( unk_08 & 0x7fffffff ) * sizeof(UnkType_10e4e030_Element20), 0x12);
        }
    }
};

struct UnkType_10e4e030_Element50
{
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0c;
    int unk_10;
    int unk_14;
    int unk_18;
    int unk_1c;
    int unk_20;
    int unk_24;
    int unk_28;
    int unk_2c;
    int unk_30;
    int unk_34;
    int unk_38;
    int unk_3c;
    int unk_40;
    int unk_44;
    int unk_48;
    int unk_4c;
};

struct UnkType_10e4e030_Array50
{
    UnkType_10e4e030_Element50* unk_00;
    int unk_04;
    int unk_08;

    // UnkType_10e4e030_Array50::~UnkType_10e4e030_Array50
    // guess: frees the storage unless the top bit of the capacity word marks it as not owned.
    ~UnkType_10e4e030_Array50()
    {
        if ( ( unk_08 & 0x80000000 ) == 0 )
        {
            GUnk_1131b3d8->VirtualSlot5(
                unk_00, ( unk_08 & 0x7fffffff ) * sizeof(UnkType_10e4e030_Element50), 0x12);
        }
    }
};

class UnkType_10e4e030
{
public:
    ~UnkType_10e4e030();

private:
    int unk_00[0x8 / 4];
    UnkType_10e4e030_Array4 unk_08;
    int unk_14[0x19c / 4];
    UnkType_10e4e030_Array50 unk_1b0;
    int unk_1bc[0x1f44 / 4];
    UnkType_10e4e030_Array20 unk_2100;
};

// UnkType_10e4e030::~UnkType_10e4e030
UnkType_10e4e030::~UnkType_10e4e030()
{
}

// File offset 0x54f450, VA 0x10e4f450: it appends Count items to Out: first the free items popped
// from the pointer stack at 0x8 (count at 0xc), then fresh 0x50-byte items taken in order from the
// pool at 0x1b0 (next index at 0x1b4). The class, method, structure, member and parameter names are
// invented; the offsets and the bytes are the binary's.

struct UnkType_10e4f450_Item
{
    unsigned char unk_0[0x50];
};

struct UnkType_10e4f450_List
{
    UnkType_10e4f450_Item** unk_0;
    int unk_4;
};

class UnkType_10e4f450
{
public:
    void Unk_10e4f450(UnkType_10e4f450_List& Out, int Count);

    unsigned char unk_0[0x8];
    UnkType_10e4f450_Item** unk_8;
    int unk_c;
    unsigned char unk_10[0x1a0];
    UnkType_10e4f450_Item* unk_1b0;
    int unk_1b4;
};

// UnkType_10e4f450::Unk_10e4f450
void UnkType_10e4f450::Unk_10e4f450(UnkType_10e4f450_List& Out, int Count)
{
    int Index = unk_c - 1;

    for ( ; Count != 0 && Index >= 0; Count--, Index-- )
    {
        Out.unk_0[Out.unk_4] = unk_8[Index];
        Out.unk_4++;
        unk_c--;
    }
    for ( ; Count > 0; Count-- )
    {
        int Next = unk_1b4++;

        Out.unk_0[Out.unk_4] = &unk_1b0[Next];
        Out.unk_4++;
    }
}

// Thiscall method at VA 0x10e4f4d0: clears the two values its first arguments point to, sets the
// members at 0x00 and 0x04 to 1e-5 and the largest float, asks the object it is given (method at VA
// 0x10e4f240) for a result, which it stores at 0x44 of that object, and when the result is 1
// returns the method at VA 0x10e4f340; otherwise returns 2. All names are invented.

class UnkType_10e4f4d0;

class UnkType_10e4f4d0_Query
{
public:
    char Unk_10e4f240(int Value, UnkType_10e4f4d0* Owner, float* Limit);

    int unk_00[17];
    char unk_44;
};

class UnkType_10e4f4d0
{
public:
    int Unk_10e4f340(float* First, float* Second, UnkType_10e4f4d0_Query* Query, int Value);
    int Unk_10e4f4d0(float* First, float* Second, UnkType_10e4f4d0_Query* Query, int Value);

private:
    float unk_00;
    float unk_04;
};

// UnkType_10e4f4d0::Unk_10e4f4d0
int UnkType_10e4f4d0::Unk_10e4f4d0(float* First, float* Second, UnkType_10e4f4d0_Query* Query,
                                   int Value)
{
    *Second = 0.0f;
    *First = 0.0f;
    unk_04 = 3.402823466e+38f;
    unk_00 = 1e-5f;
    char Result = Query->Unk_10e4f240(Value, this, &unk_04);
    Query->unk_44 = Result;
    if ( Result == 1 )
    {
        return Unk_10e4f340(First, Second, Query, Value);
    }
    return 2;
}
