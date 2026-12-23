// base_civilian.cpp -- virtual function 170 of ABaseCivilian.

// Method at VA 0x1092cb60: calls the method at VA 0x10b8f950 of its base class; then, when the
// object at 0x3f8 is set and the value at 0x31c of its object at 0x424 equals its value at 0x41c,
// clears that value. The class, member and method names are invented; the offsets and the address
// are the binary's.

class UnkType_1092cb60_424
{
public:
    unsigned char unk_000[0x31c];
    int unk_31c;
};

class UnkType_1092cb60_3f8
{
public:
    unsigned char unk_000[0x41c];
    int unk_41c;
    unsigned char unk_420[0x424 - 0x420];
    UnkType_1092cb60_424* unk_424;
};

class UnkType_1092cb60_Base
{
public:
    void Unk_10b8f950();

private:
    unsigned char unk_000[0x3f8];
};

class UnkType_1092cb60 : public UnkType_1092cb60_Base
{
public:
    void Unk_1092cb60();

private:
    UnkType_1092cb60_3f8* unk_3f8;
};

// UnkType_1092cb60::Unk_1092cb60
void UnkType_1092cb60::Unk_1092cb60()
{
    Unk_10b8f950();
    if ( unk_3f8 && unk_3f8->unk_424->unk_31c == unk_3f8->unk_41c )
    {
        unk_3f8->unk_424->unk_31c = 0;
    }
}

// File offset 0x35810, VA 0x10935810: it resets the defaults of this object: two words to zero, the
// flag word at 0x9ec to clear bits 0x9 and set bits 0x6, and four words to the constants -1.0,
// 150.0, 500.0 and 1.5. The class and method names are invented; the offset and the bytes are the
// binary's.

class UnkType_10935810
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
    float unk_9f0;                  // set to 150.0
    float unk_9f4;                  // set to 500.0
    float unk_9f8;                  // set to 1.5
};

// UnkType_10935810::UnkReset
void UnkType_10935810::UnkReset()
{
    unk_984 = 0;
    unk_978 = 0;
    int Flags = ( unk_9ec & 0xfffffff6 ) | 6;
    unk_988 = -1.0f;
    unk_9f0 = 150.0f;
    unk_9f4 = 500.0f;
    unk_9f8 = 1.5f;
    unk_9ec = Flags;
}
