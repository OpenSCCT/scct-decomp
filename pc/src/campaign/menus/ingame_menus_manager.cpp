// ingame_menus_manager.cpp -- functions at file offsets 0x221c80 to 0x222890.

#include "../core/allocator_global.h"

// A member function at VA 0x10b21c80 that does not read its object, taking a target and a settings
// record: when the target exists and its pointer at 0x920 is set, it passes the record to the
// member at VA 0x10992290 of the member at 0x2b4 of the object at 0x920, copies the record's byte
// at 0x30 to that object's byte at 0x2c0, stores the record's byte at 0x33 as a float at 0x2c of
// the object the target's pointer at 0x488 refers to and its byte at 0x32 in that object's first
// flag bit at 0x28, and stores the record's ints at 0x7c and 0x80 as floats at 0x3d0 and 0x3d4 of
// the target. The class, method, member and parameter names are invented; the offsets and addresses
// are the binary's.

class UnkType_10b21c80_Record
{
public:
    unsigned char unk_00[0x30];
    unsigned char unk_30;
    unsigned char unk_31;
    unsigned char unk_32;
    unsigned char unk_33;
    unsigned char unk_34[0x7c - 0x34];
    int unk_7c;
    int unk_80;
};

class UnkType_10b21c80_Settings
{
public:
    void Unk_10992290(const UnkType_10b21c80_Record& Record);

private:
    int unk_00;
};

class UnkType_10b21c80_View
{
public:
    unsigned char unk_000[0x2b4];
    UnkType_10b21c80_Settings unk_2b4;
    unsigned char unk_2b8[0x2c0 - 0x2b8];
    unsigned char unk_2c0;
};

class UnkType_10b21c80_State
{
public:
    unsigned char unk_00[0x28];
    unsigned int unk_28 : 1;
    float unk_2c;
};

class UnkType_10b21c80_Target
{
public:
    unsigned char unk_000[0x3d0];
    float unk_3d0;
    float unk_3d4;
    unsigned char unk_3d8[0x488 - 0x3d8];
    UnkType_10b21c80_State* unk_488;
    unsigned char unk_48c[0x920 - 0x48c];
    UnkType_10b21c80_View* unk_920;
};

class UnkType_10b21c80
{
public:
    void Unk_10b21c80(UnkType_10b21c80_Target* Target, UnkType_10b21c80_Record* Record);
};

// UnkType_10b21c80::Unk_10b21c80
void UnkType_10b21c80::Unk_10b21c80(UnkType_10b21c80_Target* Target,
                                    UnkType_10b21c80_Record* Record)
{
    if ( Target && Target->unk_920 )
    {
        Target->unk_920->unk_2b4.Unk_10992290(*Record);
        Target->unk_920->unk_2c0 = Record->unk_30;
        Target->unk_488->unk_2c = Record->unk_33;
        Target->unk_488->unk_28 = Record->unk_32;
        Target->unk_3d0 = Record->unk_7c;
        Target->unk_3d4 = Record->unk_80;
    }
}

// A member function at VA 0x10b22070: it returns false when the pointer at 0x04 is null; otherwise
// it looks up an object (the entry the object at 0x04 gives for the byte at 0x0c with the member at
// VA 0x10a0e220, then the member at VA 0x10a45b50 of that entry's object at 0x64) and returns false
// when there is none or its pointer at 0x400 is null. It returns true when that object's member at
// VA 0x10b21990 returns non-zero and the int at 0x2c of the object its pointer at 0x400 refers to
// is set, and false otherwise. The class, method and member names are invented; the offsets and
// addresses are the binary's.

class UnkType_10b22070_State
{
public:
    unsigned char unk_00[0x2c];
    int unk_2c;
};

class UnkType_10b22070_Target
{
public:
    int Unk_10b21990();

    unsigned char unk_000[0x400];
    UnkType_10b22070_State* unk_400;
};

class UnkType_10b22070_Lookup
{
public:
    UnkType_10b22070_Target* Unk_10a45b50();
};

class UnkType_10b22070_Entry
{
public:
    unsigned char unk_00[0x64];
    UnkType_10b22070_Lookup* unk_64;
};

class UnkType_10b22070_Table
{
public:
    UnkType_10b22070_Entry* Unk_10a0e220(unsigned char Index);
};

class UnkType_10b22070
{
public:
    bool Unk_10b22070();

private:
    int unk_00;
    UnkType_10b22070_Table* unk_04;
    int unk_08;
    unsigned char unk_0c;
};

// UnkType_10b22070::Unk_10b22070
bool UnkType_10b22070::Unk_10b22070()
{
    if ( !unk_04 )
    {
        return false;
    }
    UnkType_10b22070_Target* Target = unk_04->Unk_10a0e220(unk_0c)->unk_64->Unk_10a45b50();
    if ( !Target || !Target->unk_400 )
    {
        return false;
    }
    return Target->Unk_10b21990() && Target->unk_400->unk_2c;
}

