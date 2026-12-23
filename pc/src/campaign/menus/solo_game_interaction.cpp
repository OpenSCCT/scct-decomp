// solo_game_interaction.cpp -- virtual function 55 of USCMagmaInteractionSPGame.

// A member function at VA 0x10b20fe0 taking three ints: when the pointer at 0x40 is set and that
// object's member at VA 0x10ad4790 returns non-zero, it clears the object's byte at 0x14 and
// returns 1 when the object's int at 0xe4 is set and its member at VA 0x10ad4ac0 accepts the three
// ints; otherwise it returns what its own member at VA 0x10a0db60 returns for them. It returns 0
// when there is no such object. The class, method, member and parameter names are invented; the
// offsets and addresses are the binary's.

class UnkType_10b20fe0_Item
{
public:
    int Unk_10ad4790();
    int Unk_10ad4ac0(int First, int Second, int Third);

    unsigned char unk_00[0x14];
    bool unk_14;
    unsigned char unk_15[0xe4 - 0x15];
    int unk_e4;
};

class UnkType_10b20fe0
{
public:
    int Unk_10a0db60(int First, int Second, int Third);
    int Unk_10b20fe0(int First, int Second, int Third);

private:
    unsigned char unk_00[0x40];
    UnkType_10b20fe0_Item* unk_40;
};

// UnkType_10b20fe0::Unk_10b20fe0
int UnkType_10b20fe0::Unk_10b20fe0(int First, int Second, int Third)
{
    UnkType_10b20fe0_Item* Item = unk_40;
    if ( Item && Item->Unk_10ad4790() )
    {
        Item->unk_14 = false;
        if ( Item->unk_e4 && Item->Unk_10ad4ac0(First, Second, Third) )
        {
            return 1;
        }
        return Unk_10a0db60(First, Second, Third);
    }
    return 0;
}

// A member function at VA 0x10b21070 that passes its second, third and fourth arguments to its own
// virtual slot 37. It does not read its first argument. The class, method and parameter names are
// invented; the slot is the binary's.

class UnkType_10b21070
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
    virtual void VirtualSlot37(int First, int Second, int Third);

    void Unk_10b21070(int Unused, int First, int Second, int Third);
};

// UnkType_10b21070::Unk_10b21070
void UnkType_10b21070::Unk_10b21070(int Unused, int First, int Second, int Third)
{
    VirtualSlot37(First, Second, Third);
}

// A member function at VA 0x10b210a0 that returns 1 when the pointer at 0x40 is not null and the
// member at VA 0x10b225e0 of its object returns true, and 0 otherwise. It does not read its
// argument. The class, method and member names are invented; the offsets and addresses are the
// binary's.

class UnkType_10b225e0
{
public:
    bool Unk_10b225e0();
};

class UnkType_10b210a0
{
public:
    int Unk_10b210a0(int Unused);

private:
    unsigned char unk_00[0x40];
    UnkType_10b225e0* unk_40;
};

// UnkType_10b210a0::Unk_10b210a0
int UnkType_10b210a0::Unk_10b210a0(int Unused)
{
    if ( unk_40 && unk_40->Unk_10b225e0() )
    {
        return 1;
    }
    return 0;
}

// A member function at VA 0x10b210c0 that returns 1 when the pointer at 0x40 is not null and the
// member at VA 0x10b225e0 of its object returns false, and 0 otherwise. The class, method and
// member names are invented; the offsets and addresses are the binary's.

class UnkType_10b210c0
{
public:
    int Unk_10b210c0();

private:
    unsigned char unk_00[0x40];
    UnkType_10b225e0* unk_40;
};

// UnkType_10b210c0::Unk_10b210c0
int UnkType_10b210c0::Unk_10b210c0()
{
    if ( unk_40 && !unk_40->Unk_10b225e0() )
    {
        return 1;
    }
    return 0;
}
