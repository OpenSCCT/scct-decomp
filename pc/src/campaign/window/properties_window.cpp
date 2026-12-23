// properties_window.cpp -- functions at file offsets 0x14960 to 0x15d80.

#include "../lib/win32/user32.h"
#include "../core/allocator_global.h"
#include "../launch/launch_globals.h"

// Method at VA 0x10914960: passes the member at 0x08 to virtual slot 7 (vtable offset 0x1c) of the
// archive its argument refers to, then passes the archive to virtual slot 7 of the object its own
// virtual slot 57 (offset 0xe4) returns. The class, member and method names are invented; the
// offsets and the slots are the binary's.

class UnkType_10914960_08
{
public:
    int unk_00;
};

class UnkType_10914960_Archive
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7(UnkType_10914960_08& Value);
};

class UnkType_10914960_Object
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7(UnkType_10914960_Archive& Archive);
};

class UnkType_10914960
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
    virtual UnkType_10914960_Object* VirtualSlot57();

    void Unk_10914960(UnkType_10914960_Archive& Archive);

private:
    int unk_04;
    UnkType_10914960_08 unk_08;
};

// UnkType_10914960::Unk_10914960
void UnkType_10914960::Unk_10914960(UnkType_10914960_Archive& Archive)
{
    Archive.VirtualSlot7(unk_08);
    VirtualSlot57()->VirtualSlot7(Archive);
}

// Method at VA 0x10914990: when IsWindow accepts the window handle at 0x44 and the method at VA
// 0x10d09f20 of the member at 0x40 returns nonzero, passes the 8-byte value the method at VA
// 0x10914a00 returns to the method at VA 0x10d09f90 of that member and, when that returns a
// positive value, returns what virtual slot 8 (vtable offset 0x20) of the object its own virtual
// slot 63 (offset 0xfc) returns for it returns; otherwise returns 0. The class, member and method
// names are invented; the offsets and the addresses are the binary's.

class UnkType_10914a00_014990
{
public:
    UnkType_10914a00_014990();

private:
    int unk_00;
    int unk_04;
};

class UnkType_10d09f20_014990
{
public:
    int Unk_10d09f20();
    int Unk_10d09f90(UnkType_10914a00_014990 Value);
};

class UnkType_10914990_Object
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
    virtual int VirtualSlot8();
};

class UnkType_10914990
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
    virtual UnkType_10914990_Object* VirtualSlot63(int Index);

    int Unk_10914990();
    UnkType_10914a00_014990 Unk_10914a00();

private:
    unsigned char unk_04[0x3c];
    UnkType_10d09f20_014990 unk_40;
    unsigned char unk_41[0x03];
    HWND unk_44;
};

// UnkType_10914990::Unk_10914990
int UnkType_10914990::Unk_10914990()
{
    if ( IsWindow(unk_44) && unk_40.Unk_10d09f20() )
    {
        UnkType_10914a00_014990 Value = Unk_10914a00();
        int Index = unk_40.Unk_10d09f90(Value);
        if ( Index > 0 )
        {
            return VirtualSlot63(Index)->VirtualSlot8();
        }
    }
    return 0;
}

// Method at VA 0x10914a90 taking three values it does not read: when the window at 0x44 is set,
// passes 0 to virtual slot 60 (vtable offset 0xf0), invalidates the whole window with
// InvalidateRect without erasing, calls virtual slot 59 (offset 0xec) and passes 1 to virtual slot
// 60. The class, member and method names are invented; the offset and the slots are the binary's.

class UnkType_10914a90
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
    virtual void VirtualSlot60(int Value);

    void Unk_10914a90(int, int, int);

private:
    unsigned char unk_04[0x44 - 0x04];
    HWND unk_44;
};

// UnkType_10914a90::Unk_10914a90
void UnkType_10914a90::Unk_10914a90(int, int, int)
{
    if ( unk_44 )
    {
        VirtualSlot60(0);
        InvalidateRect(unk_44, 0, 0);
        VirtualSlot59();
        VirtualSlot60(1);
    }
}

// Method at VA 0x10914d60: calls virtual slot 12 (vtable offset 0x30) with 0 on the object at 0xc8
// and clears the pointer; when its argument is set and the method at VA 0x10d09f20 of the member at
// 0x40 returns a positive count, stores at 0xc8 what virtual slot 63 (vtable offset 0xfc) returns
// for the result of that member's method at VA 0x10d09d00; finally calls virtual slot 11 (vtable
// offset 0x2c) of the object at 0xc8, if any. The class, member and method names are invented; the
// offsets, the slots and the addresses are the binary's.

class UnkType_10914d60_c8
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
    virtual void VirtualSlot12(int Value);
};

class UnkType_10914d60_40
{
public:
    int Unk_10d09f20();
    int Unk_10d09d00();
};

class UnkType_10914d60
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
    virtual UnkType_10914d60_c8* VirtualSlot63(int Value);

    void Unk_10914d60(int Flag);

private:
    unsigned char unk_04[0x3c];
    UnkType_10914d60_40 unk_40;
    unsigned char unk_41[0xc8 - 0x41];
    UnkType_10914d60_c8* unk_c8;
};

// UnkType_10914d60::Unk_10914d60
void UnkType_10914d60::Unk_10914d60(int Flag)
{
    if ( unk_c8 )
    {
        unk_c8->VirtualSlot12(0);
    }
    unk_c8 = 0;
    if ( Flag && unk_40.Unk_10d09f20() > 0 )
    {
        unk_c8 = VirtualSlot63(unk_40.Unk_10d09d00());
    }
    if ( unk_c8 )
    {
        unk_c8->VirtualSlot11();
    }
}

// Method at VA 0x10915d80: calls the method at VA 0x1090ec40, then appends this object to the
// pointer array the global at VA 0x11317078 holds, growing its capacity to the new count plus three
// eighths plus 2 and reallocating its data through virtual slot 1 of the allocator the global at VA
// 0x111c88a0 points to, tagged "FArray", when the count passes it. The class and method names are
// invented; the constants and the addresses are the binary's.

class UnkType_10915d80
{
public:
    void Unk_10915d80();
    void Unk_1090ec40();
};

// UnkType_10915d80::Unk_10915d80
void UnkType_10915d80::Unk_10915d80()
{
    Unk_1090ec40();
    int Index = GUnk_11317078.unk_04++;
    if ( GUnk_11317078.unk_04 > GUnk_11317078.unk_08 )
    {
        GUnk_11317078.unk_08 = GUnk_11317078.unk_04 + 3 * GUnk_11317078.unk_04 / 8 + 2;
        GUnk_11317078.unk_00 = static_cast<void**>(GUnk_111c88a0->Realloc(
            GUnk_11317078.unk_00, GUnk_11317078.unk_08 * sizeof(void*), L"FArray"));
    }
    GUnk_11317078.unk_00[Index] = this;
}
