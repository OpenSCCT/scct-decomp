// base_door.cpp -- virtual function 192 of AEBaseDoor.

#include "../../core/allocator_global.h"

// Method at VA 0x10bef7f0 taking one argument: passes it to the method at VA 0x10bf1670 of each of
// the objects at 0x404 and 0x408 that is set, then does the same for the objects at 0x404 and 0x408
// of the object at 0x40c when that is set. The class, member and method names are invented; the
// offsets and the address are the binary's.

class UnkType_10bef7f0_Item
{
public:
    void Unk_10bf1670(int Value);
};

class UnkType_10bef7f0
{
public:
    void Unk_10bef7f0(int Value);

private:
    unsigned char unk_00[0x404];
    UnkType_10bef7f0_Item* unk_404;
    UnkType_10bef7f0_Item* unk_408;
    UnkType_10bef7f0* unk_40c;
};

// UnkType_10bef7f0::Unk_10bef7f0
void UnkType_10bef7f0::Unk_10bef7f0(int Value)
{
    if ( unk_404 )
    {
        unk_404->Unk_10bf1670(Value);
    }
    if ( unk_408 )
    {
        unk_408->Unk_10bf1670(Value);
    }
    if ( unk_40c )
    {
        if ( unk_40c->unk_404 )
        {
            unk_40c->unk_404->Unk_10bf1670(Value);
        }
        if ( unk_40c->unk_408 )
        {
            unk_40c->unk_408->Unk_10bf1670(Value);
        }
    }
}

// Method at VA 0x10befbf0 taking a name: passes it to the method at VA 0x1098fde0, makes two
// function-local static names on first use (L"FrontOpener" and L"BackOpener", through the name
// constructor at VA 0x10cd4790 with 2), and passes 1 to this object's virtual slot 183 (vtable
// offset 0x2dc) when the argument equals the first, or 0 when it equals the second. The class,
// member and method names are invented; the slot, the strings and the addresses are the binary's.

class UnkType_10befbf0_Name
{
public:
    UnkType_10befbf0_Name(const unsigned short* Text, int FindType);

    int operator==(const UnkType_10befbf0_Name& Other) const
    {
        return unk_00 == Other.unk_00;
    }

private:
    int unk_00;
};

class UnkType_10befbf0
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
    virtual void VirtualSlot168();
    virtual void VirtualSlot169();
    virtual void VirtualSlot170();
    virtual void VirtualSlot171();
    virtual void VirtualSlot172();
    virtual void VirtualSlot173();
    virtual void VirtualSlot174();
    virtual void VirtualSlot175();
    virtual void VirtualSlot176();
    virtual void VirtualSlot177();
    virtual void VirtualSlot178();
    virtual void VirtualSlot179();
    virtual void VirtualSlot180();
    virtual void VirtualSlot181();
    virtual void VirtualSlot182();
    virtual void VirtualSlot183(int Front);

    void Unk_10befbf0(UnkType_10befbf0_Name Name);
    void Unk_1098fde0(UnkType_10befbf0_Name Name);
};

// UnkType_10befbf0::Unk_10befbf0
void UnkType_10befbf0::Unk_10befbf0(UnkType_10befbf0_Name Name)
{
    Unk_1098fde0(Name);
    static UnkType_10befbf0_Name FrontOpener(L"FrontOpener", 2);
    static UnkType_10befbf0_Name BackOpener(L"BackOpener", 2);
    if ( Name == FrontOpener )
    {
        VirtualSlot183(1);
    }
    else if ( Name == BackOpener )
    {
        VirtualSlot183(0);
    }
}

// Method at VA 0x10befe30 taking an object: picks the object's 12 bytes at 0xe8 when bit 5 of its
// word at 0x2c is set, else those at 0x858 of its object at 0x2b4 when bit 6 is set, else returns
// 0; passes them with 0 to the method at VA 0x10befc90, and returns the word at 0x284 of the object
// at 0x404 for a result of 1 or of the object at 0x408 for 2, when that object is set; otherwise 0.
// The class, member and method names are invented; the offsets and the address are the binary's.

class UnkType_10befe30_2b4
{
public:
    unsigned char unk_00[0x858];
    int unk_858[3];
};

class UnkType_10befe30_Other
{
public:
    unsigned char unk_00[0x2c];
    int unk_2c;
    unsigned char unk_30[0xe8 - 0x30];
    int unk_e8[3];
    unsigned char unk_f4[0x2b4 - 0xf4];
    UnkType_10befe30_2b4* unk_2b4;
};

class UnkType_10befe30_Side
{
public:
    unsigned char unk_00[0x284];
    int unk_284;
};

class UnkType_10befe30
{
public:
    int Unk_10befe30(UnkType_10befe30_Other* Other);
    int Unk_10befc90(int* Location, int Flag);

private:
    unsigned char unk_00[0x404];
    UnkType_10befe30_Side* unk_404;
    UnkType_10befe30_Side* unk_408;
};

