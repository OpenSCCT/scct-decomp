// do_core.cpp -- functions at file offsets 0x4bbd40 to 0x4c41b0.

// File offset 0x4bbd40, VA 0x10dbbd40: the destructor destroys the members at offsets 0x40, 0x2c
// and 0x18 (destructor at 0x10d9a410) and then the member at offset 4 (destructor at 0x10d98ee0).
// The class and member names are invented; the offset and the bytes are the binary's.

class UnkType_10dbbd40_Member
{
public:
    unsigned char unk_0[0x14];

    ~UnkType_10dbbd40_Member();
};

class UnkType_10dbbd40_Member2
{
public:
    unsigned char unk_0[0x14];

    ~UnkType_10dbbd40_Member2();
};

class UnkType_10dbbd40
{
public:
    int unk_0;
    UnkType_10dbbd40_Member unk_4;
    UnkType_10dbbd40_Member2 unk_18;
    UnkType_10dbbd40_Member2 unk_2c;
    UnkType_10dbbd40_Member2 unk_40;

    ~UnkType_10dbbd40();
};

// UnkType_10dbbd40::~UnkType_10dbbd40
UnkType_10dbbd40::~UnkType_10dbbd40()
{
}

// File offset 0x4bbe20, VA 0x10dbbe20: it calls the method at 0x10d998b0 on each of the members at
// offsets 0x18, 0x2c and 0x40. The class, method and member names are invented; the offset and the
// bytes are the binary's.

class UnkType_10dbbe20_Member
{
public:
    unsigned char unk_0[0x14];

    void Unk_10d998b0();
};

class UnkType_10dbbe20
{
public:
    unsigned char unk_0[0x18];
    UnkType_10dbbe20_Member unk_18;
    UnkType_10dbbe20_Member unk_2c;
    UnkType_10dbbe20_Member unk_40;

    void Unk_10dbbe20();
};

// UnkType_10dbbe20::Unk_10dbbe20
void UnkType_10dbbe20::Unk_10dbbe20()
{
    unk_18.Unk_10d998b0();
    unk_2c.Unk_10d998b0();
    unk_40.Unk_10d998b0();
}

// File offset 0x4c41b0, VA 0x10dc41b0: it passes 3 and the message "An error has been detected in
// the DOCore." to the cdecl function at 0x10d97ba0 and then sets the byte at offset 0x40. The
// class, function, method and member names are invented; the offset and the bytes are the binary's.

void Unk_10d97ba0(int Kind, const unsigned short* Message);

class UnkType_10dc41b0
{
public:
    unsigned char unk_0[0x40];
    bool unk_40;

    void Unk_10dc41b0();
};

// UnkType_10dc41b0::Unk_10dc41b0
void UnkType_10dc41b0::Unk_10dc41b0()
{
    Unk_10d97ba0(3, L"An error has been detected in the DOCore.");
    unk_40 = true;
}
