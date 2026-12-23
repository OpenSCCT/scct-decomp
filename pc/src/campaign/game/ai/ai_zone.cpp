// ai_zone.cpp -- functions at file offsets 0x99cf0 to 0x9c990.

#include "../../core/allocator_global.h"

// File offset 0x99cf0, VA 0x10999cf0: it returns 1 unless bit 2 of the word at offset 0x3d8 is set
// and bit 1 is not, in which case it returns 0. The class and method names are invented; the offset
// and the bytes are the binary's.

class UnkType_10999cf0
{
public:
    int UnkFlagTest() const;

private:
    unsigned char unk_00[0x3d8];    // not read by this function
    int unk_3d8;
};

// UnkType_10999cf0::UnkFlagTest
int UnkType_10999cf0::UnkFlagTest() const
{
    int Result = 0;
    if ( ( unk_3d8 & 2 ) != 0 )
    {
        Result = 1;
    }
    else if ( ( unk_3d8 & 4 ) == 0 )
    {
        Result = 1;
    }
    return Result;
}

// File offset 0x9a120, VA 0x1099a120: it returns 1 when a word of the int array at offset 0x3c0
// equals its argument, for one of the first count words (the count at 0x3c4), and 0 otherwise. The
// class and method names are invented; the offset and the bytes are the binary's.

class UnkType_1099a120
{
public:
    int UnkContains(int Value) const;

private:
    unsigned char unk_00[0x3c0];    // not read by this function
    int *unk_3c0;
    int unk_3c4;
};

// UnkType_1099a120::UnkContains
int UnkType_1099a120::UnkContains(int Value) const
{
    for ( int i = 0; i < unk_3c4; ++i )
    {
        if ( unk_3c0[i] == Value )
        {
            return 1;
        }
    }
    return 0;
}

// File offset 0x9a160, VA 0x1099a160: it replaces the first word of the int array at offset 0x2b4,
// among its first count words (the count at 0x2b8), that equals its first argument, with its second
// argument. The class and method names are invented; the offset and the bytes are the binary's.

class UnkType_1099a160
{
public:
    void UnkReplace(int Old, int New);

private:
    unsigned char unk_00[0x2b4];    // not read by this function
    int *unk_2b4;
    int unk_2b8;
};

// UnkType_1099a160::UnkReplace
void UnkType_1099a160::UnkReplace(int Old, int New)
{
    for ( int i = 0; i < unk_2b8; ++i )
    {
        if ( unk_2b4[i] == Old )
        {
            unk_2b4[i] = New;
            return;
        }
    }
}

// Method at VA 0x1099bb30: passes this object, by reference, to the method at VA 0x1099b960 of the
// member at 0x728 in the object the pointer at 0x78 points to, and returns the result. The class,
// member and method names are invented; the offsets and the addresses are the binary's.

class UnkType_1099bb30;

class UnkType_1099bb30_1099b960
{
public:
    int Unk_1099b960(UnkType_1099bb30* const& Item);
};

class UnkType_1099bb30_78
{
public:
    unsigned char unk_000[0x728];
    UnkType_1099bb30_1099b960 unk_728;
};

class UnkType_1099bb30
{
public:
    int Unk_1099bb30();

private:
    unsigned char unk_00[0x78];
    UnkType_1099bb30_78* unk_78;
};

// UnkType_1099bb30::Unk_1099bb30
int UnkType_1099bb30::Unk_1099bb30()
{
    return unk_78->unk_728.Unk_1099b960(this);
}

// Destructor at VA 0x1099c800: destroys the dynamic array at 0x18 (method at VA 0x10919a00, element
// size 4), the dynamic array at 0xc (method at VA 0x10929a90, element size 4), the dynamic array at
// 0x0 (method at VA 0x1099a6b0, element size 0x24); each array is passed 0 and its count, then its
// data is freed through virtual slot 2 of the allocator global at VA 0x111c88a0. The class, member
// and method names are invented; the offsets and the addresses are the binary's.

class UnkType_1099c800_Array1
{
public:
    ~UnkType_1099c800_Array1()
    {
        Unk_1099a6b0(0, unk_04, 0x24);
        if ( unk_00 )
        {
            GUnk_111c88a0->Free(unk_00);
        }
        unk_00 = 0;
        unk_04 = unk_08 = 0;
    }

