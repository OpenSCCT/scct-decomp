// controls_settings_page.cpp -- functions at file offsets 0x2627e0 to 0x2640f0.

#include "menus_globals.h"

// A member function at VA 0x10b627e0: it calls its own member at VA 0x10b645c0, then passes the
// object the pointer at 0x38 refers to with "A_PressBouton", "L_SensitivityMouse" and
// "L_InvertMouse", and the one the pointer at 0x78 refers to with "T_PressAKey" and "T_EscCancel",
// each with a section, key and package of localized text and 1, to the free function at VA
// 0x10b721a0, and the object at 0x38 with the global at VA 0x1122e3fc likewise to the free function
// at VA 0x10b71f10. guess: sets the localized text of the controls. The class, method, member,
// parameter and global names are invented; the offsets, addresses and strings are the binary's.

class UnkType_10b627e0_Page;

void __cdecl Unk_10b71f10(UnkType_10b627e0_Page* Page, int Name, const unsigned short* Section,
                          const unsigned short* Key, const unsigned short* Package, int Flags);

void __cdecl Unk_10b721a0(UnkType_10b627e0_Page* Page, const char* Name,
                          const unsigned short* Section, const unsigned short* Key,
                          const unsigned short* Package, int Flags);

class UnkType_10b627e0
{
public:
    void Unk_10b645c0();
    void Unk_10b627e0();

private:
    unsigned char unk_00[0x38];
    UnkType_10b627e0_Page* unk_38;
    unsigned char unk_3c[0x78 - 0x3c];
    UnkType_10b627e0_Page* unk_78;
};

// UnkType_10b627e0::Unk_10b627e0
void UnkType_10b627e0::Unk_10b627e0()
{
    Unk_10b645c0();
    Unk_10b721a0(unk_38, "A_PressBouton", L"MenuSettings", L"Controls", L"Localization\\PreGame_PC",
                 1);
    Unk_10b721a0(unk_38, "L_SensitivityMouse", L"MenuSettings", L"MouseSensitivity",
                 L"Localization\\PreGame_PC", 1);
    Unk_10b721a0(unk_38, "L_InvertMouse", L"MenuSettings", L"InvertMouse",
                 L"Localization\\PreGame_PC", 1);
    Unk_10b71f10(unk_38, GUnk_1122e3fc, L"MenuSettings", L"Joystick", L"Localization\\PreGame_PC",
                 1);
    Unk_10b721a0(unk_78, "T_PressAKey", L"MenuSettings", L"PressAKey", L"Localization\\PreGame_PC",
                 1);
    Unk_10b721a0(unk_78, "T_EscCancel", L"MenuSettings", L"EscCancel", L"Localization\\PreGame_PC",
                 1);
}

// A member function at VA 0x10b628b0: when the byte at 0x3c is set it calls the member at VA
// 0x10b64690, clears the ints at 0x78 to 0x98 and 0xac to 0xb8 and clears the byte at 0x3c. It
// returns true. The class, method and member names are invented; the offsets and addresses are the
// binary's.

class UnkType_10b628b0
{
public:
    void Unk_10b64690();
    bool Unk_10b628b0();

private:
    unsigned char unk_00[0x3c];
    bool unk_3c;
    unsigned char unk_3d[0x78 - 0x3d];
    int unk_78;
    int unk_7c;
    int unk_80;
    int unk_84;
    int unk_88;
    int unk_8c;
    int unk_90;
    int unk_94;
    int unk_98;
    unsigned char unk_9c[0xac - 0x9c];
    int unk_ac;
    int unk_b0;
    int unk_b4;
    int unk_b8;
};

// UnkType_10b628b0::Unk_10b628b0
bool UnkType_10b628b0::Unk_10b628b0()
{
    if ( unk_3c )
    {
        Unk_10b64690();
        unk_78 = 0;
        unk_7c = 0;
        unk_80 = 0;
        unk_84 = 0;
        unk_88 = 0;
        unk_8c = 0;
        unk_90 = 0;
        unk_94 = 0;
        unk_98 = 0;
        unk_ac = 0;
        unk_b0 = 0;
        unk_b4 = 0;
        unk_b8 = 0;
        unk_3c = false;
    }
    return true;
}

