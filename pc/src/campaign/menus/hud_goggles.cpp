// hud_goggles.cpp -- functions at file offsets 0x26a790 to 0x26aa20.

// A member function at VA 0x10b6a790: when the pointer at 0x60 is set it first, when the pointer at
// 0x5c is set, passes an empty wide string and the length the free function at VA 0x10f32740 gives
// for it to the member at VA 0x10ad8220 of the member at 0x38 of that object, calling its virtual
// slot 5 of its base at 0x08 when its int at 0x34 is set; it then calls the member at VA 0x10d5ba90
// of the object at 0x60 and sets that object's flags at 0x20 to 2 within the mask 0x0d. Last it
// calls the member at VA 0x10b69740 with 0. The class, method and member names are invented; the
// offsets, constants, addresses and slot are the binary's.

int __cdecl Unk_10f32740(const unsigned short* Text);

class UnkType_10b6a790_Label
{
public:
    void Unk_10ad8220(const unsigned short* Text, int Length);

private:
    int unk_00;
};

class UnkType_10b6a790_Base0
{
public:
    virtual void VirtualSlot0();

private:
    int unk_04;
};

class UnkType_10b6a790_Base8
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();

private:
    unsigned char unk_04[0x34 - 0x0c];
};

class UnkType_10b6a790_Text : public UnkType_10b6a790_Base0, public UnkType_10b6a790_Base8
{
public:
    // guess: sets the displayed text (an inline helper; name invented)
    void SetUnk38(const unsigned short* Text)
    {
        unk_38.Unk_10ad8220(Text, Unk_10f32740(Text));
        if ( unk_34 )
        {
            VirtualSlot5();
        }
    }

    int unk_34;
    UnkType_10b6a790_Label unk_38;
};

class UnkType_10b6a790_Owner
{
public:
    void Unk_10d5ba90();

    unsigned char unk_00[0x20];
    unsigned int unk_20;
};

class UnkType_10b6a790
{
public:
    void Unk_10b69740(int Value);
    void Unk_10b6a790();

private:
    unsigned char unk_00[0x5c];
    UnkType_10b6a790_Text* unk_5c;
    UnkType_10b6a790_Owner* unk_60;
};

// UnkType_10b6a790::Unk_10b6a790
void UnkType_10b6a790::Unk_10b6a790()
{
    if ( unk_60 )
    {
        if ( unk_5c )
        {
            unk_5c->SetUnk38(L"");
        }
        unk_60->Unk_10d5ba90();
        unk_60->unk_20 = ( unk_60->unk_20 & ~0x0d ) | 2;
    }
    Unk_10b69740(0);
}

// A member function at VA 0x10b6aa00: when the pointer at 0x18 and the pointer at 0x08 of its
// object are both non-null it passes its argument and 1 to the member at VA 0x10d307f0 of the inner
// object. The class, method and member names are invented; the offsets and addresses are the
// binary's.

class UnkType_10d307f0
{
public:
    void Unk_10d307f0(int Value, int Flag);
};

class UnkType_10b6aa00_Item
{
public:
    int unk_00;
    int unk_04;
    UnkType_10d307f0* unk_08;
};

class UnkType_10b6aa00
{
public:
    void Unk_10b6aa00(int Value);

private:
    unsigned char unk_00[0x18];
    UnkType_10b6aa00_Item* unk_18;
};

// UnkType_10b6aa00::Unk_10b6aa00
void UnkType_10b6aa00::Unk_10b6aa00(int Value)
{
    if ( unk_18 && unk_18->unk_08 )
    {
        unk_18->unk_08->Unk_10d307f0(Value, 1);
    }
}

// A member function at VA 0x10b6aa20 taking two ints it does not read: when the object the pointer
// at 0x1c refers to exists and its flag byte at 0x20 has bit 1 set and bit 0 clear, it divides that
// object's unsigned int at 0x18 by its unsigned int at 0x1c; when the quotient is at most 6 it
// calls the object's member at VA 0x10d308c0 with seven times the divisor and 1, and when it is at
// least 25 it calls the object's member at VA 0x10d307f0 with 0 and 1 and clears the byte at 0x24.
// It returns false. The class, method, member and parameter names are invented; the offsets,
// addresses and constants are the binary's.

class UnkType_10b6aa20_Item
{
public:
    void Unk_10d307f0(int First, int Second);
    void Unk_10d308c0(int First, int Second);

    // guess: the int at 0x18 divided by the int at 0x1c (an inline accessor; name invented)
    int GetRatio() const
    {
        return unk_18 / unk_1c;
    }

    unsigned char unk_00[0x18];
    unsigned int unk_18;
    unsigned int unk_1c;
    unsigned char unk_20;
};

class UnkType_10b6aa20
{
public:
    bool Unk_10b6aa20(int First, int Second);

private:
    unsigned char unk_00[0x1c];
    UnkType_10b6aa20_Item* unk_1c;
    unsigned char unk_20[0x24 - 0x20];
    bool unk_24;
};

// UnkType_10b6aa20::Unk_10b6aa20
bool UnkType_10b6aa20::Unk_10b6aa20(int First, int Second)
{
    if ( unk_1c && ( unk_1c->unk_20 & 2 ) && !( unk_1c->unk_20 & 1 ) )
    {
        if ( unk_1c->GetRatio() <= 6 )
        {
            unk_1c->Unk_10d308c0(unk_1c->unk_1c * 7, 1);
            return false;
        }
        if ( unk_1c->GetRatio() >= 25 )
        {
            unk_1c->Unk_10d307f0(0, 1);
            unk_24 = false;
        }
    }
    return false;
}
