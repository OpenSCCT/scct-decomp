// hud_reticules.cpp -- functions at file offsets 0x266e60 to 0x2673b0.

// A member function at VA 0x10b66e60 taking an object pointer: it returns false when the pointer is
// null. Otherwise, when the object's pointer at 0x04 is set, it has that object's virtual slot 5
// fill a local pair of 16-bit values (cleared beforehand), clears each value that is not zero and
// passes the pair to virtual slot 6. It returns true. The class, method, member and parameter names
// are invented; the offsets and slots are the binary's.

class UnkType_10b66e60_Pair
{
public:
    short unk_00;
    short unk_02;
};

class UnkType_10b66e60_Target
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5(UnkType_10b66e60_Pair* Pair);
    virtual void VirtualSlot6(UnkType_10b66e60_Pair* Pair);
};

class UnkType_10b66e60_Item
{
public:
    int unk_00;
    UnkType_10b66e60_Target* unk_04;
};

class UnkType_10b66e60
{
public:
    bool Unk_10b66e60(UnkType_10b66e60_Item* Item);
};

// UnkType_10b66e60::Unk_10b66e60
bool UnkType_10b66e60::Unk_10b66e60(UnkType_10b66e60_Item* Item)
{
    if ( !Item )
    {
        return false;
    }
    UnkType_10b66e60_Target* Target = Item->unk_04;
    UnkType_10b66e60_Pair Pair;
    Pair.unk_00 = 0;
    Pair.unk_02 = 0;
    if ( Target )
    {
        Target->VirtualSlot5(&Pair);
        if ( Pair.unk_00 != 0 )
        {
            Pair.unk_00 = 0;
        }
        if ( Pair.unk_02 != 0 )
        {
            Pair.unk_02 = 0;
        }
        Target->VirtualSlot6(&Pair);
    }
    return true;
}

// A member function at VA 0x10b66f10 taking a flag: it returns false unless the object the pointer
// at 0x34 refers to exists and the item pointer at 0x08 of its part at 0x14 is set. When the flag
// is set and bit 0 of the item's flag byte at 0x20 is clear, it calls the item's member at VA
// 0x10d30870 with 1; when the flag is clear and that bit is set, it calls the item's members at VA
// 0x10d30870 with 0 and VA 0x10d308c0 with 0 and 0. It then returns true. The class, method, member
// and parameter names are invented; the offsets and addresses are the binary's.

class UnkType_10b66f10_Item
{
public:
    void Unk_10d30870(int Value);
    void Unk_10d308c0(int First, int Second);

    unsigned char unk_00[0x20];
    unsigned char unk_20;
};

class UnkType_10b66f10_Part
{
public:
    int unk_00;
    int unk_04;
    UnkType_10b66f10_Item* unk_08;
};

class UnkType_10b66f10_Owner
{
public:
    // guess: the part at 0x14 (an inline accessor; name invented)
    UnkType_10b66f10_Part* GetPart()
    {
        return &unk_14;
    }

    unsigned char unk_00[0x14];
    UnkType_10b66f10_Part unk_14;
};

class UnkType_10b66f10
{
public:
    bool Unk_10b66f10(bool Flag);

private:
    unsigned char unk_00[0x34];
    UnkType_10b66f10_Owner* unk_34;
};

// UnkType_10b66f10::Unk_10b66f10
bool UnkType_10b66f10::Unk_10b66f10(bool Flag)
{
    if ( !unk_34 || !unk_34->GetPart() || !unk_34->GetPart()->unk_08 )
    {
        return false;
    }
    if ( Flag )
    {
        if ( !( unk_34->GetPart()->unk_08->unk_20 & 1 ) )
        {
            unk_34->GetPart()->unk_08->Unk_10d30870(1);
        }
    }
    else if ( unk_34->GetPart()->unk_08->unk_20 & 1 )
    {
        unk_34->GetPart()->unk_08->Unk_10d30870(0);
        unk_34->GetPart()->unk_08->Unk_10d308c0(0, 0);
    }
    return true;
}

// A member function at VA 0x10b671d0 taking two flags: when the pointer at 0x144 is set and the
// lookup through the object the pointer at 0x1c refers to (the entry its member at 0x04 gives for
// its byte at 0x0c with the member at VA 0x10a0e220, then the member at VA 0x10a45b50 of that
// entry's object at 0x64) gives non-zero, it calls the member at VA 0x10d308c0 of the object at
// 0x144 with 0 and 1 when the first flag is set, then passes that object's member at VA 0x10d30870
// the second flag, and its member at VA 0x10d307f0 1 and 1 when the second flag is set, or the
// first flag and 1 when it is not. The class, method, member and parameter names are invented; the
// offsets and addresses are the binary's.

