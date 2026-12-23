// hk_gsk_manifold.cpp -- functions at file offsets 0x543430 to 0x5468b0.

// File offset 0x543430, VA 0x10e43430: it searches the six-byte entries at 0x20 (count at 0x54)
// from the last for one whose first two halfwords equal Key's and returns a one-byte result saying
// whether it found one. The class, method, structure and member names are invented; the offsets and
// the bytes are the binary's.

struct UnkType_10e43430_Result
{
    UnkType_10e43430_Result(unsigned char Value)
    {
        unk_0 = Value;
    }

    unsigned char unk_0;
};

struct UnkType_10e43430_Entry
{
    unsigned short unk_0;
    unsigned short unk_2;
    unsigned short unk_4;
};

class UnkType_10e43430
{
public:
    UnkType_10e43430_Result Unk_10e43430(const UnkType_10e43430_Entry& Key) const;

    unsigned char unk_0[0x20];
    UnkType_10e43430_Entry unk_20[6];
    unsigned char unk_44[0x10];
    int unk_54;
};

// UnkType_10e43430::Unk_10e43430
UnkType_10e43430_Result UnkType_10e43430::Unk_10e43430(const UnkType_10e43430_Entry& Key) const
{
    int Index;

    for ( Index = unk_54 - 1; Index >= 0; Index-- )
    {
        if ( unk_20[Index].unk_0 == Key.unk_0 && unk_20[Index].unk_2 == Key.unk_2 )
        {
            return UnkType_10e43430_Result(1);
        }
    }
    return UnkType_10e43430_Result(0);
}

// File offset 0x543560, VA 0x10e43560: it sets Result to 1 when any of the three floats of Value
// exceeds Limit, otherwise to 0. It has no this pointer. The function, structure, member and
// parameter names are invented; the bytes are the binary's.

struct UnkType_10e43560_Vector
{
    float unk_0;
    float unk_4;
    float unk_8;
};

// Unk_10e43560
void Unk_10e43560(const UnkType_10e43560_Vector& Value, const float& Limit, int& Result)
{
    Result = Value.unk_0 > Limit || Value.unk_4 > Limit || Value.unk_8 > Limit;
}

// File offset 0x5435f0, VA 0x10e435f0: for each of the three floats it replaces Out's component
// with Value where Test's component exceeds Limit. It has no this pointer. The function, structure,
// member and parameter names are invented; the bytes are the binary's.

struct UnkType_10e435f0_Vector
{
    float unk_0;
    float unk_4;
    float unk_8;
};

// Unk_10e435f0
void Unk_10e435f0(UnkType_10e435f0_Vector& Out, const float& Value,
                  const UnkType_10e435f0_Vector& Test, const float& Limit)
{
    Out.unk_0 = Test.unk_0 > Limit ? Value : Out.unk_0;
    Out.unk_4 = Test.unk_4 > Limit ? Value : Out.unk_4;
    Out.unk_8 = Test.unk_8 > Limit ? Value : Out.unk_8;
}

// File offset 0x546880, VA 0x10e46880: it clears the byte at 0x58, moves the last of the six-byte
// entries at 0x20 (count at 0x54) into the slot Index and drops the count by one. Its second and
// third parameters are unused. The class, method, structure and member names are invented; the
// offsets and the bytes are the binary's.

struct UnkType_10e46880_Entry
{
    unsigned short unk_0;
    unsigned short unk_2;
    unsigned short unk_4;
};

class UnkType_10e46880
{
public:
    void Unk_10e46880(int Index, int, int);

    unsigned char unk_0[0x20];
    UnkType_10e46880_Entry unk_20[6];
    unsigned char unk_44[0x10];
    int unk_54;
    unsigned char unk_58;
};

// UnkType_10e46880::Unk_10e46880
void UnkType_10e46880::Unk_10e46880(int Index, int, int)
{
    unk_58 = 0;
    unk_20[Index] = unk_20[unk_54 - 1];
    unk_54--;
}

// File offset 0x5468b0, VA 0x10e468b0: a constructor: it clears the halfword at 0x4 of each of the
// eight six-byte entries at 0x20, the words at 0x50 and 0x54 and the byte at 0x58. The class,
// structure and member names are invented; the offsets and the bytes are the binary's.

struct UnkType_10e468b0_Entry
{
    UnkType_10e468b0_Entry()
    {
        unk_4 = 0;
    }

    unsigned short unk_0;
    unsigned short unk_2;
    unsigned short unk_4;
};

class UnkType_10e468b0
{
public:
    UnkType_10e468b0();

    unsigned char unk_0[0x20];
    UnkType_10e468b0_Entry unk_20[8];
    int unk_50;
    int unk_54;
    unsigned char unk_58;
};

// UnkType_10e468b0::UnkType_10e468b0
UnkType_10e468b0::UnkType_10e468b0()
{
    unk_54 = 0;
    unk_50 = 0;
    unk_58 = 0;
}
