// soft_body_actor.cpp -- virtual function 45 of AESoftBodyActor.

#include "../core/allocator_global.h"

// Method at VA 0x109a65d0: calls virtual slot 166 (vtable offset 0x298) when the pointer at 0x2b4
// is null, then calls the method at VA 0x10995730. The class, member and method names are invented;
// the offsets, the slot and the address are the binary's.

class UnkType_109a65d0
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
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual void VirtualSlot87();
    virtual void VirtualSlot88();
    virtual void VirtualSlot89();
    virtual void VirtualSlot90();
    virtual void VirtualSlot91();
    virtual void VirtualSlot92();
    virtual void VirtualSlot93();
    virtual void VirtualSlot94();
    virtual void VirtualSlot95();
    virtual void VirtualSlot96();
    virtual void VirtualSlot97();
    virtual void VirtualSlot98();
    virtual void VirtualSlot99();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual void VirtualSlot103();
    virtual void VirtualSlot104();
    virtual void VirtualSlot105();
    virtual void VirtualSlot106();
    virtual void VirtualSlot107();
    virtual void VirtualSlot108();
    virtual void VirtualSlot109();
    virtual void VirtualSlot110();
    virtual void VirtualSlot111();
    virtual void VirtualSlot112();
    virtual void VirtualSlot113();
    virtual void VirtualSlot114();
    virtual void VirtualSlot115();
    virtual void VirtualSlot116();
    virtual void VirtualSlot117();
    virtual void VirtualSlot118();
    virtual void VirtualSlot119();
    virtual void VirtualSlot120();
    virtual void VirtualSlot121();
    virtual void VirtualSlot122();
    virtual void VirtualSlot123();
    virtual void VirtualSlot124();
    virtual void VirtualSlot125();
    virtual void VirtualSlot126();
    virtual void VirtualSlot127();
    virtual void VirtualSlot128();
    virtual void VirtualSlot129();
    virtual void VirtualSlot130();
    virtual void VirtualSlot131();
    virtual void VirtualSlot132();
    virtual void VirtualSlot133();
    virtual void VirtualSlot134();
    virtual void VirtualSlot135();
    virtual void VirtualSlot136();
    virtual void VirtualSlot137();
    virtual void VirtualSlot138();
    virtual void VirtualSlot139();
    virtual void VirtualSlot140();
    virtual void VirtualSlot141();
    virtual void VirtualSlot142();
    virtual void VirtualSlot143();
    virtual void VirtualSlot144();
    virtual void VirtualSlot145();
    virtual void VirtualSlot146();
    virtual void VirtualSlot147();
    virtual void VirtualSlot148();
    virtual void VirtualSlot149();
    virtual void VirtualSlot150();
    virtual void VirtualSlot151();
    virtual void VirtualSlot152();
    virtual void VirtualSlot153();
    virtual void VirtualSlot154();
    virtual void VirtualSlot155();
    virtual void VirtualSlot156();
    virtual void VirtualSlot157();
    virtual void VirtualSlot158();
    virtual void VirtualSlot159();
    virtual void VirtualSlot160();
    virtual void VirtualSlot161();
    virtual void VirtualSlot162();
    virtual void VirtualSlot163();
    virtual void VirtualSlot164();
    virtual void VirtualSlot165();
    virtual void VirtualSlot166();

    void Unk_109a65d0();
    void Unk_10995730();

private:
    unsigned char unk_004[0x2b0];
    void* unk_2b4;
};

// UnkType_109a65d0::Unk_109a65d0
void UnkType_109a65d0::Unk_109a65d0()
{
    if ( !unk_2b4 )
    {
        VirtualSlot166();
    }
    Unk_10995730();
}

// File offset 0xa65f0, VA 0x109a65f0: it returns the array at offset 0x344 when its argument is
// nonzero or when one of its four words is nonzero, and 0 otherwise. The class and method names are
// invented; the offset and the bytes are the binary's.

class UnkType_109a65f0
{
public:
    int *UnkFindNonZero(unsigned char Flag);

private:
    unsigned char unk_00[0x344];    // not read by this function
    int unk_344[4];
};

// UnkType_109a65f0::UnkFindNonZero
int *UnkType_109a65f0::UnkFindNonZero(unsigned char Flag)
{
    if ( Flag != 0 )
    {
        return unk_344;
    }
    for ( int i = 0; i < 4; ++i )
    {
        if ( unk_344[i] != 0 )
        {
            return unk_344;
        }
    }
    return 0;
}

// File offset 0xa6a90, VA 0x109a6a90: it returns the word at offset 0x2b4 when that word is
// nonzero. Otherwise it returns the word at offset 0x40 of the object that the pointer at offset
// 0x38 of the object at offset 0x7c designates, or 0 when that pointer is null. Its argument is not
// used. The class and method names are invented; the offset and the bytes are the binary's.

struct UnkType_109a6a90_Target
{
    unsigned char unk_00[0x40];     // not read by this function
    int unk_40;
};

struct UnkType_109a6a90_Mid
{
    unsigned char unk_00[0x38];     // not read by this function
    UnkType_109a6a90_Target *unk_38;
};