// UnkType_10befe30::Unk_10befe30
int UnkType_10befe30::Unk_10befe30(UnkType_10befe30_Other* Other)
{
    int Side;
    if ( Other->unk_2c & 0x20 )
    {
        Side = Unk_10befc90(Other->unk_e8, 0);
    }
    else if ( Other->unk_2c & 0x40 )
    {
        Side = Unk_10befc90(Other->unk_2b4->unk_858, 0);
    }
    else
    {
        return 0;
    }
    if ( Side == 1 )
    {
        if ( unk_404 )
        {
            return unk_404->unk_284;
        }
    }
    else if ( Side == 2 )
    {
        if ( unk_408 )
        {
            return unk_408->unk_284;
        }
    }
    return 0;
}

// Method at VA 0x10bf12e0: when the byte at 0x41c is set, calls the method at VA 0x10a7bcb0 with
// the word at 0x440, 8 or 0 (8 when the object at 0x84 is set and bit 5 of its word at 0x2c is set)
// and four zeros, unless bit 1 of the word at 0x44c is set or the byte is already 3; then stores 3
// in the byte and calls the method at VA 0x10bf04d0 with 1. The class, member and method names are
// invented; the offsets and the addresses are the binary's.

class UnkType_10bf12e0_84
{
public:
    unsigned char unk_00[0x2c];
    int unk_2c;
};

class UnkType_10bf12e0
{
public:
    void Unk_10bf12e0();
    void Unk_10a7bcb0(int Value, int Mode, int, int, int, int);
    void Unk_10bf04d0(int Flag);

private:
    unsigned char unk_00[0x84];
    UnkType_10bf12e0_84* unk_84;
    unsigned char unk_88[0x41c - 0x88];
    unsigned char unk_41c;
    unsigned char unk_41d[0x440 - 0x41d];
    int unk_440;
    unsigned char unk_444[0x44c - 0x444];
    int unk_44c;
};

// UnkType_10bf12e0::Unk_10bf12e0
void UnkType_10bf12e0::Unk_10bf12e0()
{
    if ( unk_41c )
    {
        if ( !( unk_44c & 2 ) && unk_41c != 3 )
        {
            if ( unk_84 && ( unk_84->unk_2c & 0x20 ) )
            {
                Unk_10a7bcb0(unk_440, 8, 0, 0, 0, 0);
            }
            else
            {
                Unk_10a7bcb0(unk_440, 0, 0, 0, 0, 0);
            }
        }
        unk_41c = 3;
        Unk_10bf04d0(1);
    }
}

// Destructor at VA 0x10bf1450 of a class with a vtable (VA 0x110ee7b0): calls the method at VA
// 0x10cd7a30, then destroys the dynamic arrays at 0x45c and 0x450 (contents removed through the
// methods at VA 0x10929b20 and VA 0x10929b20, element size 4 and 4; data freed through virtual slot
// 2 of the allocator at VA 0x111c88a0; three words cleared), and runs the base class destructor at
// VA 0x10bee4f0. The class, member and method names are invented; the offsets and the addresses are
// the binary's.

class UnkType_10bf1450_Base
{
public:
    virtual ~UnkType_10bf1450_Base();

    void Unk_10cd7a30();

private:
    unsigned char unk_04[0x3fc - 0x04];
};

class UnkType_10bf1450_450
{
public:
    ~UnkType_10bf1450_450()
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

    void* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_10bf1450_45c
{
public:
    ~UnkType_10bf1450_45c()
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

    void* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_10bf1450 : public UnkType_10bf1450_Base
{
public:
    virtual ~UnkType_10bf1450();

private:
    unsigned char unk_3fc[0x450 - 0x3fc];
    UnkType_10bf1450_450 unk_450;
    UnkType_10bf1450_45c unk_45c;
};

// UnkType_10bf1450::~UnkType_10bf1450
UnkType_10bf1450::~UnkType_10bf1450()
{
    Unk_10cd7a30();
}

// A member function at VA 0x10bf1a20 that appends its argument to the array at 0x408: the array's
// member at VA 0x10bf1920, given 4 and 1, returns the new index, and the argument is stored in the
// array's data at that index. The class, method and member names are invented; the offsets and
// addresses are the binary's.

class UnkType_10bf1920
{
public:
    int Unk_10bf1920(int First, int Second);

    int* unk_00;
};

class UnkType_10bf1a20
{
public:
    void Unk_10bf1a20(int Value);

private:
    unsigned char unk_000[0x408];
    UnkType_10bf1920 unk_408;
};

// UnkType_10bf1a20::Unk_10bf1a20
void UnkType_10bf1a20::Unk_10bf1a20(int Value)
{
    int Index = unk_408.Unk_10bf1920(4, 1);
    unk_408.unk_00[Index] = Value;
}
