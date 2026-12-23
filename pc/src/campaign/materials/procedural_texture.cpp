// procedural_texture.cpp -- virtual function 69 of UProceduralTexture.

#include "../core/allocator_global.h"

// Method at VA 0x10974270: while the byte at 0xa9 is below the byte at 0xa8, increments it and
// calls virtual slot 65 (vtable offset 0x104). The class, member and method names are invented; the
// offsets and the slot are the binary's.

class UnkType_10974270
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

    void Unk_10974270();

private:
    unsigned char unk_04[0xa4];
    unsigned char unk_a8;
    unsigned char unk_a9;
};

// UnkType_10974270::Unk_10974270
void UnkType_10974270::Unk_10974270()
{
    while ( unk_a9 < unk_a8 )
    {
        unk_a9++;
        VirtualSlot65();
    }
}

// Destructor at VA 0x109746a0: frees the data at 0xf4 through virtual slot 2 of the allocator the
// global at VA 0x111c88a0 points to when it is set and clears it, then frees the data at 0xcc the
// same way without the check and clears it, then runs the base destructor at VA 0x10cd8ea0. The
// class, member and method names are invented; the offsets and the addresses are the binary's.

class UnkType_109746a0_Base
{
public:
    ~UnkType_109746a0_Base();

private:
    unsigned char unk_00[0xcc];
};

class UnkType_109746a0 : public UnkType_109746a0_Base
{
public:
    ~UnkType_109746a0();

private:
    void* unk_cc;
    unsigned char unk_d0[0xf4 - 0xd0];
    void* unk_f4;
};

// UnkType_109746a0::~UnkType_109746a0
UnkType_109746a0::~UnkType_109746a0()
{
    if ( unk_f4 )
    {
        GUnk_111c88a0->Free(unk_f4);
    }
    unk_f4 = 0;
    GUnk_111c88a0->Free(unk_cc);
    unk_cc = 0;
}

// Method at VA 0x10975d00: when bit 0 of the value at 0xf8 is set, passes 1, the value at 0xe4, 0,
// 1.0, 0 and 0 to virtual slot 5 (vtable offset 0x14) of the object its argument points to, then
// clears the value at 0x0c of the object at 0xf4. The class, member and method names are invented;
// the offsets, the constants and the slot are the binary's.

class UnkType_10975d00_Target
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5(int Arg0, int Arg1, int Arg2, float Arg3, int Arg4, int Arg5);
};

class UnkType_10975d00_f4
{
public:
    unsigned char unk_00[0x0c];
    int unk_0c;
};

class UnkType_10975d00
{
public:
    void Unk_10975d00(UnkType_10975d00_Target* Target);

private:
    unsigned char unk_00[0xe4];
    int unk_e4;
    unsigned char unk_e8[0xf4 - 0xe8];
    UnkType_10975d00_f4* unk_f4;
    unsigned int unk_f8;
};

// UnkType_10975d00::Unk_10975d00
void UnkType_10975d00::Unk_10975d00(UnkType_10975d00_Target* Target)
{
    if ( unk_f8 & 1 )
    {
        Target->VirtualSlot5(1, unk_e4, 0, 1.0f, 0, 0);
        unk_f4->unk_0c = 0;
    }
}

// Method at VA 0x10976970: passes what its own virtual slot 53 (vtable offset 0xd4) returns to
// virtual slot 111 (offset 0x1bc) of the object its argument points to, calls the method at VA
// 0x10976900 and sets bit 9 of the value at 0x98. The class, member and method names are invented;
// the offset, the constant, the slots and the address are the binary's.

class UnkType_10976970_Target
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
    virtual void VirtualSlot111(int Value);
};

class UnkType_10976970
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
    virtual int VirtualSlot53();

    void Unk_10976970(UnkType_10976970_Target* Target);
    void Unk_10976900();

private:
    unsigned char unk_04[0x98 - 0x04];
    unsigned int unk_98;
};

