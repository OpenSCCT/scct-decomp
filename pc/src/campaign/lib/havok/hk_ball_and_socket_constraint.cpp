// hk_ball_and_socket_constraint.cpp -- functions at file offsets 0x55b2b0 to 0x55bc60.

// Thiscall method at VA 0x10e5b2b0: takes a value from the fifth virtual method of the object at
// 0x20 and calls its seventh, then passes its two arguments with that value to the cdecl function
// at VA 0x110133a0 before and after calling the function at VA 0x11013350 (with the members at 0x24
// and 0x28) and the tenth virtual method of the object, and ends with the function at VA
// 0x11013380. All names are invented.

void Unk_110133a0(int First, int Second, int Value, int Size);

void Unk_11013350(int First, int Second, int Third);

void Unk_11013380(int Value);

class UnkType_10e5b2b0_Device
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual int VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void VirtualSlot9(int First, int Second);
};

class UnkType_10e5b2b0
{
public:
    void Unk_10e5b2b0(int First, int Second);

private:
    int unk_00[8];
    UnkType_10e5b2b0_Device* unk_20;
    int unk_24;
    int unk_28;
};

// UnkType_10e5b2b0::Unk_10e5b2b0
void UnkType_10e5b2b0::Unk_10e5b2b0(int First, int Second)
{
    int Value = unk_20->VirtualSlot5();
    unk_20->VirtualSlot6();
    Unk_110133a0(First, Second, Value, 8);
    Unk_11013350(unk_24, unk_28, Second);
    unk_20->VirtualSlot9(First, Second);
    Unk_110133a0(First, Second, Value, 8);
    Unk_11013380(Second);
}

// Constructor at VA 0x10e5bc60: runs the base class constructor at VA 0x10e6d1a0 with the record it
// is given, installs this class's two vtables (VA 0x1114cba8 and, for the base part at 0x08, VA
// 0x1114cb98), constructs the three cleared pairs at 0x40 and copies the record's words at
// 0x10-0x2f to 0x20-0x3f. The class names are invented; the addresses are the binary's.

struct UnkType_10e5bc60_Record
{
    int unk_00[4];
    int unk_10;
    int unk_14;
    int unk_18;
    int unk_1c;
    int unk_20;
    int unk_24;
    int unk_28;
    int unk_2c;
};

struct UnkType_10e5bc60_Pair
{
    // UnkType_10e5bc60_Pair::UnkType_10e5bc60_Pair
    UnkType_10e5bc60_Pair()
        : unk_00(0), unk_04(0)
    {
    }

    int unk_00;
    int unk_04;
};

class UnkType_10e5bc60_Base0
{
public:
    virtual void VirtualSlot0();

private:
    int unk_04;
};

class UnkType_10e5bc60_Base8
{
public:
    virtual void VirtualSlot0();

private:
    int unk_0c[5];
};

class UnkType_10e5bc60_10e6d1a0 : public UnkType_10e5bc60_Base0, public UnkType_10e5bc60_Base8
{
public:
    UnkType_10e5bc60_10e6d1a0(const UnkType_10e5bc60_Record& Record);
};

class UnkType_10e5bc60 : public UnkType_10e5bc60_10e6d1a0
{
public:
    UnkType_10e5bc60(const UnkType_10e5bc60_Record& Record);

private:
    int unk_20;
    int unk_24;
    int unk_28;
    int unk_2c;
    int unk_30;
    int unk_34;
    int unk_38;
    int unk_3c;
    UnkType_10e5bc60_Pair unk_40[3];
};

// UnkType_10e5bc60::UnkType_10e5bc60
UnkType_10e5bc60::UnkType_10e5bc60(const UnkType_10e5bc60_Record& Record)
    : UnkType_10e5bc60_10e6d1a0(Record)
{
    unk_20 = Record.unk_10;
    unk_24 = Record.unk_14;
    unk_28 = Record.unk_18;
    unk_2c = Record.unk_1c;
    unk_30 = Record.unk_20;
    unk_34 = Record.unk_24;
    unk_38 = Record.unk_28;
    unk_3c = Record.unk_2c;
}
