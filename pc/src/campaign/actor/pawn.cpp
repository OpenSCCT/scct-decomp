// pawn.cpp -- virtual function 62 of APawn.

#include "../core/allocator_global.h"
#include "actor_globals.h"

// Method at VA 0x1098e010: returns 0 when the object its first argument points to exists, has bit
// 15 of its value at 0x2c set and its value at 0x6c equal to the value at 0x2b4 of this object, or
// when bit 3 of the second argument is set; otherwise returns what the method at VA 0x1098dd60
// returns for the three arguments. The class, member and method names are invented; the offsets,
// the bits and the address are the binary's.

class UnkType_1098e010_Object
{
public:
    unsigned char unk_00[0x2c];
    unsigned int unk_2c;
    unsigned char unk_30[0x6c - 0x30];
    int unk_6c;
};

class UnkType_1098e010
{
public:
    int Unk_1098e010(UnkType_1098e010_Object* Object, unsigned int Flags, int Value);
    int Unk_1098dd60(UnkType_1098e010_Object* Object, unsigned int Flags, int Value);

private:
    unsigned char unk_000[0x2b4];
    int unk_2b4;
};

// UnkType_1098e010::Unk_1098e010
int UnkType_1098e010::Unk_1098e010(UnkType_1098e010_Object* Object, unsigned int Flags,
                                   int Value)
{
    if ( (Object && (Object->unk_2c & 0x8000) && Object->unk_6c == unk_2b4) || (Flags & 8) )
    {
        return 0;
    }
    return Unk_1098dd60(Object, Flags, Value);
}

// Virtual destructor at VA 0x109951f0 (vtable at VA 0x110c81b0): calls the method at VA 0x10cd7a30,
// then destroys the dynamic array at 0x518 (method at VA 0x10991db0, element size 4), the dynamic
// array at 0x50c (method at VA 0x10991f60, element size 156), the dynamic array at 0x4f8 (method at
// VA 0x10936600, element size 4), the dynamic array at 0x4e8 (method at VA 0x10929cd0, element size
// 8), the dynamic array at 0x4dc (method at VA 0x10929cd0, element size 8), the dynamic array at
// 0x4d0 (method at VA 0x10929cd0, element size 8), the dynamic array at 0x4c4 (method at VA
// 0x10929cd0, element size 8), the dynamic array at 0x39c (method at VA 0x10929170, element size
// 4), the dynamic array at 0x390 (method at VA 0x10929b20, element size 4); each array is passed 0
// and its count, then its data is freed through virtual slot 2 of the allocator global at VA
// 0x111c88a0; it ends in the outermost base destructor at VA 0x1092ad20. The class, member and
// method names are invented; the offsets and the addresses are the binary's.

class UnkType_109951f0_Array1
{
public:
    ~UnkType_109951f0_Array1()
    {
        Unk_10991db0(0, unk_04, 4);
        if ( unk_00 )
        {
            GUnk_111c88a0->Free(unk_00);
        }
        unk_00 = 0;
        unk_04 = unk_08 = 0;
    }

