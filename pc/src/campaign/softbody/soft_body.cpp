// soft_body.cpp -- virtual function 36 of UESoftBody.

#include "../core/allocator_global.h"

// Does nothing with its argument. File offset 0x14b4f0, VA 0x10a4b4f0. The class and method names
// are invented; the offset is the binary's.

class UnkType_10a4b4f0
{
public:
    void UnkMethod_10a4b4f0(int);
};

// UnkType_10a4b4f0::UnkMethod_10a4b4f0
void UnkType_10a4b4f0::UnkMethod_10a4b4f0(int)
{
}

// Stores its two arguments at offsets 0x15c and 0x160 of this. File offset 0x14b510, VA 0x10a4b510.
// The class and method names are invented; the offsets are the binary's, and the argument types are
// guesses.

class UnkType_10a4b510
{
public:
    void SetUnk15CAnd160(int Value0, int Value1);

private:
    unsigned char unk_00[0x15c];    // not read by this function
    int unk_15c;
    int unk_160;
};

// UnkType_10a4b510::SetUnk15CAnd160
void UnkType_10a4b510::SetUnk15CAnd160(int Value0, int Value1)
{
    unk_15c = Value0;
    unk_160 = Value1;
}

// Sets the dword at offset 0x15c of this to -1 and the dword at offset 0x160 to 0. File offset
// 0x14b530, VA 0x10a4b530. The class and method names are invented; the offsets are the binary's.

class UnkType_10a4b530
{
public:
    void ResetUnk15CAnd160();

private:
    unsigned char unk_00[0x15c];    // not read by this function
    int unk_15c;
    int unk_160;
};

// UnkType_10a4b530::ResetUnk15CAnd160
void UnkType_10a4b530::ResetUnk15CAnd160()
{
    unk_15c = -1;
    unk_160 = 0;
}

// File offset 0x14c4a0, VA 0x10a4c4a0: it returns by value a copy of the four floats at offset 0x44
// of its object, and pops one more argument it never reads. The class, method and member names are
// invented; the offset and the bytes are the binary's.

struct UnkType_10a4c4a0_Vector
{
    float X;
    float Y;
    float Z;
};

struct UnkType_10a4c4a0_Plane : public UnkType_10a4c4a0_Vector
{
    float W;

    UnkType_10a4c4a0_Plane(const UnkType_10a4c4a0_Plane& Other)
        : UnkType_10a4c4a0_Vector(Other), W(Other.W)
    {
    }
};

class UnkType_10a4c4a0
{
public:
    unsigned char unk_0[0x44];
    UnkType_10a4c4a0_Plane unk_44;

    UnkType_10a4c4a0_Plane Unk_10a4c4a0(int Unused) const;
};

// UnkType_10a4c4a0::Unk_10a4c4a0
UnkType_10a4c4a0_Plane UnkType_10a4c4a0::Unk_10a4c4a0(int Unused) const
{
    return unk_44;
}

// File offset 0x153580, VA 0x10a53580: guess: when both indices are valid entries of the array at
// offset 0x90 (72-byte entries) and at least one of the two entries lacks its first flag, passes
// the pair and the third argument to the method at VA 0x10a52ae0 of its list at offset 0x9c. The
// class, member, parameter and callee names are invented; the offset and the bytes are the
// binary's.

class UnkType_10a53580_Entry
{
public:
    unsigned char unk_0_0 : 1;
    unsigned char unk_1[0x48 - 0x1];
};

class UnkType_10a53580_Link
{
public:
    int First;
    int Second;
    int Value;
};

class UnkType_10a53580_List
{
public:
    void Unk_10a52ae0(const UnkType_10a53580_Link& Link);
};

class UnkType_10a53580
{
public:
    unsigned char unk_0[0x90];
    UnkType_10a53580_Entry* unk_90;
    int unk_94;
    unsigned char unk_98[0x9c - 0x98];
    UnkType_10a53580_List unk_9c;

    void Unk_10a53580(int First, int Second, int Value);
};

// UnkType_10a53580::Unk_10a53580
void UnkType_10a53580::Unk_10a53580(int First, int Second, int Value)
{
    if ( First >= 0 && First < unk_94 && Second >= 0 && Second < unk_94 )
    {
        if ( !unk_90[First].unk_0_0 || !unk_90[Second].unk_0_0 )
        {
            UnkType_10a53580_Link Link;
            Link.First = First;
            Link.Second = Second;
            Link.Value = Value;
            unk_9c.Unk_10a52ae0(Link);
        }
    }
}

// File offset 0x153b70, VA 0x10a53b70: a destructor of a class two levels above the object base:
// each level installs its virtual table and calls the base's method at VA 0x10cd7a30. The most
// derived level destroys the array at offset 0x164 (its method at VA 0x10a50e60 removes every
// element), the array at offset 0xe4 (its method at VA 0x10a50dd0 removes every element), the array
// at offset 0xd8 (its method at VA 0x10a50dd0 removes every element), the array at offset 0xcc (its
// method at VA 0x109a6fa0 removes every element), the array at offset 0xc0 (its method at VA
// 0x10a50d40 removes every element), the array at offset 0xb4 (its method at VA 0x10a50cb0 removes
// every element), the array at offset 0xa8 (its method at VA 0x10a50c20 removes every element), the
// array at offset 0x9c (its method at VA 0x10a50b90 removes every element), the array at offset
// 0x90 (its method at VA 0x10a50b00 removes every element), freeing each block through the
// allocator at VA 0x111c88a0, and the base destructor at VA 0x10cdc460 runs last. The class and
// member names are invented; the offset and the bytes are the binary's.