// A member function at VA 0x10b220d0 returning true: when there is a target (what the member at VA
// 0x10a45b50 of the object at 0x64 of the entry the member at VA 0x10a0e220 of the object the
// pointer at 0x04 refers to gives for the byte at 0x0c returns), it passes whether the target's
// member at VA 0x10b219d0 returns non-zero for 2 to the member at VA 0x10b710e0 of the member at
// 0xd64, and for 3 to the member at VA 0x10b6fdb0 of the member at 0xdd0; each call is skipped when
// the target's pointer at 0x5c0 is set, that object's byte at 0xb4 is set and the answer is
// non-zero. It then passes 0 to the member at VA 0x10b67080 of the member at 0xa2c. The class,
// method and member names are invented; the offsets and addresses are the binary's.

class UnkType_10b220d0_State
{
public:
    unsigned char unk_00[0xb4];
    bool unk_b4;
};

class UnkType_10b220d0_Target
{
public:
    int Unk_10b219d0(int Kind);

    unsigned char unk_000[0x5c0];
    UnkType_10b220d0_State* unk_5c0;
};

class UnkType_10b220d0_Lookup
{
public:
    UnkType_10b220d0_Target* Unk_10a45b50();
};

class UnkType_10b220d0_Entry
{
public:
    unsigned char unk_00[0x64];
    UnkType_10b220d0_Lookup* unk_64;
};

class UnkType_10b220d0_Table
{
public:
    UnkType_10b220d0_Entry* Unk_10a0e220(unsigned char Index);
};

class UnkType_10b220d0_Unka2c
{
public:
    void Unk_10b67080(int Value);

private:
    unsigned char unk_00[0x338];
};

class UnkType_10b220d0_Unkd64
{
public:
    void Unk_10b710e0(bool Flag);

private:
    unsigned char unk_00[0x6c];
};

class UnkType_10b220d0_Unkdd0
{
public:
    void Unk_10b6fdb0(bool Flag);
};

class UnkType_10b220d0
{
public:
    bool Unk_10b220d0();

private:
    int unk_000;
    UnkType_10b220d0_Table* unk_004;
    int unk_008;
    unsigned char unk_00c;
    unsigned char unk_00d[0xa2c - 0x00d];
    UnkType_10b220d0_Unka2c unk_a2c;
    UnkType_10b220d0_Unkd64 unk_d64;
    UnkType_10b220d0_Unkdd0 unk_dd0;
};

// UnkType_10b220d0::Unk_10b220d0
bool UnkType_10b220d0::Unk_10b220d0()
{
    UnkType_10b220d0_Target* Target = unk_004->Unk_10a0e220(unk_00c)->unk_64->Unk_10a45b50();
    if ( Target )
    {
        int Locked = Target->unk_5c0 && Target->unk_5c0->unk_b4;
        if ( !Locked || !Target->Unk_10b219d0(2) )
        {
            unk_d64.Unk_10b710e0(Target->Unk_10b219d0(2) != 0);
        }
        if ( !Locked || !Target->Unk_10b219d0(3) )
        {
            unk_dd0.Unk_10b6fdb0(Target->Unk_10b219d0(3) != 0);
        }
        unk_a2c.Unk_10b67080(0);
    }
    return true;
}

// A member function at VA 0x10b22890 of an iterator over an array of 4-byte elements: it removes
// the element at the current index (the later elements move down with the free function at VA
// 0x10ccad30, and the block shrinks to the new count through virtual slot 1 of the allocator the
// global at VA 0x111c88a0 points to, tagged L"FArray::INT", when enough of it is unused) and steps
// the index back by one. guess: removes the current element. The class, method and member names are
// invented; the offsets, addresses, string and slot are the binary's.

void __cdecl Unk_10ccad30(void* Dest, const void* Source, int Count);

class UnkType_10b22890_Array
{
public:
    void* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_10b22890
{
public:
    void Unk_10b22890();

private:
    UnkType_10b22890_Array* unk_00;
    int unk_04;
};

// UnkType_10b22890::Unk_10b22890
void UnkType_10b22890::Unk_10b22890()
{
    UnkType_10b22890_Array* Array = unk_00;
    int Index = unk_04--;
    Unk_10ccad30((int*)Array->unk_00 + Index, (int*)Array->unk_00 + Index + 1,
                 ( Array->unk_04 - Index - 1 ) * 4);
    Array->unk_04--;
    if ( ( 3 * Array->unk_04 < 2 * Array->unk_08
           || ( Array->unk_08 - Array->unk_04 ) * 4 >= 0x4000 )
         &&( Array->unk_08 - Array->unk_04 > 64 || Array->unk_04 == 0 ) )
    {
        Array->unk_08 = Array->unk_04;
        Array->unk_00 = GUnk_111c88a0->Realloc(Array->unk_00, Array->unk_08 * 4,
                                                    L"FArray::INT");
    }
}
