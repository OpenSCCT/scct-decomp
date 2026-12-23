// tree_nodes.cpp -- functions at file offsets 0x4abcc0 to 0x4f75f0.

// File offset 0x4abcc0, VA 0x10dabcc0: a constructor: it stores three words at 0x0-0x8, a four-word
// structure at 0x10 and a byte at 0x20, and clears the byte at 0x21. The class, structure, member
// and parameter names are invented; the offsets and the bytes are the binary's.

struct UnkType_10dabcc0_Quad
{
    int unk_0;
    int unk_4;
    int unk_8;
    int unk_c;
};

class UnkType_10dabcc0
{
public:
    UnkType_10dabcc0(int First, int Second, int Third, const UnkType_10dabcc0_Quad& Fourth,
                     unsigned char Fifth);

    int unk_0;
    int unk_4;
    int unk_8;
    int unk_c;
    UnkType_10dabcc0_Quad unk_10;
    unsigned char unk_20;
    unsigned char unk_21;
};

// UnkType_10dabcc0::UnkType_10dabcc0
UnkType_10dabcc0::UnkType_10dabcc0(int First, int Second, int Third,
                                   const UnkType_10dabcc0_Quad& Fourth, unsigned char Fifth)
{
    unk_0 = First;
    unk_4 = Second;
    unk_8 = Third;
    unk_10 = Fourth;
    unk_20 = Fifth;
    unk_21 = 0;
}

// File offset 0x4ec450, VA 0x10dec450: a constructor: it stores three words at 0x0-0x8, a
// halfword-and-word structure at 0xc, a byte at 0x14 and clears the byte at 0x15. The class,
// structure, member and parameter names are invented; the offsets and the bytes are the binary's.

struct UnkType_10dec450_Pair
{
    short unk_0;
    int unk_4;
};

class UnkType_10dec450
{
public:
    UnkType_10dec450(int First, int Second, int Third, const UnkType_10dec450_Pair& Fourth,
                     unsigned char Fifth);

    int unk_0;
    int unk_4;
    int unk_8;
    UnkType_10dec450_Pair unk_c;
    unsigned char unk_14;
    unsigned char unk_15;
};

// UnkType_10dec450::UnkType_10dec450
UnkType_10dec450::UnkType_10dec450(int First, int Second, int Third,
                                   const UnkType_10dec450_Pair& Fourth, unsigned char Fifth)
{
    unk_0 = First;
    unk_4 = Second;
    unk_8 = Third;
    unk_c.unk_0 = Fourth.unk_0;
    unk_c.unk_4 = Fourth.unk_4;
    unk_14 = Fifth;
    unk_15 = 0;
}

// File offset 0x4edb20, VA 0x10dedb20: a constructor: it stores three words at 0x0-0x8, a
// halfword-and-word structure at 0xc, a byte at 0x14 and clears the byte at 0x15. The class,
// structure, member and parameter names are invented; the offsets and the bytes are the binary's.

struct UnkType_10dedb20_Pair
{
    short unk_0;
    int unk_4;
};

class UnkType_10dedb20
{
public:
    UnkType_10dedb20(int First, int Second, int Third, const UnkType_10dedb20_Pair& Fourth,
                     unsigned char Fifth);

    int unk_0;
    int unk_4;
    int unk_8;
    UnkType_10dedb20_Pair unk_c;
    unsigned char unk_14;
    unsigned char unk_15;
};

// UnkType_10dedb20::UnkType_10dedb20
UnkType_10dedb20::UnkType_10dedb20(int First, int Second, int Third,
                                   const UnkType_10dedb20_Pair& Fourth, unsigned char Fifth)
{
    unk_0 = First;
    unk_4 = Second;
    unk_8 = Third;
    unk_c.unk_0 = Fourth.unk_0;
    unk_c.unk_4 = Fourth.unk_4;
    unk_14 = Fifth;
    unk_15 = 0;
}

// File offset 0x4f75f0, VA 0x10df75f0: a constructor: it stores its two words at 0x0 and 0x4 and
// copies its four-word structure to 0x8. The class, structure, member and parameter names are
// invented; the offsets and the bytes are the binary's.

struct UnkType_10df75f0_Quad
{
    int unk_0;
    int unk_4;
    int unk_8;
    int unk_c;
};

class UnkType_10df75f0
{
public:
    UnkType_10df75f0(int First, int Second, const UnkType_10df75f0_Quad& Third);

    int unk_0;
    int unk_4;
    UnkType_10df75f0_Quad unk_8;
};

// UnkType_10df75f0::UnkType_10df75f0
UnkType_10df75f0::UnkType_10df75f0(int First, int Second, const UnkType_10df75f0_Quad& Third)
{
    unk_0 = First;
    unk_4 = Second;
    unk_8 = Third;
}
