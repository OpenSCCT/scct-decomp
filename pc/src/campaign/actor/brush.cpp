// brush.cpp -- virtual function 63 of ABrush.

// File offset 0x90120, VA 0x10990120: it returns the word at offset 0x190 when that word is
// nonzero. Otherwise it returns the word at offset 0x40 of the object that the pointer at offset
// 0x38 of the object at offset 0x7c designates, or 0 when that pointer is null. Its argument is not
// used. The class and struct names are invented; the offset and the bytes are the binary's.

struct UnkType_10990120_Target
{
    unsigned char unk_00[0x40];     // not read by this function
    int unk_40;
};

struct UnkType_10990120_Mid
{
    unsigned char unk_00[0x38];     // not read by this function
    UnkType_10990120_Target *unk_38;
};

class UnkType_10990120
{
public:
    int UnkGetValue(int Unused) const;

private:
    unsigned char unk_00[0x7c];     // not read by this function
    UnkType_10990120_Mid *unk_7c;
    unsigned char unk_80[0x110];    // not read by this function
    int unk_190;
};

// UnkType_10990120::UnkGetValue
int UnkType_10990120::UnkGetValue(int Unused) const
{
    if ( unk_190 != 0 )
    {
        return unk_190;
    }
    if ( unk_7c->unk_38 != 0 )
    {
        return unk_7c->unk_38->unk_40;
    }
    return 0;
}

// Destructor of the class at VA 0x10993c40: installs its vtable (VA 0x110c4470), calls the method
// at VA 0x10cd7a30, then runs the base class destructor at VA 0x1092ad20. The class and method
// names are invented; the addresses are the binary's.

class UnkType_10993c40_1092ad20
{
public:
    virtual ~UnkType_10993c40_1092ad20();
};

class UnkType_10993c40 : public UnkType_10993c40_1092ad20
{
public:
    ~UnkType_10993c40();
    void Unk_10cd7a30();
};

// UnkType_10993c40::~UnkType_10993c40
UnkType_10993c40::~UnkType_10993c40()
{
    Unk_10cd7a30();
}

// Method at VA 0x10995dd0: calls the method at VA 0x109957c0, then, if the pointer at 0x190 is set,
// the method at VA 0x1097e310 on the object it points to. The class, member and method names are
// invented; the offsets and the addresses are the binary's.

class UnkType_10995dd0_1097e310
{
public:
    void Unk_1097e310();
};

class UnkType_10995dd0
{
public:
    void Unk_10995dd0();
    void Unk_109957c0();

private:
    unsigned char unk_000[0x190];
    UnkType_10995dd0_1097e310* unk_190;
};

// UnkType_10995dd0::Unk_10995dd0
void UnkType_10995dd0::Unk_10995dd0()
{
    Unk_109957c0();
    if ( unk_190 )
    {
        unk_190->Unk_1097e310();
    }
}
