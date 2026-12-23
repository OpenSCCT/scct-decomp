// cryo_tank.cpp -- functions at file offsets 0x3459c0 to 0x3472d0.

#include "../../core/allocator_global.h"

// File offset 0x3459c0, VA 0x10c459c0: it calls the method at 0x10995870 with 0, stores Third at
// 0x400, Second at 0x284 and First at 0x3fc, copies bit 0 of Second's word at 0x2f8 into bit 0 of
// the word at 0x428, registers this object in First's slot at 0x448 (or at 0x44c when that one is
// taken), and calls the method at 0x10c45810. The class, method, member and parameter names are
// invented; the offsets and the bytes are the binary's.

class UnkType_10c459c0;

class UnkType_10c459c0_First
{
public:
    unsigned char unk_0[0x448];
    UnkType_10c459c0* unk_448;
    UnkType_10c459c0* unk_44c;
};

class UnkType_10c459c0_Second
{
public:
    unsigned char unk_0[0x2f8];
    unsigned int bUnk_2f8_0 : 1;
};

class UnkType_10c459c0
{
public:
    void Unk_10995870(int Value);
    void Unk_10c45810();
    void Unk_10c459c0(UnkType_10c459c0_First* First, UnkType_10c459c0_Second* Second, int Third);

    unsigned char unk_0[0x284];
    UnkType_10c459c0_Second* unk_284;
    unsigned char unk_288[0x174];
    UnkType_10c459c0_First* unk_3fc;
    int unk_400;
    unsigned char unk_404[0x24];
    unsigned int bUnk_428_0 : 1;
};

// UnkType_10c459c0::Unk_10c459c0
void UnkType_10c459c0::Unk_10c459c0(UnkType_10c459c0_First* First,
                                    UnkType_10c459c0_Second* Second, int Third)
{
    Unk_10995870(0);
    unk_400 = Third;
    unk_284 = Second;
    unk_3fc = First;
    bUnk_428_0 = Second->bUnk_2f8_0;
    if ( First->unk_448 == 0 )
    {
        First->unk_448 = this;
    }
    else
    {
        First->unk_44c = this;
    }
    Unk_10c45810();
}

// File offset 0x346210, VA 0x10c46210: it takes the first byte of the 24-byte entry of its
// argument's array at offset 0x414 selected by the argument's word at offset 0x420, and returns 1
// when it equals either byte of the 4-byte entry of this object's array at offset 0x438 selected by
// the word at offset 0x42c, else 0. The class, method and member names are invented; the offset and
// the bytes are the binary's.

struct UnkType_10c46210_WideEntry
{
    unsigned char unk_0;
    unsigned char unk_1[23];
};

struct UnkType_10c46210_PairEntry
{
    unsigned char unk_0;
    unsigned char unk_1;
    unsigned char unk_2[2];
};

class UnkType_10c46210
{
public:
    unsigned char unk_0[0x414];
    UnkType_10c46210_WideEntry* unk_414;
    unsigned char unk_418[0x420 - 0x418];
    int unk_420;
    unsigned char unk_424[0x42c - 0x424];
    int unk_42c;
    unsigned char unk_430[0x438 - 0x430];
    UnkType_10c46210_PairEntry* unk_438;

    int Unk_10c46210(const UnkType_10c46210* Other);
};

// UnkType_10c46210::Unk_10c46210
int UnkType_10c46210::Unk_10c46210(const UnkType_10c46210* Other)
{
    int Value = Other->unk_414[Other->unk_420].unk_0;
    UnkType_10c46210_PairEntry* Entry = &unk_438[unk_42c];
    if ( Value == Entry->unk_0 || Value == Entry->unk_1 )
    {
        return 1;
    }
    return 0;
}

// File offset 0x346260, VA 0x10c46260: it returns 0 when the byte array at offset 0x444 (count at
// 0x448) contains the word its argument points to, else 1. The class, method and member names are
// invented; the offset and the bytes are the binary's.

