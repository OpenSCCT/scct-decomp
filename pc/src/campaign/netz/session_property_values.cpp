// session_property_values.cpp -- functions at file offsets 0x5c0b0 to 0x5e680.

// Constructor at VA 0x1095c0b0 taking three values: stores the first at 0x00 and the second at
// 0x04, and constructs the member at 0x08 from the third with the constructor at VA 0x10d7cf20. The
// class and member names are invented; the offsets and the address are the binary's.

class UnkType_10d7cf20_05c0b0
{
public:
    UnkType_10d7cf20_05c0b0(int Value);
};

class UnkType_1095c0b0
{
public:
    UnkType_1095c0b0(int Arg0, int Arg1, int Arg2);

private:
    int unk_00;
    int unk_04;
    UnkType_10d7cf20_05c0b0 unk_08;
};

// UnkType_1095c0b0::UnkType_1095c0b0
UnkType_1095c0b0::UnkType_1095c0b0(int Arg0, int Arg1, int Arg2)
: unk_00(Arg0)
, unk_04(Arg1)
, unk_08(Arg2)
{
}

// Constructor at VA 0x1095e610 taking a byte: constructs the member at 0x08 with the constructor at
// VA 0x10d7ce90, then stores the byte at 0x00, clears the value at 0x04 and sets the one at 0x0c to
// 1. The class and member names are invented; the offsets, the constant and the address are the
// binary's.

class UnkType_10d7ce90_05e610
{
public:
    UnkType_10d7ce90_05e610();
};

class UnkType_1095e610
{
public:
    UnkType_1095e610(unsigned char Value);

private:
    unsigned char unk_00;
    int unk_04;
    UnkType_10d7ce90_05e610 unk_08;
    int unk_0c;
};

// UnkType_1095e610::UnkType_1095e610
UnkType_1095e610::UnkType_1095e610(unsigned char Value)
{
    unk_00 = Value;
    unk_04 = 0;
    unk_0c = 1;
}

// Constructor at VA 0x1095e640 taking a byte and a value: constructs the member at 0x08 with the
// constructor at VA 0x10d7ce90, stores the byte at 0x00, clears the value at 0x04, sets the one at
// 0x0c to 1 and passes the second argument to the method at VA 0x10d7cfe0 of the member at 0x08.
// The class and member names are invented; the offsets, the constant and the addresses are the
// binary's.

class UnkType_10d7ce90_05e640
{
public:
    UnkType_10d7ce90_05e640();
    void Unk_10d7cfe0(int Value);
};

class UnkType_1095e640
{
public:
    UnkType_1095e640(unsigned char Value, int Arg);

private:
    unsigned char unk_00;
    int unk_04;
    UnkType_10d7ce90_05e640 unk_08;
    int unk_0c;
};

// UnkType_1095e640::UnkType_1095e640
UnkType_1095e640::UnkType_1095e640(unsigned char Value, int Arg)
{
    unk_00 = Value;
    unk_04 = 0;
    unk_0c = 1;
    unk_08.Unk_10d7cfe0(Arg);
}

// Copy constructor at VA 0x1095e680: constructs the member at 0x08 with the constructor at VA
// 0x10d7ce90, copies the byte at 0x00 and the value at 0x04, passes the other object's member at
// 0x08 to the method at VA 0x10d7cfe0 of this one's, and copies the value at 0x0c. The class and
// member names are invented; the offsets and the addresses are the binary's.

class UnkType_10d7ce90_05e680
{
public:
    UnkType_10d7ce90_05e680();
    void Unk_10d7cfe0(const UnkType_10d7ce90_05e680& Other);
};

class UnkType_1095e680
{
public:
    UnkType_1095e680(const UnkType_1095e680& Other);

private:
    unsigned char unk_00;
    int unk_04;
    UnkType_10d7ce90_05e680 unk_08;
    int unk_0c;
};

// UnkType_1095e680::UnkType_1095e680
UnkType_1095e680::UnkType_1095e680(const UnkType_1095e680& Other)
{
    unk_00 = Other.unk_00;
    unk_04 = Other.unk_04;
    unk_08.Unk_10d7cfe0(Other.unk_08);
    unk_0c = Other.unk_0c;
}
