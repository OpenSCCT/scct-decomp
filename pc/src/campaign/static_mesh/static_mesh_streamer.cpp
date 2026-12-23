// static_mesh_streamer.cpp -- functions at file offsets 0xc4b80 to 0x1c83f0.

#include "../core/allocator_global.h"
#include "static_mesh_globals.h"
#include "../engine/engine_globals.h"

// Free function at VA 0x109c4b80: creates the object the global at VA 0x1120a9bc points to if there
// is none yet (0x64 bytes from the allocator at VA 0x111c88a0, tag "USMStreamer", constructor at VA
// 0x109c4600) and returns it. The function name is invented; the tag and the addresses are the
// binary's.

inline void* operator new(unsigned int Size, const unsigned short* Tag)
{
    return GUnk_111c88a0->Malloc(Size, Tag);
}

// Unk_109c4b80
UnkType_1120a9bc* Unk_109c4b80()
{
    if ( GUnk_1120a9bc == 0 )
    {
        GUnk_1120a9bc = new(L"USMStreamer") UnkType_1120a9bc;
    }
    return GUnk_1120a9bc;
}

// Destructor at VA 0x109c4c50: destroys the dynamic arrays at 0x58 (method at VA 0x109c1960) and
// 0x4c (method at VA 0x10978750), each passed 0 and its count; then the record at 0x38: frees its
// pointer at 0x0c, clears it and the count at 0x10, and destroys its dynamic array at 0x00 (method
// at VA 0x109bedf0, element size 12); every array's data is freed through virtual slot 2 of the
// allocator global at VA 0x111c88a0. It ends in the base class destructor at VA 0x1097b710. The
// class, member and method names are invented; the offsets and the addresses are the binary's.

class UnkType_109c4c50_Pairs
{
public:
    ~UnkType_109c4c50_Pairs()
    {
        Unk_109bedf0(0, unk_04, 12);
        if ( unk_00 )
        {
            GUnk_111c88a0->Free(unk_00);
        }
        unk_00 = 0;
        unk_04 = unk_08 = 0;
    }

    void Unk_109bedf0(int Index, int Count, int ElementSize);

private:
    void* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_109c4c50_Table
{
public:
    ~UnkType_109c4c50_Table()
    {
        if ( unk_0c )
        {
            GUnk_111c88a0->Free(unk_0c);
        }
        unk_0c = 0;
        unk_10 = 0;
    }

private:
    UnkType_109c4c50_Pairs unk_00;
    void* unk_0c;
    int unk_10;
};

class UnkType_109c4c50_Array1
{
public:
    ~UnkType_109c4c50_Array1()
    {
        Unk_10978750(0, unk_04);
        if ( unk_00 )
        {
            GUnk_111c88a0->Free(unk_00);
        }
        unk_00 = 0;
        unk_04 = unk_08 = 0;
    }

