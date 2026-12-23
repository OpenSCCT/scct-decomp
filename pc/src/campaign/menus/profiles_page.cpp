// profiles_page.cpp -- functions at file offsets 0x25d7d0 to 0x25d830.

// The destructor at VA 0x10b5d7d0: it installs the class's virtual tables at 0x00, 0x08 and 0x10;
// when the byte at 0x40 is set it calls the member at VA 0x10b65820, clears the int at 0x44 and the
// byte at 0x41, sets the ints at 0x48 and 0x4c to -1, calls virtual slot 14 of the object the
// pointer at 0x50 refers to and clears the byte at 0x40. It then deletes that object through its
// virtual destructor, clears the pointer and runs the base destructor at VA 0x10b65af0. The class,
// method and member names are invented; the offsets, addresses and slot are the binary's.

class UnkType_10b5d7d0_Face0
{
public:
    virtual void VirtualSlot0();

private:
    int unk_04;
};

class UnkType_10b5d7d0_Face8
{
public:
    virtual void VirtualSlot0();

private:
    int unk_04;
};

class UnkType_10b5d7d0_Face10
{
public:
    virtual void VirtualSlot0();
};

class UnkType_10b5d7d0_Base : public UnkType_10b5d7d0_Face0,
                              public UnkType_10b5d7d0_Face8,
                              public UnkType_10b5d7d0_Face10
{
public:
    ~UnkType_10b5d7d0_Base();

    void Unk_10b65820();

private:
    unsigned char unk_14[0x40 - 0x14];
};

class UnkType_10b5d7d0_Item
{
public:
    virtual ~UnkType_10b5d7d0_Item();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
};

class UnkType_10b5d7d0 : public UnkType_10b5d7d0_Base
{
public:
    ~UnkType_10b5d7d0();

private:
    bool unk_40;
    bool unk_41;
    int unk_44;
    int unk_48;
    int unk_4c;
    UnkType_10b5d7d0_Item* unk_50;
};

// UnkType_10b5d7d0::~UnkType_10b5d7d0
UnkType_10b5d7d0::~UnkType_10b5d7d0()
{
    if ( unk_40 )
    {
        Unk_10b65820();
        unk_44 = 0;
        unk_41 = false;
        unk_48 = -1;
        unk_4c = -1;
        unk_50->VirtualSlot14();
        unk_40 = false;
    }
    delete unk_50;
    unk_50 = 0;
}

// A member function at VA 0x10b5d830: when the byte at 0x40 is already set it returns true;
// otherwise, when the member at VA 0x10b65b30 accepts its argument, it passes the argument to
// virtual slot 13 of the object the pointer at 0x50 refers to, calls the member at VA 0x10d2a530 of
// the object the pointer at 0x44 refers to with 1 and 1 and sets that object's byte at 0xb5. It
// stores and returns whether that happened. The class, method and member names are invented; the
// offsets, addresses and slot are the binary's.

class UnkType_10b5d830_Target
{
public:
    void Unk_10d2a530(int First, int Second);
    void Unk_10d2a830(int First, int Second, int Third);

    unsigned char unk_00[0xb5];
    bool unk_b5;
};

class UnkType_10b5d830_Item
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13(int Value);
};

class UnkType_10b5d830
{
public:
    bool Unk_10b65b30(int Value);
    bool Unk_10b5d830(int Value);

private:
    unsigned char unk_00[0x40];
    bool unk_40;
    unsigned char unk_41[3];
    UnkType_10b5d830_Target* unk_44;
    unsigned char unk_48[8];
    UnkType_10b5d830_Item* unk_50;
};

// UnkType_10b5d830::Unk_10b5d830
bool UnkType_10b5d830::Unk_10b5d830(int Value)
{
    if ( unk_40 )
    {
        return true;
    }
    bool Result = false;
    if ( Unk_10b65b30(Value) )
    {
        unk_50->VirtualSlot13(Value);
        Result = true;
        unk_44->Unk_10d2a530(1, 1);
        unk_44->unk_b5 = true;
    }
    unk_40 = Result;
    return Result;
}