// A member function at VA 0x10b62920 that sets the ints at 0xac and 0xb0 to 0 and those at 0xb4 and
// 0xb8 to -1, clears the int at 0xe4 of the object the pointer at 0x14 refers to and calls its
// member at VA 0x10ad5820 with the int at 0x78 and three zeros, then looks up an object through it
// (the member at VA 0x10a0e220 of its pointer at 0x04 with its byte at 0x0c, then the member at VA
// 0x10a45b50 of the result's pointer at 0x64) and clears bit 8 of that object's flags at 0x398. The
// class, method and member names are invented; the offsets and addresses are the binary's.

class UnkType_10b62920_Owner
{
public:
    unsigned char unk_000[0x398];
    unsigned int unk_398;
};

class UnkType_10b62920_Lookup
{
public:
    UnkType_10b62920_Owner* Unk_10a45b50();
};

class UnkType_10b62920_Entry
{
public:
    unsigned char unk_00[0x64];
    UnkType_10b62920_Lookup* unk_64;
};

class UnkType_10b62920_Table
{
public:
    UnkType_10b62920_Entry* Unk_10a0e220(unsigned char Index);
};

class UnkType_10b62920_Item
{
public:
    void Unk_10ad5820(int Value, int Second, int Third, int Fourth);

    int unk_00;
    UnkType_10b62920_Table* unk_04;
    int unk_08;
    unsigned char unk_0c;
    unsigned char unk_0d[0xe4 - 0x0d];
    int unk_e4;
};

class UnkType_10b62920
{
public:
    void Unk_10b62920();

private:
    unsigned char unk_00[0x14];
    UnkType_10b62920_Item* unk_14;
    unsigned char unk_18[0x78 - 0x18];
    int unk_78;
    unsigned char unk_7c[0xac - 0x7c];
    int unk_ac;
    int unk_b0;
    int unk_b4;
    int unk_b8;
};

// UnkType_10b62920::Unk_10b62920
void UnkType_10b62920::Unk_10b62920()
{
    unk_ac = 0;
    unk_b0 = 0;
    unk_b4 = -1;
    unk_b8 = -1;
    unk_14->unk_e4 = 0;
    unk_14->Unk_10ad5820(unk_78, 0, 0, 0);
    UnkType_10b62920_Item* Item = unk_14;
    UnkType_10b62920_Owner* Owner =
        Item->unk_04->Unk_10a0e220(Item->unk_0c)->unk_64->Unk_10a45b50();
    Owner->unk_398 &= ~0x100;
}

// A member function at VA 0x10b63b80 taking a value: when its target (what the member at VA
// 0x10a45b50 of the object at 0x64 of the entry the member at VA 0x10a0e220 of the object the
// pointer at 0x04 of the object the pointer at 0x14 refers to gives for that object's byte at 0x0c
// returns) has its pointer at 0x488 set, it sets the byte at 0x40 when bit 0 of the int at 0x28 of
// the object that pointer refers to differs from the value, passes whether the value is non-zero to
// the virtual slot 7 of the object the pointer at 0x9c refers to, and sets the text of the object
// the pointer at 0xa0 refers to (its label at 0x38 takes the text and the length the free function
// at VA 0x10f32740 gives for it, and its virtual slot 5 of its base at 0x08 is called when its int
// at 0x34 is set) to what the free function at VA 0x10ccc4b0 returns for L"MenuSettings", L"ON" or
// L"OFF" (by the byte at 0x50 of the object at 0x9c), L"Localization\\PreGame_PC", 0, 0 and 1. The
// class, method, member and parameter names are invented; the offsets, addresses, strings and slots
// are the binary's.

int __cdecl Unk_10f32740(const unsigned short* Text);

const unsigned short* __cdecl Unk_10ccc4b0(const unsigned short* Key,
                                           const unsigned short* Section,
                                           const unsigned short* Package, int First, int Second,
                                           int Third);

class UnkType_10b63b80_Label
{
public:
    void Unk_10ad8220(const unsigned short* Text, int Length);

private:
    int unk_00;
};

class UnkType_10b63b80_Base0
{
public:
    virtual void VirtualSlot0();

private:
    int unk_04;
};

class UnkType_10b63b80_Base8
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

class UnkType_10b63b80_Text : public UnkType_10b63b80_Base0, public UnkType_10b63b80_Base8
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
    UnkType_10b63b80_Label unk_38;
};

