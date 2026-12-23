// base_soldier.cpp -- virtual function 170 of ABaseSoldier.

// Method at VA 0x10943040: calls the method at VA 0x1092cb60, clears bits 7 and 14 (mask 0x4080) of
// the value at 0xbfc and bit 29 (0x20000000) of the value at 0xc00; then, when the object at 0x3f8
// exists and the value at 0x318 of the object its pointer at 0x424 points to equals its value at
// 0x41c, clears that value. The class, member and method names are invented; the offsets, the bits
// and the address are the binary's.

class UnkType_10943040_424
{
public:
    unsigned char unk_000[0x318];
    int unk_318;
};

class UnkType_10943040_3f8
{
public:
    unsigned char unk_000[0x41c];
    int unk_41c;
    int unk_420;
    UnkType_10943040_424* unk_424;
};

class UnkType_10943040
{
public:
    void Unk_10943040();
    void Unk_1092cb60();

private:
    unsigned char unk_000[0x3f8];
    UnkType_10943040_3f8* unk_3f8;
    unsigned char unk_3fc[0xbfc - 0x3fc];
    unsigned int unk_bfc;
    unsigned int unk_c00;
};

// UnkType_10943040::Unk_10943040
void UnkType_10943040::Unk_10943040()
{
    Unk_1092cb60();
    unk_bfc &= ~0x4080;
    unk_c00 &= ~0x20000000;
    UnkType_10943040_3f8* Other = unk_3f8;
    if ( Other && Other->unk_424->unk_318 == Other->unk_41c )
    {
        Other->unk_424->unk_318 = 0;
    }
}

// Method at VA 0x109430a0: returns 1 when the method at VA 0x10cd72b0 returns nonzero for the
// member at 0x438, bit 8 of the value at 0x410 is set, bit 2 of the byte at 0x814 is clear and bit
// 0 of the byte at 0xbfc is clear; otherwise 0. The class, member and method names are invented;
// the offsets, the bits and the address are the binary's.

class UnkType_109430a0_438
{
public:
    int unk_00;
};

class UnkType_109430a0
{
public:
    int Unk_109430a0();
    int Unk_10cd72b0(UnkType_109430a0_438* Value);

private:
    unsigned char unk_000[0x410];
    unsigned int unk_410;
    unsigned char unk_414[0x438 - 0x414];
    UnkType_109430a0_438 unk_438;
    unsigned char unk_43c[0x814 - 0x43c];
    unsigned char unk_814;
    unsigned char unk_815[0xbfc - 0x815];
    unsigned char unk_bfc;
};

// UnkType_109430a0::Unk_109430a0
int UnkType_109430a0::Unk_109430a0()
{
    if ( Unk_10cd72b0(&unk_438) && (unk_410 & 0x100) && !(unk_814 & 4) && !(unk_bfc & 1) )
    {
        return 1;
    }
    return 0;
}

// File offset 0x4ba30, VA 0x1094ba30: it resets the defaults of this object: two words to zero, the
// flag word at 0x9ec to clear bits 0x9 and set bits 0x6, and four words to the constants -1.0,
// 85.0, 1500.0 and 5.0. The class and method names are invented; the offset and the bytes are the
// binary's.

class UnkType_1094ba30
{
public:
    void UnkReset();

private:
    unsigned char unk_00[0x978];    // not touched by this function
    int unk_978;                    // cleared
    unsigned char unk_97c[0x8];     // not touched by this function
    int unk_984;                    // cleared
    float unk_988;                  // set to -1.0
    unsigned char unk_98c[0x60];    // not touched by this function
    int unk_9ec;                    // flag word
    float unk_9f0;                  // set to 85.0
    float unk_9f4;                  // set to 1500.0
    float unk_9f8;                  // set to 5.0
};

// UnkType_1094ba30::UnkReset
void UnkType_1094ba30::UnkReset()
{
    unk_984 = 0;
    unk_978 = 0;
    int Flags = ( unk_9ec & 0xfffffff6 ) | 6;
    unk_988 = -1.0f;
    unk_9f0 = 85.0f;
    unk_9f4 = 1500.0f;
    unk_9f8 = 5.0f;
    unk_9ec = Flags;
}
