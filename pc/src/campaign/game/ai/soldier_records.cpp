// soldier_records.cpp -- functions at file offsets 0x44670 to 0x59d30.

#include "../../core/allocator_global.h"

// File offset 0x44670, VA 0x10944670: it returns the word at offset 0 plus (the word at offset 4,
// less the argument, less one) times 0x98. The class and method names are invented; the offset and
// the bytes are the binary's.

class UnkType_10944670
{
public:
    int UnkElement(int Index) const;

private:
    int unk_00;                     // base value
    int unk_04;                     // count, less one for the index
};

// UnkType_10944670::UnkElement
int UnkType_10944670::UnkElement(int Index) const
{
    return unk_00 + ( unk_04 - Index - 1 ) * 0x98;
}

// Destructor at VA 0x10951330: destroys the array member at 0x8c and then the one at 0x80 (4-byte
// elements removed with the method at VA 0x10929170), freeing each array's data through virtual
// slot 2 of the allocator the global at VA 0x111c88a0 points to and clearing it. The class, member
// and method names are invented; the offsets, the size and the addresses are the binary's.

class UnkType_10929170_051330
{
public:
    ~UnkType_10929170_051330()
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

class UnkType_10951330
{
public:
    ~UnkType_10951330();

private:
    unsigned char unk_00[0x80];
    UnkType_10929170_051330 unk_80;
    UnkType_10929170_051330 unk_8c;
};

// UnkType_10951330::~UnkType_10951330
UnkType_10951330::~UnkType_10951330()
{
}

// Method at VA 0x10951bd0: destroys each 0x98-byte element of the array at 0x00 (count at 0x04)
// with the destructor at VA 0x10951330 and sets the count to 0. The class, member and method names
// are invented; the offsets, the size and the address are the binary's.

class UnkType_10951330_051bd0
{
public:
    ~UnkType_10951330_051bd0();

private:
    unsigned char unk_00[0x98];
};

class UnkType_10951bd0
{
public:
    void Unk_10951bd0();

private:
    UnkType_10951330_051bd0* unk_00;
    int unk_04;
};

// UnkType_10951bd0::Unk_10951bd0
void UnkType_10951bd0::Unk_10951bd0()
{
    for ( int i = 0; i < unk_04; i++ )
    {
        unk_00[i].~UnkType_10951330_051bd0();
    }
    unk_04 = 0;
}

// Method at VA 0x10951c10: calls the method at VA 0x10951210 on the same object with the constant
// 0x98 and its argument. The class and method names are invented; the constant and the addresses
// are the binary's.

class UnkType_10951c10
{
public:
    void Unk_10951c10(int Value);
    void Unk_10951210(int Code, int Value);
};

// UnkType_10951c10::Unk_10951c10
void UnkType_10951c10::Unk_10951c10(int Value)
{
    Unk_10951210(0x98, Value);
}

// Destructor at VA 0x10959940: destroys the array member at 0x14 (20-byte elements removed with the
// method at VA 0x1094bd60) then the array member at 0x8 (4-byte elements removed with the method at
// VA 0x10929170), freeing each array's data through virtual slot 2 of the allocator the global at
// VA 0x111c88a0 points to and clearing it. The class, member and method names are invented; the
// offsets, the sizes and the addresses are the binary's.

class UnkType_10929170_059940
{
public:
    ~UnkType_10929170_059940()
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

class UnkType_1094bd60_059940
{
public:
    ~UnkType_1094bd60_059940()
    {
        Unk_1094bd60(0, unk_04, 20);
        if ( unk_00 )
        {
            GUnk_111c88a0->Free(unk_00);
        }
        unk_00 = 0;
        unk_04 = unk_08 = 0;
    }

    void Unk_1094bd60(int Index, int Count, int ElementSize);

private:
    void* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_10959940
{
public:
    ~UnkType_10959940();

private:
    unsigned char unk_00[0x8];
    UnkType_10929170_059940 unk_08;
    UnkType_1094bd60_059940 unk_14;
};

// UnkType_10959940::~UnkType_10959940
UnkType_10959940::~UnkType_10959940()
{
}

// Destructor at VA 0x10959d30: destroys the array member at 0x1c (elements removed with the method
// at VA 0x10951d30), then the array member at 0x10 (elements removed with the method at VA
// 0x10951d30), then the array member at 0x4 (12-byte elements removed with the method at VA
// 0x10929260), freeing each array's data through virtual slot 2 of the allocator the global at VA
// 0x111c88a0 points to and clearing it. The class, member and method names are invented; the
// offsets, the sizes and the addresses are the binary's.

class UnkType_10929260_059d30
{
public:
    ~UnkType_10929260_059d30()
    {
        Unk_10929260(0, unk_04, 12);
        if ( unk_00 )
        {
            GUnk_111c88a0->Free(unk_00);
        }
        unk_00 = 0;
        unk_04 = unk_08 = 0;
    }

    void Unk_10929260(int Index, int Count, int ElementSize);

private:
    void* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_10951d30_059d30
{
public:
    ~UnkType_10951d30_059d30()
    {
        Unk_10951d30(0, unk_04);
        if ( unk_00 )
        {
            GUnk_111c88a0->Free(unk_00);
        }
        unk_00 = 0;
        unk_04 = unk_08 = 0;
    }

    void Unk_10951d30(int Index, int Count);

private:
    void* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_10959d30
{
public:
    ~UnkType_10959d30();

private:
    unsigned char unk_00[0x4];
    UnkType_10929260_059d30 unk_04;
    UnkType_10951d30_059d30 unk_10;
    UnkType_10951d30_059d30 unk_1c;
};

// UnkType_10959d30::~UnkType_10959d30
UnkType_10959d30::~UnkType_10959d30()
{
}