    void Unk_10991db0(int Index, int Count, int ElementSize);

private:
    void* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_109951f0_Array2
{
public:
    ~UnkType_109951f0_Array2()
    {
        Unk_10991f60(0, unk_04, 156);
        if ( unk_00 )
        {
            GUnk_111c88a0->Free(unk_00);
        }
        unk_00 = 0;
        unk_04 = unk_08 = 0;
    }

    void Unk_10991f60(int Index, int Count, int ElementSize);

private:
    void* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_109951f0_Array3
{
public:
    ~UnkType_109951f0_Array3()
    {
        Unk_10936600(0, unk_04, 4);
        if ( unk_00 )
        {
            GUnk_111c88a0->Free(unk_00);
        }
        unk_00 = 0;
        unk_04 = unk_08 = 0;
    }

    void Unk_10936600(int Index, int Count, int ElementSize);

private:
    void* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_109951f0_Array4
{
public:
    ~UnkType_109951f0_Array4()
    {
        Unk_10929cd0(0, unk_04, 8);
        if ( unk_00 )
        {
            GUnk_111c88a0->Free(unk_00);
        }
        unk_00 = 0;
        unk_04 = unk_08 = 0;
    }

    void Unk_10929cd0(int Index, int Count, int ElementSize);

private:
    void* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_109951f0_Array5
{
public:
    ~UnkType_109951f0_Array5()
    {
        Unk_10929170(0, unk_04, 4);
        if ( unk_00 )
        {
            GUnk_111c88a0->Free(unk_00);
        }
        unk_00 = 0;
        unk_04 = unk_08 = 0;
    }

    void Unk_10929170(int Index, int Count, int ElementSize);

private:
    void* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_109951f0_Array6
{
public:
    ~UnkType_109951f0_Array6()
    {
        Unk_10929b20(0, unk_04, 4);
        if ( unk_00 )
        {
            GUnk_111c88a0->Free(unk_00);
        }
        unk_00 = 0;
        unk_04 = unk_08 = 0;
    }

    void Unk_10929b20(int Index, int Count, int ElementSize);

private:
    void* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_109951f0_Base
{
public:
    virtual ~UnkType_109951f0_Base();
    void Unk_10cd7a30();

private:
    unsigned char unk_04[0x390 - 0x04];
};

class UnkType_109951f0 : public UnkType_109951f0_Base
{
public:
    virtual ~UnkType_109951f0();

private:
    UnkType_109951f0_Array6 unk_390;
    UnkType_109951f0_Array5 unk_39c;
    unsigned char unk_3a8[0x4c4 - 0x3a8];
    UnkType_109951f0_Array4 unk_4c4;
    UnkType_109951f0_Array4 unk_4d0;
    UnkType_109951f0_Array4 unk_4dc;
    UnkType_109951f0_Array4 unk_4e8;
    unsigned char unk_4f4[0x4f8 - 0x4f4];
    UnkType_109951f0_Array3 unk_4f8;
    unsigned char unk_504[0x50c - 0x504];
    UnkType_109951f0_Array2 unk_50c;
    UnkType_109951f0_Array1 unk_518;
};

// UnkType_109951f0::~UnkType_109951f0
UnkType_109951f0::~UnkType_109951f0()
{
    Unk_10cd7a30();
}

// File offset 0x95480, VA 0x10995480: it stores zero through its second and then its first pointer
// argument; the remaining seven arguments are not used. It has no this pointer. The class, method
// and parameter names are invented; the offset and the bytes are the binary's.

class UnkType_10995480
{
public:
    void UnkClearPair(int *First, int *Second, int Third, int Fourth, int Fifth, int Sixth,
                             int Seventh, int Eighth, int Ninth);
};

// UnkType_10995480::UnkClearPair
void UnkType_10995480::UnkClearPair(int *First, int *Second, int Third, int Fourth,
                                    int Fifth, int Sixth, int Seventh, int Eighth, int Ninth)
{
    *Second = 0;
    *First = 0;
}

// Method at VA 0x109b0920 taking one argument: sets bit 2 of the flags at 0x28; when the object at
// 0x2b4 is set and either has no object at 0x0c or that object has bit 0x1000000 of its 64-bit
// flags at 0x20 set, hands the argument on to the method at VA 0x1098e5c0 of the object at 0x2b4;
// otherwise, unless the object at 0x0c exists with that bit clear, calls virtual slot 4 with the
// result of the method at VA 0x10cd92d0 (called with the global at VA 0x111f9fa0, 0, a one-word
// record holding the argument, and 0). The class, member and method names are invented; the
// offsets, the slot and the addresses are the binary's.

class UnkType_109b0920_Class
{
public:
    unsigned char unk_00[0x20];
    unsigned __int64 unk_20;
};

class UnkType_109b0920_Other
{
public:
    void Unk_1098e5c0(int Value);

    unsigned char unk_00[0x0c];
    UnkType_109b0920_Class* unk_0c;
};

struct UnkType_109b0920_Parms
{
    int unk_00;
};

class UnkType_109b0920
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4(int Value);

    void Unk_109b0920(int Value);
    int Unk_10cd92d0(int Name, int Arg1, void* Parms, int Arg3);

private:
    unsigned char unk_04[0x0c - 0x04];
    UnkType_109b0920_Class* unk_0c;
    unsigned char unk_10[0x28 - 0x10];
    unsigned int unk_28;
    unsigned char unk_2c[0x2b4 - 0x2c];
    UnkType_109b0920_Other* unk_2b4;
};

// UnkType_109b0920::Unk_109b0920
void UnkType_109b0920::Unk_109b0920(int Value)
{
    unk_28 |= 2;
    if ( unk_2b4 && (!unk_2b4->unk_0c || (unk_2b4->unk_0c->unk_20 & 0x1000000)) )
    {
        unk_2b4->Unk_1098e5c0(Value);
        return;
    }
    if ( !unk_0c || (unk_0c->unk_20 & 0x1000000) )
    {
        UnkType_109b0920_Parms Parms;
        Parms.unk_00 = Value;
        VirtualSlot4(Unk_10cd92d0(GUnk_111f9fa0, 0, &Parms, 0));
    }
}

// Method at VA 0x109b38c0 taking an object (this is unused): returns 1 when, for some entry of the
// object's array at 0xc8 (count at 0xcc), the function at VA 0x109b33f0 returns an object with bit
// 1 of the flags at 0x38c set and a float at 0x378 above zero; otherwise returns 0. The class,
// member and method names are invented; the offsets and the address are the binary's.

class UnkType_109b38c0_Found
{
public:
    unsigned char unk_00[0x378];
    float unk_378;
    unsigned char unk_37c[0x38c - 0x37c];
    unsigned int unk_38c;
};

UnkType_109b38c0_Found* Unk_109b33f0(int Entry);

class UnkType_109b38c0_Source
{
public:
    unsigned char unk_00[0xc8];
    int* unk_c8;
    int unk_cc;
};

class UnkType_109b38c0
{
public:
    int Unk_109b38c0(UnkType_109b38c0_Source* Source);
};

// UnkType_109b38c0::Unk_109b38c0
int UnkType_109b38c0::Unk_109b38c0(UnkType_109b38c0_Source* Source)
{
    for ( int i = 0; i < Source->unk_cc; i++ )
    {
        UnkType_109b38c0_Found* Found = Unk_109b33f0(Source->unk_c8[i]);
        if ( Found && (Found->unk_38c & 1) && Found->unk_378 > 0.0f )
        {
            return 1;
        }
    }
    return 0;
}

// Returns bit 0x20 of the dword at offset 0x2c of this, shifted down to bit 0. File offset
// 0x178450, VA 0x10a78450. The class and method names are invented; the offsets are the binary's.

class UnkType_10a78450
{
public:
    int GetUnk2CBit5();

private:
    unsigned char unk_00[0x2c];     // not read by this function
    unsigned int unk_2c;
};

// UnkType_10a78450::GetUnk2CBit5
int UnkType_10a78450::GetUnk2CBit5()
{
    return ( unk_2c >> 5 ) & 1;
}

// File offset 0x18a540, VA 0x10a8a540: it returns 1 when the float at offset 0x224 equals the one
// at 0x320 and is below the one at 0x328, or the float at offset 0x220 equals the one at 0x324 and
// is below the one at 0x32c; otherwise 0. The class, method and member names are invented; the
// offset and the bytes are the binary's.

class UnkType_10a8a540
{
public:
    unsigned char unk_0[0x220];
    float unk_220;
    float unk_224;
    unsigned char unk_228[0x320 - 0x228];
    float unk_320;
    float unk_324;
    float unk_328;
    float unk_32c;

    int Unk_10a8a540();
};

// UnkType_10a8a540::Unk_10a8a540
int UnkType_10a8a540::Unk_10a8a540()
{
    if ( ( unk_224 == unk_320 && unk_224 < unk_328 )
        || ( unk_220 == unk_324 && unk_220 < unk_32c ) )
    {
        return 1;
    }
    return 0;
}

// File offset 0x18afc0, VA 0x10a8afc0: when the object at offset 0x2b4 exists it copies its last
// argument into bit field 9 of that object's word at offset 0x2c0; then it passes all its
// arguments, the vector by value, to its own method at VA 0x10a8ade0. The class, method and member
// names are invented; the offset and the bytes are the binary's.

struct UnkType_10a8afc0_Vector
{
    float X;
    float Y;
    float Z;
};

class UnkType_10a8afc0_Owner
{
public:
    unsigned char unk_0[0x2c0];
    unsigned int unk_2c0_0 : 9;
    unsigned int unk_2c0_9 : 1;
};

class UnkType_10a8afc0
{
public:
    unsigned char unk_0[0x2b4];
    UnkType_10a8afc0_Owner* unk_2b4;

    void Unk_10a8ade0(int First, int Second, UnkType_10a8afc0_Vector Vector, unsigned int Flag);
    void Unk_10a8afc0(int First, int Second, UnkType_10a8afc0_Vector Vector, unsigned int Flag);
};

// UnkType_10a8afc0::Unk_10a8afc0
void UnkType_10a8afc0::Unk_10a8afc0(int First, int Second, UnkType_10a8afc0_Vector Vector,
    unsigned int Flag)
{
    if ( unk_2b4 )
    {
        unk_2b4->unk_2c0_9 = Flag;
    }
    Unk_10a8ade0(First, Second, Vector, Flag);
}
