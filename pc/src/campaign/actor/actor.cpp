// actor.cpp -- virtual function 130 of AActor.

#include "../core/allocator_global.h"

// File offset 0x2bb10, VA 0x1092bb10: it stores the value 1 through each of its two pointer
// arguments. It has no this pointer use. The class, method and parameter names are invented; the
// offset and the bytes are the binary's.

class UnkType_1092bb10
{
public:
    void UnkSetPair(int *First, int *Second);
};

// UnkType_1092bb10::UnkSetPair
void UnkType_1092bb10::UnkSetPair(int *First, int *Second)
{
    *First = 1;
    *Second = 1;
}

// File offset 0x2bbc0, VA 0x1092bbc0: it clears the bytes at offsets 0x22d and 0x22f of this
// object. The class and method names are invented; the offset and the bytes are the binary's.

class UnkType_1092bbc0
{
public:
    void UnkClearFlags();

private:
    unsigned char unk_00[0x22d];    // not touched by this function
    unsigned char unk_22d;          // cleared
    unsigned char unk_22e;          // not touched by this function
    unsigned char unk_22f;          // cleared
};

// UnkType_1092bbc0::UnkClearFlags
void UnkType_1092bbc0::UnkClearFlags()
{
    unk_22d = 0;
    unk_22f = 0;
}

// File offset 0x8e090, VA 0x1098e090: it copies the three words at offset 0xe8 of this object to
// the block its first argument points to, and returns that block. Its second argument is not used.
// The class, struct, method and parameter names are invented; the offset and the bytes are the
// binary's.

struct UnkType_1098e090_Triple
{
    int unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_1098e090
{
public:
    UnkType_1098e090_Triple *UnkCopyTriple(UnkType_1098e090_Triple *Out, int Unused) const;

private:
    unsigned char unk_00[0xe8];     // not read by this function
    UnkType_1098e090_Triple unk_e8;
};

// UnkType_1098e090::UnkCopyTriple
UnkType_1098e090_Triple *
UnkType_1098e090::UnkCopyTriple(UnkType_1098e090_Triple *Out, int Unused) const
{
    *Out = unk_e8;
    return Out;
}

// File offset 0x8fc30, VA 0x1098fc30: it returns the element of the int array at offset 0x1b0 at
// the index in its argument, or 0 when the index is negative or not below the count at offset
// 0x1b4. The class and method names are invented; the offset and the bytes are the binary's.

class UnkType_1098fc30
{
public:
    int UnkGetItem(int Index) const;

private:
    unsigned char unk_00[0x1b0];    // not read by this function
    int *unk_1b0;
    int unk_1b4;
};

// UnkType_1098fc30::UnkGetItem
int UnkType_1098fc30::UnkGetItem(int Index) const
{
    if ( Index < 0 || Index >= unk_1b4 )
    {
        return 0;
    }
    return unk_1b0[Index];
}

// Method at VA 0x1098fd40: calls the method at VA 0x10cd79f0; calls the method at VA 0x10cdb590
// with two zeros when bit 5 (0x20) of the value at 0x284 of the object at 0x24 is set; sets bit 0
// of the value at 0x1c of the object at 0x190 and of the object at 0x54 of that one, where they
// exist; and when bit 15 (0x8000) of the value at 0x28 is set, clears it and sets bits 12 and 13
// (0x3000) of the value at 0x30. The class, member and method names are invented; the offsets, the
// bits and the addresses are the binary's.

class UnkType_1098fd40_24
{
public:
    unsigned char unk_000[0x284];
    unsigned int unk_284;
};

class UnkType_1098fd40_190
{
public:
    unsigned char unk_00[0x1c];
    unsigned int unk_1c;
    unsigned char unk_20[0x54 - 0x20];
    UnkType_1098fd40_190* unk_54;
};

class UnkType_1098fd40
{
public:
    void Unk_1098fd40();
    void Unk_10cd79f0();
    void Unk_10cdb590(int Arg0, int Arg1);

private:
    unsigned char unk_000[0x24];
    UnkType_1098fd40_24* unk_024;
    unsigned int unk_028;
    int unk_02c;
    unsigned int unk_030;
    unsigned char unk_034[0x190 - 0x34];
    UnkType_1098fd40_190* unk_190;
};

// UnkType_1098fd40::Unk_1098fd40
void UnkType_1098fd40::Unk_1098fd40()
{
    Unk_10cd79f0();
    if ( unk_024->unk_284 & 0x20 )
    {
        Unk_10cdb590(0, 0);
    }
    if ( unk_190 )
    {
        unk_190->unk_1c |= 1;
    }
    if ( unk_190 )
    {
        UnkType_1098fd40_190* Next = unk_190->unk_54;
        if ( Next )
        {
            Next->unk_1c |= 1;
        }
    }
    if ( unk_028 & 0x8000 )
    {
        unk_030 |= 0x3000;
        unk_028 &= ~0x8000;
    }
}

// File offset 0x900d0, VA 0x109900d0: it returns the first available of: the pointer at offset
// 0x184; the pointer at offset 0x188 when bit 0x4000000 of the flags at offset 0x30 is clear or its
// argument is zero; the pointer at offset 0x1c8; the pointer at offset 0x40 of the object reached
// through offsets 0x7c and 0x38; else null. The class, method and member names are invented; the
// offset and the bytes are the binary's.

class UnkType_109900d0_Item;

class UnkType_109900d0_Inner
{
public:
    unsigned char unk_0[0x40];
    UnkType_109900d0_Item* unk_40;
};

class UnkType_109900d0_Outer
{
public:
    unsigned char unk_0[0x38];
    UnkType_109900d0_Inner* unk_38;
};

class UnkType_109900d0
{
public:
    unsigned char unk_0[0x30];
    int unk_30;
    unsigned char unk_34[0x7c - 0x34];
    UnkType_109900d0_Outer* unk_7c;
    unsigned char unk_80[0x184 - 0x80];
    UnkType_109900d0_Item* unk_184;
    UnkType_109900d0_Item* unk_188;
    unsigned char unk_18c[0x1c8 - 0x18c];
    UnkType_109900d0_Item* unk_1c8;

