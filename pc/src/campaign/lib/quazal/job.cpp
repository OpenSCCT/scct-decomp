// job.cpp -- functions at file offsets 0x4c13b0 to 0x4c1540.

// File offset 0x4c13b0, VA 0x10dc13b0: the virtual destructor destroys the member at offset 0x24
// (destructor at 0x10ddd4f0) and the member at offset 0x10 (destructor at 0x10d7cf40) and then runs
// the base destructor at 0x10da4690. The class and member names are invented; the offset and the
// bytes are the binary's.

class UnkType_10dc13b0_Base
{
public:
    unsigned char unk_4[0xc];

    virtual ~UnkType_10dc13b0_Base();
};

class UnkType_10dc13b0_Member
{
public:
    unsigned char unk_0[0x14];

    ~UnkType_10dc13b0_Member();
};

class UnkType_10dc13b0_Member2
{
public:
    int unk_0;

    ~UnkType_10dc13b0_Member2();
};

class UnkType_10dc13b0 : public UnkType_10dc13b0_Base
{
public:
    UnkType_10dc13b0_Member unk_10;
    UnkType_10dc13b0_Member2 unk_24;

    virtual ~UnkType_10dc13b0();
};

// UnkType_10dc13b0::~UnkType_10dc13b0
UnkType_10dc13b0::~UnkType_10dc13b0()
{
}

// File offset 0x4c14d0, VA 0x10dc14d0: it stores State at offset 0x18 and, when State is 4 and the
// callback at offset 8 is set, calls the callback with the object and the address of the member at
// offset 0xc. The class, method, member and parameter names are invented; the offset and the bytes
// are the binary's.

class UnkType_10dc14d0;
typedef void (*UnkType_10dc14d0_Callback)(UnkType_10dc14d0* Item, int* Data);

class UnkType_10dc14d0
{
public:
    int unk_0;
    int unk_4;
    UnkType_10dc14d0_Callback unk_8;
    int unk_c;
    int unk_10;
    int unk_14;
    int unk_18;

    void Unk_10dc14d0(int State);
};

// UnkType_10dc14d0::Unk_10dc14d0
void UnkType_10dc14d0::Unk_10dc14d0(int State)
{
    unk_18 = State;
    if ( State == 4 && unk_8 != 0 )
    {
        unk_8(this, &unk_c);
    }
}

// Thiscall at VA 0x10dc1540: stores the address of the function at VA 0x10dc1520 at offset 8 and
// its argument at offset 0x0c. All names are invented.

void Unk_10dc1520();

class UnkType_10dc1540
{
public:
    void Unk_10dc1540(int Value);

private:
    int unk_00;
    int unk_04;
    void (*unk_08)();
    int unk_0c;
};

// UnkType_10dc1540::Unk_10dc1540
void UnkType_10dc1540::Unk_10dc1540(int Value)
{
    unk_08 = Unk_10dc1520;
    unk_0c = Value;
}
