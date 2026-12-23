// tex_modifiers.cpp -- virtual function 53 of UTexEnvMap.

// File offset 0x6a410, VA 0x1096a410: it sets the byte at offset 0x4c to 0xa when the byte at
// offset 0x54 is 0, to 0xb when it is 1, and leaves it alone otherwise; it returns 0 in every case.
// The class and method names are invented; the offset and the bytes are the binary's.

class UnkType_1096a410
{
public:
    int UnkSetMode();

private:
    unsigned char unk_00[0x4c];     // not read by this function
    unsigned char unk_4c;           // set from the mode
    unsigned char unk_4d[0x7];      // not read by this function
    unsigned char unk_54;           // mode, 0 or 1 selects a value
};

// UnkType_1096a410::UnkSetMode
int UnkType_1096a410::UnkSetMode()
{
    switch ( unk_54 )
    {
    case 0:
        unk_4c = 0xa;
        break;
    case 1:
        unk_4c = 0xb;
        break;
    }
    return 0;
}

// Destructor at VA 0x1096ae30 of a class whose vtable is at VA 0x110bfb38: calls the method at VA
// 0x10cd7a30, then runs the destructors of the base classes whose vtables are at VA 0x110bf700,
// 0x110bf2a8, each of which calls that method again, before the base destructor at VA 0x10cdc460.
// The class and method names are invented; the addresses are the binary's.

class UnkType_1096ae30_Base
{
public:
    virtual ~UnkType_1096ae30_Base();
    void Unk_10cd7a30();
};

class UnkType_110bf2a8 : public UnkType_1096ae30_Base
{
public:
    virtual ~UnkType_110bf2a8()
    {
        Unk_10cd7a30();
    }
};

class UnkType_110bf700 : public UnkType_110bf2a8
{
public:
    virtual ~UnkType_110bf700()
    {
        Unk_10cd7a30();
    }
};

class UnkType_1096ae30 : public UnkType_110bf700
{
public:
    virtual ~UnkType_1096ae30();
};

// UnkType_1096ae30::~UnkType_1096ae30
UnkType_1096ae30::~UnkType_1096ae30()
{
    Unk_10cd7a30();
}

// Method at VA 0x1096aff0: returns whether either of the floats at 0x54 and 0x58 is non-zero. The
// class, member and method names are invented; the offsets are the binary's.

class UnkType_1096aff0
{
public:
    int Unk_1096aff0();

private:
    char unk_0[0x54];
    float unk_54;
    float unk_58;
};

// UnkType_1096aff0::Unk_1096aff0
int UnkType_1096aff0::Unk_1096aff0()
{
    return unk_54 != 0.0f || unk_58 != 0.0f;
}

// File offset 0x6b100, VA 0x1096b100: it returns 1 when bit 0 of the byte at offset 0xa0 is set and
// the low 16 bits of any of the words at offsets 0x94, 0x98 and 0x9c are set, and 0 otherwise. The
// class and method names are invented; the offset and the bytes are the binary's.

class UnkType_1096b100
{
public:
    int UnkMatches() const;

private:
    unsigned char unk_00[0x94];     // not read by this function
    int unk_94;                     // low 16 bits tested
    int unk_98;                     // low 16 bits tested
    int unk_9c;                     // low 16 bits tested
    unsigned char unk_a0;           // bit 0 tested
};

// UnkType_1096b100::UnkMatches
int UnkType_1096b100::UnkMatches() const
{
    if ( ( unk_a0 & 1 ) != 0 )
    {
        if ( ( unk_94 & 0xffff ) != 0 || ( unk_98 & 0xffff ) != 0 || ( unk_9c & 0xffff ) != 0 )
        {
            return 1;
        }
    }
    return 0;
}
