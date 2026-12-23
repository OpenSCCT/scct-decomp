// wizard_dialog.cpp -- functions at file offsets 0x12e80 to 0x13390.

// Method at VA 0x10912e80: when the pointer array at 0x2d4 (count at 0x2d8) is not empty and
// virtual slot 62 (vtable offset 0xf8) of its last object returns nonzero, passes what virtual slot
// 60 (offset 0xf0) of that object returns, when it is set, to this object's virtual slot 59 (offset
// 0xec). The class, member and method names are invented; the offsets and the slots are the
// binary's.

class UnkType_10912e80_Item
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
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual int VirtualSlot60();
    virtual void VirtualSlot61();
    virtual int VirtualSlot62();
};

class UnkType_10912e80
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
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59(int Value);

    void Unk_10912e80();

private:
    unsigned char unk_004[0x2d4 - 0x004];
    UnkType_10912e80_Item** unk_2d4;
    int unk_2d8;
};

// UnkType_10912e80::Unk_10912e80
void UnkType_10912e80::Unk_10912e80()
{
    if ( unk_2d8 && unk_2d4[unk_2d8 - 1]->VirtualSlot62() )
    {
        int Value = unk_2d4[unk_2d8 - 1]->VirtualSlot60();
        if ( Value )
        {
            VirtualSlot59(Value);
        }
    }
}

// Method at VA 0x10913390: deletes each object in the pointer array at 0x2d4 (count at 0x2d8) that
// exists through its virtual destructor (slot 1), then calls the method at VA 0x1090ec40. The
// class, member and method names are invented; the offsets, the slot and the address are the
// binary's.

class UnkType_10913390_Item
{
public:
    virtual void VirtualSlot0();
    virtual ~UnkType_10913390_Item();
};

class UnkType_10913390
{
public:
    void Unk_10913390();
    void Unk_1090ec40();

private:
    unsigned char unk_000[0x2d4];
    UnkType_10913390_Item** unk_2d4;
    int unk_2d8;
};

// UnkType_10913390::Unk_10913390
void UnkType_10913390::Unk_10913390()
{
    for ( int i = 0; i < unk_2d8; i++ )
    {
        delete unk_2d4[i];
    }
    Unk_1090ec40();
}
