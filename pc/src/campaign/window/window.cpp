// window.cpp -- functions at file offsets 0xf230 to 0x10ea0.

#include "../launch/launch_globals.h"
#include "../lib/win32/user32.h"

// Method at VA 0x1090f230: when IsWindow accepts the window handle at 0x04, passes its three
// arguments as a message to the window procedure at 0x38 for that window through CallWindowProcW
// when the global at VA 0x112327f8 is set and CallWindowProcA otherwise, and returns the result;
// otherwise returns 1. The class, member and method names are invented; the offsets and the address
// are the binary's.

class UnkType_1090f230
{
public:
    long Unk_1090f230(unsigned int Message, unsigned int WParam, long LParam);

private:
    int unk_00;
    HWND unk_04;
    unsigned char unk_08[0x30];
    WNDPROC unk_38;
};

// UnkType_1090f230::Unk_1090f230
long UnkType_1090f230::Unk_1090f230(unsigned int Message, unsigned int WParam, long LParam)
{
    if ( IsWindow(unk_04) )
    {
        if ( GUnk_112327f8 )
        {
            return CallWindowProcW(unk_38, unk_04, Message, WParam, LParam);
        }
        return CallWindowProcA(unk_38, unk_04, Message, WParam, LParam);
    }
    return 1;
}

// Method at VA 0x10910c90: sends message 0x30 to the window at 0x04 with its argument as the first
// parameter and 0 as the second, through SendMessageW when the global at VA 0x112327f8 is set and
// SendMessageA otherwise. The class, member and method names are invented; the offset, the constant
// and the address are the binary's.

class UnkType_10910c90
{
public:
    void Unk_10910c90(unsigned int Value);

private:
    int unk_00;
    HWND unk_04;
};

// UnkType_10910c90::Unk_10910c90
void UnkType_10910c90::Unk_10910c90(unsigned int Value)
{
    if ( GUnk_112327f8 )
    {
        SendMessageW(unk_04, 0x30, Value, 0);
    }
    else
    {
        SendMessageA(unk_04, 0x30, Value, 0);
    }
}

// Method at VA 0x10910ea0: sends message 0x0b to the window at 0x04 with its argument as the first
// parameter and 0 as the second, through SendMessageW when the global at VA 0x112327f8 is set and
// SendMessageA otherwise. The class, member and method names are invented; the offset, the constant
// and the address are the binary's.

class UnkType_10910ea0
{
public:
    void Unk_10910ea0(unsigned int Value);

private:
    int unk_00;
    HWND unk_04;
};

// UnkType_10910ea0::Unk_10910ea0
void UnkType_10910ea0::Unk_10910ea0(unsigned int Value)
{
    if ( GUnk_112327f8 )
    {
        SendMessageW(unk_04, 0x0b, Value, 0);
    }
    else
    {
        SendMessageA(unk_04, 0x0b, Value, 0);
    }
}
