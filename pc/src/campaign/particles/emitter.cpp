// emitter.cpp -- virtual function 52 of AEmitter.

#include "../core/allocator_global.h"

// File offset 0xa46c0, VA 0x109a46c0: it returns the array at offset 0x2c4 when its argument is
// nonzero or when one of its four words is nonzero, and 0 otherwise. The class and method names are
// invented; the offset and the bytes are the binary's.

class UnkType_109a46c0
{
public:
    int *UnkFindNonZero(unsigned char Flag);

private:
    unsigned char unk_00[0x2c4];    // not read by this function
    int unk_2c4[4];
};

// UnkType_109a46c0::UnkFindNonZero
int *UnkType_109a46c0::UnkFindNonZero(unsigned char Flag)
{
    if ( Flag != 0 )
    {
        return unk_2c4;
    }
    for ( int i = 0; i < 4; ++i )
    {
        if ( unk_2c4[i] != 0 )
        {
            return unk_2c4;
        }
    }
    return 0;
}

// File offset 0xa4d00, VA 0x109a4d00: for every non-null entry of the pointer array at offset 0x2b4
// (count at 0x2b8) it clears the words at offsets 0x244 and 0x240 and the three lowest bits of the
// word at offset 0x128 and sets the word at offset 0x35c to 1; then it clears bit field 1 and sets
// bit field 0 of the word at offset 0x2dc. The class, method and member names are invented; the
// offset and the bytes are the binary's.

class UnkType_109a4d00_Item
{
public:
    unsigned char unk_0[0x128];
    int unk_128;
    unsigned char unk_12c[0x240 - 0x12c];
    int unk_240;
    int unk_244;
    unsigned char unk_248[0x35c - 0x248];
    int unk_35c;
};

class UnkType_109a4d00
{
public:
    unsigned char unk_0[0x2b4];
    UnkType_109a4d00_Item** unk_2b4;
    int unk_2b8;
    unsigned char unk_2bc[0x2dc - 0x2bc];
    unsigned int unk_2dc_0 : 1;
    unsigned int unk_2dc_1 : 1;

    void Unk_109a4d00();
};

// UnkType_109a4d00::Unk_109a4d00
void UnkType_109a4d00::Unk_109a4d00()
{
    for ( int i = 0; i < unk_2b8; i++ )
    {
        UnkType_109a4d00_Item* Item = unk_2b4[i];
        if ( Item )
        {
            Item->unk_244 = 0;
            Item->unk_240 = 0;
            Item->unk_128 &= ~7;
            Item->unk_35c = 1;
        }
    }
    unk_2dc_1 = 0;
    unk_2dc_0 = 1;
}

// Method at VA 0x109a5010: when the pointer at 0x2c0 is set, walks the pointer array at 0x2c (count
// at 0x30) of the object reached through 0x7c, 0x38 and 0x44, and for the first entry whose pointer
// at 0x190 is set calls virtual slot 36 (vtable offset 0x90) of the object at 0x2c0 with that
// pointer. The class, member and method names are invented; the offsets and the slot are the
// binary's.

class UnkType_109a5010_Target;

class UnkType_109a5010_Entry
{
public:
    unsigned char unk_00[0x190];
    UnkType_109a5010_Target* unk_190;
};

class UnkType_109a5010_List
{
public:
    unsigned char unk_00[0x2c];
    UnkType_109a5010_Entry** unk_2c;
    int unk_30;
};

class UnkType_109a5010_Inner
{
public:
    unsigned char unk_00[0x44];
    UnkType_109a5010_List* unk_44;
};

class UnkType_109a5010_Outer
{
public:
    unsigned char unk_00[0x38];
    UnkType_109a5010_Inner* unk_38;
};

class UnkType_109a5010_Handler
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
    virtual void VirtualSlot36(UnkType_109a5010_Target* Target);
};

class UnkType_109a5010
{
public:
    void Unk_109a5010();

private:
    unsigned char unk_00[0x7c];
    UnkType_109a5010_Outer* unk_7c;
    unsigned char unk_80[0x2c0 - 0x80];
    UnkType_109a5010_Handler* unk_2c0;
};

// UnkType_109a5010::Unk_109a5010
void UnkType_109a5010::Unk_109a5010()
{
    if ( unk_2c0 )
    {
        for ( int i = 0; i < unk_7c->unk_38->unk_44->unk_30; i++ )
        {
            UnkType_109a5010_Entry* Entry = unk_7c->unk_38->unk_44->unk_2c[i];
            if ( Entry && Entry->unk_190 )
            {
                unk_2c0->VirtualSlot36(Entry->unk_190);
                return;
            }
        }
    }
}

