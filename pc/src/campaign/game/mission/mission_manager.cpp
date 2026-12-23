// mission_manager.cpp -- functions at file offsets 0x3282b0 to 0x32ac30.

// A member function at VA 0x10c282b0 that passes the empty wide string to the member at VA
// 0x10992290 of the object at 0xe0. The class, method and member names are invented; the offsets
// and addresses are the binary's.

class UnkType_10992290
{
public:
    void Unk_10992290(const unsigned short* Text);
};

class UnkType_10c282b0
{
public:
    void Unk_10c282b0();

private:
    unsigned char unk_00[0xe0];
    UnkType_10992290 unk_e0;
};

// UnkType_10c282b0::Unk_10c282b0
void UnkType_10c282b0::Unk_10c282b0()
{
    unk_e0.Unk_10992290(L"");
}

// A member function at VA 0x10c28a30 that returns, by value, a copy of the 12-byte string member at
// 0xe0 (copy constructor at VA 0x1090b9a0). The destructor at VA 0x1090ba70 names the string class.
// The class, method and member names are invented; the offsets and addresses are the binary's.

class UnkType_1090ba00
{
public:
    UnkType_1090ba00(const unsigned short* Text);
    UnkType_1090ba00(const UnkType_1090ba00& Other);
    ~UnkType_1090ba00();

private:
    int unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_10c28a30
{
public:
    UnkType_1090ba00 Unk_10c28a30();

private:
    unsigned char unk_00[0xe0];
    UnkType_1090ba00 unk_e0;
};

// UnkType_10c28a30::Unk_10c28a30
UnkType_1090ba00 UnkType_10c28a30::Unk_10c28a30()
{
    return unk_e0;
}

// Destructor of the class at VA 0x10c28d80, which destroys two 12-byte members at 0x10 and 0x04
// with the destructor at VA 0x1090ba70. The class names are invented; the offsets and the member
// destructor's address are the binary's.

class UnkType_1090ba70
{
public:
    ~UnkType_1090ba70();

private:
    int unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_10c28d80
{
public:
    ~UnkType_10c28d80();

private:
    int unk_00;
    UnkType_1090ba70 unk_04;
    UnkType_1090ba70 unk_10;
};

// UnkType_10c28d80::~UnkType_10c28d80
UnkType_10c28d80::~UnkType_10c28d80()
{
}

// A member function at VA 0x10c2a6f0: when the int at 0x04 of its member at 0xd4 is not zero it
// calls that member's method at VA 0x10c29e50 with 0 and 1. guess: removes the first element of an
// array. The class, method and member names are invented; the offsets and addresses are the
// binary's.

class UnkType_10c29e50
{
public:
    void Unk_10c29e50(int Index, int Count);

    int unk_00;
    int unk_04;
};

class UnkType_10c2a6f0
{
public:
    void Unk_10c2a6f0();

private:
    unsigned char unk_00[0xd4];
    UnkType_10c29e50 unk_d4;
};

// UnkType_10c2a6f0::Unk_10c2a6f0
void UnkType_10c2a6f0::Unk_10c2a6f0()
{
    if ( unk_d4.unk_04 )
    {
        unk_d4.Unk_10c29e50(0, 1);
    }
}

// File offset 0x32ac30, VA 0x10c2ac30: it stores its argument at offset 0x28 when that word is
// zero, clears the words at offsets 0x78 and 0x74, sets bit 0x1 of the flags at offset 0xac and
// clears bit 0x1 of the flags at offset 0xd4. The class, method and member names are invented; the
// offset and the bytes are the binary's.

class UnkType_10c2ac30
{
public:
    unsigned char unk_0[0x28];
    int unk_28;
    unsigned char unk_2c[0x74 - 0x2c];
    int unk_74;
    int unk_78;
    unsigned char unk_7c[0xac - 0x7c];
    int unk_ac;
    unsigned char unk_b0[0xd4 - 0xb0];
    int unk_d4;

    void Unk_10c2ac30(int Value);
};

// UnkType_10c2ac30::Unk_10c2ac30
void UnkType_10c2ac30::Unk_10c2ac30(int Value)
{
    if ( unk_28 == 0 )
    {
        unk_28 = Value;
    }
    unk_78 = 0;
    unk_74 = 0;
    unk_ac |= 1;
    unk_d4 &= ~1;
}