class UnkType_10c46260
{
public:
    unsigned char unk_0[0x444];
    unsigned char* unk_444;
    int unk_448;

    int Unk_10c46260(const int& Value);
};

// UnkType_10c46260::Unk_10c46260
int UnkType_10c46260::Unk_10c46260(const int& Value)
{
    for ( int i = 0; i < unk_448; i++ )
    {
        if ( unk_444[i] == Value )
        {
            return 0;
        }
    }
    return 1;
}

// File offset 0x3472d0, VA 0x10c472d0: a destructor: it installs the vtable at 0x111006c0, calls
// the method at 0x10cd7a30, destroys 0x450 (removing its 1-byte elements with the method at
// 0x10966210) and 0x444 (removing its 1-byte elements with the method at 0x10966210) and 0x438
// (removing its 4-byte elements with the method at 0x10c46510) and 0x428 (removing its 4-byte
// elements with the method at 0x10c46510) and 0x410 (removing its 0xc-byte elements with the method
// at 0x10c46480) and 0x400 (removing its 0x18-byte elements with the method at 0x10c463f0), freeing
// their data through the allocator at 0x111c88a0, and ends in the base destructor at 0x10bee4f0.
// The class, method and member names are invented; the offsets and the bytes are the binary's.

class UnkType_10c472d0_Base
{
public:
    virtual ~UnkType_10c472d0_Base();

    unsigned char unk_4[0x3fc];
};

class UnkType_10c463f0
{
public:
    ~UnkType_10c463f0()
    {
        Unk_10c463f0(0, unk_4, 0x18);
        if ( unk_0 != 0 )
        {
            GUnk_111c88a0->Free(unk_0);
        }
        unk_0 = 0;
        unk_8 = 0;
        unk_4 = 0;
    }

    void Unk_10c463f0(int Index, int Count, int Size);

    void* unk_0;
    int unk_4;
    int unk_8;
};

class UnkType_10c46480
{
public:
    ~UnkType_10c46480()
    {
        Unk_10c46480(0, unk_4, 0xc);
        if ( unk_0 != 0 )
        {
            GUnk_111c88a0->Free(unk_0);
        }
        unk_0 = 0;
        unk_8 = 0;
        unk_4 = 0;
    }

    void Unk_10c46480(int Index, int Count, int Size);

    void* unk_0;
    int unk_4;
    int unk_8;
};

class UnkType_10c46510
{
public:
    ~UnkType_10c46510()
    {
        Unk_10c46510(0, unk_4, 4);
        if ( unk_0 != 0 )
        {
            GUnk_111c88a0->Free(unk_0);
        }
        unk_0 = 0;
        unk_8 = 0;
        unk_4 = 0;
    }

    void Unk_10c46510(int Index, int Count, int Size);

    void* unk_0;
    int unk_4;
    int unk_8;
};

class UnkType_10966210
{
public:
    ~UnkType_10966210()
    {
        Unk_10966210(0, unk_4, 1);
        if ( unk_0 != 0 )
        {
            GUnk_111c88a0->Free(unk_0);
        }
        unk_0 = 0;
        unk_8 = 0;
        unk_4 = 0;
    }

    void Unk_10966210(int Index, int Count, int Size);

    void* unk_0;
    int unk_4;
    int unk_8;
};

class UnkType_10c472d0 : public UnkType_10c472d0_Base
{
public:
    virtual ~UnkType_10c472d0();
    void Unk_10cd7a30();

    UnkType_10c463f0 unk_400;
    unsigned char unk_40c[0x4];
    UnkType_10c46480 unk_410;
    unsigned char unk_41c[0xc];
    UnkType_10c46510 unk_428;
    unsigned char unk_434[0x4];
    UnkType_10c46510 unk_438;
    UnkType_10966210 unk_444;
    UnkType_10966210 unk_450;
};

// UnkType_10c472d0::~UnkType_10c472d0
UnkType_10c472d0::~UnkType_10c472d0()
{
    Unk_10cd7a30();
}
