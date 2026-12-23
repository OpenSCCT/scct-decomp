// streamed_texture.cpp -- functions at file offsets 0x1b0af0 to 0x1b0b10.

// Constructor at VA 0x10ab0af0: runs the base class constructor at VA 0x1097b7f0, then constructs
// the 12-byte member at 0x64, whose inline constructor zeroes its three values. The same class's
// destructor is at VA 0x10ab0b10. The class names are invented; the offsets and the address are the
// binary's.

class UnkType_10ab0af0_1090ba70
{
public:
    UnkType_10ab0af0_1090ba70()
    : unk_00(0)
    , unk_04(0)
    , unk_08(0)
    {
    }

private:
    int unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_10ab0af0_1097b7f0
{
public:
    UnkType_10ab0af0_1097b7f0();

private:
    unsigned char unk_00[0x64];
};

class UnkType_10ab0af0 : public UnkType_10ab0af0_1097b7f0
{
public:
    UnkType_10ab0af0();

private:
    UnkType_10ab0af0_1090ba70 unk_64;
};

// UnkType_10ab0af0::UnkType_10ab0af0
UnkType_10ab0af0::UnkType_10ab0af0()
{
}

// Destructor of the class at VA 0x10ab0b10: destroys the 12-byte member at 0x64 with the destructor
// at VA 0x1090ba70, then runs the base class destructor at VA 0x1097c520. The class names are
// invented; the offsets and the addresses are the binary's.

class UnkType_10ab0b10_1090ba70
{
public:
    ~UnkType_10ab0b10_1090ba70();

private:
    int unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_10ab0b10_1097c520
{
public:
    ~UnkType_10ab0b10_1097c520();

private:
    unsigned char unk_00[0x64];
};

class UnkType_10ab0b10 : public UnkType_10ab0b10_1097c520
{
public:
    ~UnkType_10ab0b10();

private:
    UnkType_10ab0b10_1090ba70 unk_64;
};

// UnkType_10ab0b10::~UnkType_10ab0b10
UnkType_10ab0b10::~UnkType_10ab0b10()
{
}
