// hk_mopp_code_box.cpp -- functions at file offsets 0x53c680 to 0x53e9c0.

// File offset 0x53c680, VA 0x10e3c680: it snaps three low/high pairs of words (0xc/0x10, 0x14/0x18,
// 0x1c/0x20) to a grid of 2^n, n being the word at 0x24: each low is rounded down into 0x48-0x50
// and each high rounded up past its cell into 0x54-0x5c. The class, method and member names are
// invented; the offsets and the bytes are the binary's.

struct UnkType_10e3c680_Range
{
    int unk_0;
    int unk_4;
};

class UnkType_10e3c680
{
public:
    void Unk_10e3c680();

    unsigned char unk_0[0xc];
    UnkType_10e3c680_Range unk_c[3];
    int unk_24;
    unsigned char unk_28[0x20];
    int unk_48[3];
    int unk_54[3];
};

// UnkType_10e3c680::Unk_10e3c680
void UnkType_10e3c680::Unk_10e3c680()
{
    int Axis;

    for ( Axis = 0; Axis < 3; Axis++ )
    {
        int Shift = unk_24;

        unk_48[Axis] = ( unk_c[Axis].unk_0 >> Shift ) << Shift;
        unk_54[Axis] = ( ( unk_c[Axis].unk_4 >> Shift ) + 1 ) << Shift;
    }
}

// File offset 0x53c830, VA 0x10e3c830: it copies From's word at 0x34 to To, then replaces it with
// Source's word at 0x24 when the grown size (To's word at 0x38, less From's word at 0x34, plus that
// word) reaches 0x20, and 0x100 when To's size is at most 2, and To's size is below one of the
// limits 0x20, 0x100 and 0x10000 that From's size at 0x38 reaches. It never reads its this pointer.
// The class, method, structure, member and parameter names are invented; the offsets and the bytes
// are the binary's.

struct UnkType_10e3c830_Source
{
    unsigned char unk_0[0x24];
    unsigned int unk_24;
};

struct UnkType_10e3c830_Range
{
    unsigned char unk_0[0x34];
    unsigned int unk_34;
    unsigned int unk_38;
};

class UnkType_10e3c830
{
public:
    void Unk_10e3c830(const UnkType_10e3c830_Source& Source, const UnkType_10e3c830_Range& From,
                      UnkType_10e3c830_Range& To) const;
};

// UnkType_10e3c830::Unk_10e3c830
void UnkType_10e3c830::Unk_10e3c830(const UnkType_10e3c830_Source& Source,
                                    const UnkType_10e3c830_Range& From,
                                    UnkType_10e3c830_Range& To) const
{
    unsigned int Extra;
    unsigned int Size;
    unsigned int Total;

    To.unk_34 = From.unk_34;
    Extra = Source.unk_24;
    Size = To.unk_38;
    Total = Size - From.unk_34 + Extra;
    if ( Total < 0x20 )
    {
        return;
    }
    if ( Size <= 2 && Total < 0x100 )
    {
        return;
    }
    if ( (Size < 0x20 && From.unk_38 >= 0x20) || (Size < 0x100 && From.unk_38 >= 0x100)
        || (Size < 0x10000 && From.unk_38 >= 0x10000) )
    {
        To.unk_34 = Extra;
    }
}

// File offset 0x53e9c0, VA 0x10e3e9c0: it clears the 32 words at 0x38. The class, method and member
// names are invented; the offsets and the bytes are the binary's.

class UnkType_10e3e9c0
{
public:
    void Unk_10e3e9c0();

    unsigned char unk_0[0x38];
    int unk_38[32];
};

// UnkType_10e3e9c0::Unk_10e3e9c0
void UnkType_10e3e9c0::Unk_10e3e9c0()
{
    int Index;

    for ( Index = 0; Index < 32; Index++ )
    {
        unk_38[Index] = 0;
    }
}
