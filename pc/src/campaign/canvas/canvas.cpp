// canvas.cpp -- virtual function 32 of UCanvas.

#include "../core/allocator_global.h"

// Stores the four arguments, as floats, at offsets 0x40 to 0x4c of this, and clears the dwords at
// offsets 0x50 and 0x54. File offset 0x1488a0, VA 0x10a488a0. The class and method names are
// invented; the offsets are the binary's.

class UnkType_10a488a0
{
public:
    void UnkMethod_10a488a0(int Value0, int Value1, int Value2, int Value3);

private:
    unsigned char unk_00[0x40];     // not read by this function
    float unk_40;
    float unk_44;
    float unk_48;
    float unk_4c;
    int unk_50;
    int unk_54;
};

// UnkType_10a488a0::UnkMethod_10a488a0
void UnkType_10a488a0::UnkMethod_10a488a0(int Value0, int Value1, int Value2, int Value3)
{
    unk_40 = Value0;
    unk_44 = Value1;
    unk_48 = Value2;
    unk_4c = Value3;
    unk_50 = 0;
    unk_54 = 0;
}

// File offset 0x1488d0, VA 0x10a488d0: guess: binds the object at its argument: stores the argument
// at offset 0x7c, clears the member at 0x9c and, if it has none yet, creates its helper object at
// 0x80 (allocated through the allocator at VA 0x111c88a0 with the tag "FCanvasUtil", constructor at
// VA 0x10aa7670) from the argument and the argument's member at 0x190. The class, member and callee
// names are invented; the offset and the bytes are the binary's.

inline void* operator new(unsigned int Size, const unsigned short* Tag)
{
    return GUnk_111c88a0->Malloc(Size, Tag);
}

class UnkType_10a488d0_Owner
{
public:
    unsigned char unk_0[0x190];
    void* unk_190;
};

class UnkType_10a488d0_Helper
{
public:
    unsigned char unk_0[0xbc];

    UnkType_10a488d0_Helper(UnkType_10a488d0_Owner* Owner, void* Second);
};

class UnkType_10a488d0
{
public:
    unsigned char unk_0[0x7c];
    UnkType_10a488d0_Owner* unk_7c;
    UnkType_10a488d0_Helper* unk_80;
    unsigned char unk_84[0x9c - 0x84];
    int unk_9c;

    void Unk_10a488d0(UnkType_10a488d0_Owner* Owner);
};

// UnkType_10a488d0::Unk_10a488d0
void UnkType_10a488d0::Unk_10a488d0(UnkType_10a488d0_Owner* Owner)
{
    unk_7c = Owner;
    unk_9c = 0;
    if ( !unk_80 )
    {
        unk_80 = new(L"FCanvasUtil") UnkType_10a488d0_Helper(unk_7c, unk_7c->unk_190);
    }
}

// Stores its two arguments at offsets 0x50 and 0x54 of this. File offset 0x148a10, VA 0x10a48a10.
// The class and method names are invented; the offsets are the binary's, and the argument types are
// guesses.

class UnkType_10a48a10
{
public:
    void SetUnk50And54(int Value0, int Value1);

private:
    unsigned char unk_00[0x50];     // not read by this function
    int unk_50;
    int unk_54;
};

// UnkType_10a48a10::SetUnk50And54
void UnkType_10a48a10::SetUnk50And54(int Value0, int Value1)
{
    unk_50 = Value0;
    unk_54 = Value1;
}

// Stores its two arguments at offsets 0x40 and 0x44 of this. File offset 0x148a30, VA 0x10a48a30.
// The class and method names are invented; the offsets are the binary's, and the argument types are
// guesses.

class UnkType_10a48a30
{
public:
    void SetUnk40And44(int Value0, int Value1);

private:
    unsigned char unk_00[0x40];     // not read by this function
    int unk_40;
    int unk_44;
};

// UnkType_10a48a30::SetUnk40And44
void UnkType_10a48a30::SetUnk40And44(int Value0, int Value1)
{
    unk_40 = Value0;
    unk_44 = Value1;
}

// Stores its two arguments at offsets 0x48 and 0x4c of this. File offset 0x148a50, VA 0x10a48a50.
// The class and method names are invented; the offsets are the binary's, and the argument types are
// guesses.

class UnkType_10a48a50
{
public:
    void SetUnk48And4C(int Value0, int Value1);

private:
    unsigned char unk_00[0x48];     // not read by this function
    int unk_48;
    int unk_4c;
};

// UnkType_10a48a50::SetUnk48And4C
void UnkType_10a48a50::SetUnk48And4C(int Value0, int Value1)
{
    unk_48 = Value0;
    unk_4c = Value1;
}

// File offset 0x148a70, VA 0x10a48a70: it stores its first three byte arguments at offsets 0x66,
// 0x65 and 0x64, and its fourth at 0x67, or 0xff in its place when the fourth is zero. The class,
// method and member names are invented; the offset and the bytes are the binary's.

class UnkType_10a48a70
{
public:
    unsigned char unk_0[0x64];
    unsigned char unk_64;
    unsigned char unk_65;
    unsigned char unk_66;
    unsigned char unk_67;

    void Unk_10a48a70(unsigned char First, unsigned char Second, unsigned char Third,
        unsigned char Fourth);
};

// UnkType_10a48a70::Unk_10a48a70
void UnkType_10a48a70::Unk_10a48a70(unsigned char First, unsigned char Second, unsigned char Third,
    unsigned char Fourth)
{
    unk_66 = First;
    unk_65 = Second;
    unk_64 = Third;
    if ( !Fourth )
    {
        unk_67 = 0xff;
    }
    else
    {
        unk_67 = Fourth;
    }
}