class UnkType_10b671d0_Lookup
{
public:
    int Unk_10a45b50();
};

class UnkType_10b671d0_Entry
{
public:
    unsigned char unk_00[0x64];
    UnkType_10b671d0_Lookup* unk_64;
};

class UnkType_10b671d0_Table
{
public:
    UnkType_10b671d0_Entry* Unk_10a0e220(unsigned char Index);
};

class UnkType_10b671d0_Item
{
public:
    int unk_00;
    UnkType_10b671d0_Table* unk_04;
    int unk_08;
    unsigned char unk_0c;
};

class UnkType_10b671d0_Target
{
public:
    void Unk_10d307f0(bool First, int Second);
    void Unk_10d30870(bool Value);
    void Unk_10d308c0(int First, int Second);
};

class UnkType_10b671d0
{
public:
    void Unk_10b671d0(bool First, bool Second);

private:
    unsigned char unk_000[0x1c];
    UnkType_10b671d0_Item* unk_01c;
    unsigned char unk_020[0x144 - 0x20];
    UnkType_10b671d0_Target* unk_144;
};

// UnkType_10b671d0::Unk_10b671d0
void UnkType_10b671d0::Unk_10b671d0(bool First, bool Second)
{
    if ( unk_144 && unk_01c->unk_04->Unk_10a0e220(unk_01c->unk_0c)->unk_64->Unk_10a45b50() )
    {
        if ( First )
        {
            unk_144->Unk_10d308c0(0, 1);
        }
        if ( Second )
        {
            unk_144->Unk_10d30870(true);
            unk_144->Unk_10d307f0(true, 1);
        }
        else
        {
            unk_144->Unk_10d30870(false);
            unk_144->Unk_10d307f0(First, 1);
        }
    }
}

// A member function at VA 0x10b672b0: it clears bit 0 of the int at 0xec of the object the pointer
// at 0x5c0 of its target refers to, when there is a target and that pointer is set (the target is
// what the member at VA 0x10a45b50 of the object at 0x64 of the entry the member at VA 0x10a0e220
// gives for the byte at 0x0c returns, both reached through the pointer at 0x1c). Then, when the
// pointer at 0x184 is set, the object it refers to has its pointer at 0x08 set and that object's
// pointer at 0x1c is set, it clears bit 0 of the first's byte at 0x18 and passes 0 and 0 to the
// member at VA 0x10d308c0, then 0 to the member at VA 0x10d30870, of the object at 0x1c. The class,
// method and member names are invented; the offsets and addresses are the binary's.

class UnkType_10b672b0_Flags
{
public:
    unsigned char unk_00[0xec];
    int unk_ec;
};

class UnkType_10b672b0_Target
{
public:
    unsigned char unk_000[0x5c0];
    UnkType_10b672b0_Flags* unk_5c0;
};

class UnkType_10b672b0_Lookup
{
public:
    UnkType_10b672b0_Target* Unk_10a45b50();
};

class UnkType_10b672b0_Entry
{
public:
    unsigned char unk_00[0x64];
    UnkType_10b672b0_Lookup* unk_64;
};

class UnkType_10b672b0_Table
{
public:
    UnkType_10b672b0_Entry* Unk_10a0e220(unsigned char Index);
};

class UnkType_10b672b0_Menu
{
public:
    // guess: the current target (an inline accessor; name invented)
    UnkType_10b672b0_Target* GetTarget()
    {
        return unk_04->Unk_10a0e220(unk_0c)->unk_64->Unk_10a45b50();
    }

    int unk_00;
    UnkType_10b672b0_Table* unk_04;
    int unk_08;
    unsigned char unk_0c;
};

class UnkType_10b672b0_Control
{
public:
    void Unk_10d30870(int Value);
    void Unk_10d308c0(int First, int Second);
};

class UnkType_10b672b0_Part
{
public:
    int unk_00;
    int unk_04;
    UnkType_10b672b0_Control* unk_08;
};

class UnkType_10b672b0_Holder
{
public:
    // guess: the part at 0x14 (an inline accessor; name invented)
    UnkType_10b672b0_Part* GetPart()
    {
        return &unk_14;
    }

    unsigned char unk_00[0x14];
    UnkType_10b672b0_Part unk_14;
};

class UnkType_10b672b0_Item
{
public:
    unsigned char unk_00[0x08];
    UnkType_10b672b0_Holder* unk_08;
    unsigned char unk_0c[0x18 - 0x0c];
    unsigned char unk_18 : 1;
};

