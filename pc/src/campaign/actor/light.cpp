// light.cpp -- virtual function 168 of ALight.

#include "../core/allocator_global.h"

// File offset 0x962b0, VA 0x109962b0: it returns the float at offset 0x2dc, or the larger of it and
// the float at offset 0x2e0 when the byte at offset 0x2fc is at least 2. The class, method and
// member names are invented; the offset and the bytes are the binary's.

template<class T> inline T Max(const T A, const T B)
{
    return ( A >= B ) ? A : B;
}

class UnkType_109962b0
{
public:
    unsigned char unk_0[0x2dc];
    float unk_2dc;
    float unk_2e0;
    unsigned char unk_2e4[0x2fc - 0x2e4];
    unsigned char unk_2fc;

    float Unk_109962b0();
};

// UnkType_109962b0::Unk_109962b0
float UnkType_109962b0::Unk_109962b0()
{
    if ( unk_2fc >= 2 )
    {
        return Max(unk_2dc, unk_2e0);
    }
    return unk_2dc;
}

// Virtual destructor at VA 0x10996320 (vtable at VA 0x110c8d30): calls the method at VA 0x10cd7a30,
// then destroys the dynamic array at 0x344 (method at VA 0x10992880), the dynamic array at 0x338
// (method at VA 0x10929170, element size 4); each array is passed 0 and its count, then its data is
// freed through virtual slot 2 of the allocator global at VA 0x111c88a0; it ends in the outermost
// base destructor at VA 0x1092ad20. The class, member and method names are invented; the offsets
// and the addresses are the binary's.

class UnkType_10996320_Array1
{
public:
    ~UnkType_10996320_Array1()
    {
        Unk_10992880(0, unk_04);
        if ( unk_00 )
        {
            GUnk_111c88a0->Free(unk_00);
        }
        unk_00 = 0;
        unk_04 = unk_08 = 0;
    }

    void Unk_10992880(int Index, int Count);

private:
    void* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_10996320_Array2
{
public:
    ~UnkType_10996320_Array2()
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

class UnkType_10996320_Base
{
public:
    virtual ~UnkType_10996320_Base();
    void Unk_10cd7a30();

private:
    unsigned char unk_04[0x338 - 0x04];
};

class UnkType_10996320 : public UnkType_10996320_Base
{
public:
    virtual ~UnkType_10996320();

private:
    UnkType_10996320_Array2 unk_338;
    UnkType_10996320_Array1 unk_344;
};

// UnkType_10996320::~UnkType_10996320
UnkType_10996320::~UnkType_10996320()
{
    Unk_10cd7a30();
}

// Method at VA 0x10a81d40: raises the float at 0x2dc to at least 100; copies it to the float at
// 0x2e0 unless the byte at 0x2fd is 4, when it raises that float to at least 100 instead; stores
// the larger of the two at 0x330, calls the method at VA 0x109957c0 and virtual slot 167 (vtable
// offset 0x29c), and sets flag 1 at 0x314 when any of the four values at 0x304 is set. The class,
// member and method names are invented; the offsets, the slot, the constants and the address are
// the binary's.

class UnkType_10a81d40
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
    virtual void VirtualSlot167();

    void Unk_109957c0();
    void Unk_10a81d40();

private:
    char unk_4[0x2dc - 0x4];
    float unk_2dc;
    float unk_2e0;
    char unk_2e4[0x2fd - 0x2e4];
    unsigned char unk_2fd;
    char unk_2fe[0x304 - 0x2fe];
    int unk_304[4];
    unsigned int unk_314_0 : 1;
    char unk_318[0x330 - 0x318];
    float unk_330;
};

// UnkType_10a81d40::Unk_10a81d40
void UnkType_10a81d40::Unk_10a81d40()
{
    unsigned int i;

    if ( unk_2dc < 100.0f )
    {
        unk_2dc = 100.0f;
    }
    if ( unk_2fd != 4 )
    {
        unk_2e0 = unk_2dc;
    }
    else
    {
        unk_2e0 = unk_2e0 < 100.0f ? 100.0f : unk_2e0;
    }
    unk_330 = unk_2dc > unk_2e0 ? unk_2dc : unk_2e0;
    Unk_109957c0();
    VirtualSlot167();
    unk_314_0 = 0;
    for ( i = 0; i < 4; i++ )
    {
        if ( unk_304[i] )
        {
            unk_314_0 = 1;
            return;
        }
    }
}
