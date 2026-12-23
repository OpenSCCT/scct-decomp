// job_execute_delayed_operation.cpp -- functions at file offsets 0x4dbdc0 to 0x4dc010.

// File offset 0x4dbdc0, VA 0x10ddbdc0: the constructor runs the base constructor at 0x10dc1560 with
// Value, installs the vtable at 0x11146794, calls the method at 0x10dc14d0 with 0 and stores Extra
// at offset 0x1c. The class, method, member and parameter names are invented; the offset and the
// bytes are the binary's.

class UnkType_10ddbdc0_Base
{
public:
    unsigned char unk_4[0x18];

    UnkType_10ddbdc0_Base(int Value);

    virtual void VirtualSlot0();

    void Unk_10dc14d0(int State);
};

class UnkType_10ddbdc0 : public UnkType_10ddbdc0_Base
{
public:
    int unk_1c;

    UnkType_10ddbdc0(int Value, int Extra);

    virtual void VirtualSlot0();
};

// UnkType_10ddbdc0::UnkType_10ddbdc0
UnkType_10ddbdc0::UnkType_10ddbdc0(int Value, int Extra)
    : UnkType_10ddbdc0_Base(Value)
{
    Unk_10dc14d0(0);
    unk_1c = Extra;
}

// File offset 0x4dbee0, VA 0x10ddbee0: it passes the object to the method at 0x10db00e0 of what the
// function at 0x10daf690 returns and then sets the byte at offset 0x88. The class, function, method
// and member names are invented; the offset and the bytes are the binary's.

class UnkType_10ddbee0;

class UnkType_10ddbee0_Callee
{
public:
    void Unk_10db00e0(UnkType_10ddbee0* Item);
};

UnkType_10ddbee0_Callee* Unk_10daf690();

class UnkType_10ddbee0
{
public:
    unsigned char unk_0[0x88];
    bool unk_88;

    void Unk_10ddbee0();
};

// UnkType_10ddbee0::Unk_10ddbee0
void UnkType_10ddbee0::Unk_10ddbee0()
{
    Unk_10daf690()->Unk_10db00e0(this);
    unk_88 = true;
}

// File offset 0x4dc010, VA 0x10ddc010: the virtual destructor deletes the object at offset 0x64, if
// any, through its virtual destructor and clears the pointer, then runs the base destructor at
// 0x10dc13b0. The class and member names are invented; the offset and the bytes are the binary's.

class UnkType_10ddc010_Item
{
public:
    virtual ~UnkType_10ddc010_Item();
};

class UnkType_10ddc010_Base
{
public:
    unsigned char unk_4[0x60];

    virtual ~UnkType_10ddc010_Base();
};

class UnkType_10ddc010 : public UnkType_10ddc010_Base
{
public:
    UnkType_10ddc010_Item* unk_64;

    virtual ~UnkType_10ddc010();
};

// UnkType_10ddc010::~UnkType_10ddc010
UnkType_10ddc010::~UnkType_10ddc010()
{
    if ( unk_64 != 0 )
    {
        delete unk_64;
        unk_64 = 0;
    }
}
