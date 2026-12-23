// quick_inventory.cpp -- functions at file offsets 0x235500 to 0x274c90.

#include "../core/allocator_global.h"

// A member function at VA 0x10b35500 that calls the member at VA 0x10b74d30 and its own virtual
// slot 15 with 0, sets the byte at 0x14 of the object the pointer at 0x10 refers to and returns
// true. It does not read its two arguments. The class, method and member names are invented; the
// offsets, addresses and slot are the binary's.

class UnkType_10b35500_Item
{
public:
    unsigned char unk_00[0x14];
    bool unk_14;
};

class UnkType_10b35500
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15(int Value);

    void Unk_10b74d30();
    bool Unk_10b35500(int First, int Second);

private:
    int unk_04;
    int unk_08;
    int unk_0c;
    UnkType_10b35500_Item* unk_10;
};

// UnkType_10b35500::Unk_10b35500
bool UnkType_10b35500::Unk_10b35500(int First, int Second)
{
    Unk_10b74d30();
    VirtualSlot15(0);
    unk_10->unk_14 = true;
    return true;
}

// File offset 0x235750, VA 0x10b35750: it clears bit 0x1 of the byte at offset 0x18 of every entry
// of the pointer arrays at offsets 0x40 (count at 0x44) and 0x4c (count at 0x50), and of the object
// at offset 0x3c. The class, method and member names are invented; the offset and the bytes are the
// binary's.

class UnkType_10b35750_Item
{
public:
    unsigned char unk_0[0x18];
    unsigned char unk_18;
};

class UnkType_10b35750
{
public:
    unsigned char unk_0[0x3c];
    UnkType_10b35750_Item* unk_3c;
    UnkType_10b35750_Item** unk_40;
    int unk_44;
    unsigned char unk_48[0x4c - 0x48];
    UnkType_10b35750_Item** unk_4c;
    int unk_50;

    void Unk_10b35750();
};

// UnkType_10b35750::Unk_10b35750
void UnkType_10b35750::Unk_10b35750()
{
    int i;
    for ( i = 0; i < unk_44; i++ )
    {
        unk_40[i]->unk_18 &= ~1;
    }
    for ( i = 0; i < unk_50; i++ )
    {
        unk_4c[i]->unk_18 &= ~1;
    }
    unk_3c->unk_18 &= ~1;
}

// A member function at VA 0x10b35a40: it clears the first flag bit at 0x18 of every item of the
// array at 0x40 (count at 0x44); then, when the count at 0x5c is between 1 and that count, it
// passes each of the first that many items, the item before it (null for the first), 0 and the
// matching entry of the array at 0x58 to its own member at VA 0x10b357a0, links the first and last
// items (the first's pointer at 0x48 to the last and the last's pointer at 0x44 to the first, or
// only clears the first's pointer at 0x44 when they are the same) and returns true. Otherwise it
// returns false. guess: chains the items into a ring. The class, method and member names are
// invented; the offsets and addresses are the binary's.

class UnkType_10b35a40_Item
{
public:
    unsigned char unk_00[0x18];
    unsigned char unk_18 : 1;
    unsigned char unk_19[0x44 - 0x19];
    UnkType_10b35a40_Item* unk_44;
    UnkType_10b35a40_Item* unk_48;
};

class UnkType_10b35a40
{
public:
    void Unk_10b357a0(UnkType_10b35a40_Item* Item, UnkType_10b35a40_Item* Previous, int Value,
                      int Entry);
    bool Unk_10b35a40();

private:
    unsigned char unk_00[0x40];
    UnkType_10b35a40_Item** unk_40;
    int unk_44;
    unsigned char unk_48[0x58 - 0x48];
    int* unk_58;
    int unk_5c;
};

// UnkType_10b35a40::Unk_10b35a40
bool UnkType_10b35a40::Unk_10b35a40()
{
    int i;
    for ( i = 0; i < unk_44; i++ )
    {
        unk_40[i]->unk_18 = 0;
    }
    if ( unk_5c > 0 && unk_5c <= unk_44 )
    {
        UnkType_10b35a40_Item* Previous = 0;
        for ( i = 0; i < unk_5c; i++ )
        {
            UnkType_10b35a40_Item* Item = unk_40[i];
            Unk_10b357a0(Item, Previous, 0, unk_58[i]);
            Previous = Item;
        }
        UnkType_10b35a40_Item* First = unk_40[0];
        if ( Previous != First )
        {
            First->unk_48 = Previous;
            Previous->unk_44 = First;
        }
        else
        {
            First->unk_44 = 0;
        }
        return true;
    }
    return false;
}

