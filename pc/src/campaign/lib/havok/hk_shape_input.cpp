// hk_shape_input.cpp -- functions at file offsets 0x511100 to 0x5113e0.

// File offset 0x511100, VA 0x10e11100: it copies its six-word argument into the structure at 0x18.
// The class, method, structure and member names are invented; the offsets and the bytes are the
// binary's.

struct UnkType_10e11100_Six
{
    int unk_0;
    int unk_4;
    int unk_8;
    int unk_c;
    int unk_10;
    int unk_14;
};

class UnkType_10e11100
{
public:
    void Unk_10e11100(const UnkType_10e11100_Six& Value);

    unsigned char unk_0[0x18];
    UnkType_10e11100_Six unk_18;
};

// UnkType_10e11100::Unk_10e11100
void UnkType_10e11100::Unk_10e11100(const UnkType_10e11100_Six& Value)
{
    unk_18 = Value;
}

// File offset 0x5113a0, VA 0x10e113a0: it copies the words at 0x0-0x8 and 0x10-0x20 of its argument
// to 0x30-0x38 and 0x40-0x50, leaving the word between each range alone. The class, method,
// structure and member names are invented; the offsets and the bytes are the binary's.

struct UnkType_10e113a0_Source
{
    int unk_0;
    int unk_4;
    int unk_8;
    int unk_c;
    int unk_10;
    int unk_14;
    int unk_18;
    int unk_1c;
    int unk_20;
};

class UnkType_10e113a0
{
public:
    void Unk_10e113a0(const UnkType_10e113a0_Source& Source);

    unsigned char unk_0[0x30];
    int unk_30;
    int unk_34;
    int unk_38;
    int unk_3c;
    int unk_40;
    int unk_44;
    int unk_48;
    int unk_4c;
    int unk_50;
};

// UnkType_10e113a0::Unk_10e113a0
void UnkType_10e113a0::Unk_10e113a0(const UnkType_10e113a0_Source& Source)
{
    unk_30 = Source.unk_0;
    unk_34 = Source.unk_4;
    unk_38 = Source.unk_8;
    unk_40 = Source.unk_10;
    unk_44 = Source.unk_14;
    unk_48 = Source.unk_18;
    unk_4c = Source.unk_1c;
    unk_50 = Source.unk_20;
}

// File offset 0x5113e0, VA 0x10e113e0: a constructor taking a mode: it sets the float at 0x0 to
// 0.1, the words at 0x4-0x10 to 1000, 10, 5 and 5, then for mode 0 sets the float to 0.2 and for
// mode 1 the float to 0.05 and the word at 0x8 to 30. The class, member and parameter names are
// invented; the offsets, the constants and the bytes are the binary's.

class UnkType_10e113e0
{
public:
    UnkType_10e113e0(int Mode);

    float unk_0;
    int unk_4;
    int unk_8;
    int unk_c;
    int unk_10;
};

// UnkType_10e113e0::UnkType_10e113e0
UnkType_10e113e0::UnkType_10e113e0(int Mode)
{
    unk_0 = 0.1f;
    unk_4 = 1000;
    unk_8 = 10;
    unk_c = unk_10 = 5;
    switch ( Mode )
    {
    case 0:
        unk_0 = 0.2f;
        break;
    case 1:
        unk_0 = 0.05f;
        unk_8 = 30;
        break;
    }
}