class UnkType_109a6a90
{
public:
    int UnkGetValue(int Unused) const;

private:
    unsigned char unk_00[0x7c];     // not read by this function
    UnkType_109a6a90_Mid *unk_7c;
    unsigned char unk_80[0x234];    // not read by this function
    int unk_2b4;
};

// UnkType_109a6a90::UnkGetValue
int UnkType_109a6a90::UnkGetValue(int Unused) const
{
    if ( unk_2b4 != 0 )
    {
        return unk_2b4;
    }
    if ( unk_7c->unk_38 != 0 )
    {
        return unk_7c->unk_38->unk_40;
    }
    return 0;
}

// Virtual destructor at VA 0x109a76d0 (vtable at VA 0x110cc0a8): calls the method at VA 0x10cd7a30,
// then destroys the dynamic array at 0x304 (method at VA 0x109a7150, element size 8), the dynamic
// array at 0x2f8 (method at VA 0x10929260, element size 12), the dynamic array at 0x2ec (method at
// VA 0x109a7030, element size 16), the dynamic array at 0x2e0 (method at VA 0x109a70c0, element
// size 24), the dynamic array at 0x2d4 (method at VA 0x109a7030, element size 16), the dynamic
// array at 0x2c8 (method at VA 0x109a6fa0, element size 16), the dynamic array at 0x2bc (method at
// VA 0x10929a90, element size 4); each array is passed 0 and its count, then its data is freed
// through virtual slot 2 of the allocator global at VA 0x111c88a0; it ends in the outermost base
// destructor at VA 0x1092ad20. The class, member and method names are invented; the offsets and the
// addresses are the binary's.

class UnkType_109a76d0_Array1
{
public:
    ~UnkType_109a76d0_Array1()
    {
        Unk_109a7150(0, unk_04, 8);
        if ( unk_00 )
        {
            GUnk_111c88a0->Free(unk_00);
        }
        unk_00 = 0;
        unk_04 = unk_08 = 0;
    }

    void Unk_109a7150(int Index, int Count, int ElementSize);

private:
    void* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_109a76d0_Array2
{
public:
    ~UnkType_109a76d0_Array2()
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

class UnkType_109a76d0_Array3
{
public:
    ~UnkType_109a76d0_Array3()
    {
        Unk_109a7030(0, unk_04, 16);
        if ( unk_00 )
        {
            GUnk_111c88a0->Free(unk_00);
        }
        unk_00 = 0;
        unk_04 = unk_08 = 0;
    }

    void Unk_109a7030(int Index, int Count, int ElementSize);

private:
    void* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_109a76d0_Array4
{
public:
    ~UnkType_109a76d0_Array4()
    {
        Unk_109a70c0(0, unk_04, 24);
        if ( unk_00 )
        {
            GUnk_111c88a0->Free(unk_00);
        }
        unk_00 = 0;
        unk_04 = unk_08 = 0;
    }

    void Unk_109a70c0(int Index, int Count, int ElementSize);

private:
    void* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_109a76d0_Array5
{
public:
    ~UnkType_109a76d0_Array5()
    {
        Unk_109a6fa0(0, unk_04, 16);
        if ( unk_00 )
        {
            GUnk_111c88a0->Free(unk_00);
        }
        unk_00 = 0;
        unk_04 = unk_08 = 0;
    }

    void Unk_109a6fa0(int Index, int Count, int ElementSize);

private:
    void* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_109a76d0_Array6
{
public:
    ~UnkType_109a76d0_Array6()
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

class UnkType_109a76d0_Base
{
public:
    virtual ~UnkType_109a76d0_Base();
    void Unk_10cd7a30();

private:
    unsigned char unk_04[0x2bc - 0x04];
};

class UnkType_109a76d0 : public UnkType_109a76d0_Base
{
public:
    virtual ~UnkType_109a76d0();

private:
    UnkType_109a76d0_Array6 unk_2bc;
    UnkType_109a76d0_Array5 unk_2c8;
    UnkType_109a76d0_Array3 unk_2d4;
    UnkType_109a76d0_Array4 unk_2e0;
    UnkType_109a76d0_Array3 unk_2ec;
    UnkType_109a76d0_Array2 unk_2f8;
    UnkType_109a76d0_Array1 unk_304;
};

// UnkType_109a76d0::~UnkType_109a76d0
UnkType_109a76d0::~UnkType_109a76d0()
{
    Unk_10cd7a30();
}

// File offset 0xa7ca0, VA 0x109a7ca0: it returns true when the word at offset 0x20 of its argument
// equals one of the first count words of the array at offset 0x2c0, the count being at 0x2c4. The
// class and method names are invented; the offset and the bytes are the binary's.

struct UnkType_109a7ca0_Obj
{
    unsigned char unk_00[0x20];     // not read by this function
    int unk_20;
};

class UnkType_109a7ca0
{
public:
    bool UnkContains(const UnkType_109a7ca0_Obj *Other) const;

private:
    unsigned char unk_00[0x2c0];    // not read by this function
    int *unk_2c0;
    int unk_2c4;
};

// UnkType_109a7ca0::UnkContains
bool UnkType_109a7ca0::UnkContains(const UnkType_109a7ca0_Obj *Other) const
{
    for ( int i = 0; i < unk_2c4; ++i )
    {
        if ( Other->unk_20 == unk_2c0[i] )
        {
            return true;
        }
    }
    return false;
}
