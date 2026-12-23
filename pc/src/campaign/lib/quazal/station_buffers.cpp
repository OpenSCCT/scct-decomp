// station_buffers.cpp -- functions at file offsets 0x4ab3e0 to 0x4ab520.

// File offset 0x4ab3e0, VA 0x10dab3e0: the constructor runs the base constructor at 0x10d9d560 and
// clears the int at offset 4 and the short at offset 0. The class and member names are invented;
// the offset and the bytes are the binary's.

class UnkType_10dab3e0_Base
{
public:
    UnkType_10dab3e0_Base();
};

class UnkType_10dab3e0 : public UnkType_10dab3e0_Base
{
public:
    short unk_0;
    int unk_4;

    UnkType_10dab3e0();
};

// UnkType_10dab3e0::UnkType_10dab3e0
UnkType_10dab3e0::UnkType_10dab3e0()
{
    unk_4 = 0;
    unk_0 = 0;
}

// Destructor at VA 0x10dab4f0 of a class with two members at 0 and 0x30, each destroyed by the
// destructor at VA 0x10d9d610. All names are invented.

class UnkType_10d9d610
{
public:
    ~UnkType_10d9d610();

private:
    unsigned char unk_00[0x30];
};

class UnkType_10dab4f0
{
public:
    ~UnkType_10dab4f0();

private:
    UnkType_10d9d610 unk_00;
    UnkType_10d9d610 unk_30;
};

// UnkType_10dab4f0::~UnkType_10dab4f0
UnkType_10dab4f0::~UnkType_10dab4f0()
{
}

// File offset 0x4ab520, VA 0x10dab520: it builds a local object with the constructor at 0x10d9ef20,
// passes it to the method at 0x10d9ea80 and destroys it with the destructor at 0x10d9d610. The
// class, method and variable names are invented; the offset and the bytes are the binary's.

class UnkType_10dab520_Local
{
public:
    unsigned char unk_0[0x30];

    UnkType_10dab520_Local();
    ~UnkType_10dab520_Local();
};

class UnkType_10dab520
{
public:
    void Unk_10d9ea80(const UnkType_10dab520_Local& Value);
    void Unk_10dab520();
};

// UnkType_10dab520::Unk_10dab520
void UnkType_10dab520::Unk_10dab520()
{
    UnkType_10dab520_Local Value;

    Unk_10d9ea80(Value);
}
