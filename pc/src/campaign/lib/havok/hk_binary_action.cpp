// hk_binary_action.cpp -- functions at file offsets 0x718c00 to 0x718c60.

// Constructor at VA 0x11018c00: constructs the 4-byte member at 0x00 with the constructor at VA
// 0x10e681e0, then clears the members at 0x04 and 0x08. The class names are invented; the offsets
// and addresses are the binary's.

class UnkType_10e681e0
{
public:
    UnkType_10e681e0();

private:
    int unk_00;
};

class UnkType_11018c00
{
public:
    UnkType_11018c00();

private:
    UnkType_10e681e0 unk_00;
    int unk_04;
    int unk_08;
};

// UnkType_11018c00::UnkType_11018c00
UnkType_11018c00::UnkType_11018c00()
{
    unk_04 = 0;
    unk_08 = 0;
}

// File offset 0x718c30, VA 0x11018c30: for each of the objects at 0x18 and 0x1c that is set it
// increments the object's short at 0x6 and passes this object to its method at VA 0x10e50290. The
// class, method and member names are invented; the offsets and the callee's address are the
// binary's.

class UnkType_11018c30;

class UnkType_11018c30_Object
{
public:
    void Unk_10e50290(UnkType_11018c30* Owner);

    int unk_0;
    short unk_4;
    short unk_6;
};

class UnkType_11018c30
{
public:
    void Unk_11018c30();

    unsigned char unk_0[0x18];
    UnkType_11018c30_Object* unk_18;
    UnkType_11018c30_Object* unk_1c;
};

// UnkType_11018c30::Unk_11018c30
void UnkType_11018c30::Unk_11018c30()
{
    if ( unk_18 != 0 )
    {
        ++unk_18->unk_6;
        unk_18->Unk_10e50290(this);
    }
    if ( unk_1c != 0 )
    {
        ++unk_1c->unk_6;
        unk_1c->Unk_10e50290(this);
    }
}

// File offset 0x718c60, VA 0x11018c60: it fills the record it is given: the base class's method at
// VA 0x10e6d2a0 writes its first word, and it then copies the words at 0x18 and 0x1c into the
// record's words at 0x4 and 0x8. The class, method and member names are invented; the offsets and
// the callee's address are the binary's.

struct UnkType_11018c60_Record
{
    int unk_0;
    int unk_4;
    int unk_8;
};

class UnkType_11018c60_Base
{
public:
    void Unk_10e6d2a0(UnkType_11018c60_Record* Record);

    unsigned char unk_0[0x14];
    int unk_14;
};

class UnkType_11018c60 : public UnkType_11018c60_Base
{
public:
    void Unk_11018c60(UnkType_11018c60_Record* Record);

    int unk_18;
    int unk_1c;
};

// UnkType_11018c60::Unk_11018c60
void UnkType_11018c60::Unk_11018c60(UnkType_11018c60_Record* Record)
{
    Unk_10e6d2a0(Record);
    Record->unk_4 = unk_18;
    Record->unk_8 = unk_1c;
}
