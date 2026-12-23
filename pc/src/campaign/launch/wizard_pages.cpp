// wizard_pages.cpp -- functions at file offsets 0x1c8f0 to 0x1ca00.

// Method at VA 0x1091c8f0: if virtual slot 18 (vtable offset 0x48) returns an object, calls the
// slot again and returns the value at 0x5c of the object it returns; otherwise returns 0. The
// class, member and method names are invented; the slot and the offset are the binary's.

class UnkType_1091c8f0_Result
{
public:
    unsigned char unk_00[0x5c];
    int unk_5c;
};

class UnkType_1091c8f0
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
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual UnkType_1091c8f0_Result* VirtualSlot18();

    int Unk_1091c8f0();
};

// UnkType_1091c8f0::Unk_1091c8f0
int UnkType_1091c8f0::Unk_1091c8f0()
{
    if ( VirtualSlot18() )
    {
        return VirtualSlot18()->unk_5c;
    }
    return 0;
}

// Constructor at VA 0x1091ca00 of a class whose vtable is at VA 0x110ba9c0: runs the inline
// constructor of its base class, which runs the base constructor at VA 0x1091c7c0 and clears the
// values at 0xf4-0x100. The class and member names are invented; the offsets and the addresses are
// the binary's.

class UnkType_1091ca00_Base
{
public:
    UnkType_1091ca00_Base();
    virtual void VirtualSlot0();

private:
    unsigned char unk_04[0xf0];
};

class UnkType_1091c7c0_01ca00 : public UnkType_1091ca00_Base
{
public:
    UnkType_1091c7c0_01ca00()
    : unk_f4(0)
    , unk_f8(0)
    , unk_fc(0)
    , unk_100(0)
    {
    }

    virtual void VirtualSlot0();

private:
    int unk_f4;
    int unk_f8;
    int unk_fc;
    int unk_100;
};

class UnkType_1091ca00 : public UnkType_1091c7c0_01ca00
{
public:
    UnkType_1091ca00();
    virtual void VirtualSlot0();
};

// UnkType_1091ca00::UnkType_1091ca00
UnkType_1091ca00::UnkType_1091ca00()
{
}
