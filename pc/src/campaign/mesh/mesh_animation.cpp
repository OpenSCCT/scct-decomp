// mesh_animation.cpp -- virtual function 24 of UMeshAnimation.

#include "../core/allocator_global.h"

// File offset 0xfe780, VA 0x109fe780: it returns a pointer to the first element of the array at
// offset 0x44 whose first word equals its argument, or 0 when there is none. Elements are 0x48
// bytes and the count is at offset 0x48. The class and method names are invented; the offset and
// the bytes are the binary's.

struct UnkType_109fe780_Elem
{
    int unk_00;
    unsigned char unk_04[0x44];     // not read by this function
};

class UnkType_109fe780
{
public:
    UnkType_109fe780_Elem *UnkFind(int Key) const;

private:
    unsigned char unk_00[0x44];     // not read by this function
    UnkType_109fe780_Elem *unk_44;
    int unk_48;
};

// UnkType_109fe780::UnkFind
UnkType_109fe780_Elem *UnkType_109fe780::UnkFind(int Key) const
{
    for ( int i = 0; i < unk_48; ++i )
    {
        if ( Key == unk_44[i].unk_00 )
        {
            return &unk_44[i];
        }
    }
    return 0;
}

// File offset 0xfe7c0, VA 0x109fe7c0: it returns the element of the array at offset 0x38 at the
// position of the first element of the array at offset 0x44 whose first word equals its argument,
// or 0 when there is none. The class and method names are invented; the offset and the bytes are
// the binary's.

struct UnkType_109fe7c0_Elem
{
    int unk_00;
    unsigned char unk_04[0x44];     // not read by this function
};

struct UnkType_109fe7c0_Other
{
    unsigned char unk_00[0x3c];     // not read by this function
};

class UnkType_109fe7c0
{
public:
    UnkType_109fe7c0_Other *UnkFindOther(int Key) const;

private:
    unsigned char unk_00[0x38];     // not read by this function
    UnkType_109fe7c0_Other *unk_38;
    unsigned char unk_3c[0x8];      // not read by this function
    UnkType_109fe7c0_Elem *unk_44;
    int unk_48;
};

// UnkType_109fe7c0::UnkFindOther
UnkType_109fe7c0_Other *UnkType_109fe7c0::UnkFindOther(int Key) const
{
    for ( int i = 0; i < unk_48; ++i )
    {
        if ( Key == unk_44[i].unk_00 )
        {
            return unk_38 + i;
        }
    }
    return 0;
}

// File offset 0x100390, VA 0x10a00390: a destructor: it installs its class's virtual table, calls
// the base's method at VA 0x10cd7a30, destroys the array at offset 0x44 (its method at VA
// 0x109f34e0 removes every element), the array at offset 0x38 (its method at VA 0x109fd520 removes
// every element), the array at offset 0x2c (its method at VA 0x109e0aa0 removes every element),
// freeing each block through the allocator at VA 0x111c88a0, and the base destructor at VA
// 0x10cdc460 runs last. The class and member names are invented; the offset and the bytes are the
// binary's.

class UnkType_10a00390_Object
{
public:
    virtual ~UnkType_10a00390_Object();

    void Unk_10cd7a30();

    unsigned char unk_4[0x28 - 0x4];
};

class UnkType_10a00390_ArrayA
{
public:
    void* Data;
    int ArrayNum;
    int ArrayMax;

    void Unk_109e0aa0(int Index, int Count, int ElementSize);

    ~UnkType_10a00390_ArrayA()
    {
        Unk_109e0aa0(0, ArrayNum, 12);
        if ( Data )
        {
            GUnk_111c88a0->Free(Data);
        }
        Data = 0;
        ArrayNum = ArrayMax = 0;
    }
};

class UnkType_10a00390_ArrayB
{
public:
    void* Data;
    int ArrayNum;
    int ArrayMax;

    void Unk_109f34e0(int Index, int Count);

    ~UnkType_10a00390_ArrayB()
    {
        Unk_109f34e0(0, ArrayNum);
        if ( Data )
        {
            GUnk_111c88a0->Free(Data);
        }
        Data = 0;
        ArrayNum = ArrayMax = 0;
    }
};

class UnkType_10a00390_ArrayC
{
public:
    void* Data;
    int ArrayNum;
    int ArrayMax;

    void Unk_109fd520(int Index, int Count);

    ~UnkType_10a00390_ArrayC()
    {
        Unk_109fd520(0, ArrayNum);
        if ( Data )
        {
            GUnk_111c88a0->Free(Data);
        }
        Data = 0;
        ArrayNum = ArrayMax = 0;
    }
};

class UnkType_10a00390 : public UnkType_10a00390_Object
{
public:
    unsigned char unk_28[0x2c - 0x28];
    UnkType_10a00390_ArrayA unk_2c;
    UnkType_10a00390_ArrayC unk_38;
    UnkType_10a00390_ArrayB unk_44;

    virtual ~UnkType_10a00390();
};

// UnkType_10a00390::~UnkType_10a00390
UnkType_10a00390::~UnkType_10a00390()
{
    Unk_10cd7a30();
}
