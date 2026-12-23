// id_range.cpp -- functions at file offsets 0x4d3f10 to 0x4e99f0.

#include "id_generator_member.h"

// File offset 0x4d3f10, VA 0x10dd3f10: it orders two pairs of unsigned words, first word first: it
// returns 1 when the first pair sorts before the second. It never reads its this pointer. The
// class, method, structure and member names are invented; the offsets and the bytes are the
// binary's.

struct UnkType_10dd3f10_Key
{
    unsigned int unk_0;
    unsigned int unk_4;
};

class UnkType_10dd3f10
{
public:
    int Unk_10dd3f10(const UnkType_10dd3f10_Key& First, const UnkType_10dd3f10_Key& Second) const;
};

// UnkType_10dd3f10::Unk_10dd3f10
int UnkType_10dd3f10::Unk_10dd3f10(const UnkType_10dd3f10_Key& First,
                                   const UnkType_10dd3f10_Key& Second) const
{
    return First.unk_0 < Second.unk_0
        || ( !( Second.unk_0 < First.unk_0 ) && First.unk_4 < Second.unk_4 );
}

// Method at VA 0x10de9900: when the member at 0x08 of its first argument matches the name
// L"m_uiFirst" or L"m_uiLast" (method at VA 0x10d7d020), formats the word at 0x00 or 0x04 with
// L"%d" into its second argument (function at VA 0x10d7d200) and returns true; otherwise returns
// false. The class, method and member names are invented; the strings and addresses are the
// binary's.

class UnkType_10de9900_Name
{
public:
    UnkType_10de9900_Name(const unsigned short* Text);
    ~UnkType_10de9900_Name();

    int unk_00;
};

class UnkType_10de9900_Key
{
public:
    bool Unk_10d7d020(const UnkType_10de9900_Name& Name);
};

class UnkType_10de9900_Arg
{
public:
    unsigned char unk_00[0x08];
    UnkType_10de9900_Key unk_08;
};

int Unk_10d7d200(unsigned short* Out, const unsigned short* Format, ...);

class UnkType_10de9900
{
public:
    bool Unk_10de9900(UnkType_10de9900_Arg* Arg, unsigned short* Out);

    unsigned int unk_00;
    unsigned int unk_04;
};

// UnkType_10de9900::Unk_10de9900
bool UnkType_10de9900::Unk_10de9900(UnkType_10de9900_Arg* Arg, unsigned short* Out)
{
    if ( Arg->unk_08.Unk_10d7d020(UnkType_10de9900_Name(L"m_uiFirst")) )
    {
        Unk_10d7d200(Out, L"%d", unk_00);
        return true;
    }
    if ( Arg->unk_08.Unk_10d7d020(UnkType_10de9900_Name(L"m_uiLast")) )
    {
        Unk_10d7d200(Out, L"%d", unk_04);
        return true;
    }
    return false;
}

// Method at VA 0x10de99a0: writes the words at 0x00 and 0x04 to the stream that is its first
// argument (method at VA 0x10d9e850). The class, method, member and parameter names are invented;
// the offsets and the addresses are the binary's.

class UnkType_10de99a0_Writer
{
public:
    void Unk_10d9e810(unsigned short Value);
    void Unk_10d9e850(int Value);
};

class UnkType_10de99a0
{
public:
    void Unk_10de99a0(UnkType_10de99a0_Writer* Writer, int Arg1, int Arg2, int Arg3);

    int unk_00;
    int unk_04;
};

// UnkType_10de99a0::Unk_10de99a0
void UnkType_10de99a0::Unk_10de99a0(UnkType_10de99a0_Writer* Writer, int Arg1, int Arg2, int Arg3)
{
    Writer->Unk_10d9e850(unk_00);
    Writer->Unk_10d9e850(unk_04);
}

// Empty member destructor at VA 0x10de99f0.

// The destructor at VA 0x10dd32d0 calls this for its member at offset 0x44.
UnkType_10dd32d0_Member::~UnkType_10dd32d0_Member()
{
}
