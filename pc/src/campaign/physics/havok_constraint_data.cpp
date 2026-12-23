// havok_constraint_data.cpp -- functions at file offsets 0xa13a0 to 0xa2270.

// Constructor at VA 0x109a13a0 (vtable at VA 0x110ca1f8): runs the base class constructor at VA
// 0x10cd7930 and the inline constructor of the intermediate class, then zeroes the 16-byte record
// at 0x1cc except its float at 0x1d4, which it sets to 1e-8, and zeroes the word at 0x2b4. The
// class and member names are invented; the offsets, the values and the addresses are the binary's.

struct UnkType_109a13a0_Sub
{
    UnkType_109a13a0_Sub() : unk_00(0), unk_04(0), unk_08(1e-8f), unk_0c(0)
    {
    }

    int unk_00;
    int unk_04;
    float unk_08;
    int unk_0c;
};

class UnkType_109a13a0_Base
{
public:
    UnkType_109a13a0_Base();
    virtual ~UnkType_109a13a0_Base();

private:
    unsigned char unk_04[0x1cc - 0x04];
};

class UnkType_109a13a0_Middle : public UnkType_109a13a0_Base
{
public:
    virtual ~UnkType_109a13a0_Middle();

private:
    UnkType_109a13a0_Sub unk_1cc;
};

class UnkType_109a13a0 : public UnkType_109a13a0_Middle
{
public:
    UnkType_109a13a0();
    virtual ~UnkType_109a13a0();

private:
    unsigned char unk_1dc[0x2b4 - 0x1dc];
    int unk_2b4;
};

// UnkType_109a13a0::UnkType_109a13a0
UnkType_109a13a0::UnkType_109a13a0() : unk_2b4(0)
{
}

// Virtual destructor at VA 0x109a1f80 (vtable at VA 0x110c1d64): when bit 0x8000 of the 16-bit word
// at 0x04 is set, clears it and calls the method at VA 0x10dfc240 with 0; then runs the empty
// inline destructor of its base class (vtable at VA 0x110c1d60). The class, member and method names
// are invented; the offsets and the addresses are the binary's.

class UnkType_109a1f80_Base
{
public:
    virtual ~UnkType_109a1f80_Base()
    {
    }
};

class UnkType_109a1f80 : public UnkType_109a1f80_Base
{
public:
    virtual ~UnkType_109a1f80();
    void Unk_10dfc240(int Value);

private:
    unsigned short unk_04;
};

// UnkType_109a1f80::~UnkType_109a1f80
UnkType_109a1f80::~UnkType_109a1f80()
{
    if ( unk_04 & 0x8000 )
    {
        unk_04 &= 0x7fff;
        Unk_10dfc240(0);
    }
}

// Virtual destructor at VA 0x109a2270 (vtable at VA 0x110c1d64): when bit 0x8000 of the 16-bit word
// at 0x04 is set, clears it and calls the method at VA 0x10dfc240 with 0; then runs the empty
// inline destructor of its base class (vtable at VA 0x110c1d60). The class, member and method names
// are invented; the offsets and the addresses are the binary's.

class UnkType_109a2270_Base
{
public:
    virtual ~UnkType_109a2270_Base()
    {
    }
};

class UnkType_109a2270 : public UnkType_109a2270_Base
{
public:
    virtual ~UnkType_109a2270();
    void Unk_10dfc240(int Value);

private:
    unsigned short unk_04;
};

// UnkType_109a2270::~UnkType_109a2270
UnkType_109a2270::~UnkType_109a2270()
{
    if ( unk_04 & 0x8000 )
    {
        unk_04 &= 0x7fff;
        Unk_10dfc240(0);
    }
}
