// match_search_page.cpp -- functions at file offsets 0x24e430 to 0x24e8d0.

// A member function at VA 0x10b4e430: when the int at 0x50 is zero it passes the member at 0x40 to
// the free function at VA 0x10961f00, sets the int at 0x50 to 2 and gives the text the free
// function at VA 0x10ccc4b0 returns for L"MATCHLIST", L"MatchesSearch" and
// L"Localization\\PreGameMenus" to the object the pointer at 0x4c refers to (its label at 0x38
// takes the text and the length the free function at VA 0x10f32740 gives for it, and its virtual
// slot 5 of its base at 0x08 is called when its int at 0x34 is set). It returns true when the free
// function at VA 0x109620c0 then returns non-zero; otherwise it clears the int at 0x50 and returns
// false, as it does when the int was not zero. The class, method, member and parameter names are
// invented; the offsets, addresses, strings and slot are the binary's.

int __cdecl Unk_10f32740(const unsigned short* Text);

class UnkType_10b4e430_Unk40
{
private:
    int unk_00;
    int unk_04;
    int unk_08;
};

void __cdecl Unk_10961f00(UnkType_10b4e430_Unk40* Value);

const unsigned short* __cdecl Unk_10ccc4b0(const unsigned short* Key,
                                           const unsigned short* Section,
                                           const unsigned short* Package, int First, int Second,
                                           int Third);

int __cdecl Unk_109620c0();

class UnkType_10b4e430_Label
{
public:
    void Unk_10ad8220(const unsigned short* Text, int Length);

private:
    int unk_00;
};

class UnkType_10b4e430_Base0
{
public:
    virtual void VirtualSlot0();

private:
    int unk_04;
};

class UnkType_10b4e430_Base8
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

class UnkType_10b4e430_Text : public UnkType_10b4e430_Base0, public UnkType_10b4e430_Base8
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
    UnkType_10b4e430_Label unk_38;
};

class UnkType_10b4e430
{
public:
    bool Unk_10b4e430();

private:
    unsigned char unk_00[0x40];
    UnkType_10b4e430_Unk40 unk_40;
    UnkType_10b4e430_Text* unk_4c;
    int unk_50;
};

// UnkType_10b4e430::Unk_10b4e430
bool UnkType_10b4e430::Unk_10b4e430()
{
    if ( unk_50 == 0 )
    {
        Unk_10961f00(&unk_40);
        unk_50 = 2;
        unk_4c->SetUnk38(Unk_10ccc4b0(L"MATCHLIST", L"MatchesSearch",
                                      L"Localization\\PreGameMenus", 0, 0, 1));
        if ( !Unk_109620c0() )
        {
            unk_50 = 0;
            return false;
        }
        return true;
    }
    return false;
}

// A virtual member function at VA 0x10b4e8d0 taking an int it does not read and a float, overriding
// one of the base at 0x08 (so it is entered with that base's address): when the float at 0x80 is
// above the float at 0x84 it clears it and calls the member at VA 0x10b4e430, otherwise it adds the
// float argument to it; then, while the float at 0x7c is above zero, it lowers it by the float
// argument, and once it reaches zero it clears it and calls the member at VA 0x10d32e70 of the
// object the pointer at 0x44 refers to with 1. It returns false. guess: steps two timers. The
// class, method, member and parameter names are invented; the offsets, addresses and constants are
// the binary's.

class UnkType_10b4e8d0_Item
{
public:
    void Unk_10d32e70(int Value);
};

class UnkType_10b4e8d0_Face0
{
public:
    virtual void VirtualSlot0();

private:
    int unk_04;
};

class UnkType_10b4e8d0_Face8
{
public:
    virtual bool Unk_10b4e8d0(int Unused, float Delta);
};

class UnkType_10b4e8d0 : public UnkType_10b4e8d0_Face0, public UnkType_10b4e8d0_Face8
{
public:
    bool Unk_10b4e430();
    virtual bool Unk_10b4e8d0(int Unused, float Delta);

private:
    unsigned char unk_0c[0x44 - 0x0c];
    UnkType_10b4e8d0_Item* unk_44;
    unsigned char unk_48[0x7c - 0x48];
    float unk_7c;
    float unk_80;
    float unk_84;
};

// UnkType_10b4e8d0::Unk_10b4e8d0
bool UnkType_10b4e8d0::Unk_10b4e8d0(int Unused, float Delta)
{
    if ( unk_80 > unk_84 )
    {
        unk_80 = 0.0f;
        Unk_10b4e430();
    }
    else
    {
        unk_80 += Delta;
    }
    if ( 0.0f < unk_7c )
    {
        unk_7c -= Delta;
        if ( 0.0f >= unk_7c )
        {
            unk_7c = 0.0f;
            unk_44->Unk_10d32e70(1);
        }
    }
    return false;
}
