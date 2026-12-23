// shader_settings_page.cpp -- functions at file offsets 0x25a9b0 to 0x25aef0.

// The constructor at VA 0x10b5a9b0 taking an int: it runs the base constructor at VA 0x10b65a90
// with the int, installs the class's virtual tables at 0x00, 0x08 and 0x10, clears the ints at 0x40
// to 0x78 and clears the byte at 0x7c. The class and member names are invented; the offsets and
// addresses are the binary's.

class UnkType_10b5a9b0_Face0
{
public:
    virtual void VirtualSlot0();

private:
    int unk_04;
};

class UnkType_10b5a9b0_Face8
{
public:
    virtual void VirtualSlot0();

private:
    int unk_04;
};

class UnkType_10b5a9b0_Face10
{
public:
    virtual void VirtualSlot0();
};

class UnkType_10b5a9b0_Base : public UnkType_10b5a9b0_Face0,
                             public UnkType_10b5a9b0_Face8,
                             public UnkType_10b5a9b0_Face10
{
public:
    UnkType_10b5a9b0_Base(int Value);

private:
    unsigned char unk_14[0x40 - 0x14];
};

class UnkType_10b5a9b0 : public UnkType_10b5a9b0_Base
{
public:
    UnkType_10b5a9b0(int Value);

private:
    int unk_40;
    int unk_44;
    int unk_48;
    int unk_4c;
    int unk_50;
    int unk_54;
    int unk_58;
    int unk_5c;
    int unk_60;
    int unk_64;
    int unk_68;
    int unk_6c;
    int unk_70;
    int unk_74;
    int unk_78;
    bool unk_7c;
};

// UnkType_10b5a9b0::UnkType_10b5a9b0
UnkType_10b5a9b0::UnkType_10b5a9b0(int Value)
    : UnkType_10b5a9b0_Base(Value),
      unk_40(0),
      unk_44(0),
      unk_48(0),
      unk_4c(0),
      unk_50(0),
      unk_54(0),
      unk_58(0),
      unk_5c(0),
      unk_60(0),
      unk_64(0),
      unk_68(0),
      unk_6c(0),
      unk_70(0),
      unk_74(0),
      unk_78(0),
      unk_7c(false)
{
}

// A member function at VA 0x10b5aef0: for each of the objects the pointers at 0x44, 0x50, 0x4c and
// 0x48 refer to, in that order, when bit 1 of the object's byte at 0x4c differs from its byte at
// 0x50, it passes the bit to the object's virtual slot 7 and passes the object to its own virtual
// slot 3. The class, method and member names are invented; the offsets and slots are the binary's.

class UnkType_10b5aef0_Item
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7(bool Value);

    unsigned char unk_04[0x4c - 0x04];
    unsigned char unk_4c : 1;
    unsigned char unk_4c_1 : 1;
    unsigned char unk_4d[0x50 - 0x4d];
    bool unk_50;
};

class UnkType_10b5aef0
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3(UnkType_10b5aef0_Item* Item);

    // guess: brings an item up to date (an inline helper; name invented)
    void Update(UnkType_10b5aef0_Item* Item)
    {
        bool Value = Item->unk_4c_1;
        if ( Value != Item->unk_50 )
        {
            Item->VirtualSlot7(Value);
            VirtualSlot3(Item);
        }
    }

    void Unk_10b5aef0();

private:
    unsigned char unk_04[0x44 - 0x04];
    UnkType_10b5aef0_Item* unk_44;
    UnkType_10b5aef0_Item* unk_48;
    UnkType_10b5aef0_Item* unk_4c;
    UnkType_10b5aef0_Item* unk_50;
};

// UnkType_10b5aef0::Unk_10b5aef0
void UnkType_10b5aef0::Unk_10b5aef0()
{
    Update(unk_44);
    Update(unk_50);
    Update(unk_4c);
    Update(unk_48);
}