    void Unk_10978750(int Index, int Count);

private:
    void* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_109c4c50_Array2
{
public:
    ~UnkType_109c4c50_Array2()
    {
        Unk_109c1960(0, unk_04);
        if ( unk_00 )
        {
            GUnk_111c88a0->Free(unk_00);
        }
        unk_00 = 0;
        unk_04 = unk_08 = 0;
    }

    void Unk_109c1960(int Index, int Count);

private:
    void* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_109c4c50_Base
{
public:
    ~UnkType_109c4c50_Base();

private:
    unsigned char unk_00[0x38];
};

class UnkType_109c4c50 : public UnkType_109c4c50_Base
{
public:
    ~UnkType_109c4c50();

private:
    UnkType_109c4c50_Table unk_38;
    UnkType_109c4c50_Array1 unk_4c;
    UnkType_109c4c50_Array2 unk_58;
};

// UnkType_109c4c50::~UnkType_109c4c50
UnkType_109c4c50::~UnkType_109c4c50()
{
}

// File offset 0x12f720, VA 0x10a2f720: a constructor taking one argument: it runs the object base
// constructor at VA 0x10cd7930, installs its virtual table, clears its arrays at offsets 0x28 to
// 0x58, 0x8c and 0x98 and the blocks at offsets 0x7c and 0xa4, constructs the member at offset 0xcc
// (constructor at VA 0x10adea00) and passes the argument to its method at VA 0x10ac5f70. Its class
// is the one destroyed by the destructor at VA 0x10a2f800. The class and member names are invented;
// the offset and the bytes are the binary's.

class UnkType_10a2f720_Object
{
public:
    UnkType_10a2f720_Object();
    virtual ~UnkType_10a2f720_Object();

    unsigned char unk_4[0x28 - 0x4];
};

class UnkType_10a2f720_Array
{
public:
    void* Data;
    int ArrayNum;
    int ArrayMax;

    UnkType_10a2f720_Array()
        : Data(0), ArrayNum(0), ArrayMax(0)
    {
    }
};

class UnkType_10a2f720_Block
{
public:
    int unk_0;
    int unk_4;
    int unk_8;
    int unk_c;

    UnkType_10a2f720_Block()
        : unk_0(0), unk_4(0), unk_8(0), unk_c(0)
    {
    }
};

class UnkType_10a2f720_Member
{
public:
    int unk_0;

    UnkType_10a2f720_Member();
};

class UnkType_10a2f720 : public UnkType_10a2f720_Object
{
public:
    UnkType_10a2f720_Array unk_28;
    UnkType_10a2f720_Array unk_34;
    UnkType_10a2f720_Array unk_40;
    UnkType_10a2f720_Array unk_4c;
    UnkType_10a2f720_Array unk_58;
    unsigned char unk_64[0x7c - 0x64];
    UnkType_10a2f720_Block unk_7c;
    UnkType_10a2f720_Array unk_8c;
    UnkType_10a2f720_Array unk_98;
    UnkType_10a2f720_Block unk_a4;
    unsigned char unk_b4[0xcc - 0xb4];
    UnkType_10a2f720_Member unk_cc;

    UnkType_10a2f720(void* Arg);
    virtual ~UnkType_10a2f720();

    void Unk_10ac5f70(void* Arg);
};

// UnkType_10a2f720::UnkType_10a2f720
UnkType_10a2f720::UnkType_10a2f720(void* Arg)
{
    Unk_10ac5f70(Arg);
}

// File offset 0x12f800, VA 0x10a2f800: a destructor: it installs its class's virtual table, calls
// the base's method at VA 0x10cd7a30, destroys the member at offset 0xcc (destructor at VA
// 0x10ade980), the array at offset 0x98 (its method at VA 0x10929170 removes every element), the
// array at offset 0x8c (its method at VA 0x10929170 removes every element), the array at offset
// 0x58 (its method at VA 0x1090d050 removes every element), the array at offset 0x4c (its method at
// VA 0x10a2f110 removes every element), the array at offset 0x40 (its method at VA 0x109beb60
// removes every element), the array at offset 0x34 (its method at VA 0x109beb60 removes every
// element), the array at offset 0x28 (its method at VA 0x109beb60 removes every element), freeing
// each block through the allocator at VA 0x111c88a0, and the base destructor at VA 0x10cdc460 runs
// last. The class and member names are invented; the offset and the bytes are the binary's.

class UnkType_10a2f800_Object
{
public:
    virtual ~UnkType_10a2f800_Object();

    void Unk_10cd7a30();

    unsigned char unk_4[0x28 - 0x4];
};

class UnkType_10a2f800_ArrayA
{
public:
    void* Data;
    int ArrayNum;
    int ArrayMax;

    void Unk_1090d050(int Index, int Count);

    ~UnkType_10a2f800_ArrayA()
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

class UnkType_10a2f800_ArrayB
{
public:
    void* Data;
    int ArrayNum;
    int ArrayMax;

    void Unk_10929170(int Index, int Count, int ElementSize);

    ~UnkType_10a2f800_ArrayB()
    {
        Unk_10929170(0, ArrayNum, 4);
        if ( Data )
        {
            GUnk_111c88a0->Free(Data);
        }
        Data = 0;
        ArrayNum = ArrayMax = 0;
    }
};

class UnkType_10a2f800_ArrayC
{
public:
    void* Data;
    int ArrayNum;
    int ArrayMax;

    void Unk_109beb60(int Index, int Count, int ElementSize);

    ~UnkType_10a2f800_ArrayC()
    {
        Unk_109beb60(0, ArrayNum, 4);
        if ( Data )
        {
            GUnk_111c88a0->Free(Data);
        }
        Data = 0;
        ArrayNum = ArrayMax = 0;
    }
};

class UnkType_10a2f800_ArrayD
{
public:
    void* Data;
    int ArrayNum;
    int ArrayMax;

    void Unk_10a2f110(int Index, int Count, int ElementSize);

    ~UnkType_10a2f800_ArrayD()
    {
        Unk_10a2f110(0, ArrayNum, 20);
        if ( Data )
        {
            GUnk_111c88a0->Free(Data);
        }
        Data = 0;
        ArrayNum = ArrayMax = 0;
    }
};

class UnkType_10a2f800_Member
{
public:
    int unk_0;

    ~UnkType_10a2f800_Member();
};

class UnkType_10a2f800 : public UnkType_10a2f800_Object
{
public:
    UnkType_10a2f800_ArrayC unk_28;
    UnkType_10a2f800_ArrayC unk_34;
    UnkType_10a2f800_ArrayC unk_40;
    UnkType_10a2f800_ArrayD unk_4c;
    UnkType_10a2f800_ArrayA unk_58;
    unsigned char unk_64[0x8c - 0x64];
    UnkType_10a2f800_ArrayB unk_8c;
    UnkType_10a2f800_ArrayB unk_98;
    unsigned char unk_a4[0xcc - 0xa4];
    UnkType_10a2f800_Member unk_cc;

    virtual ~UnkType_10a2f800();
};

// UnkType_10a2f800::~UnkType_10a2f800
UnkType_10a2f800::~UnkType_10a2f800()
{
    Unk_10cd7a30();
}

// Thiscall method at VA 0x10ac7a70. It calls the base class's method at VA 0x10cd8ea0; when the
// object at 0x170 is set it clears the global at VA 0x1120a9b8 if that points to the same object,
// deletes the object (destructor at VA 0x10aaf880, memory freed through slot 2 of the allocator at
// VA 0x111c88a0) and clears the member. It then calls the method at VA 0x109b5bc0 with two zeros on
// every object in the pointer array at 0x28. The class, method and member names are invented.

inline void operator delete(void* Original)
{
    GUnk_111c88a0->Free(Original);
}

class UnkType_10ac7a70_Item
{
public:
    void Unk_109b5bc0(int First, int Second);
};

class UnkType_10ac7a70_Base
{
public:
    void Unk_10cd8ea0();
};

class UnkType_10ac7a70 : public UnkType_10ac7a70_Base
{
public:
    void Unk_10ac7a70();

private:
    char unk_000[0x28];
    UnkType_10ac7a70_Item** unk_028;
    int unk_02c;
    char unk_030[0x170 - 0x30];
    UnkType_1120a9b8* unk_170;
};

// UnkType_10ac7a70::Unk_10ac7a70
void UnkType_10ac7a70::Unk_10ac7a70()
{
    UnkType_10ac7a70_Base::Unk_10cd8ea0();
    if ( unk_170 )
    {
        if ( GUnk_1120a9b8 == unk_170 )
        {
            GUnk_1120a9b8 = 0;
        }
        delete unk_170;
        unk_170 = 0;
    }
    for ( int i = 0; i < unk_02c; i++ )
    {
        unk_028[i]->Unk_109b5bc0(0, 0);
    }
}

// Thiscall method at VA 0x10ac83f0. It passes its argument to the base class's method at VA
// 0x10cd9030; then, when the argument's words at 0x18 and 0x1c are both zero, it creates the object
// the global at VA 0x1120a9bc points to if there is none yet (0x64 bytes from the allocator at VA
// 0x111c88a0, tag "USMStreamer", constructor at VA 0x109c4600) and calls its slot 2 with the
// argument and two zeros. The class, method and member names are invented; the tag is the binary's.

struct UnkType_10ac83f0_Object
{
    char unk_00[0x18];
    int unk_18;
    int unk_1c;
};

class UnkType_10ac83f0_Base
{
public:
    void Unk_10cd9030(UnkType_10ac83f0_Object* Object);
};

class UnkType_10ac83f0 : public UnkType_10ac83f0_Base
{
public:
    void Unk_10ac83f0(UnkType_10ac83f0_Object* Object);
};

// UnkType_10ac83f0::Unk_10ac83f0
void UnkType_10ac83f0::Unk_10ac83f0(UnkType_10ac83f0_Object* Object)
{
    UnkType_10ac83f0_Base::Unk_10cd9030(Object);
    if ( Object->unk_18 == 0 && Object->unk_1c == 0 )
    {
        if ( GUnk_1120a9bc == 0 )
        {
            GUnk_1120a9bc = new(L"USMStreamer") UnkType_1120a9bc;
        }
        GUnk_1120a9bc->VirtualSlot2(Object, 0, 0);
    }
}
