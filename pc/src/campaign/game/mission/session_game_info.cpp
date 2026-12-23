// session_game_info.cpp -- functions at file offsets 0x3119f0 to 0x316880.

// File offset 0x3119f0, VA 0x10c119f0: it walks the chain of objects that starts at offset 0x5e0
// and is linked through offset 0x2d4, and sets bit 0x1 of the flags at offset 0x52c of each one
// whose flags at offset 0x2c0 lack bit 0x1 and whose word at offset 0x518 equals its argument. The
// class, method and member names are invented; the offset and the bytes are the binary's.

class UnkType_10c119f0_Link
{
public:
    unsigned char unk_0[0x2c0];
    int unk_2c0;
    unsigned char unk_2c4[0x2d4 - 0x2c4];
    UnkType_10c119f0_Link* unk_2d4;
    unsigned char unk_2d8[0x518 - 0x2d8];
    int unk_518;
    unsigned char unk_51c[0x52c - 0x51c];
    int unk_52c;
};

class UnkType_10c119f0
{
public:
    unsigned char unk_0[0x5e0];
    UnkType_10c119f0_Link* unk_5e0;

    void Unk_10c119f0(int Key);
};

// UnkType_10c119f0::Unk_10c119f0
void UnkType_10c119f0::Unk_10c119f0(int Key)
{
    for ( UnkType_10c119f0_Link* Link = unk_5e0; Link; Link = Link->unk_2d4 )
    {
        if ( !( Link->unk_2c0 & 1 ) && Link->unk_518 == Key )
        {
            Link->unk_52c |= 1;
        }
    }
}

// File offset 0x312570, VA 0x10c12570: when the index its first argument points to is below the
// count at offset 0x894, it copies the first word of that 16-byte entry of the array at offset
// 0x890 through its second argument and returns 1; otherwise it returns 0. The class, method and
// member names are invented; the offset and the bytes are the binary's.

struct UnkEntry_10c12570
{
    int unk_0;
    int unk_4[3];
};

class UnkType_10c12570
{
public:
    unsigned char unk_0[0x890];
    UnkEntry_10c12570* unk_890;
    int unk_894;

    int Unk_10c12570(const int* Index, int* Out);
};

// UnkType_10c12570::Unk_10c12570
int UnkType_10c12570::Unk_10c12570(const int* Index, int* Out)
{
    if ( *Index < unk_894 )
    {
        *Out = unk_890[*Index].unk_0;
        return 1;
    }
    return 0;
}

// File offset 0x316880, VA 0x10c16880: it removes Count 0x254-byte elements from Index of the array
// at 0x0, destroying each first: every element holds at 0x8 nine 0x40-byte members, which the
// destructor at 0x10c14d60 destroys in reverse order. Then the method at 0x10c12d50 removes the
// elements. The class, method, member, local and parameter names are invented; the offsets and the
// bytes are the binary's.

class UnkType_10c14d60
{
public:
    ~UnkType_10c14d60();

    unsigned char unk_0[0x40];
};

class UnkType_10c16880_Element
{
public:
    unsigned char unk_0[0x8];
    UnkType_10c14d60 unk_8[9];
    unsigned char unk_248[0xc];
};

class UnkType_10c16880
{
public:
    void Unk_10c12d50(int Index, int Count, int Size);
    void Unk_10c16880(int Index, int Count);

    UnkType_10c16880_Element* unk_0;
    int unk_4;
    int unk_8;
};

// UnkType_10c16880::Unk_10c16880
void UnkType_10c16880::Unk_10c16880(int Index, int Count)
{
    int Element;

    for ( Element = Index; Element < Index + Count; Element++ )
    {
        unk_0[Element].~UnkType_10c16880_Element();
    }
    Unk_10c12d50(Index, Count, sizeof(UnkType_10c16880_Element));
}
