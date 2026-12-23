// windows_viewport.cpp -- functions at file offsets 0x3c1a10 to 0x3c3740.

#include "../lib/win32/user32.h"

// File offset 0x3c1a10, VA 0x10cc1a10: when the window at 0x4 of the object at 0x1f0 is unset or
// still a window (IsWindow), the word at 0x200 is clear and the words at 0x8c, 0x90 and 0x60 are
// set, it copies the word at 0x8c to 0x18c and returns the method at 0x10a45910 with (First,
// Second); otherwise it returns 0. The class, method, member and parameter names are invented; the
// import is named by the retail import table, and the offsets and the bytes are the binary's.

class UnkType_10cc1a10_Window
{
public:
    int unk_0;
    HWND unk_4;
};

class UnkType_10cc1a10
{
public:
    int Unk_10a45910(int First, int Second);
    int Unk_10cc1a10(int First, int Second);

    unsigned char unk_0[0x60];
    int unk_60;
    unsigned char unk_64[0x28];
    int unk_8c;
    int unk_90;
    unsigned char unk_94[0xf8];
    int unk_18c;
    unsigned char unk_190[0x60];
    UnkType_10cc1a10_Window* unk_1f0;
    unsigned char unk_1f4[0xc];
    int unk_200;
};

// UnkType_10cc1a10::Unk_10cc1a10
int UnkType_10cc1a10::Unk_10cc1a10(int First, int Second)
{
    HWND Window = unk_1f0->unk_4;

    if ( Window != 0 && !IsWindow(Window) )
    {
        return 0;
    }
    if ( unk_200 != 0 || unk_8c == 0 || unk_90 == 0 || unk_60 == 0 )
    {
        return 0;
    }
    unk_18c = unk_8c;
    return Unk_10a45910(First, Second);
}

// File offset 0x3c3740, VA 0x10cc3740: it translates bits 0, 1, 4, 5 and 6 of Flags, and the low
// bits of the three bytes at 0xf8c to 0xf8e of the object at 0x5c, into another flag word. The
// class, method, structure, member and parameter names are invented; the offsets and the bytes are
// the binary's.

struct UnkType_10cc3740_Owner
{
    unsigned char unk_0[0xf8c];
    unsigned char unk_f8c;
    unsigned char unk_f8d;
    unsigned char unk_f8e;
};

class UnkType_10cc3740
{
public:
    int Unk_10cc3740(unsigned char Flags) const;

    unsigned char unk_0[0x5c];
    UnkType_10cc3740_Owner* unk_5c;
};

// UnkType_10cc3740::Unk_10cc3740
int UnkType_10cc3740::Unk_10cc3740(unsigned char Flags) const
{
    int Used = Flags & 0x73;
    int Result = 0;

    if ( Used & 0x01 )
    {
        Result = 0x0001;
    }
    if ( Used & 0x02 )
    {
        Result |= 0x0002;
    }
    if ( Used & 0x10 )
    {
        Result |= 0x0004;
    }
    if ( Used & 0x20 )
    {
        Result |= 0x2000;
    }
    if ( Used & 0x40 )
    {
        Result |= 0x4000;
    }
    if ( unk_5c->unk_f8c & 1 )
    {
        Result |= 0x0100;
    }
    if ( unk_5c->unk_f8d & 1 )
    {
        Result |= 0x0080;
    }
    if ( unk_5c->unk_f8e & 1 )
    {
        Result |= 0x0200;
    }
    return Result;
}
