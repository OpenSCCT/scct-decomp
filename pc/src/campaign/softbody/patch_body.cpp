// patch_body.cpp -- functions at file offsets 0x378630 to 0x378740.

#include "../core/allocator_global.h"

// File offset 0x378630, VA 0x10c78630: it serializes this object through Ar: the method at
// 0x10a4b4f0 first; then, unless Ar's words at 0x1c or 0x18 are set, the member at 0x220 with the
// function at 0x10a56210, the word at 0x22c through the returned archive's virtual slot 1 and the
// member at 0x230 with the function at 0x10aa73c0. The class, method, member and parameter names
// are invented; the offsets, the slot and the bytes are the binary's.

class UnkType_10c78630_Archive
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1(void* Data, int Size);

    unsigned char unk_4[0x14];
    int unk_18;
    int unk_1c;
};

struct UnkType_10c78630_First
{
    unsigned char unk_0[0xc];
};

struct UnkType_10c78630_Second
{
    unsigned char unk_0[0x4];
};

UnkType_10c78630_Archive& Unk_10a56210(UnkType_10c78630_Archive& Ar,
                                       UnkType_10c78630_First& Value);

UnkType_10c78630_Archive& Unk_10aa73c0(UnkType_10c78630_Archive& Ar,
                                       UnkType_10c78630_Second& Value);

class UnkType_10c78630
{
public:
    void Unk_10a4b4f0(UnkType_10c78630_Archive& Ar);
    void Unk_10c78630(UnkType_10c78630_Archive& Ar);

    unsigned char unk_0[0x220];
    UnkType_10c78630_First unk_220;
    int unk_22c;
    UnkType_10c78630_Second unk_230;
};

// UnkType_10c78630::Unk_10c78630
void UnkType_10c78630::Unk_10c78630(UnkType_10c78630_Archive& Ar)
{
    Unk_10a4b4f0(Ar);
    if ( Ar.unk_1c == 0 && Ar.unk_18 == 0 )
    {
        UnkType_10c78630_Archive& Out = Unk_10a56210(Ar, unk_220);

        Out.VirtualSlot1(&unk_22c, 4);
        Unk_10aa73c0(Out, unk_230);
    }
}

// File offset 0x378740, VA 0x10c78740: a destructor: it installs the vtable at 0x1110fab8, calls
// the method at 0x10cd7a30, destroys the arrays at 0x244 (removing its 2-byte elements with the
// method at 0x10907710) and 0x220 (removing its 0x1c-byte elements with the method at 0x10a54a40),
// freeing their data through the allocator at 0x111c88a0, and ends in the base destructor at
// 0x10a53b70. The class, method and member names are invented; the offsets and the bytes are the
// binary's.

class UnkType_10c78740_Base
{
public:
    virtual ~UnkType_10c78740_Base();

    unsigned char unk_4[0x21c];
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

class UnkType_10c78740 : public UnkType_10c78740_Base
{
public:
    virtual ~UnkType_10c78740();
    void Unk_10cd7a30();

    UnkType_10a54a40 unk_220;
    unsigned char unk_22c[0x18];
    UnkType_10907710 unk_244;
};

// UnkType_10c78740::~UnkType_10c78740
UnkType_10c78740::~UnkType_10c78740()
{
    Unk_10cd7a30();
}
