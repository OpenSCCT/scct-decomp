// hk_group_filter.cpp -- functions at file offsets 0x506820 to 0x5069f0.

// File offset 0x506820, VA 0x10e06820: it copies the word at 0x18 and the 32 words at 0x1c out into
// the argument. The class, method, structure and member names are invented; the offsets and the
// bytes are the binary's.

struct UnkType_10e06820_Block
{
    int unk_0;
    int unk_4[32];
};

class UnkType_10e06820
{
public:
    void Unk_10e06820(UnkType_10e06820_Block& Out) const;

    unsigned char unk_0[0x18];
    int unk_18;
    int unk_1c[32];
};

// UnkType_10e06820::Unk_10e06820
void UnkType_10e06820::Unk_10e06820(UnkType_10e06820_Block& Out) const
{
    int Index;

    for ( Index = 0; Index < 32; Index++ )
    {
        Out.unk_4[Index] = unk_1c[Index];
    }
    Out.unk_0 = unk_18;
}

// File offset 0x506850, VA 0x10e06850: it copies the word at 0x0 and the 32 words at 0x4 of the
// argument in, to 0x18 and 0x1c. The class, method, structure and member names are invented; the
// offsets and the bytes are the binary's.

struct UnkType_10e06850_Block
{
    int unk_0;
    int unk_4[32];
};

class UnkType_10e06850
{
public:
    void Unk_10e06850(const UnkType_10e06850_Block& Out);

    unsigned char unk_0[0x18];
    int unk_18;
    int unk_1c[32];
};

// UnkType_10e06850::Unk_10e06850
void UnkType_10e06850::Unk_10e06850(const UnkType_10e06850_Block& Out)
{
    int Index;

    for ( Index = 0; Index < 32; Index++ )
    {
        unk_1c[Index] = Out.unk_4[Index];
    }
    unk_18 = Out.unk_0;
}

// File offset 0x506880, VA 0x10e06880: it returns a one-byte result: 0 when First and Second share
// their high halfwords and First's is nonzero, otherwise whether bit (Second & 31) is set in the
// word at 0x1c + 4 * (First & 31). The class, method, structure, member and parameter names are
// invented; the offsets and the bytes are the binary's.

struct UnkType_10e06880_Result
{
    UnkType_10e06880_Result(unsigned char Value)
    {
        unk_0 = Value;
    }

    unsigned char unk_0;
};

class UnkType_10e06880
{
public:
    UnkType_10e06880_Result Unk_10e06880(unsigned int First, unsigned int Second) const;

    unsigned char unk_0[0x1c];
    unsigned int unk_1c[32];
};

// UnkType_10e06880::Unk_10e06880
UnkType_10e06880_Result UnkType_10e06880::Unk_10e06880(unsigned int First,
                                                       unsigned int Second) const
{
    if ( ( ( First ^ Second ) & 0xffff0000 ) == 0 && ( First & 0xffff0000 ) != 0 )
    {
        return UnkType_10e06880_Result(0);
    }
    return UnkType_10e06880_Result(( unk_1c[First & 0x1f] & ( 1 << ( Second & 0x1f ) ) ) != 0);
}

// File offset 0x506930, VA 0x10e06930: for each of 32 bits it ors Second into the word at 0x1c + 4
// * bit when First has that bit, and First when Second has it. The class, method, member and
// parameter names are invented; the offsets and the bytes are the binary's.

class UnkType_10e06930
{
public:
    void Unk_10e06930(unsigned int First, unsigned int Second);

    unsigned char unk_0[0x1c];
    unsigned int unk_1c[32];
};

// UnkType_10e06930::Unk_10e06930
void UnkType_10e06930::Unk_10e06930(unsigned int First, unsigned int Second)
{
    int Index;

    for ( Index = 0; Index < 32; Index++ )
    {
        unsigned int Bit = 1 << Index;

        if ( First & Bit )
        {
            unk_1c[Index] |= Second;
        }
        if ( Second & Bit )
        {
            unk_1c[Index] |= First;
        }
    }
}

// File offset 0x5069b0, VA 0x10e069b0: it clears bit Second in the word at 0x1c + 4 * First and bit
// First in the word at 0x1c + 4 * Second. The class, method, member and parameter names are
// invented; the offsets and the bytes are the binary's.

class UnkType_10e069b0
{
public:
    void Unk_10e069b0(int First, int Second);

    unsigned char unk_0[0x1c];
    unsigned int unk_1c[32];
};

// UnkType_10e069b0::Unk_10e069b0
void UnkType_10e069b0::Unk_10e069b0(int First, int Second)
{
    unk_1c[First] &= ~( 1 << Second );
    unk_1c[Second] &= ~( 1 << First );
}

// File offset 0x5069f0, VA 0x10e069f0: for each of 32 bits it clears the bits of Second in the word
// at 0x1c + 4 * bit when First has that bit, and the bits of First when Second has it. The class,
// method, member and parameter names are invented; the offsets and the bytes are the binary's.

class UnkType_10e069f0
{
public:
    void Unk_10e069f0(unsigned int First, unsigned int Second);

    unsigned char unk_0[0x1c];
    unsigned int unk_1c[32];
};

// UnkType_10e069f0::Unk_10e069f0
void UnkType_10e069f0::Unk_10e069f0(unsigned int First, unsigned int Second)
{
    int Index;

    for ( Index = 0; Index < 32; Index++ )
    {
        unsigned int Bit = 1 << Index;

        if ( First & Bit )
        {
            unk_1c[Index] &= ~Second;
        }
        if ( Second & Bit )
        {
            unk_1c[Index] &= ~First;
        }
    }
}