    void Unk_1099a6b0(int Index, int Count, int ElementSize);

private:
    void* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_1099c800_Array2
{
public:
    ~UnkType_1099c800_Array2()
    {
        Unk_10929a90(0, unk_04, 4);
        if ( unk_00 )
        {
            GUnk_111c88a0->Free(unk_00);
        }
        unk_00 = 0;
        unk_04 = unk_08 = 0;
    }

    void Unk_10929a90(int Index, int Count, int ElementSize);

private:
    void* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_1099c800_Array3
{
public:
    ~UnkType_1099c800_Array3()
    {
        Unk_10919a00(0, unk_04, 4);
        if ( unk_00 )
        {
            GUnk_111c88a0->Free(unk_00);
        }
        unk_00 = 0;
        unk_04 = unk_08 = 0;
    }

    void Unk_10919a00(int Index, int Count, int ElementSize);

private:
    void* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_1099c800
{
public:
    ~UnkType_1099c800();

private:
    UnkType_1099c800_Array1 unk_00;
    UnkType_1099c800_Array2 unk_0c;
    UnkType_1099c800_Array3 unk_18;
    unsigned char unk_24[0x2c - 0x24];
};

// UnkType_1099c800::~UnkType_1099c800
UnkType_1099c800::~UnkType_1099c800()
{
}

// Virtual destructor at VA 0x1099c990 (vtable at VA 0x110c95a0): calls the method at VA 0x10cd7a30,
// then destroys the dynamic array at 0x3cc (method at VA 0x1099a860, element size 4), the dynamic
// array at 0x3c0 (method at VA 0x10936600, element size 4), the dynamic array at 0x3b4 (method at
// VA 0x10929170, element size 4), the dynamic array at 0x3a8 (method at VA 0x10929a90, element size
// 4), the dynamic array at 0x39c (method at VA 0x10929a90, element size 4), the 4 0x2c-byte objects
// at 0x2ec, last first (destructor at VA 0x1099c800), the dynamic array at 0x2d0 (method at VA
// 0x1099a7d0, element size 4), the dynamic array at 0x2c4 (method at VA 0x1099a740, element size
// 4), the dynamic array at 0x2b4 (method at VA 0x10936600, element size 4); each array is passed 0
// and its count, then its data is freed through virtual slot 2 of the allocator global at VA
// 0x111c88a0; it ends in the outermost base destructor at VA 0x1092ad20. The class, member and
// method names are invented; the offsets and the addresses are the binary's.

class UnkType_1099c990_Array1
{
public:
    ~UnkType_1099c990_Array1()
    {
        Unk_1099a860(0, unk_04, 4);
        if ( unk_00 )
        {
            GUnk_111c88a0->Free(unk_00);
        }
        unk_00 = 0;
        unk_04 = unk_08 = 0;
    }

    void Unk_1099a860(int Index, int Count, int ElementSize);

private:
    void* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_1099c990_Array2
{
public:
    ~UnkType_1099c990_Array2()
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

class UnkType_1099c990_Array3
{
public:
    ~UnkType_1099c990_Array3()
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

class UnkType_1099c990_Array4
{
public:
    ~UnkType_1099c990_Array4()
    {
        Unk_10929a90(0, unk_04, 4);
        if ( unk_00 )
        {
            GUnk_111c88a0->Free(unk_00);
        }
        unk_00 = 0;
        unk_04 = unk_08 = 0;
    }

    void Unk_10929a90(int Index, int Count, int ElementSize);

private:
    void* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_1099c990_Object5
{
public:
    ~UnkType_1099c990_Object5();

private:
    unsigned char unk_00[0x2c];
};

class UnkType_1099c990_Array6
{
public:
    ~UnkType_1099c990_Array6()
    {
        Unk_1099a7d0(0, unk_04, 4);
        if ( unk_00 )
        {
            GUnk_111c88a0->Free(unk_00);
        }
        unk_00 = 0;
        unk_04 = unk_08 = 0;
    }

    void Unk_1099a7d0(int Index, int Count, int ElementSize);

private:
    void* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_1099c990_Array7
{
public:
    ~UnkType_1099c990_Array7()
    {
        Unk_1099a740(0, unk_04, 4);
        if ( unk_00 )
        {
            GUnk_111c88a0->Free(unk_00);
        }
        unk_00 = 0;
        unk_04 = unk_08 = 0;
    }

    void Unk_1099a740(int Index, int Count, int ElementSize);

private:
    void* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_1099c990_Base
{
public:
    virtual ~UnkType_1099c990_Base();
    void Unk_10cd7a30();

private:
    unsigned char unk_04[0x2b4 - 0x04];
};

class UnkType_1099c990 : public UnkType_1099c990_Base
{
public:
    virtual ~UnkType_1099c990();

private:
    UnkType_1099c990_Array2 unk_2b4;
    unsigned char unk_2c0[0x2c4 - 0x2c0];
    UnkType_1099c990_Array7 unk_2c4;
    UnkType_1099c990_Array6 unk_2d0;
    unsigned char unk_2dc[0x2ec - 0x2dc];
    UnkType_1099c990_Object5 unk_2ec[4];
    UnkType_1099c990_Array4 unk_39c;
    UnkType_1099c990_Array4 unk_3a8;
    UnkType_1099c990_Array3 unk_3b4;
    UnkType_1099c990_Array2 unk_3c0;
    UnkType_1099c990_Array1 unk_3cc;
};

// UnkType_1099c990::~UnkType_1099c990
UnkType_1099c990::~UnkType_1099c990()
{
    Unk_10cd7a30();
}