// A member function at VA 0x10b36240: when the byte at 0x28 is set it passes its argument to the
// member at VA 0x10b35e10; it stores that result, or false, in the byte at 0x14 of the object the
// pointer at 0x10 refers to and returns it. The class, method and member names are invented; the
// offsets and addresses are the binary's.

class UnkType_10b36240_Item
{
public:
    unsigned char unk_00[0x14];
    bool unk_14;
};

class UnkType_10b36240
{
public:
    bool Unk_10b35e10(int Value);
    bool Unk_10b36240(int Value);

private:
    unsigned char unk_00[0x10];
    UnkType_10b36240_Item* unk_10;
    unsigned char unk_14[0x28 - 0x14];
    bool unk_28;
};

// UnkType_10b36240::Unk_10b36240
bool UnkType_10b36240::Unk_10b36240(int Value)
{
    bool Result = false;
    if ( unk_28 )
    {
        Result = Unk_10b35e10(Value);
    }
    unk_10->unk_14 = Result;
    return Result;
}

// A member function at VA 0x10b363b0: when the byte at 0x30 is set, it calls its own member at VA
// 0x10b74b70, clears the ints at 0x34 and 0x38, empties the arrays at 0x40, 0x4c, 0x58 and 0x64
// (each block is reallocated to no bytes through virtual slot 1 of the allocator the global at VA
// 0x111c88a0 points to, tagged L"FArray"), sets the ints at 0x70 and 0x74 to -1 and clears the
// bytes at 0x78 and 0x30. It returns true. guess: resets the object. The class, method and member
// names are invented; the offsets, addresses, string and slot are the binary's.

class UnkType_10b363b0_Array
{
public:
    // guess: removes every element and frees the block (an inline helper; name invented)
    void Empty()
    {
        unk_04 = 0;
        unk_08 = 0;
        unk_00 = GUnk_111c88a0->Realloc(unk_00, 0, L"FArray");
    }

private:
    void* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_10b363b0
{
public:
    void Unk_10b74b70();
    bool Unk_10b363b0();

private:
    unsigned char unk_00[0x30];
    bool unk_30;
    int unk_34;
    int unk_38;
    int unk_3c;
    UnkType_10b363b0_Array unk_40;
    UnkType_10b363b0_Array unk_4c;
    UnkType_10b363b0_Array unk_58;
    UnkType_10b363b0_Array unk_64;
    int unk_70;
    int unk_74;
    bool unk_78;
};

// UnkType_10b363b0::Unk_10b363b0
bool UnkType_10b363b0::Unk_10b363b0()
{
    if ( unk_30 )
    {
        Unk_10b74b70();
        unk_34 = 0;
        unk_38 = 0;
        unk_40.Empty();
        unk_4c.Empty();
        unk_58.Empty();
        unk_64.Empty();
        unk_70 = -1;
        unk_74 = -1;
        unk_78 = false;
        unk_30 = false;
    }
    return true;
}

// A member function at VA 0x10b74c90 that looks up an object with the member at VA 0x10a0e220,
// given the byte at 0x0c of the object the pointer at 0x10 refers to and called on that object's
// pointer at 0x04, and returns whether the member at VA 0x10a45b50 of the result's object at 0x64
// returns non-zero. The class, method and member names are invented; the offsets and addresses are
// the binary's.

class UnkType_10a45b50
{
public:
    int Unk_10a45b50();
};

class UnkType_10a0e220_Result
{
public:
    unsigned char unk_00[0x64];
    UnkType_10a45b50* unk_64;
};

class UnkType_10a0e220
{
public:
    UnkType_10a0e220_Result* Unk_10a0e220(unsigned char Index);
};

class UnkType_10b74c90_Item
{
public:
    int unk_00;
    UnkType_10a0e220* unk_04;
    int unk_08;
    unsigned char unk_0c;
};

class UnkType_10b74c90
{
public:
    bool Unk_10b74c90();

private:
    unsigned char unk_00[0x10];
    UnkType_10b74c90_Item* unk_10;
};

// UnkType_10b74c90::Unk_10b74c90
bool UnkType_10b74c90::Unk_10b74c90()
{
    return unk_10->unk_04->Unk_10a0e220(unk_10->unk_0c)->unk_64->Unk_10a45b50() ? true : false;
}
