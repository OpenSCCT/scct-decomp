// magma_interaction.cpp -- virtual function 25 of USCMagmaInteraction.

#include "../core/allocator_global.h"

// Clears the dword at offset 0x40 of this and returns 1. File offset 0x10da80, VA 0x10a0da80. The
// class and method names are invented; the offsets are the binary's.

class UnkType_10a0da80
{
public:
    int UnkMethod_10a0da80();

private:
    unsigned char unk_00[0x40];     // not read by this function
    int unk_40;
};

// UnkType_10a0da80::UnkMethod_10a0da80
int UnkType_10a0da80::UnkMethod_10a0da80()
{
    unk_40 = 0;
    return 1;
}

// Method at VA 0x10a0dac0: if the pointer at 0x40 is set, calls virtual slot 5 (vtable offset 0x14)
// on the object it points to; returns 1. The class, member and method names are invented; the
// offsets are the binary's.

class UnkType_10a0dac0_40
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
};

class UnkType_10a0dac0
{
public:
    int Unk_10a0dac0();

private:
    unsigned char unk_00[0x40];
    UnkType_10a0dac0_40* unk_40;
};

// UnkType_10a0dac0::Unk_10a0dac0
int UnkType_10a0dac0::Unk_10a0dac0()
{
    UnkType_10a0dac0_40* Unk40 = unk_40;
    if ( Unk40 )
    {
        Unk40->VirtualSlot5();
    }
    return 1;
}

// Returns unk_2c of this when it is nonzero. Otherwise it returns the dword that the pointers
// unk_30, then unk_28, then unk_2c lead to. File offset 0x10e220, VA 0x10a0e220. The class and
// method names are invented; the pointee types are guesses.

class UnkTarget_10a0e220_30;

class UnkType_10a0e220
{
public:
    int GetUnk2COrChainValue();

private:
    unsigned char unk_00[0x2c];     // not read by this function
    int unk_2c;
    UnkTarget_10a0e220_30 *unk_30;  // guess: pointer to another object
};

class UnkTarget_10a0e220_28;

class UnkTarget_10a0e220_30
{
public:
    unsigned char unk_00[0x28];     // not read by this function
    UnkTarget_10a0e220_28 *unk_28;  // guess: pointer to another object
};

class UnkTarget_10a0e220_28
{
public:
    unsigned char unk_00[0x2c];     // not read by this function
    int *unk_2c;                    // guess: pointer to a dword
};

// UnkType_10a0e220::GetUnk2COrChainValue
int UnkType_10a0e220::GetUnk2COrChainValue()
{
    if ( unk_2c != 0 )
    {
        return unk_2c;
    }
    return *unk_30->unk_28->unk_2c;
}

// File offset 0x10e2a0, VA 0x10a0e2a0: it takes the object at offset 0x2c, or when that is null the
// first entry of the array reached through offsets 0x30, 0x28 and 0x2c, and returns the word at
// offset 0x30 of it, or 0 when there is none. The class, method and member names are invented; the
// offset and the bytes are the binary's.

class UnkType_10a0e2a0_Item
{
public:
    unsigned char unk_0[0x30];
    int unk_30;
};

class UnkType_10a0e2a0_Inner
{
public:
    unsigned char unk_0[0x2c];
    UnkType_10a0e2a0_Item** unk_2c;
};

class UnkType_10a0e2a0_Outer
{
public:
    unsigned char unk_0[0x28];
    UnkType_10a0e2a0_Inner* unk_28;
};

class UnkType_10a0e2a0
{
public:
    unsigned char unk_0[0x2c];
    UnkType_10a0e2a0_Item* unk_2c;
    UnkType_10a0e2a0_Outer* unk_30;

    UnkType_10a0e2a0_Item* GetUnkItem() const
    {
        return unk_2c ? unk_2c : unk_30->unk_28->unk_2c[0];
    }

    int Unk_10a0e2a0();
};

// UnkType_10a0e2a0::Unk_10a0e2a0
int UnkType_10a0e2a0::Unk_10a0e2a0()
{
    if ( GetUnkItem() )
    {
        return GetUnkItem()->unk_30;
    }
    return 0;
}

// Method at VA 0x10a0e310: finds an object as the pointer at 0x2c or, when that is null, through
// the chain at 0x30, and returns the float at 0x3d4 of the object at its 0x30, or 480 when there is
// none. The class, member and method names are invented; the offsets and the constant are the
// binary's.

class UnkType_10a0e310_Target
{
public:
    char unk_0[0x3d4];
    float unk_3d4;
};

class UnkType_10a0e310_Owner
{
public:
    char unk_0[0x30];
    UnkType_10a0e310_Target* unk_30;
};

class UnkType_10a0e310_Link2
{
public:
    char unk_0[0x2c];
    UnkType_10a0e310_Owner** unk_2c;
};

class UnkType_10a0e310_Link1
{
public:
    char unk_0[0x28];
    UnkType_10a0e310_Link2* unk_28;
};

class UnkType_10a0e310
{
public:
    UnkType_10a0e310_Owner* GetOwner()
    {
        return unk_2c ? unk_2c : *unk_30->unk_28->unk_2c;
    }
    float Unk_10a0e310();

private:
    char unk_0[0x2c];
    UnkType_10a0e310_Owner* unk_2c;
    UnkType_10a0e310_Link1* unk_30;
};

