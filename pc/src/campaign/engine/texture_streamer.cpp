// texture_streamer.cpp -- functions at file offsets 0x12f4a0 to 0x1b0c50.

#include "../core/allocator_global.h"
#include "engine_globals.h"

// File offset 0x12f4a0, VA 0x10a2f4a0: a constructor taking one argument: it runs the object base
// constructor at VA 0x10cd7930, installs its virtual table, clears its arrays at offsets 0x28 to
// 0x58, 0x8c and 0x98 and the blocks at offsets 0x7c and 0xa4, constructs the member at offset 0xcc
// (constructor at VA 0x10adea00), clears the array at offset 0x178 and passes the argument to its
// method at VA 0x10aacaa0. Its class is the one destroyed by the destructor at VA 0x10a2f590. The
// class and member names are invented; the offset and the bytes are the binary's.

class UnkType_10a2f4a0_Object
{
public:
    UnkType_10a2f4a0_Object();
    virtual ~UnkType_10a2f4a0_Object();

    unsigned char unk_4[0x28 - 0x4];
};

class UnkType_10a2f4a0_Array
{
public:
    void* Data;
    int ArrayNum;
    int ArrayMax;

    UnkType_10a2f4a0_Array()
        : Data(0), ArrayNum(0), ArrayMax(0)
    {
    }
};

class UnkType_10a2f4a0_Block
{
public:
    int unk_0;
    int unk_4;
    int unk_8;
    int unk_c;

    UnkType_10a2f4a0_Block()
        : unk_0(0), unk_4(0), unk_8(0), unk_c(0)
    {
    }
};

class UnkType_10a2f4a0_Member
{
public:
    int unk_0;

    UnkType_10a2f4a0_Member();
};

class UnkType_10a2f4a0 : public UnkType_10a2f4a0_Object
{
public:
    UnkType_10a2f4a0_Array unk_28;
    UnkType_10a2f4a0_Array unk_34;
    UnkType_10a2f4a0_Array unk_40;
    UnkType_10a2f4a0_Array unk_4c;
    UnkType_10a2f4a0_Array unk_58;
    unsigned char unk_64[0x7c - 0x64];
    UnkType_10a2f4a0_Block unk_7c;
    UnkType_10a2f4a0_Array unk_8c;
    UnkType_10a2f4a0_Array unk_98;
    UnkType_10a2f4a0_Block unk_a4;
    unsigned char unk_b4[0xcc - 0xb4];
    UnkType_10a2f4a0_Member unk_cc;
    unsigned char unk_d0[0x178 - 0xd0];
    UnkType_10a2f4a0_Array unk_178;

    UnkType_10a2f4a0(void* Arg);
    virtual ~UnkType_10a2f4a0();

    void Unk_10aacaa0(void* Arg);
};

// UnkType_10a2f4a0::UnkType_10a2f4a0
UnkType_10a2f4a0::UnkType_10a2f4a0(void* Arg)
{
    Unk_10aacaa0(Arg);
}

// File offset 0x12f590, VA 0x10a2f590: a destructor: it installs its class's virtual table, calls
// the base's method at VA 0x10cd7a30, destroys the array at offset 0x178 (its method at VA
// 0x10a2f080 removes every element), the member at offset 0xcc (destructor at VA 0x10ade980), the
// array at offset 0x98 (its method at VA 0x10929170 removes every element), the array at offset
// 0x8c (its method at VA 0x10929170 removes every element), the array at offset 0x58 (its method at
// VA 0x1090d050 removes every element), the array at offset 0x4c (its method at VA 0x10a2eff0
// removes every element), the array at offset 0x40 (its method at VA 0x10977690 removes every
// element), the array at offset 0x34 (its method at VA 0x10977690 removes every element), the array
// at offset 0x28 (its method at VA 0x10977690 removes every element), freeing each block through
// the allocator at VA 0x111c88a0, and the base destructor at VA 0x10cdc460 runs last. The class and
// member names are invented; the offset and the bytes are the binary's.

class UnkType_10a2f590_Object
{
public:
    virtual ~UnkType_10a2f590_Object();