// UnkType_10976970::Unk_10976970
void UnkType_10976970::Unk_10976970(UnkType_10976970_Target* Target)
{
    Target->VirtualSlot111(VirtualSlot53());
    Unk_10976900();
    unk_98 |= 0x200;
}

// Method at VA 0x109769b0: passes what its own virtual slot 53 (vtable offset 0xd4) returns to
// virtual slot 113 (offset 0x1c4) of the object its argument points to, calls the method at VA
// 0x10976900 and clears bit 9 of the value at 0x98. The class, member and method names are
// invented; the offset, the constant, the slots and the address are the binary's.

class UnkType_109769b0_Target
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
    virtual void VirtualSlot113(int Value);
};

class UnkType_109769b0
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
    virtual int VirtualSlot53();

    void Unk_109769b0(UnkType_109769b0_Target* Target);
    void Unk_10976900();

private:
    unsigned char unk_04[0x98 - 0x04];
    unsigned int unk_98;
};

// UnkType_109769b0::Unk_109769b0
void UnkType_109769b0::Unk_109769b0(UnkType_109769b0_Target* Target)
{
    Target->VirtualSlot113(VirtualSlot53());
    Unk_10976900();
    unk_98 &= ~0x200;
}

// Constructor at VA 0x1097c0d0 of a class whose vtable is at VA 0x110c1270: runs the base
// constructor at VA 0x1097b210, sets the byte at 0x48 to 5, copies the width at 0xe8 to 0x54 and
// 0x5c and the height at 0xec to 0x58 and 0x60, stores at 0x50 and 0x51 the power of two each of
// them is (12 when it is none below 12), then stores at 0xf4 a new 0x20-byte object (allocated
// through slot 0 of the allocator the global at VA 0x111c88a0 points to, tagged "FAuxRenderTarget")
// built by the constructor at VA 0x10aa5ff0 from the values at 0x54, 0x58 and 0x48, or 0 when the
// allocation fails. The class, member and function names are invented; the offsets, the sizes, the
// constants, the tag and the addresses are the binary's.

inline void* operator new(unsigned int Size, const unsigned short* Tag)
{
    return GUnk_111c88a0->Malloc(Size, Tag);
}

class UnkType_10aa5ff0_07c0d0
{
public:
    UnkType_10aa5ff0_07c0d0(int Width, int Height, int Format);

private:
    unsigned char unk_00[0x20];
};

class UnkType_1097c0d0_Base
{
public:
    UnkType_1097c0d0_Base();
    virtual ~UnkType_1097c0d0_Base();

protected:
    unsigned char unk_04[0x48 - 0x04];
    unsigned char unk_48;
    unsigned char unk_49[0x50 - 0x49];
    unsigned char unk_50;
    unsigned char unk_51;
    unsigned char unk_52[0x54 - 0x52];
    int unk_54;
    int unk_58;
    int unk_5c;
    int unk_60;
    unsigned char unk_64[0xe8 - 0x64];
};

inline int Unk_07c0d0_Bits(int Size)
{
    int Power = 1;
    for ( int i = 0; i < 12; i++, Power += Power )
    {
        if ( Size == Power )
        {
            return i;
        }
    }
    return 12;
}

class UnkType_1097c0d0 : public UnkType_1097c0d0_Base
{
public:
    UnkType_1097c0d0();
    virtual ~UnkType_1097c0d0();

private:
    int unk_e8;
    int unk_ec;
    int unk_f0;
    UnkType_10aa5ff0_07c0d0* unk_f4;
};

// UnkType_1097c0d0::UnkType_1097c0d0
UnkType_1097c0d0::UnkType_1097c0d0()
{
    unk_48 = 5;
    unk_54 = unk_e8;
    unk_5c = unk_e8;
    unk_58 = unk_ec;
    unk_60 = unk_ec;
    unk_50 = Unk_07c0d0_Bits(unk_e8);
    unk_51 = Unk_07c0d0_Bits(unk_ec);
    unk_f4 = new(L"FAuxRenderTarget") UnkType_10aa5ff0_07c0d0(unk_54, unk_58, unk_48);
}
