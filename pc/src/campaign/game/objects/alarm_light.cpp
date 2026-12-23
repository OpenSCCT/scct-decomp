// alarm_light.cpp -- functions at file offsets 0x2f2eb0 to 0x34ebf0.

#include "../../core/allocator_global.h"

// Method at VA 0x10bf2eb0 taking a flag and a pointer: sets bit 0 of the word at 0x41c when the
// flag is nonzero and clears it otherwise, sets bit 2 when the word the pointer addresses is 0x50,
// then calls the method at VA 0x10c173d0 on the pointer of every 12-byte entry of the array at
// 0x3fc (count at 0x400) that is set. The class, member and method names are invented; the offsets
// and the address are the binary's.

class UnkType_10bf2eb0_Item
{
public:
    void Unk_10c173d0();
};

class UnkType_10bf2eb0_Entry
{
public:
    UnkType_10bf2eb0_Item* unk_00;
    unsigned char unk_04[0x0c - 0x04];
};

class UnkType_10bf2eb0_Kind
{
public:
    int unk_00;
};

class UnkType_10bf2eb0
{
public:
    void Unk_10bf2eb0(int Enable, UnkType_10bf2eb0_Kind* Kind);

private:
    unsigned char unk_00[0x3fc];
    UnkType_10bf2eb0_Entry* unk_3fc;
    int unk_400;
    unsigned char unk_404[0x41c - 0x404];
    unsigned int unk_41c;
};

// UnkType_10bf2eb0::Unk_10bf2eb0
void UnkType_10bf2eb0::Unk_10bf2eb0(int Enable, UnkType_10bf2eb0_Kind* Kind)
{
    if ( Enable )
    {
        unk_41c |= 1;
    }
    else
    {
        unk_41c &= ~1;
    }
    if ( Kind->unk_00 == 0x50 )
    {
        unk_41c |= 4;
    }
    for ( int Index = 0; Index < unk_400; Index++ )
    {
        UnkType_10bf2eb0_Entry* Entry = &unk_3fc[Index];
        if ( Entry->unk_00 )
        {
            Entry->unk_00->Unk_10c173d0();
        }
    }
}

// Method at VA 0x10bf2f20 taking one argument: sets bit 1 of the word at 0x41c when the argument is
// nonzero and clears it otherwise, then calls the method at VA 0x10c173d0 on the pointer of every
// 12-byte entry of the array at 0x3fc (count at 0x400) that is set. The class, member and method
// names are invented; the offsets and the address are the binary's.

class UnkType_10bf2f20_Item
{
public:
    void Unk_10c173d0();
};

class UnkType_10bf2f20_Entry
{
public:
    UnkType_10bf2f20_Item* unk_00;
    unsigned char unk_04[0x0c - 0x04];
};

class UnkType_10bf2f20
{
public:
    void Unk_10bf2f20(int Enable);

private:
    unsigned char unk_00[0x3fc];
    UnkType_10bf2f20_Entry* unk_3fc;
    int unk_400;
    unsigned char unk_404[0x41c - 0x404];
    unsigned int unk_41c;
};

// UnkType_10bf2f20::Unk_10bf2f20
void UnkType_10bf2f20::Unk_10bf2f20(int Enable)
{
    if ( Enable )
    {
        unk_41c |= 2;
    }
    else
    {
        unk_41c &= ~2;
    }
    for ( int Index = 0; Index < unk_400; Index++ )
    {
        UnkType_10bf2f20_Entry* Entry = &unk_3fc[Index];
        if ( Entry->unk_00 )
        {
            Entry->unk_00->Unk_10c173d0();
        }
    }
}

// File offset 0x34ebf0, VA 0x10c4ebf0: a destructor: it installs the vtable at 0x111027f8, calls
// the method at 0x10cd7a30, destroys the arrays at 0x43c (removing its 1-byte elements with the
// method at 0x10966210) and 0x430 (removing its 1-byte elements with the method at 0x10966210),
// freeing their data through the allocator at 0x111c88a0, and ends in the base destructor at
// 0x10c3a680. The class, method and member names are invented; the offsets and the bytes are the
// binary's.

class UnkType_10c4ebf0_Base
{
public:
    virtual ~UnkType_10c4ebf0_Base();

    unsigned char unk_4[0x42c];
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

class UnkType_10c4ebf0 : public UnkType_10c4ebf0_Base
{
public:
    virtual ~UnkType_10c4ebf0();
    void Unk_10cd7a30();

    UnkType_10966210 unk_430;
    UnkType_10966210 unk_43c;
};

// UnkType_10c4ebf0::~UnkType_10c4ebf0
UnkType_10c4ebf0::~UnkType_10c4ebf0()
{
    Unk_10cd7a30();
}