    void Unk_10cd7a30();

    unsigned char unk_4[0x28 - 0x4];
};

class UnkType_10a2f590_ArrayA
{
public:
    void* Data;
    int ArrayNum;
    int ArrayMax;

    void Unk_1090d050(int Index, int Count);

    ~UnkType_10a2f590_ArrayA()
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

class UnkType_10a2f590_ArrayB
{
public:
    void* Data;
    int ArrayNum;
    int ArrayMax;

    void Unk_10929170(int Index, int Count, int ElementSize);

    ~UnkType_10a2f590_ArrayB()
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

class UnkType_10a2f590_ArrayC
{
public:
    void* Data;
    int ArrayNum;
    int ArrayMax;

    void Unk_10977690(int Index, int Count, int ElementSize);

    ~UnkType_10a2f590_ArrayC()
    {
        Unk_10977690(0, ArrayNum, 4);
        if ( Data )
        {
            GUnk_111c88a0->Free(Data);
        }
        Data = 0;
        ArrayNum = ArrayMax = 0;
    }
};

class UnkType_10a2f590_ArrayD
{
public:
    void* Data;
    int ArrayNum;
    int ArrayMax;

    void Unk_10a2eff0(int Index, int Count, int ElementSize);

    ~UnkType_10a2f590_ArrayD()
    {
        Unk_10a2eff0(0, ArrayNum, 20);
        if ( Data )
        {
            GUnk_111c88a0->Free(Data);
        }
        Data = 0;
        ArrayNum = ArrayMax = 0;
    }
};

class UnkType_10a2f590_ArrayE
{
public:
    void* Data;
    int ArrayNum;
    int ArrayMax;

    void Unk_10a2f080(int Index, int Count, int ElementSize);

    ~UnkType_10a2f590_ArrayE()
    {
        Unk_10a2f080(0, ArrayNum, 8);
        if ( Data )
        {
            GUnk_111c88a0->Free(Data);
        }
        Data = 0;
        ArrayNum = ArrayMax = 0;
    }
};

class UnkType_10a2f590_Member
{
public:
    int unk_0;

    ~UnkType_10a2f590_Member();
};

class UnkType_10a2f590 : public UnkType_10a2f590_Object
{
public:
    UnkType_10a2f590_ArrayC unk_28;
    UnkType_10a2f590_ArrayC unk_34;
    UnkType_10a2f590_ArrayC unk_40;
    UnkType_10a2f590_ArrayD unk_4c;
    UnkType_10a2f590_ArrayA unk_58;
    unsigned char unk_64[0x8c - 0x64];
    UnkType_10a2f590_ArrayB unk_8c;
    UnkType_10a2f590_ArrayB unk_98;
    unsigned char unk_a4[0xcc - 0xa4];
    UnkType_10a2f590_Member unk_cc;
    unsigned char unk_d0[0x178 - 0xd0];
    UnkType_10a2f590_ArrayE unk_178;