    UnkType_109900d0_Item* Unk_109900d0(int Flag);
};

// UnkType_109900d0::Unk_109900d0
UnkType_109900d0_Item* UnkType_109900d0::Unk_109900d0(int Flag)
{
    if ( unk_184 )
    {
        return unk_184;
    }
    if ( unk_188 && ( !( unk_30 & 0x4000000 ) || !Flag ) )
    {
        return unk_188;
    }
    if ( unk_1c8 )
    {
        return unk_1c8;
    }
    if ( unk_7c->unk_38 )
    {
        return unk_7c->unk_38->unk_40;
    }
    return 0;
}

// Method at VA 0x10993690: releases every object in the pointer array at 0x170 (count at 0x174,
// capacity at 0x178), deleting an object through its virtual destructor (vtable slot 3) when the
// reference count at 0x28 drops to 0; empties the array (zeroes count and capacity and reallocates
// the data to nothing through virtual slot 1 of the allocator global at VA 0x111c88a0 with the tag
// "FArray"); frees and clears the pointers at 0xdc, 0x21c, 0xe0 and 0x218 through virtual slot 2 of
// the same object; then calls the method at VA 0x10992c20 and ends in the method at VA 0x10cd8ea0.
// The class, member and method names are invented; the offsets, the slots and the addresses are the
// binary's.

class UnkType_10993690_Item
{
public:
    virtual void Malloc();
    virtual void Realloc();
    virtual void Free();
    virtual ~UnkType_10993690_Item();

    unsigned char unk_04[0x28 - 0x04];
    int unk_28;
};

class UnkType_10993690
{
public:
    void Unk_10993690();
    void Unk_10992c20();
    void Unk_10cd8ea0();

private:
    unsigned char unk_00[0xdc];
    void* unk_dc;
    void* unk_e0;
    unsigned char unk_e4[0x170 - 0xe4];
    UnkType_10993690_Item** unk_170;
    int unk_174;
    int unk_178;
    unsigned char unk_17c[0x218 - 0x17c];
    void* unk_218;
    void* unk_21c;
};

// UnkType_10993690::Unk_10993690
void UnkType_10993690::Unk_10993690()
{
    for ( int i = 0; i < unk_174; i++ )
    {
        UnkType_10993690_Item* Item = unk_170[i];
        if ( --Item->unk_28 == 0 )
        {
            delete Item;
        }
    }
    unk_174 = 0;
    unk_178 = 0;
    unk_170 = (UnkType_10993690_Item**)GUnk_111c88a0->Realloc(
        unk_170, unk_178 * sizeof(UnkType_10993690_Item*), L"FArray");
    if ( unk_dc )
    {
        GUnk_111c88a0->Free(unk_dc);
        unk_dc = 0;
    }
    if ( unk_21c )
    {
        GUnk_111c88a0->Free(unk_21c);
        unk_21c = 0;
    }
    if ( unk_e0 )
    {
        GUnk_111c88a0->Free(unk_e0);
        unk_e0 = 0;
    }
    if ( unk_218 )
    {
        GUnk_111c88a0->Free(unk_218);
        unk_218 = 0;
    }
    Unk_10992c20();
    Unk_10cd8ea0();
}

// File offset 0x179800, VA 0x10a79800: it returns 1 when the object at offset 0x184 is missing;
// otherwise it calls that object's virtual slot 33 with its own pointer and returns 0 only when its
// own method at VA 0x1098dbc0 accepts the argument and virtual slot 63 of the object at offset 0x64
// refuses it. The class, method and member names are invented; the offset and the bytes are the
// binary's.

class UnkType_10a79800_Observer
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
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33(void* Owner);
};

class UnkType_10a79800_Target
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
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual int VirtualSlot63(void* Arg);
};

