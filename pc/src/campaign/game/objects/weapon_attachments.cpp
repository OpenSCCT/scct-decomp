// weapon_attachments.cpp -- virtual function 184 of AEScopeAttachment.

#include "../../core/allocator_global.h"

// File offset 0x2fb5d0, VA 0x10bfb5d0: when bit 0x1 of the byte at offset 0x444 is set it copies
// the 12-byte value at offset 0x438 through its argument and returns 1; otherwise it returns 0. The
// class, method and member names are invented; the offset and the bytes are the binary's.

struct UnkType_10bfb5d0_Triple
{
    int unk_0;
    int unk_4;
    int unk_8;
};

class UnkType_10bfb5d0
{
public:
    unsigned char unk_0[0x438];
    UnkType_10bfb5d0_Triple unk_438;
    unsigned char unk_444;

    int Unk_10bfb5d0(UnkType_10bfb5d0_Triple& Out);
};

// UnkType_10bfb5d0::Unk_10bfb5d0
int UnkType_10bfb5d0::Unk_10bfb5d0(UnkType_10bfb5d0_Triple& Out)
{
    if ( unk_444 & 1 )
    {
        Out = unk_438;
        return 1;
    }
    return 0;
}

// Destructor at VA 0x10bfd480 of a class with a vtable (VA 0x110f15c0): calls the method at VA
// 0x10cd7a30, then destroys the string at 0x410 (destructor at VA 0x1090ba70), and runs the base
// class destructor at VA 0x10bee4f0. The class, member and method names are invented; the offsets
// and the addresses are the binary's.

class UnkType_10bfd480_Base
{
public:
    virtual ~UnkType_10bfd480_Base();

    void Unk_10cd7a30();

private:
    unsigned char unk_04[0x410 - 0x04];
};

class UnkType_10bfd480_String
{
public:
    ~UnkType_10bfd480_String();

private:
    unsigned short* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_10bfd480 : public UnkType_10bfd480_Base
{
public:
    virtual ~UnkType_10bfd480();

private:
    UnkType_10bfd480_String unk_410;
};

// UnkType_10bfd480::~UnkType_10bfd480
UnkType_10bfd480::~UnkType_10bfd480()
{
    Unk_10cd7a30();
}

// Destructor at VA 0x10bfd5f0 of a class with a vtable (VA 0x110f1e60): calls the method at VA
// 0x10cd7a30 and destroys the dynamic arrays at 0x428 and 0x41c (contents removed through the
// method at VA 0x10936690, element size 4; data freed through virtual slot 2 of the allocator at VA
// 0x111c88a0; three words cleared); then its parent class's inline destructor stores that class's
// vtable (VA 0x110f15c0), calls the same method and destroys the string at 0x410 (destructor at VA
// 0x1090ba70), and the root class destructor at VA 0x10bee4f0 runs. The class, member and method
// names are invented; the offsets and the addresses are the binary's.

class UnkType_10bfd5f0_Root
{
public:
    virtual ~UnkType_10bfd5f0_Root();

    void Unk_10cd7a30();

private:
    unsigned char unk_04[0x410 - 0x04];
};

class UnkType_10bfd5f0_String
{
public:
    ~UnkType_10bfd5f0_String();

private:
    unsigned short* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_10bfd5f0_Parent : public UnkType_10bfd5f0_Root
{
public:
    virtual ~UnkType_10bfd5f0_Parent()
    {
        Unk_10cd7a30();
    }

private:
    UnkType_10bfd5f0_String unk_410;
};

class UnkType_10bfd5f0_Array
{
public:
    ~UnkType_10bfd5f0_Array()
    {
        Unk_10936690(0, unk_04, 4);
        if ( unk_00 )
        {
            GUnk_111c88a0->Free(unk_00);
        }
        unk_00 = 0;
        unk_04 = unk_08 = 0;
    }

    void Unk_10936690(int Index, int Count, int ElementSize);

    void* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_10bfd5f0 : public UnkType_10bfd5f0_Parent
{
public:
    virtual ~UnkType_10bfd5f0();

private:
    UnkType_10bfd5f0_Array unk_41c;
    UnkType_10bfd5f0_Array unk_428;
};

// UnkType_10bfd5f0::~UnkType_10bfd5f0
UnkType_10bfd5f0::~UnkType_10bfd5f0()
{
    Unk_10cd7a30();
}