    virtual ~UnkType_10a2f590();
};

// UnkType_10a2f590::~UnkType_10a2f590
UnkType_10a2f590::~UnkType_10a2f590()
{
    Unk_10cd7a30();
}

// Thiscall method at VA 0x10aacaa0. It allocates the one-byte block the global at VA 0x111fa7ec
// points to if there is none yet (slot 0 of the allocator at VA 0x111c88a0, tag
// "UTextureStreamer"), then sets the words at 0x68, 0x74, 0x78 and 0xc4 to 1, 0x6c, 0x70, 0x170 and
// 0x174 to 0, 0xc0 to 4 and 0xc8 to 3, and stores its argument at 0xb8. The class, method and
// member names are invented; the tag is the binary's.

class UnkType_10aacaa0
{
public:
    void Unk_10aacaa0(int Value);

private:
    char unk_000[0x68];
    int unk_068;
    int unk_06c;
    int unk_070;
    int unk_074;
    int unk_078;
    char unk_07c[0xb8 - 0x7c];
    int unk_0b8;
    int unk_0bc;
    int unk_0c0;
    int unk_0c4;
    int unk_0c8;
    char unk_0cc[0x170 - 0xcc];
    int unk_170;
    int unk_174;
};

// UnkType_10aacaa0::Unk_10aacaa0
void UnkType_10aacaa0::Unk_10aacaa0(int Value)
{
    if ( GUnk_111fa7ec == 0 )
    {
        GUnk_111fa7ec = GUnk_111c88a0->Malloc(1, L"UTextureStreamer");
    }
    unk_074 = 1;
    unk_078 = 1;
    unk_068 = 1;
    unk_0c4 = 1;
    unk_06c = 0;
    unk_070 = 0;
    unk_170 = 0;
    unk_174 = 0;
    unk_0b8 = Value;
    unk_0c0 = 4;
    unk_0c8 = 3;
}

// Thiscall method at VA 0x10ab0230. It calls the base class's method at VA 0x10cd8ea0; when the
// object at 0x170 is set it clears the global at VA 0x111fa7f0 if that points to the same object,
// deletes the object (destructor at VA 0x10aaf880, memory freed through slot 2 of the allocator at
// VA 0x111c88a0) and clears the member. It then calls virtual slot 58 with two zeros on every
// object in the pointer array at 0x28. The class, method and member names are invented.

inline void operator delete(void* Original)
{
    GUnk_111c88a0->Free(Original);
}

class UnkType_10ab0230_Item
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
    virtual void VirtualSlot58(int First, int Second);
};

class UnkType_10ab0230_Base
{
public:
    void Unk_10cd8ea0();
};

class UnkType_10ab0230 : public UnkType_10ab0230_Base
{
public:
    void Unk_10ab0230();

private:
    char unk_000[0x28];
    UnkType_10ab0230_Item** unk_028;
    int unk_02c;
    char unk_030[0x170 - 0x30];
    UnkType_1120a9b8* unk_170;
};

// UnkType_10ab0230::Unk_10ab0230
void UnkType_10ab0230::Unk_10ab0230()
{
    UnkType_10ab0230_Base::Unk_10cd8ea0();
    if ( unk_170 )
    {
        if ( GUnk_111fa7f0 == unk_170 )
        {
            GUnk_111fa7f0 = 0;
        }
        delete unk_170;
        unk_170 = 0;
    }
    for ( int i = 0; i < unk_02c; i++ )
    {
        unk_028[i]->VirtualSlot58(0, 0);
    }
}

// Thiscall method at VA 0x10ab0c50. It passes its argument to the base class's method at VA
// 0x10cd9030; then, when the argument's words at 0x18 and 0x1c are both zero, it creates the object
// the global at VA 0x111fa7f4 points to if there is none yet (0x64 bytes from the allocator at VA
// 0x111c88a0, tag "UTextureStreamer", constructor at VA 0x1097b7f0) and calls its slot 2 with the
// argument and two zeros. The class, method and member names are invented; the tag is the binary's.

inline void* operator new(unsigned int Size, const unsigned short* Tag)
{
    return GUnk_111c88a0->Malloc(Size, Tag);
}

struct UnkType_10ab0c50_Object
{
    char unk_00[0x18];
    int unk_18;
    int unk_1c;
};

class UnkType_10ab0c50_Base
{
public:
    void Unk_10cd9030(UnkType_10ab0c50_Object* Object);
};

class UnkType_10ab0c50 : public UnkType_10ab0c50_Base
{
public:
    void Unk_10ab0c50(UnkType_10ab0c50_Object* Object);
};

// UnkType_10ab0c50::Unk_10ab0c50
void UnkType_10ab0c50::Unk_10ab0c50(UnkType_10ab0c50_Object* Object)
{
    UnkType_10ab0c50_Base::Unk_10cd9030(Object);
    if ( Object->unk_18 == 0 && Object->unk_1c == 0 )
    {
        if ( GUnk_111fa7f4 == 0 )
        {
            GUnk_111fa7f4 = new(L"UTextureStreamer") UnkType_111fa7f4;
        }
        GUnk_111fa7f4->VirtualSlot2(Object, 0, 0);
    }
}