class UnkType_10b63b80_Setting
{
public:
    unsigned char unk_00[0x28];
    int unk_28;
};

class UnkType_10b63b80_Target
{
public:
    unsigned char unk_000[0x488];
    UnkType_10b63b80_Setting* unk_488;
};

class UnkType_10b63b80_Lookup
{
public:
    UnkType_10b63b80_Target* Unk_10a45b50();
};

class UnkType_10b63b80_Entry
{
public:
    unsigned char unk_00[0x64];
    UnkType_10b63b80_Lookup* unk_64;
};

class UnkType_10b63b80_Table
{
public:
    UnkType_10b63b80_Entry* Unk_10a0e220(unsigned char Index);
};

class UnkType_10b63b80_Menu
{
public:
    // guess: the current target (an inline accessor; name invented)
    UnkType_10b63b80_Target* GetTarget()
    {
        return unk_04->Unk_10a0e220(unk_0c)->unk_64->Unk_10a45b50();
    }

    int unk_00;
    UnkType_10b63b80_Table* unk_04;
    int unk_08;
    unsigned char unk_0c;
};

class UnkType_10b63b80_Toggle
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

    unsigned char unk_04[0x50 - 0x04];
    bool unk_50;
};

class UnkType_10b63b80
{
public:
    void Unk_10b63b80(int Value);

private:
    unsigned char unk_00[0x14];
    UnkType_10b63b80_Menu* unk_14;
    unsigned char unk_18[0x40 - 0x18];
    bool unk_40;
    unsigned char unk_41[0x9c - 0x41];
    UnkType_10b63b80_Toggle* unk_9c;
    UnkType_10b63b80_Text* unk_a0;
};

// UnkType_10b63b80::Unk_10b63b80
void UnkType_10b63b80::Unk_10b63b80(int Value)
{
    UnkType_10b63b80_Setting* Setting = unk_14->GetTarget()->unk_488;
    if ( Setting )
    {
        if ( (Setting->unk_28 & 1) != Value )
        {
            unk_40 = true;
        }
        unk_9c->VirtualSlot7(Value != 0);
        unk_a0->SetUnk38(unk_9c->unk_50
                             ? Unk_10ccc4b0(L"MenuSettings", L"ON",
                                            L"Localization\\PreGame_PC", 0, 0, 1)
                             : Unk_10ccc4b0(L"MenuSettings", L"OFF",
                                            L"Localization\\PreGame_PC", 0, 0, 1));
    }
}

// A member function at VA 0x10b63c30 taking a float: when its target (what the member at VA
// 0x10a45b50 of the object at 0x64 of the entry the member at VA 0x10a0e220 of the object the
// pointer at 0x04 of the object the pointer at 0x14 refers to gives for that object's byte at 0x0c
// returns) has its pointer at 0x488 set, it sets the byte at 0x40 when the float at 0x2c of the
// object that pointer refers to differs from the value, passes the value to the member at VA
// 0x10d5f5f0 of the object the pointer at 0xa4 refers to, and gives the text of the value truncated
// to an int and formatted with L"%i" through the free function at VA 0x10cce920 to the object the
// pointer at 0xa8 refers to (its label at 0x38 takes the text and the length the free function at
// VA 0x10f32740 gives for it, and its virtual slot 5 of its base at 0x08 is called when its int at
// 0x34 is set); the string is then destroyed with the destructor at VA 0x1090ba70. The class,
// method, member and parameter names are invented; the offsets, addresses, string and slot are the
// binary's.

class UnkType_10b63c30_String
{
public:
    ~UnkType_10b63c30_String();

    // guess: the text, or an empty string when there is none (an inline accessor; name invented)
    const unsigned short* GetText() const
    {
        return unk_04 ? unk_00 : L"";
    }

private:
    const unsigned short* unk_00;
    int unk_04;
    int unk_08;
};

UnkType_10b63c30_String __cdecl Unk_10cce920(const unsigned short* Format, ...);

class UnkType_10b63c30_Label
{
public:
    void Unk_10ad8220(const unsigned short* Text, int Length);

private:
    int unk_00;
};

class UnkType_10b63c30_Base0
{
public:
    virtual void VirtualSlot0();

private:
    int unk_04;
};

class UnkType_10b63c30_Base8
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

