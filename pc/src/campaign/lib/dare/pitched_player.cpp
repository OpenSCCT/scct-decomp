// pitched_player.cpp -- functions at file offsets 0x76ac40 to 0x76ad50.

// Thiscall method at VA 0x1106ac40: calls the method at VA 0x1105eef0 on the object at 0x68, then
// the method at VA 0x11067db0 on the object at 0x70. All names are invented.

class UnkType_1105eef0
{
public:
    void Unk_1105eef0();
};

class UnkType_11067db0
{
public:
    void Unk_11067db0();
};

class UnkType_1106ac40
{
public:
    void Unk_1106ac40();

private:
    int unk_00[26];
    UnkType_1105eef0* unk_68;
    int unk_6c;
    UnkType_11067db0* unk_70;
};

// UnkType_1106ac40::Unk_1106ac40
void UnkType_1106ac40::Unk_1106ac40()
{
    unk_68->Unk_1105eef0();
    unk_70->Unk_11067db0();
}

// File offset 0x76ac60, VA 0x1106ac60: it calls the method at VA 0x1105ef00 on the object at 0x68
// and the method at VA 0x11067df0 on the object at 0x70, each only when its pointer is set. The
// class, method and member names are invented; the offsets and the addresses are the binary's.

class UnkType_1106ac60_First
{
public:
    void Unk_1105ef00();
};

class UnkType_1106ac60_Second
{
public:
    void Unk_11067df0();
};

class UnkType_1106ac60
{
public:
    void Unk_1106ac60();

    unsigned char unk_0[0x68];
    UnkType_1106ac60_First* unk_68;
    int unk_6c;
    UnkType_1106ac60_Second* unk_70;
};

// UnkType_1106ac60::Unk_1106ac60
void UnkType_1106ac60::Unk_1106ac60()
{
    if ( unk_68 != 0 )
    {
        unk_68->Unk_1105ef00();
    }
    if ( unk_70 != 0 )
    {
        unk_70->Unk_11067df0();
    }
}

// File offset 0x76ad50, VA 0x1106ad50: a constructor: it runs the base constructor at VA
// 0x11062f40, zeroes the words at 0x68, 0x6c, 0x70 and 0x4, installs the vtable at VA 0x11176958,
// stores -1 at 0x64 and the address of the function at VA 0x1106ace0 at 0x44. The class names are
// invented; the offsets and the addresses are the binary's.

void Unk_1106ace0(void* Object);

class UnkType_1106ad50_Base
{
public:
    UnkType_1106ad50_Base();
    virtual ~UnkType_1106ad50_Base();

    int unk_4;
    unsigned char unk_8[0x44 - 0x8];
    void (*unk_44)(void* Object);
    unsigned char unk_48[0x64 - 0x48];
    int unk_64;
};

class UnkType_1106ad50 : public UnkType_1106ad50_Base
{
public:
    UnkType_1106ad50();
    virtual ~UnkType_1106ad50();

    int unk_68;
    int unk_6c;
    int unk_70;
};

// UnkType_1106ad50::UnkType_1106ad50
UnkType_1106ad50::UnkType_1106ad50()
{
    unk_68 = 0;
    unk_6c = 0;
    unk_70 = 0;
    unk_4 = 0;
    unk_64 = -1;
    unk_44 = Unk_1106ace0;
}