// Method at VA 0x109a5070: when the pointer at 0x2c0 is set, walks the pointer array at 0x2c (count
// at 0x30) of the object reached through 0x7c, 0x38 and 0x44, and for the first entry whose pointer
// at 0x190 is set calls virtual slot 37 (vtable offset 0x94) of the object at 0x2c0 with that
// pointer. The class, member and method names are invented; the offsets and the slot are the
// binary's.

class UnkType_109a5070_Target;

class UnkType_109a5070_Entry
{
public:
    unsigned char unk_00[0x190];
    UnkType_109a5070_Target* unk_190;
};

class UnkType_109a5070_List
{
public:
    unsigned char unk_00[0x2c];
    UnkType_109a5070_Entry** unk_2c;
    int unk_30;
};

class UnkType_109a5070_Inner
{
public:
    unsigned char unk_00[0x44];
    UnkType_109a5070_List* unk_44;
};

class UnkType_109a5070_Outer
{
public:
    unsigned char unk_00[0x38];
    UnkType_109a5070_Inner* unk_38;
};

class UnkType_109a5070_Handler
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
    virtual void VirtualSlot37(UnkType_109a5070_Target* Target);
};

class UnkType_109a5070
{
public:
    void Unk_109a5070();

private:
    unsigned char unk_00[0x7c];
    UnkType_109a5070_Outer* unk_7c;
    unsigned char unk_80[0x2c0 - 0x80];
    UnkType_109a5070_Handler* unk_2c0;
};

// UnkType_109a5070::Unk_109a5070
void UnkType_109a5070::Unk_109a5070()
{
    if ( unk_2c0 )
    {
        for ( int i = 0; i < unk_7c->unk_38->unk_44->unk_30; i++ )
        {
            UnkType_109a5070_Entry* Entry = unk_7c->unk_38->unk_44->unk_2c[i];
            if ( Entry && Entry->unk_190 )
            {
                unk_2c0->VirtualSlot37(Entry->unk_190);
                return;
            }
        }
    }
}

// File offset 0xa50d0, VA 0x109a50d0: it returns 0 when its second argument lacks bit 0x4 and its
// first argument has bit 0x4000 set at offset 0x28, when the first argument is this object, or when
// it has bit 0x10 set at offset 0x2c; otherwise the byte at offset 0x22f of the first argument,
// raised to at least 2, minus 2. The class, method and member names are invented; the offset and
// the bytes are the binary's.

class UnkType_109a50d0
{
public:
    unsigned char unk_0[0x28];
    int unk_28;
    int unk_2c;
    unsigned char unk_30[0x22f - 0x30];
    unsigned char unk_22f;

    int Unk_109a50d0(UnkType_109a50d0* Other, int Flags);
};

// UnkType_109a50d0::Unk_109a50d0
int UnkType_109a50d0::Unk_109a50d0(UnkType_109a50d0* Other, int Flags)
{
    if ( ( ( Flags & 4 ) || !( Other->unk_28 & 0x4000 ) ) && this != Other
        && !( Other->unk_2c & 0x10 ) )
    {
        unsigned char Value = Other->unk_22f;
        if ( Value < 2 )
        {
            Value = 2;
        }
        return Value - 2;
    }
    return 0;
}

// File offset 0x3068f0, VA 0x10c068f0: a destructor: it installs the vtable at 0x110cbac0, calls
// the method at 0x10cd7a30, destroys the array at 0x2b4 (removing its 4-byte elements with the
// method at 0x109a5e50 and freeing its data through the allocator at 0x111c88a0) and ends in the
// base destructor at 0x1092ad20. The class, method and member names are invented; the offsets and
// the bytes are the binary's.

class UnkType_10c068f0_Base
{
public:
    virtual ~UnkType_10c068f0_Base();

    unsigned char unk_4[0x2b0];
};

class UnkType_109a5e50
{
public:
    ~UnkType_109a5e50()
    {
        Unk_109a5e50(0, unk_4, 4);
        if ( unk_0 != 0 )
        {
            GUnk_111c88a0->Free(unk_0);
        }
        unk_0 = 0;
        unk_8 = 0;
        unk_4 = 0;
    }

    void Unk_109a5e50(int Index, int Count, int Size);

    void* unk_0;
    int unk_4;
    int unk_8;
};

class UnkType_10c068f0 : public UnkType_10c068f0_Base
{
public:
    virtual ~UnkType_10c068f0();
    void Unk_10cd7a30();

    UnkType_109a5e50 unk_2b4;
};

// UnkType_10c068f0::~UnkType_10c068f0
UnkType_10c068f0::~UnkType_10c068f0()
{
    Unk_10cd7a30();
}
