// save_games.cpp -- functions at file offsets 0x1ebd70 to 0x1ec600.

#include "engine_globals.h"

// File offset 0x1ebd70, VA 0x10aebd70: a constructor with no arguments: it clears the bytes at
// offsets 0 and 1 and the fifteen words at offsets 0x7c-0xb4. The class and member names are
// invented; the offset and the bytes are the binary's.

class UnkType_10aebd70
{
public:
    unsigned char unk_0;
    unsigned char unk_1;
    unsigned char unk_2[0x7c - 0x2];
    int unk_7c;
    int unk_80;
    int unk_84;
    int unk_88;
    int unk_8c;
    int unk_90;
    int unk_94;
    int unk_98;
    int unk_9c;
    int unk_a0;
    int unk_a4;
    int unk_a8;
    int unk_ac;
    int unk_b0;
    int unk_b4;

    UnkType_10aebd70();
};

// UnkType_10aebd70::UnkType_10aebd70
UnkType_10aebd70::UnkType_10aebd70()
{
    unk_0 = 0;
    unk_1 = 0;
    unk_7c = 0;
    unk_80 = 0;
    unk_84 = 0;
    unk_88 = 0;
    unk_8c = 0;
    unk_90 = 0;
    unk_94 = 0;
    unk_98 = 0;
    unk_9c = 0;
    unk_a0 = 0;
    unk_a4 = 0;
    unk_a8 = 0;
    unk_ac = 0;
    unk_b0 = 0;
    unk_b4 = 0;
}

// Thiscall method at VA 0x10aec600. When the global at VA 0x111c88a4 is zero it returns 0.
// Otherwise it builds two strings from its argument through the functions at VA 0x10aea4d0 and
// 0x10aea580 and returns 1 when the method at VA 0x10aebbd0 accepts both, 0 otherwise; the strings
// are destroyed through VA 0x1090ba70. The class, method and member names are invented.

class UnkType_10aec600_Arg;

class UnkType_10aec600_String
{
public:
    ~UnkType_10aec600_String();

private:
    unsigned short* unk_0;
    int unk_4;
    int unk_8;
};

UnkType_10aec600_String Unk_10aea4d0(UnkType_10aec600_Arg* Arg);

UnkType_10aec600_String Unk_10aea580(UnkType_10aec600_Arg* Arg);

class UnkType_10aec600
{
public:
    int Unk_10aec600(UnkType_10aec600_Arg* Arg);
    int Unk_10aebbd0(const UnkType_10aec600_String& Name);
};

// UnkType_10aec600::Unk_10aec600
int UnkType_10aec600::Unk_10aec600(UnkType_10aec600_Arg* Arg)
{
    if ( GUnk_111c88a4 == 0 )
    {
        return 0;
    }
    UnkType_10aec600_String First = Unk_10aea4d0(Arg);
    UnkType_10aec600_String Second = Unk_10aea580(Arg);
    return Unk_10aebbd0(First) && Unk_10aebbd0(Second);
}
