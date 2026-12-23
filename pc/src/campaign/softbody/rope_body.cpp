// rope_body.cpp -- functions at file offsets 0x37d2b0 to 0x37d670.

#include "../core/allocator_global.h"

// File offset 0x37d2b0, VA 0x10c7d2b0: a destructor: it installs the vtable at 0x1110fd00, calls
// the method at 0x10cd7a30, destroys the arrays at 0x24c (removing its 2-byte elements with the
// method at 0x10907710) and 0x228 (removing its 0x1c-byte elements with the method at 0x10a54a40),
// freeing their data through the allocator at 0x111c88a0, and ends in the base destructor at
// 0x10a53b70. The class, method and member names are invented; the offsets and the bytes are the
// binary's.

class UnkType_10c7d2b0_Base
{
public:
    virtual ~UnkType_10c7d2b0_Base();

    unsigned char unk_4[0x224];
};

class UnkType_10a54a40
{
public:
    ~UnkType_10a54a40()
    {
        Unk_10a54a40(0, unk_4, 0x1c);
        if ( unk_0 != 0 )
        {
            GUnk_111c88a0->Free(unk_0);
        }
        unk_0 = 0;
        unk_8 = 0;
        unk_4 = 0;
    }

    void Unk_10a54a40(int Index, int Count, int Size);

    void* unk_0;
    int unk_4;
    int unk_8;
};

class UnkType_10907710
{
public:
    // UnkType_10907710::~UnkType_10907710
    ~UnkType_10907710()
    {
        Unk_10907710(0, unk_4, 2);
        if ( unk_0 )
        {
            GUnk_111c88a0->Free(unk_0);
        }
        unk_0 = 0;
        unk_4 = unk_8 = 0;
    }

    // UnkType_10907710::Empty
    void Empty(int Slack = 0)
    {
        unk_4 = 0;
        unk_8 = Slack;
        unk_0 = (unsigned short*)GUnk_111c88a0->Realloc(unk_0, unk_8 * 2, L"FArray::_WORD");
    }

    void Unk_10907710(int Index, int Count, int ElementSize);

private:
    unsigned short* unk_0;
    int unk_4;
    int unk_8;
};

class UnkType_10c7d2b0 : public UnkType_10c7d2b0_Base
{
public:
    virtual ~UnkType_10c7d2b0();
    void Unk_10cd7a30();

    UnkType_10a54a40 unk_228;
    unsigned char unk_234[0x18];
    UnkType_10907710 unk_24c;
};

// UnkType_10c7d2b0::~UnkType_10c7d2b0
UnkType_10c7d2b0::~UnkType_10c7d2b0()
{
    Unk_10cd7a30();
}

// File offset 0x37d670, VA 0x10c7d670: it passes Ar to the method at 0x10c7d160; when the word at
// 0x54 is above 15 it passes the word at 0x268 to virtual slot 6 of Ar and writes the four-byte
// words at 0x26c and 0x270 through virtual slot 1 of the archive that returns. It then copies the
// word at 0x370 of the object at 0x58 to 0x264. The class, method, member and parameter names are
// invented; the offsets, the slots and the bytes are the binary's.

class UnkType_10c7d670_Archive
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1(void* Data, int Size);
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual UnkType_10c7d670_Archive& VirtualSlot6(int& Value);
};

class UnkType_10c7d670_Owner
{
public:
    unsigned char unk_0[0x370];
    int unk_370;
};

class UnkType_10c7d670
{
public:
    void Unk_10c7d160(UnkType_10c7d670_Archive& Ar);
    void Unk_10c7d670(UnkType_10c7d670_Archive& Ar);

    unsigned char unk_0[0x54];
    int unk_54;
    UnkType_10c7d670_Owner* unk_58;
    unsigned char unk_5c[0x208];
    int unk_264;
    int unk_268;
    int unk_26c;
    int unk_270;
};

// UnkType_10c7d670::Unk_10c7d670
void UnkType_10c7d670::Unk_10c7d670(UnkType_10c7d670_Archive& Ar)
{
    Unk_10c7d160(Ar);
    if ( unk_54 > 15 )
    {
        UnkType_10c7d670_Archive& Inner = Ar.VirtualSlot6(unk_268);

        Inner.VirtualSlot1(&unk_26c, 4);
        Inner.VirtualSlot1(&unk_270, 4);
    }
    unk_264 = unk_58->unk_370;
}
