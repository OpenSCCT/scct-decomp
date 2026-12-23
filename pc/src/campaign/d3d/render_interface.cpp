// render_interface.cpp -- functions at file offsets 0x38f600 to 0x39c150.

#include "d3d_globals.h"
#include "../lib/win32/user32.h"

// File offset 0x38f600, VA 0x10c8f600: it returns 1 when the object at 0x1a4 has a word at 0x4d48
// of at least 2, the object at 0x1a8 is missing or has a clear word at 0x19c, and both virtual slot
// 86 and virtual slot 39 of the object at 0x1a4 succeed; otherwise 0. The class, method and member
// names are invented; the offsets, the slots and the bytes are the binary's.

class UnkType_10c8f600_Device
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
    virtual bool VirtualSlot39();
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
    virtual int VirtualSlot86();

    unsigned char unk_4[0x4d44];
    int unk_4d48;
};

class UnkType_10c8f600_Other
{
public:
    unsigned char unk_0[0x19c];
    int unk_19c;
};

class UnkType_10c8f600
{
public:
    int Unk_10c8f600();

    unsigned char unk_0[0x1a4];
    UnkType_10c8f600_Device* unk_1a4;
    UnkType_10c8f600_Other* unk_1a8;
};

// UnkType_10c8f600::Unk_10c8f600
int UnkType_10c8f600::Unk_10c8f600()
{
    if ( unk_1a4->unk_4d48 >= 2 && (unk_1a8 == 0 || unk_1a8->unk_19c == 0)
        && unk_1a4->VirtualSlot86() && unk_1a4->VirtualSlot39() )
    {
        return 1;
    }
    return 0;
}

// File offset 0x3914a0, VA 0x10c914a0: it builds two equal rectangles from the origin at
// (0x11230370, 0x1123036c) and the size (Width, Height), and passes the surface at 0x4b8c of the
// object at 0x1a4 with one, the surface at 0x4b98 with the other, and 0 to virtual slot 34 of that
// object's member at 0x4d3c. The class, method, member, slot, local and parameter names are
// invented; the offsets and the bytes are the binary's.

class UnkType_10c914a0_Device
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
    virtual long __stdcall VirtualSlot34(void* Source, const RECT* SourceRect, void* Dest,
        const RECT* DestRect, int Filter);
};

class UnkType_10c914a0_Owner
{
public:
    unsigned char unk_0[0x4b8c];
    void* unk_4b8c;
    unsigned char unk_4b90[0x8];
    void* unk_4b98;
    unsigned char unk_4b9c[0x1a0];
    UnkType_10c914a0_Device* unk_4d3c;
};

class UnkType_10c914a0
{
public:
    void Unk_10c914a0(int Width, int Height);

    unsigned char unk_0[0x1a4];
    UnkType_10c914a0_Owner* unk_1a4;
};

// UnkType_10c914a0::Unk_10c914a0
void UnkType_10c914a0::Unk_10c914a0(int Width, int Height)
{
    RECT DestRect;
    RECT SourceRect;

    SourceRect.left = GUnk_11230370;
    SourceRect.top = GUnk_1123036c;
    SourceRect.right = GUnk_11230370 + Width;
    SourceRect.bottom = GUnk_1123036c + Height;
    DestRect.left = GUnk_11230370;
    DestRect.top = GUnk_1123036c;
    DestRect.right = GUnk_11230370 + Width;
    DestRect.bottom = GUnk_1123036c + Height;
    unk_1a4->unk_4d3c->VirtualSlot34(unk_1a4->unk_4b8c, &SourceRect, unk_1a4->unk_4b98,
        &DestRect, 0);
}

// File offset 0x391520, VA 0x10c91520: it builds two equal rectangles from the origin at
// (0x11230370, 0x1123036c) and the size (Width, Height), and passes the surface at 0x4b98 of the
// object at 0x1a4 with one, the surface at 0x4b8c with the other, and 0 to virtual slot 34 of that
// object's member at 0x4d3c. The class, method, member, slot, local and parameter names are
// invented; the offsets and the bytes are the binary's.

class UnkType_10c91520_Device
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
    virtual long __stdcall VirtualSlot34(void* Source, const RECT* SourceRect, void* Dest,
        const RECT* DestRect, int Filter);
};

class UnkType_10c91520_Owner
{
public:
    unsigned char unk_0[0x4b8c];
    void* unk_4b8c;
    unsigned char unk_4b90[0x8];
    void* unk_4b98;
    unsigned char unk_4b9c[0x1a0];
    UnkType_10c91520_Device* unk_4d3c;
};

class UnkType_10c91520
{
public:
    void Unk_10c91520(int Width, int Height);

    unsigned char unk_0[0x1a4];
    UnkType_10c91520_Owner* unk_1a4;
};

// UnkType_10c91520::Unk_10c91520
void UnkType_10c91520::Unk_10c91520(int Width, int Height)
{
    RECT DestRect;
    RECT SourceRect;

    SourceRect.left = GUnk_11230370;
    SourceRect.top = GUnk_1123036c;
    SourceRect.right = GUnk_11230370 + Width;
    SourceRect.bottom = GUnk_1123036c + Height;
    DestRect.left = GUnk_11230370;
    DestRect.top = GUnk_1123036c;
    DestRect.right = GUnk_11230370 + Width;
    DestRect.bottom = GUnk_1123036c + Height;
    unk_1a4->unk_4d3c->VirtualSlot34(unk_1a4->unk_4b98, &SourceRect, unk_1a4->unk_4b8c,
        &DestRect, 0);
}

// File offset 0x39c150, VA 0x10c9c150: it passes (First, Second) to virtual slot 75, to the method
// at 0x10c9bcd0 with 2, 2, 0, 0 and 1, and to virtual slot 79; it then passes the words at 0x4bc8
// and 0x4c10 of the object at 0x1a4, with zeros between and after them, to stdcall virtual slot 34
// of that object's device at 0x4d3c. The class, method, member and parameter names are invented;
// the offsets, the constants, the slots and the bytes are the binary's.

class UnkType_10c9c150_Device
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
    virtual long __stdcall VirtualSlot34(int First, int Second, int Third, int Fourth, int Fifth);
};

class UnkType_10c9c150_Owner
{
public:
    unsigned char unk_0[0x4bc8];
    int unk_4bc8;
    unsigned char unk_4bcc[0x44];
    int unk_4c10;
    unsigned char unk_4c14[0x128];
    UnkType_10c9c150_Device* unk_4d3c;
};

class UnkType_10c9c150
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
    virtual void VirtualSlot75(int First, int Second);
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79(int First, int Second);
    void Unk_10c9bcd0(int First, int Second, int Third, int Fourth, int Fifth, int Sixth,
                      int Seventh);
    void Unk_10c9c150(int First, int Second);

    unsigned char unk_4[0x1a0];
    UnkType_10c9c150_Owner* unk_1a4;
};

// UnkType_10c9c150::Unk_10c9c150
void UnkType_10c9c150::Unk_10c9c150(int First, int Second)
{
    VirtualSlot75(First, Second);
    Unk_10c9bcd0(First, Second, 2, 2, 0, 0, 1);
    VirtualSlot79(First, Second);
    unk_1a4->unk_4d3c->VirtualSlot34(unk_1a4->unk_4bc8, 0, unk_1a4->unk_4c10, 0, 0);
}