class UnkType_10b63c30_Text : public UnkType_10b63c30_Base0, public UnkType_10b63c30_Base8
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
    UnkType_10b63c30_Label unk_38;
};

class UnkType_10b63c30_Setting
{
public:
    unsigned char unk_00[0x2c];
    float unk_2c;
};

class UnkType_10b63c30_Target
{
public:
    unsigned char unk_000[0x488];
    UnkType_10b63c30_Setting* unk_488;
};

class UnkType_10b63c30_Lookup
{
public:
    UnkType_10b63c30_Target* Unk_10a45b50();
};

class UnkType_10b63c30_Entry
{
public:
    unsigned char unk_00[0x64];
    UnkType_10b63c30_Lookup* unk_64;
};

class UnkType_10b63c30_Table
{
public:
    UnkType_10b63c30_Entry* Unk_10a0e220(unsigned char Index);
};

class UnkType_10b63c30_Menu
{
public:
    // guess: the current target (an inline accessor; name invented)
    UnkType_10b63c30_Target* GetTarget()
    {
        return unk_04->Unk_10a0e220(unk_0c)->unk_64->Unk_10a45b50();
    }

    int unk_00;
    UnkType_10b63c30_Table* unk_04;
    int unk_08;
    unsigned char unk_0c;
};

class UnkType_10b63c30_Slider
{
public:
    void Unk_10d5f5f0(float Value);
};

class UnkType_10b63c30
{
public:
    void Unk_10b63c30(float Value);

private:
    unsigned char unk_00[0x14];
    UnkType_10b63c30_Menu* unk_14;
    unsigned char unk_18[0x40 - 0x18];
    bool unk_40;
    unsigned char unk_41[0xa4 - 0x41];
    UnkType_10b63c30_Slider* unk_a4;
    UnkType_10b63c30_Text* unk_a8;
};

// UnkType_10b63c30::Unk_10b63c30
void UnkType_10b63c30::Unk_10b63c30(float Value)
{
    UnkType_10b63c30_Setting* Setting = unk_14->GetTarget()->unk_488;
    if ( Setting )
    {
        if ( Setting->unk_2c != Value )
        {
            unk_40 = true;
        }
        unk_a4->Unk_10d5f5f0(Value);
        UnkType_10b63c30_String Text = Unk_10cce920(L"%i", (int)Value);
        unk_a8->SetUnk38(Text.GetText());
    }
}

// A member function at VA 0x10b640f0 taking an object and an array of ints: when both exist and the
// object's short at 0xa8 is a valid index into the array whose entry is between 1 and 254, it
// assigns an empty wide string to the string the array at 0x6c holds at that entry (with the member
// at VA 0x10907a00), passes the index and an empty wide string to the object's member at VA
// 0x10b59b30, clears the entry and sets the byte at 0x40. The class, method, member and parameter
// names are invented; the offsets, addresses and constants are the binary's.

class UnkType_10b640f0_String
{
public:
    void Unk_10907a00(const unsigned short* Text);

private:
    int unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_10b640f0_Owner
{
public:
    void Unk_10b59b30(int Index, const unsigned short* Text);

    unsigned char unk_00[0xa8];
    short unk_a8;
};

class UnkType_10b640f0_Array
{
public:
    int* unk_00;
    int unk_04;
};

class UnkType_10b640f0
{
public:
    void Unk_10b640f0(UnkType_10b640f0_Owner* Owner, UnkType_10b640f0_Array* Array);

private:
    unsigned char unk_00[0x40];
    bool unk_40;
    unsigned char unk_41[0x6c - 0x41];
    UnkType_10b640f0_String* unk_6c;
};

// UnkType_10b640f0::Unk_10b640f0
void UnkType_10b640f0::Unk_10b640f0(UnkType_10b640f0_Owner* Owner, UnkType_10b640f0_Array* Array)
{
    if ( Array && Owner )
    {
        int Index = Owner->unk_a8;
        if ( Index != -1 && Index >= 0 && Index < Array->unk_04 )
        {
            int Entry = Array->unk_00[Index];
            if ( Entry > 0 && Entry < 255 )
            {
                unk_6c[Entry].Unk_10907a00(L"");
                Owner->Unk_10b59b30(Index, L"");
                Array->unk_00[Index] = 0;
                unk_40 = true;
            }
        }
    }
}