class UnkType_10b672b0
{
public:
    void Unk_10b672b0();

private:
    unsigned char unk_000[0x1c];
    UnkType_10b672b0_Menu* unk_01c;
    unsigned char unk_020[0x184 - 0x020];
    UnkType_10b672b0_Item* unk_184;
};

// UnkType_10b672b0::Unk_10b672b0
void UnkType_10b672b0::Unk_10b672b0()
{
    if ( unk_01c->GetTarget() && unk_01c->GetTarget()->unk_5c0 )
    {
        unk_01c->GetTarget()->unk_5c0->unk_ec &= ~1;
    }
    UnkType_10b672b0_Item* Item = unk_184;
    if ( Item )
    {
        UnkType_10b672b0_Holder* Holder = Item->unk_08;
        if ( Holder && Holder->GetPart() && Holder->GetPart()->unk_08 )
        {
            Item->unk_18 = 0;
            Holder->GetPart()->unk_08->Unk_10d308c0(0, 0);
            Holder->GetPart()->unk_08->Unk_10d30870(0);
        }
    }
}

// A member function at VA 0x10b673b0: it clears bit 1 of the int at 0xec of the object the pointer
// at 0x5c0 of its target refers to, when there is a target and that pointer is set (the target is
// what the member at VA 0x10a45b50 of the object at 0x64 of the entry the member at VA 0x10a0e220
// gives for the byte at 0x0c returns, both reached through the pointer at 0x1c). Then, when the
// pointer at 0x188 is set, the object it refers to has its pointer at 0x08 set and that object's
// pointer at 0x1c is set, it clears bit 0 of the first's byte at 0x18 and passes 0 and 0 to the
// member at VA 0x10d308c0 of the object at 0x1c. The class, method and member names are invented;
// the offsets and addresses are the binary's.

class UnkType_10b673b0_Flags
{
public:
    unsigned char unk_00[0xec];
    int unk_ec;
};

class UnkType_10b673b0_Target
{
public:
    unsigned char unk_000[0x5c0];
    UnkType_10b673b0_Flags* unk_5c0;
};

class UnkType_10b673b0_Lookup
{
public:
    UnkType_10b673b0_Target* Unk_10a45b50();
};

class UnkType_10b673b0_Entry
{
public:
    unsigned char unk_00[0x64];
    UnkType_10b673b0_Lookup* unk_64;
};

class UnkType_10b673b0_Table
{
public:
    UnkType_10b673b0_Entry* Unk_10a0e220(unsigned char Index);
};

class UnkType_10b673b0_Menu
{
public:
    // guess: the current target (an inline accessor; name invented)
    UnkType_10b673b0_Target* GetTarget()
    {
        return unk_04->Unk_10a0e220(unk_0c)->unk_64->Unk_10a45b50();
    }

    int unk_00;
    UnkType_10b673b0_Table* unk_04;
    int unk_08;
    unsigned char unk_0c;
};

class UnkType_10b673b0_Control
{
public:
    void Unk_10d308c0(int First, int Second);
};

class UnkType_10b673b0_Part
{
public:
    int unk_00;
    int unk_04;
    UnkType_10b673b0_Control* unk_08;
};

class UnkType_10b673b0_Holder
{
public:
    // guess: the part at 0x14 (an inline accessor; name invented)
    UnkType_10b673b0_Part* GetPart()
    {
        return &unk_14;
    }

    unsigned char unk_00[0x14];
    UnkType_10b673b0_Part unk_14;
};

class UnkType_10b673b0_Item
{
public:
    unsigned char unk_00[0x08];
    UnkType_10b673b0_Holder* unk_08;
    unsigned char unk_0c[0x18 - 0x0c];
    unsigned char unk_18 : 1;
};

class UnkType_10b673b0
{
public:
    void Unk_10b673b0();

private:
    unsigned char unk_000[0x1c];
    UnkType_10b673b0_Menu* unk_01c;
    unsigned char unk_020[0x188 - 0x020];
    UnkType_10b673b0_Item* unk_188;
};

// UnkType_10b673b0::Unk_10b673b0
void UnkType_10b673b0::Unk_10b673b0()
{
    if ( unk_01c->GetTarget() && unk_01c->GetTarget()->unk_5c0 )
    {
        unk_01c->GetTarget()->unk_5c0->unk_ec &= ~2;
    }
    UnkType_10b673b0_Item* Item = unk_188;
    if ( Item && Item->unk_08 && Item->unk_08->GetPart() && Item->unk_08->GetPart()->unk_08 )
    {
        Item->unk_18 = 0;
        Item->unk_08->GetPart()->unk_08->Unk_10d308c0(0, 0);
    }
}
