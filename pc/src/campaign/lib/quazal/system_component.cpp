// system_component.cpp -- functions at file offsets 0x4adb90 to 0x4ae3a0.

// File offset 0x4adb90, VA 0x10dadb90: it holds a local object built with the constructor at
// 0x10d97ff0 from 2 while it passes Value to the virtual method in slot 6, then destroys it with
// the destructor at 0x10d98020. The class, method, variable and parameter names are invented; the
// offset and the bytes are the binary's.

class UnkType_10dadb90_Guard
{
public:
    int unk_0;

    UnkType_10dadb90_Guard(int Kind);
    ~UnkType_10dadb90_Guard();
};

class UnkType_10dadb90
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6(int Value);

    void Unk_10dadb90(int Value);
};

// UnkType_10dadb90::Unk_10dadb90
void UnkType_10dadb90::Unk_10dadb90(int Value)
{
    UnkType_10dadb90_Guard Guard(2);

    VirtualSlot6(Value);
}

// Thiscall at VA 0x10dade80: when the byte at offset 8 is set, calls the method at VA 0x10dad960 of
// the object at offset 0 with the dword at offset 4. All names are invented.

class UnkType_10dad960
{
public:
    void Unk_10dad960(int Value);
};

class UnkType_10dade80
{
public:
    void Unk_10dade80();

private:
    UnkType_10dad960* unk_00;
    int unk_04;
    bool unk_08;
};

// UnkType_10dade80::Unk_10dade80
void UnkType_10dade80::Unk_10dade80()
{
    if (unk_08) {
        unk_00->Unk_10dad960(unk_04);
    }
}

// File offset 0x4adea0, VA 0x10dadea0: the virtual destructor clears the int at offset 0x14 when it
// is set, destroys the member at offset 8 with the destructor at 0x10d7cf40 and runs the base
// destructor at 0x10da4690. The class and member names are invented; the offset and the bytes are
// the binary's.

class UnkType_10dadea0_Base
{
public:
    int unk_4;

    virtual ~UnkType_10dadea0_Base();
};

class UnkType_10dadea0_Member
{
public:
    unsigned char unk_0[0xc];

    ~UnkType_10dadea0_Member();
};

class UnkType_10dadea0 : public UnkType_10dadea0_Base
{
public:
    UnkType_10dadea0_Member unk_8;
    int unk_14;

    virtual ~UnkType_10dadea0();
};

// UnkType_10dadea0::~UnkType_10dadea0
UnkType_10dadea0::~UnkType_10dadea0()
{
    if ( unk_14 != 0 )
    {
        unk_14 = 0;
    }
}

// File offset 0x4ae350, VA 0x10dae350: it passes the object to the cdecl function at 0x10d80050 and
// then calls the method at 0x10da4820 with 0. The class, function and method names are invented;
// the offset and the bytes are the binary's.

class UnkType_10dae350;

void Unk_10d80050(UnkType_10dae350* Item);

class UnkType_10dae350
{
public:
    void Unk_10da4820(int Value);
    void Unk_10dae350();
};

// UnkType_10dae350::Unk_10dae350
void UnkType_10dae350::Unk_10dae350()
{
    Unk_10d80050(this);
    Unk_10da4820(0);
}

// File offset 0x4ae370, VA 0x10dae370: it passes the object to the cdecl function at 0x10d80070 and
// then calls the method at 0x10da4820 with 1. The class, function and method names are invented;
// the offset and the bytes are the binary's.

class UnkType_10dae370;

void Unk_10d80070(UnkType_10dae370* Item);

class UnkType_10dae370
{
public:
    void Unk_10da4820(int Value);
    void Unk_10dae370();
};

// UnkType_10dae370::Unk_10dae370
void UnkType_10dae370::Unk_10dae370()
{
    Unk_10d80070(this);
    Unk_10da4820(1);
}

// File offset 0x4ae3a0, VA 0x10dae3a0: the constructor runs the base constructor at 0x10da4770 with
// Value and installs the vtable at 0x1113f680. The class and parameter names are invented; the
// offset and the bytes are the binary's.

class UnkType_10dae3a0_Base
{
public:
    UnkType_10dae3a0_Base(int Value);

    virtual void VirtualSlot0();
};

class UnkType_10dae3a0 : public UnkType_10dae3a0_Base
{
public:
    UnkType_10dae3a0(int Value);

    virtual void VirtualSlot0();
};

// UnkType_10dae3a0::UnkType_10dae3a0
UnkType_10dae3a0::UnkType_10dae3a0(int Value)
    : UnkType_10dae3a0_Base(Value)
{
}
