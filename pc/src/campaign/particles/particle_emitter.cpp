// particle_emitter.cpp -- virtual function 9 of UParticleEmitter.

#include "../core/allocator_global.h"

// Method at VA 0x10a1c080: calls virtual slot 25 (vtable offset 0x64) and then the method at VA
// 0x10cd8ea0 on the same object. The class and method names are invented; the slot and the address
// are the binary's.

class UnkType_10a1c080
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

    void Unk_10a1c080();
    void Unk_10cd8ea0();
};

// UnkType_10a1c080::Unk_10a1c080
void UnkType_10a1c080::Unk_10a1c080()
{
    VirtualSlot25();
    Unk_10cd8ea0();
}

// Clears bit 0x02 of the dword at offset 0x2e4 of this and returns 0. The five arguments are not
// read. File offset 0x11c090, VA 0x10a1c090. The class and method names are invented; the offsets
// are the binary's.

class UnkType_10a1c090
{
public:
    int UnkMethod_10a1c090(int, int, int, int, int);

private:
    unsigned char unk_00[0x2e4];    // not read by this function
    unsigned int unk_2e4;           // bit 0x02 is cleared
};

// UnkType_10a1c090::UnkMethod_10a1c090
int UnkType_10a1c090::UnkMethod_10a1c090(int, int, int, int, int)
{
    unk_2e4 &= 0xfffffffd;
    return 0;
}

// File offset 0x11c720, VA 0x10a1c720: when the word at offset 0x2f0 differs from the one at offset
// 0x11c, or bit 0 of the word at offset 0x120 is set, it calls its own virtual slot 25 and then
// slot 24 with the word at offset 0x11c; then, when bit 0 of the word at offset 0x68 is set, it
// calls the method at VA 0x1092d230 on every 16-byte element of the array at offset 0x6c (count at
// 0x70). The class, method and member names are invented; the offset and the bytes are the
// binary's.

class UnkType_10a1c720_Element
{
public:
    unsigned char unk_0[0x10];

    void Unk_1092d230();
};

class UnkType_10a1c720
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
    virtual void VirtualSlot24(int Value);
    virtual void VirtualSlot25();

    unsigned char unk_4[0x68 - 0x4];
    unsigned int unk_68_0 : 1;
    UnkType_10a1c720_Element* unk_6c;
    int unk_70;
    unsigned char unk_74[0x11c - 0x74];
    int unk_11c;
    unsigned int unk_120_0 : 1;
    unsigned char unk_124[0x2f0 - 0x124];
    int unk_2f0;

    void Unk_10a1c720();
};

// UnkType_10a1c720::Unk_10a1c720
void UnkType_10a1c720::Unk_10a1c720()
{
    if ( unk_2f0 != unk_11c || unk_120_0 )
    {
        VirtualSlot25();
        VirtualSlot24(unk_11c);
    }
    if ( unk_68_0 )
    {
        for ( int i = 0; i < unk_70; i++ )
        {
            unk_6c[i].Unk_1092d230();
        }
    }
}

// File offset 0x11f560, VA 0x10a1f560: a destructor: it installs its class's virtual table, calls
// the base's method at VA 0x10cd7a30, destroys the array at offset 0x2ec (its method at VA
// 0x10a1f060 removes every element), the array at offset 0x214 (its method at VA 0x10a1efd0 removes
// every element), the string at offset 0x134 (destructor at VA 0x1090ba70), the array at offset
// 0xb4 (its method at VA 0x10a1ef40 removes every element), the array at offset 0x6c (its method at
// VA 0x109a7030 removes every element), freeing each block through the allocator at VA 0x111c88a0,
// and the base destructor at VA 0x10cdc460 runs last. The class and member names are invented; the
// offset and the bytes are the binary's.

class UnkType_10a1f560_Object
{
public:
    virtual ~UnkType_10a1f560_Object();

    void Unk_10cd7a30();

    unsigned char unk_4[0x28 - 0x4];
};

class UnkType_10a1f560_ArrayA
{
public:
    void* Data;
    int ArrayNum;
    int ArrayMax;

    void Unk_109a7030(int Index, int Count, int ElementSize);

    ~UnkType_10a1f560_ArrayA()
    {
        Unk_109a7030(0, ArrayNum, 16);
        if ( Data )
        {
            GUnk_111c88a0->Free(Data);
        }
        Data = 0;
        ArrayNum = ArrayMax = 0;
    }
};

class UnkType_10a1f560_ArrayB
{
public:
    void* Data;
    int ArrayNum;
    int ArrayMax;

    void Unk_10a1ef40(int Index, int Count, int ElementSize);

    ~UnkType_10a1f560_ArrayB()
    {
        Unk_10a1ef40(0, ArrayNum, 8);
        if ( Data )
        {
            GUnk_111c88a0->Free(Data);
        }
        Data = 0;
        ArrayNum = ArrayMax = 0;
    }
};

class UnkType_10a1f560_ArrayC
{
public:
    void* Data;
    int ArrayNum;
    int ArrayMax;

    void Unk_10a1efd0(int Index, int Count, int ElementSize);

    ~UnkType_10a1f560_ArrayC()
    {
        Unk_10a1efd0(0, ArrayNum, 8);
        if ( Data )
        {
            GUnk_111c88a0->Free(Data);
        }
        Data = 0;
        ArrayNum = ArrayMax = 0;
    }
};

class UnkType_10a1f560_ArrayD
{
public:
    void* Data;
    int ArrayNum;
    int ArrayMax;

    void Unk_10a1f060(int Index, int Count, int ElementSize);

    ~UnkType_10a1f560_ArrayD()
    {
        Unk_10a1f060(0, ArrayNum, 148);
        if ( Data )
        {
            GUnk_111c88a0->Free(Data);
        }
        Data = 0;
        ArrayNum = ArrayMax = 0;
    }
};

class UnkType_10a1f560_String
{
public:
    void* Data;
    int ArrayNum;
    int ArrayMax;

    ~UnkType_10a1f560_String();
};

class UnkType_10a1f560 : public UnkType_10a1f560_Object
{
public:
    unsigned char unk_28[0x6c - 0x28];
    UnkType_10a1f560_ArrayA unk_6c;
    unsigned char unk_78[0xb4 - 0x78];
    UnkType_10a1f560_ArrayB unk_b4;
    unsigned char unk_c0[0x134 - 0xc0];
    UnkType_10a1f560_String unk_134;
    unsigned char unk_140[0x214 - 0x140];
    UnkType_10a1f560_ArrayC unk_214;
    unsigned char unk_220[0x2ec - 0x220];
    UnkType_10a1f560_ArrayD unk_2ec;

    virtual ~UnkType_10a1f560();
};

// UnkType_10a1f560::~UnkType_10a1f560
UnkType_10a1f560::~UnkType_10a1f560()
{
    Unk_10cd7a30();
}
