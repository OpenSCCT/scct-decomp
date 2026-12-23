// windows_client.cpp -- functions at file offsets 0x3c12c0 to 0x3c16a0.

#include "../core/allocator_global.h"
#include "../lib/win32/user32.h"

// File offset 0x3c12c0, VA 0x10cc12c0: a destructor: it installs the vtable at 0x110d6ba0, calls
// the method at 0x10cd7a30, destroys the array at 0x2c (removing its elements with the method at
// 0x10a46380 and freeing its data through the allocator at 0x111c88a0) and ends in the base
// destructor at 0x10cdc460. The class, method and member names are invented; the offsets and the
// bytes are the binary's.

class UnkType_10cc12c0_Base
{
public:
    virtual ~UnkType_10cc12c0_Base();

    unsigned char unk_4[0x28];
};

class UnkType_10a46380
{
public:
    ~UnkType_10a46380()
    {
        Unk_10a46380(0, unk_4, 4);
        if ( unk_0 != 0 )
        {
            GUnk_111c88a0->Free(unk_0);
        }
        unk_0 = 0;
        unk_8 = 0;
        unk_4 = 0;
    }

    void Unk_10a46380(int Index, int Count, int Size);

    void* unk_0;
    int unk_4;
    int unk_8;
};

class UnkType_10cc12c0 : public UnkType_10cc12c0_Base
{
public:
    virtual ~UnkType_10cc12c0();
    void Unk_10cd7a30();

    UnkType_10a46380 unk_2c;
};

// UnkType_10cc12c0::~UnkType_10cc12c0
UnkType_10cc12c0::~UnkType_10cc12c0()
{
    Unk_10cd7a30();
}

// File offset 0x3c16a0, VA 0x10cc16a0: it takes the window at 0x4 of the object at 0x1f0 and,
// through SetWindowPos, puts it topmost when its menu's item 0x8031 is checked and not topmost
// otherwise, without moving, sizing or activating it. The class, method and member names are
// invented; the imports and their constants are named by the Win32 headers, and the offsets and the
// bytes are the binary's.

class UnkType_10cc16a0_Window
{
public:
    int unk_0;
    HWND unk_4;
};

class UnkType_10cc16a0
{
public:
    void Unk_10cc16a0();

    unsigned char unk_0[0x1f0];
    UnkType_10cc16a0_Window* unk_1f0;
};

// UnkType_10cc16a0::Unk_10cc16a0
void UnkType_10cc16a0::Unk_10cc16a0()
{
    HWND InsertAfter = HWND_NOTOPMOST;

    if ( GetMenu(unk_1f0->unk_4) != 0
        && (GetMenuState(GetMenu(unk_1f0->unk_4), 0x8031, MF_BYCOMMAND) & MF_CHECKED) )
    {
        InsertAfter = HWND_TOPMOST;
    }
    SetWindowPos(unk_1f0->unk_4, InsertAfter, 0, 0, 0, 0,
        SWP_NOSIZE | SWP_NOMOVE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
}
