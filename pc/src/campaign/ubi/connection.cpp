// connection.cpp -- functions at file offsets 0x610870 to 0x728870.

// Thiscall method at VA 0x10f10870: deletes the object at 0x04 through its virtual destructor and
// clears the pointer. The class and method names are invented.

class UnkType_10f10870_04
{
public:
    virtual ~UnkType_10f10870_04();
};

class UnkType_10f10870
{
public:
    void Unk_10f10870();

private:
    int unk_00;
    UnkType_10f10870_04* unk_04;
};

// UnkType_10f10870::Unk_10f10870
void UnkType_10f10870::Unk_10f10870()
{
    delete unk_04;
    unk_04 = 0;
}

// Thiscall method at VA 0x10f10960: when the pointer at 0x04 is set, deletes that object through
// its virtual destructor and clears the pointer; returns true. The class and method names are
// invented.

class UnkType_10f10960_04
{
public:
    virtual ~UnkType_10f10960_04();
};

class UnkType_10f10960
{
public:
    bool Unk_10f10960();

private:
    int unk_00;
    UnkType_10f10960_04* unk_04;
};

// UnkType_10f10960::Unk_10f10960
bool UnkType_10f10960::Unk_10f10960()
{
    if ( unk_04 )
    {
        delete unk_04;
        unk_04 = 0;
    }
    return true;
}

// File offset 0x721180, VA 0x11021180: when the flag at 0x54 is set it calls the methods at VA
// 0x11021080 and VA 0x1101fb20 and clears the flag; it always returns true. The class, method and
// member names are invented; the offsets and the addresses are the binary's.

class UnkType_11021180
{
public:
    void Unk_1101fb20();
    void Unk_11021080();
    bool Unk_11021180();

    unsigned char unk_0[0x54];
    bool unk_54;
};

// UnkType_11021180::Unk_11021180
bool UnkType_11021180::Unk_11021180()
{
    if ( unk_54 )
    {
        Unk_11021080();
        Unk_1101fb20();
        unk_54 = false;
    }
    return true;
}

// File offset 0x728870, VA 0x11028870: when the word at 0x134 of the object at 0x6c is 4 it calls
// the methods at VA 0x11021080 and VA 0x11028490; it then clears the flag at 0x54 and returns true.
// The class, method and member names are invented; the offsets and the addresses are the binary's.

struct UnkType_11028870_Object
{
    unsigned char unk_0[0x134];
    int unk_134;
};

class UnkType_11028870
{
public:
    void Unk_11021080();
    void Unk_11028490();
    bool Unk_11028870();

    unsigned char unk_0[0x54];
    bool unk_54;
    unsigned char unk_55[0x6c - 0x55];
    UnkType_11028870_Object* unk_6c;
};

// UnkType_11028870::Unk_11028870
bool UnkType_11028870::Unk_11028870()
{
    if ( unk_6c->unk_134 == 4 )
    {
        Unk_11021080();
        Unk_11028490();
    }
    unk_54 = false;
    return true;
}