class UnkType_10a53b70_Object
{
public:
    virtual ~UnkType_10a53b70_Object();

    void Unk_10cd7a30();

    unsigned char unk_4[0x28 - 0x4];
};

class UnkType_10a53b70_Base : public UnkType_10a53b70_Object
{
public:
    unsigned char unk_28[0x90 - 0x28];

    virtual ~UnkType_10a53b70_Base()
    {
        Unk_10cd7a30();
    }
};

class UnkType_10a53b70_ArrayA
{
public:
    void* Data;
    int ArrayNum;
    int ArrayMax;

    void Unk_109a6fa0(int Index, int Count, int ElementSize);

    ~UnkType_10a53b70_ArrayA()
    {
        Unk_109a6fa0(0, ArrayNum, 16);
        if ( Data )
        {
            GUnk_111c88a0->Free(Data);
        }
        Data = 0;
        ArrayNum = ArrayMax = 0;
    }
};

class UnkType_10a53b70_ArrayB
{
public:
    void* Data;
    int ArrayNum;
    int ArrayMax;

    void Unk_10a50b00(int Index, int Count, int ElementSize);

    ~UnkType_10a53b70_ArrayB()
    {
        Unk_10a50b00(0, ArrayNum, 72);
        if ( Data )
        {
            GUnk_111c88a0->Free(Data);
        }
        Data = 0;
        ArrayNum = ArrayMax = 0;
    }
};

class UnkType_10a53b70_ArrayC
{
public:
    void* Data;
    int ArrayNum;
    int ArrayMax;

    void Unk_10a50b90(int Index, int Count, int ElementSize);

    ~UnkType_10a53b70_ArrayC()
    {
        Unk_10a50b90(0, ArrayNum, 12);
        if ( Data )
        {
            GUnk_111c88a0->Free(Data);
        }
        Data = 0;
        ArrayNum = ArrayMax = 0;
    }
};

class UnkType_10a53b70_ArrayD
{
public:
    void* Data;
    int ArrayNum;
    int ArrayMax;

    void Unk_10a50c20(int Index, int Count, int ElementSize);

    ~UnkType_10a53b70_ArrayD()
    {
        Unk_10a50c20(0, ArrayNum, 16);
        if ( Data )
        {
            GUnk_111c88a0->Free(Data);
        }
        Data = 0;
        ArrayNum = ArrayMax = 0;
    }
};

class UnkType_10a53b70_ArrayE
{
public:
    void* Data;
    int ArrayNum;
    int ArrayMax;

    void Unk_10a50cb0(int Index, int Count, int ElementSize);

    ~UnkType_10a53b70_ArrayE()
    {
        Unk_10a50cb0(0, ArrayNum, 28);
        if ( Data )
        {
            GUnk_111c88a0->Free(Data);
        }
        Data = 0;
        ArrayNum = ArrayMax = 0;
    }
};

class UnkType_10a53b70_ArrayF
{
public:
    void* Data;
    int ArrayNum;
    int ArrayMax;

    void Unk_10a50d40(int Index, int Count, int ElementSize);

    ~UnkType_10a53b70_ArrayF()
    {
        Unk_10a50d40(0, ArrayNum, 16);
        if ( Data )
        {
            GUnk_111c88a0->Free(Data);
        }
        Data = 0;
        ArrayNum = ArrayMax = 0;
    }
};

class UnkType_10a53b70_ArrayG
{
public:
    void* Data;
    int ArrayNum;
    int ArrayMax;

    void Unk_10a50dd0(int Index, int Count, int ElementSize);

    ~UnkType_10a53b70_ArrayG()
    {
        Unk_10a50dd0(0, ArrayNum, 8);
        if ( Data )
        {
            GUnk_111c88a0->Free(Data);
        }
        Data = 0;
        ArrayNum = ArrayMax = 0;
    }
};

class UnkType_10a53b70_ArrayH
{
public:
    void* Data;
    int ArrayNum;
    int ArrayMax;

    void Unk_10a50e60(int Index, int Count, int ElementSize);

    ~UnkType_10a53b70_ArrayH()
    {
        Unk_10a50e60(0, ArrayNum, 28);
        if ( Data )
        {
            GUnk_111c88a0->Free(Data);
        }
        Data = 0;
        ArrayNum = ArrayMax = 0;
    }
};

class UnkType_10a53b70 : public UnkType_10a53b70_Base
{
public:
    UnkType_10a53b70_ArrayB unk_90;
    UnkType_10a53b70_ArrayC unk_9c;
    UnkType_10a53b70_ArrayD unk_a8;
    UnkType_10a53b70_ArrayE unk_b4;
    UnkType_10a53b70_ArrayF unk_c0;
    UnkType_10a53b70_ArrayA unk_cc;
    UnkType_10a53b70_ArrayG unk_d8;
    UnkType_10a53b70_ArrayG unk_e4;
    unsigned char unk_f0[0x164 - 0xf0];
    UnkType_10a53b70_ArrayH unk_164;

    virtual ~UnkType_10a53b70();
};

// UnkType_10a53b70::~UnkType_10a53b70
UnkType_10a53b70::~UnkType_10a53b70()
{
    Unk_10cd7a30();
}