class UnkType_10a79800
{
public:
    unsigned char unk_0[0x64];
    UnkType_10a79800_Target* unk_64;
    unsigned char unk_68[0x184 - 0x68];
    UnkType_10a79800_Observer* unk_184;

    int Unk_1098dbc0(void* Arg);
    int Unk_10a79800(void* Arg);
};

// UnkType_10a79800::Unk_10a79800
int UnkType_10a79800::Unk_10a79800(void* Arg)
{
    if ( !unk_184 )
    {
        return 1;
    }
    unk_184->VirtualSlot33(this);
    if ( Unk_1098dbc0(Arg) && !unk_64->VirtualSlot63(Arg) )
    {
        return 0;
    }
    return 1;
}

// File offset 0x1798d0, VA 0x10a798d0: when the object at offset 0x184 exists it calls that
// object's virtual slot 33 with its own pointer, then virtual slot 41 of the object at offset 0x64
// with its eight arguments and 0. The class, method and member names are invented; the offset and
// the bytes are the binary's.

class UnkType_10a798d0_Observer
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
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33(void* Owner);
};

class UnkType_10a798d0_Target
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
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41(int A, int B, int C, int D, int E, int F, int G, int H, int I);
};

class UnkType_10a798d0
{
public:
    unsigned char unk_0[0x64];
    UnkType_10a798d0_Target* unk_64;
    unsigned char unk_68[0x184 - 0x68];
    UnkType_10a798d0_Observer* unk_184;

    void Unk_10a798d0(int A, int B, int C, int D, int E, int F, int G, int H);
};

// UnkType_10a798d0::Unk_10a798d0
void UnkType_10a798d0::Unk_10a798d0(int A, int B, int C, int D, int E, int F, int G, int H)
{
    if ( unk_184 )
    {
        unk_184->VirtualSlot33(this);
        unk_64->VirtualSlot41(A, B, C, D, E, F, G, H, 0);
    }
}

// Stores 0x182 in the dword at offset 0x28 of the object that the pointer at offset 0x0c of this
// points to. File offset 0x179dd0, VA 0x10a79dd0. The class and method names are invented; the
// offsets are the binary's, and the pointee type is a guess.

class UnkTarget_10a79dd0;

class UnkType_10a79dd0
{
public:
    void SetUnk0CUnk28();

private:
    unsigned char unk_00[0x0c];     // not read by this function
    UnkTarget_10a79dd0 *unk_0c;     // guess: pointer to another object
};

class UnkTarget_10a79dd0
{
public:
    unsigned char unk_00[0x28];     // not read by this function
    int unk_28;
};

// UnkType_10a79dd0::SetUnk0CUnk28
void UnkType_10a79dd0::SetUnk0CUnk28()
{
    unk_0c->unk_28 = 0x182;
}

// Clears bit 0x00400000 of the dword at offset 0x2c of this and sets the float at offset 0x260 to
// -1.0. The argument is not read. File offset 0x182060, VA 0x10a82060. The class and method names
// are invented; the offsets are the binary's.

class UnkType_10a82060
{
public:
    void ClearUnk2CBit22AndSetUnk260(int);

private:
    unsigned char unk_00[0x2c];     // not read by this function
    unsigned int unk_2c;
    unsigned char unk_30[0x230];    // not read by this function
    float unk_260;
};

// UnkType_10a82060::ClearUnk2CBit22AndSetUnk260
void UnkType_10a82060::ClearUnk2CBit22AndSetUnk260(int)
{
    unk_2c &= 0xffbfffff;
    unk_260 = -1.0f;
}

// Method at VA 0x10a891a0: calls the method at VA 0x10929980 on the object its argument points to,
// passing the address of offset 0xe8 in this object. The class, member and method names are
// invented; the offsets and the addresses are the binary's.

class UnkType_10a891a0_10929980
{
public:
    void Unk_10929980(int* Value);
};

class UnkType_10a891a0
{
public:
    void Unk_10a891a0(UnkType_10a891a0_10929980* Target);

private:
    unsigned char unk_00[0xe8];
    int unk_e8;
};

// UnkType_10a891a0::Unk_10a891a0
void UnkType_10a891a0::Unk_10a891a0(UnkType_10a891a0_10929980* Target)
{
    Target->Unk_10929980(&unk_e8);
}

// Returns this when bit 0x4000 of the dword at offset 0x28 of this is set, otherwise null. File
// offset 0x1896c0, VA 0x10a896c0. The class and method names are invented; the offsets are the
// binary's.

class UnkType_10a896c0
{
public:
    UnkType_10a896c0 *UnkMethod_10a896c0();

private:
    unsigned char unk_00[0x28];     // not read by this function
    int unk_28;
};

// UnkType_10a896c0::UnkMethod_10a896c0
UnkType_10a896c0 *UnkType_10a896c0::UnkMethod_10a896c0()
{
    return ( unk_28 & 0x4000 ) ? this : 0;
}
