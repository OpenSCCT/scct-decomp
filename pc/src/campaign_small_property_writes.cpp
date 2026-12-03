// campaign_small_property_writes.cpp -- simple field updates
class UnkType_10c174b0
{
public:
    unsigned char Unknown00[0x36c];
    unsigned int Field36c;
    void Unk_10c174b0();
};

void UnkType_10c174b0::Unk_10c174b0()
{
    Field36c = 0;
}

class UnkType_10ff1a30
{
public:
    unsigned char Unknown00[0x100];
    void* Field100;
    void Unk_10ff1a30();
};

void UnkType_10ff1a30::Unk_10ff1a30()
{
    Field100 = reinterpret_cast<void*>(0x1114bc90);
}

class UnkType_10e10ec0
{
public:
    void* VTable;
    unsigned int Unknown04;
    unsigned int Field08;
    void Unk_10e10ec0();
};

void UnkType_10e10ec0::Unk_10e10ec0()
{
    Field08 = 0;
    VTable = reinterpret_cast<void*>(0x110c1d60);
}

class UnkType_10d4a690
{
public:
    void* VTable;
    unsigned short Field04;
    void Unk_10d4a690();
};

void UnkType_10d4a690::Unk_10d4a690()
{
    VTable = reinterpret_cast<void*>(0x1113e6f0);
    Field04 = 0;
}

class UnkType_11067230
{
public:
    unsigned char Unknown00[0x14];
    unsigned int Field14;
    unsigned int Unknown18;
    unsigned int Field1c;
    void Unk_11067230();
};

void UnkType_11067230::Unk_11067230()
{
    Field1c = 0;
    Field14 = 0xfffe0000;
}

class UnkType_1105ae20
{
public:
    unsigned char Unknown00[4];
    unsigned int Field04;
    void Unk_1105ae20();
};

void UnkType_1105ae20::Unk_1105ae20()
{
    if (Field04 != 0x14)
    {
        Field04 = 0x13;
    }
}

class UnkType_1105ef00
{
public:
    unsigned char Unknown00[8];
    unsigned int Field08;
    void Unk_1105ef00();
};

void UnkType_1105ef00::Unk_1105ef00()
{
    if (Field08 == 1)
    {
        Field08 = 0;
    }
}

class UnkType_10bf6720
{
public:
    unsigned char Unknown00[0x30];
    unsigned int Flags;
    int Unk_10bf6720(int First, int Second, int Third, int Fourth);
};

int UnkType_10bf6720::Unk_10bf6720(int First, int Second, int Third, int Fourth)
{
    Flags &= 0xffffff7f;
    return 0;
}