// UnkType_10a0e310::Unk_10a0e310
float UnkType_10a0e310::Unk_10a0e310()
{
    if ( GetOwner() )
    {
        UnkType_10a0e310_Target* Target = GetOwner()->unk_30;

        if ( Target )
        {
            return Target->unk_3d4;
        }
    }
    return 480.0f;
}

// File offset 0x10e5e0, VA 0x10a0e5e0: a constructor taking an index and an object: it points the
// member at offset 0x8 at offset 0x3f8 of the object's object at offset 0x30 and the one at offset
// 0xc at the 12-byte entry the index selects at offset 0x2ac of the object's object at offset 0x5c,
// then stores the result of its method at VA 0x10a0e000 (the index and bit field 8 of the word at
// offset 0x398 of the first object) at offset 0 and the index at offset 4. The class and member
// names are invented; the offset and the bytes are the binary's.

struct UnkType_10a0e5e0_Entry
{
    int unk_0;
    int unk_4;
    int unk_8;
};

class UnkType_10a0e5e0_Pawn
{
public:
    unsigned char unk_0[0x398];
    unsigned int unk_398_0 : 8;
    unsigned int unk_398_8 : 1;
    unsigned char unk_39c[0x3f8 - 0x39c];
    int unk_3f8;
};

class UnkType_10a0e5e0_Info
{
public:
    unsigned char unk_0[0x2ac];
    UnkType_10a0e5e0_Entry unk_2ac[1];
};

class UnkType_10a0e5e0_Owner
{
public:
    unsigned char unk_0[0x30];
    UnkType_10a0e5e0_Pawn* unk_30;
    unsigned char unk_34[0x5c - 0x34];
    UnkType_10a0e5e0_Info* unk_5c;
};

class UnkType_10a0e5e0
{
public:
    void* unk_0;
    short unk_4;
    int* unk_8;
    UnkType_10a0e5e0_Entry* unk_c;

    void* Unk_10a0e000(int Index, unsigned char Flag);
    UnkType_10a0e5e0(int Index, UnkType_10a0e5e0_Owner* Owner);
};

// UnkType_10a0e5e0::UnkType_10a0e5e0
UnkType_10a0e5e0::UnkType_10a0e5e0(int Index, UnkType_10a0e5e0_Owner* Owner)
    : unk_0(0), unk_4(0), unk_8(&Owner->unk_30->unk_3f8), unk_c(&Owner->unk_5c->unk_2ac[Index])
{
    unk_0 = Unk_10a0e000(Index, Owner->unk_30->unk_398_8);
    unk_4 = Index;
}

// File offset 0x10f830, VA 0x10a0f830: a destructor of a class three levels above the object base:
// each level installs its virtual table and calls the base's method at VA 0x10cd7a30. The most
// derived level destroys the array of 4-byte elements at offset 0x8c (its method at VA 0x10991ae0
// removes every element) and the array at offset 0x34 (its method at VA 0x1090d050), freeing each
// block through the allocator at VA 0x111c88a0; the last level runs the base destructor at VA
// 0x10cdc460. The class and member names are invented; the offset and the bytes are the binary's.

class UnkType_10a0f830_Object
{
public:
    virtual ~UnkType_10a0f830_Object();

    void Unk_10cd7a30();

    unsigned char unk_4[0x28 - 0x4];
};

class UnkType_10a0f830_Base : public UnkType_10a0f830_Object
{
public:
    virtual ~UnkType_10a0f830_Base()
    {
        Unk_10cd7a30();
    }
};

class UnkType_10a0f830_Middle : public UnkType_10a0f830_Base
{
public:
    unsigned char unk_28[0x34 - 0x28];

    virtual ~UnkType_10a0f830_Middle()
    {
        Unk_10cd7a30();
    }
};

class UnkType_10a0f830_Array
{
public:
    void* Data;
    int ArrayNum;
    int ArrayMax;

    void Unk_1090d050(int Index, int Count);

    ~UnkType_10a0f830_Array()
    {
        Unk_1090d050(0, ArrayNum);
        if ( Data )
        {
            GUnk_111c88a0->Free(Data);
        }
        Data = 0;
        ArrayNum = ArrayMax = 0;
    }
};

class UnkType_10a0f830_PointerArray
{
public:
    void* Data;
    int ArrayNum;
    int ArrayMax;

    void Unk_10991ae0(int Index, int Count, int ElementSize);

    ~UnkType_10a0f830_PointerArray()
    {
        Unk_10991ae0(0, ArrayNum, 4);
        if ( Data )
        {
            GUnk_111c88a0->Free(Data);
        }
        Data = 0;
        ArrayNum = ArrayMax = 0;
    }
};

class UnkType_10a0f830 : public UnkType_10a0f830_Middle
{
public:
    UnkType_10a0f830_Array unk_34;
    unsigned char unk_40[0x8c - 0x40];
    UnkType_10a0f830_PointerArray unk_8c;

    virtual ~UnkType_10a0f830();
};

// UnkType_10a0f830::~UnkType_10a0f830
UnkType_10a0f830::~UnkType_10a0f830()
{
    Unk_10cd7a30();
}
