// joystick_manager.cpp -- functions at file offsets 0x3c7280 to 0x3c8300.

#include "../core/allocator_global.h"

// File offset 0x3c7280, VA 0x10cc7280: it fills a six-word block (0x18, 0x10, Object's word at
// 0x18, 2, -32768, 32767) and passes 4 and its address to stdcall virtual slot 6 of Device,
// returning 1 when the result is not negative. It never reads its this pointer. The class, method,
// structure, member and parameter names are invented; the offsets, the constants, the slot and the
// bytes are the binary's.

struct UnkType_10cc7280_Range
{
    int unk_0;
    int unk_4;
    int unk_8;
    int unk_c;
    int unk_10;
    int unk_14;
};

class UnkType_10cc7280_Object
{
public:
    unsigned char unk_0[0x18];
    int unk_18;
};

class UnkType_10cc7280_Device
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual long __stdcall VirtualSlot6(int Property, UnkType_10cc7280_Range* Range);
};

class UnkType_10cc7280
{
public:
    int Unk_10cc7280(UnkType_10cc7280_Object* Object, UnkType_10cc7280_Device* Device) const;
};

// UnkType_10cc7280::Unk_10cc7280
int UnkType_10cc7280::Unk_10cc7280(UnkType_10cc7280_Object* Object,
                                   UnkType_10cc7280_Device* Device) const
{
    UnkType_10cc7280_Range Range;

    Range.unk_0 = 0x18;
    Range.unk_4 = 0x10;
    Range.unk_8 = Object->unk_18;
    Range.unk_c = 2;
    Range.unk_10 = -32768;
    Range.unk_14 = 32767;
    return Device->VirtualSlot6(4, &Range) >= 0;
}

// File offset 0x3c8300, VA 0x10cc8300: a destructor: it destroys the members at 0x88, 0x7c, 0x70
// and 0x64 (destructor at 0x1090ba70), the array at 0x58 (removing its elements with the method at
// 0x1090d050 and freeing its data through the allocator at 0x111c88a0) and the member at 0x34. The
// class, method and member names are invented; the offsets and the bytes are the binary's.

class UnkType_1090ba70
{
public:
    ~UnkType_1090ba70();

private:
    int unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_10cc8300_1090d050
{
public:
    ~UnkType_10cc8300_1090d050()
    {
        Unk_1090d050(0, unk_4);
        if ( unk_0 != 0 )
        {
            GUnk_111c88a0->Free(unk_0);
        }
        unk_0 = 0;
        unk_8 = 0;
        unk_4 = 0;
    }

    void Unk_1090d050(int Index, int Count);

    void* unk_0;
    int unk_4;
    int unk_8;
};

class UnkType_10cc8300
{
public:
    ~UnkType_10cc8300();

    unsigned char unk_0[0x34];
    UnkType_1090ba70 unk_34;
    unsigned char unk_40[0x18];
    UnkType_10cc8300_1090d050 unk_58;
    UnkType_1090ba70 unk_64;
    UnkType_1090ba70 unk_70;
    UnkType_1090ba70 unk_7c;
    UnkType_1090ba70 unk_88;
    unsigned char unk_94[0x8];
};

// UnkType_10cc8300::~UnkType_10cc8300
UnkType_10cc8300::~UnkType_10cc8300()
{
}
