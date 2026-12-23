// detonator.cpp -- functions at file offsets 0x3480b0 to 0x349550.

#include "../../core/allocator_global.h"

// File offset 0x3480b0, VA 0x10c480b0: it calls the method at 0x10995870 with 0, stores Third at
// 0x42c, Second at 0x284 and First at 0x430, registers this object in First's slot at 0x45c (or at
// 0x460 when the byte at 0x2f8 of Second is set) when that slot is empty, and calls the method at
// 0x10c47ea0. The class, method, member and parameter names are invented; the offsets and the bytes
// are the binary's.

class UnkType_10c480b0;

class UnkType_10c480b0_First
{
public:
    unsigned char unk_0[0x45c];
    UnkType_10c480b0* unk_45c;
    UnkType_10c480b0* unk_460;
};

class UnkType_10c480b0_Second
{
public:
    unsigned char unk_0[0x2f8];
    unsigned char unk_2f8;
};

class UnkType_10c480b0
{
public:
    void Unk_10995870(int Value);
    void Unk_10c47ea0();
    void Unk_10c480b0(UnkType_10c480b0_First* First, UnkType_10c480b0_Second* Second, int Third);

    unsigned char unk_0[0x284];
    UnkType_10c480b0_Second* unk_284;
    unsigned char unk_288[0x1a4];
    int unk_42c;
    UnkType_10c480b0_First* unk_430;
};

// UnkType_10c480b0::Unk_10c480b0
void UnkType_10c480b0::Unk_10c480b0(UnkType_10c480b0_First* First,
                                    UnkType_10c480b0_Second* Second, int Third)
{
    Unk_10995870(0);
    unk_42c = Third;
    unk_284 = Second;
    unk_430 = First;
    if ( !Second->unk_2f8 )
    {
        if ( First->unk_45c == 0 )
        {
            First->unk_45c = this;
        }
    }
    else
    {
        if ( First->unk_460 == 0 )
        {
            First->unk_460 = this;
        }
    }
    Unk_10c47ea0();
}

// File offset 0x348210, VA 0x10c48210: it clears bit field 0 and sets bit field 1 of the word at
// offset 0x44c, clears the word at offset 0x410, and sets bit 0x80 of the flags at offset 0x30 of
// the object reached through offsets 0x474 and 0x470 when both pointers are non-null. The class,
// method and member names are invented; the offset and the bytes are the binary's.

class UnkType_10c48210_Target
{
public:
    unsigned char unk_0[0x30];
    int unk_30;
};

class UnkType_10c48210_Owner
{
public:
    unsigned char unk_0[0x470];
    UnkType_10c48210_Target* unk_470;
};

class UnkType_10c48210
{
public:
    unsigned char unk_0[0x410];
    int unk_410;
    unsigned char unk_414[0x44c - 0x414];
    unsigned int unk_44c_0 : 1;
    unsigned int unk_44c_1 : 1;
    unsigned char unk_450[0x474 - 0x450];
    UnkType_10c48210_Owner* unk_474;

    void Unk_10c48210();
};

// UnkType_10c48210::Unk_10c48210
void UnkType_10c48210::Unk_10c48210()
{
    unk_44c_0 = 0;
    unk_44c_1 = 1;
    unk_410 = 0;
    if ( unk_474 && unk_474->unk_470 )
    {
        unk_474->unk_470->unk_30 |= 0x80;
    }
}

// File offset 0x348250, VA 0x10c48250: it sets bit 0x1 of the flags at offset 0x44c, copies the
// word at offset 0x40c to 0x408 and the one at 0x440 to 0x444, and clears the word at offset 0x410.
// The class, method and member names are invented; the offset and the bytes are the binary's.

class UnkType_10c48250
{
public:
    unsigned char unk_0[0x408];
    int unk_408;
    int unk_40c;
    int unk_410;
    unsigned char unk_414[0x440 - 0x414];
    int unk_440;
    int unk_444;
    unsigned char unk_448[0x44c - 0x448];
    int unk_44c;

    void Unk_10c48250();
};

// UnkType_10c48250::Unk_10c48250
void UnkType_10c48250::Unk_10c48250()
{
    unk_44c |= 1;
    unk_408 = unk_40c;
    unk_444 = unk_440;
    unk_410 = 0;
}

// File offset 0x349280, VA 0x10c49280: it sets bit 0 of Other's word at 0x46c, passes 0 to Other's
// method at 0x10995870, copies the words at 0x284 and 0x45c to Other, passes the first entry of the
// array at 0x47c to Other's method at 0x10a86090, links the two objects through 0x474 and Other's
// 0x478, copies the word at 0x410 of the object at 0x414 when that object's word at 0x45c is set,
// and calls Other's method at 0x10c48ee0. The class, method, member and parameter names are
// invented; the offsets and the bytes are the binary's.

class UnkType_10c49280
{
public:
    void Unk_10995870(int Value);
    void Unk_10a86090(void* Value);
    void Unk_10c48ee0();
    void Unk_10c49280(UnkType_10c49280* Other);

    unsigned char unk_0[0x284];
    int unk_284;
    unsigned char unk_288[0x188];
    int unk_410;
    UnkType_10c49280* unk_414;
    unsigned char unk_418[0x44];
    int unk_45c;
    unsigned char unk_460[0xc];
    int unk_46c;
    unsigned char unk_470[0x4];
    UnkType_10c49280* unk_474;
    UnkType_10c49280* unk_478;
    void** unk_47c;
};

// UnkType_10c49280::Unk_10c49280
void UnkType_10c49280::Unk_10c49280(UnkType_10c49280* Other)
{
    Other->unk_46c |= 1;
    Other->Unk_10995870(0);
    Other->unk_284 = unk_284;
    Other->unk_45c = unk_45c;
    Other->Unk_10a86090(unk_47c[0]);
    unk_474 = Other;
    Other->unk_478 = this;
    if ( unk_414 != 0 && unk_414->unk_45c != 0 )
    {
        unk_410 = unk_414->unk_410;
    }
    Other->Unk_10c48ee0();
}

// File offset 0x349360, VA 0x10c49360: a destructor: it installs the vtable at 0x11100f88, calls
// the method at 0x10cd7a30, destroys the arrays at 0x47c (removing its 4-byte elements with the
// method at 0x109beb60) and 0x430 (removing its 4-byte elements with the method at 0x10bec6b0) and
// 0x424 (removing its 4-byte elements with the method at 0x10bec6b0), freeing their data through
// the allocator at 0x111c88a0, and ends in the base destructor at 0x10bee4f0. The class, method and
// member names are invented; the offsets and the bytes are the binary's.

class UnkType_10c49360_Base
{
public:
    virtual ~UnkType_10c49360_Base();

    unsigned char unk_4[0x420];
};

class UnkType_10bec6b0
{
public:
    ~UnkType_10bec6b0()
    {
        Unk_10bec6b0(0, unk_4, 4);
        if ( unk_0 != 0 )
        {
            GUnk_111c88a0->Free(unk_0);
        }
        unk_0 = 0;
        unk_8 = 0;
        unk_4 = 0;
    }

    void Unk_10bec6b0(int Index, int Count, int Size);

    void* unk_0;
    int unk_4;
    int unk_8;
};

class UnkType_109beb60
{
public:
    ~UnkType_109beb60()
    {
        Unk_109beb60(0, unk_4, 4);
        if ( unk_0 != 0 )
        {
            GUnk_111c88a0->Free(unk_0);
        }
        unk_0 = 0;
        unk_8 = 0;
        unk_4 = 0;
    }

    void Unk_109beb60(int Index, int Count, int Size);

    void* unk_0;
    int unk_4;
    int unk_8;
};

class UnkType_10c49360 : public UnkType_10c49360_Base
{
public:
    virtual ~UnkType_10c49360();
    void Unk_10cd7a30();

    UnkType_10bec6b0 unk_424;
    UnkType_10bec6b0 unk_430;
    unsigned char unk_43c[0x40];
    UnkType_109beb60 unk_47c;
};

// UnkType_10c49360::~UnkType_10c49360
UnkType_10c49360::~UnkType_10c49360()
{
    Unk_10cd7a30();
}

// File offset 0x349550, VA 0x10c49550: it returns 0 when the method at 0x10bee910 fails for (Ar,
// Second); otherwise it passes every set object of the pointer array at 0x47c (count at 0x480)
// whose word at 0x1d0 is set to the method at 0x10993620 of Ar and returns 1. The class, method,
// member, local and parameter names are invented; the offsets and the bytes are the binary's.

class UnkType_10c49550_Object
{
};

class UnkType_10c49550_Item : public UnkType_10c49550_Object
{
public:
    unsigned char unk_0[0x1d0];
    int unk_1d0;
};

class UnkType_10c49550_Archive
{
public:
    void Unk_10993620(UnkType_10c49550_Object* const& Object);
};

class UnkType_10c49550
{
public:
    int Unk_10bee910(UnkType_10c49550_Archive& Ar, int Second);
    int Unk_10c49550(UnkType_10c49550_Archive& Ar, int Second);

    unsigned char unk_0[0x47c];
    UnkType_10c49550_Item** unk_47c;
    int unk_480;
};

// UnkType_10c49550::Unk_10c49550
int UnkType_10c49550::Unk_10c49550(UnkType_10c49550_Archive& Ar, int Second)
{
    int Index;

    if ( Unk_10bee910(Ar, Second) )
    {
        for ( Index = 0; Index < unk_480; Index++ )
        {
            UnkType_10c49550_Item* Item = unk_47c[Index];

            if ( Item != 0 && Item->unk_1d0 != 0 )
            {
                Ar.Unk_10993620(Item);
            }
        }
        return 1;
    }
    return 0;
}
