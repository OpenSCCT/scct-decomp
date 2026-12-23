// sound_settings_page.cpp -- functions at file offsets 0x25c0c0 to 0x25c430.

#include "menus_globals.h"

// The constructor at VA 0x10b5c0c0 taking an int: it runs the base constructor at VA 0x10b64560
// with the int, installs the class's virtual tables at 0x00, 0x08 and 0x10, clears the two arrays
// of four ints at 0x44 and 0x54 and the ints at 0x64, 0x68, 0x70 and 0x74, and clears the byte at
// 0x78. The class and member names are invented; the offsets and addresses are the binary's.

class UnkType_10b5c0c0_Face0
{
public:
    virtual void VirtualSlot0();

private:
    int unk_04;
};

class UnkType_10b5c0c0_Face8
{
public:
    virtual void VirtualSlot0();

private:
    int unk_04;
};

class UnkType_10b5c0c0_Face10
{
public:
    virtual void VirtualSlot0();
};

class UnkType_10b5c0c0_Base : public UnkType_10b5c0c0_Face0,
                              public UnkType_10b5c0c0_Face8,
                              public UnkType_10b5c0c0_Face10
{
public:
    UnkType_10b5c0c0_Base(int Value);

private:
    unsigned char unk_14[0x44 - 0x14];
};

class UnkType_10b5c0c0 : public UnkType_10b5c0c0_Base
{
public:
    UnkType_10b5c0c0(int Value);

private:
    int unk_44[4];
    int unk_54[4];
    int unk_64;
    int unk_68;
    int unk_6c;
    int unk_70;
    int unk_74;
    bool unk_78;
};

// UnkType_10b5c0c0::UnkType_10b5c0c0
UnkType_10b5c0c0::UnkType_10b5c0c0(int Value)
    : UnkType_10b5c0c0_Base(Value),
      unk_64(0),
      unk_68(0),
      unk_70(0),
      unk_74(0),
      unk_78(false)
{
    for ( int i = 0; i < 4; i++ )
    {
        unk_44[i] = 0;
        unk_54[i] = 0;
    }
}

// A member function at VA 0x10b5c150: it calls its own member at VA 0x10b645c0, then passes the
// object the pointer at 0x38 refers to with "A_PressBouton", "L_Voice", "L_Music", "L_Ambient",
// "L_SFX", "L_VoiceChatEnable" and "L_OriginalVoices", each with a section, key and package of
// localized text and 1, to the free function at VA 0x10b721a0. guess: sets the localized text of
// the sound settings. The class, method, member and parameter names are invented; the offsets,
// addresses and strings are the binary's.

class UnkType_10b5c150_Page;

void __cdecl Unk_10b721a0(UnkType_10b5c150_Page* Page, const char* Name,
                          const unsigned short* Section, const unsigned short* Key,
                          const unsigned short* Package, int Flags);

class UnkType_10b5c150
{
public:
    void Unk_10b645c0();
    void Unk_10b5c150();

private:
    unsigned char unk_00[0x38];
    UnkType_10b5c150_Page* unk_38;
};

// UnkType_10b5c150::Unk_10b5c150
void UnkType_10b5c150::Unk_10b5c150()
{
    Unk_10b645c0();
    Unk_10b721a0(unk_38, "A_PressBouton", L"MenuSettings", L"Sounds", L"Localization\\PreGame_PC",
                 1);
    Unk_10b721a0(unk_38, "L_Voice", L"MenuSettings", L"VoiceConfig", L"Localization\\PreGame_PC",
                 1);
    Unk_10b721a0(unk_38, "L_Music", L"MenuSettings", L"MusicVolume", L"Localization\\PreGame_PC",
                 1);
    Unk_10b721a0(unk_38, "L_Ambient", L"MenuSettings", L"AmbientVolume",
                 L"Localization\\PreGame_PC", 1);
    Unk_10b721a0(unk_38, "L_SFX", L"MenuSettings", L"SFXVolume", L"Localization\\PreGame_PC", 1);
    Unk_10b721a0(unk_38, "L_VoiceChatEnable", L"MenuSettings", L"VoiceChatEnable",
                 L"Localization\\PreGame_PC", 1);
    Unk_10b721a0(unk_38, "L_OriginalVoices", L"MenuSettings", L"OriginalVoices",
                 L"Localization\\PreGame_PC", 1);
}

// A member function at VA 0x10b5c280 taking a flag: it passes 1 when the flag is set, otherwise 0,
// to virtual slot 7 of the object the pointer at 0x6c refers to, and then passes the pointer at
// 0x38, the global at VA 0x1122e28c, L"MenuSettings", L"YES" or L"NO", L"Localization\\PreGame_PC"
// and 1 to the free function at VA 0x10b71f10. The class, function, method, member, parameter and
// global names are invented; the offsets, strings, addresses and slot are the binary's.

void Unk_10b71f10(void* Owner, int Name, const unsigned short* Section, const unsigned short* Value,
                  const unsigned short* File, int Flags);

class UnkType_10b5c280_Item
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7(int Value);
};

class UnkType_10b5c280
{
public:
    void Unk_10b5c280(int Flag);

private:
    unsigned char unk_00[0x38];
    void* unk_38;
    unsigned char unk_3c[0x6c - 0x3c];
    UnkType_10b5c280_Item* unk_6c;
};

// UnkType_10b5c280::Unk_10b5c280
void UnkType_10b5c280::Unk_10b5c280(int Flag)
{
    if ( Flag )
    {
        unk_6c->VirtualSlot7(1);
        Unk_10b71f10(unk_38, GUnk_1122e28c, L"MenuSettings", L"YES", L"Localization\\PreGame_PC",
                     1);
    }
    else
    {
        unk_6c->VirtualSlot7(0);
        Unk_10b71f10(unk_38, GUnk_1122e28c, L"MenuSettings", L"NO", L"Localization\\PreGame_PC", 1);
    }
}

// The destructor at VA 0x10b5c430: it installs the class's virtual tables at 0x00, 0x08 and 0x10;
// when the byte at 0x3c is set it clears the two arrays of four ints at 0x44 and 0x54 and the ints
// at 0x68 and 0x6c, calls the member at VA 0x10b64690 and clears the byte. It then runs the base
// destructor at VA 0x10b64760. The class, method and member names are invented; the offsets,
// addresses and slot are the binary's.

class UnkType_10b5c430_Face0
{
public:
    virtual void VirtualSlot0();

private:
    int unk_04;
};

class UnkType_10b5c430_Face8
{
public:
    virtual void VirtualSlot0();

private:
    int unk_04;
};

class UnkType_10b5c430_Face10
{
public:
    virtual void VirtualSlot0();
};

class UnkType_10b5c430_Base : public UnkType_10b5c430_Face0,
                              public UnkType_10b5c430_Face8,
                              public UnkType_10b5c430_Face10
{
public:
    ~UnkType_10b5c430_Base();

    void Unk_10b64690();

private:
    unsigned char unk_14[0x3c - 0x14];

public:
    bool unk_3c;

private:
    unsigned char unk_3d[0x44 - 0x3d];
};

class UnkType_10b5c430 : public UnkType_10b5c430_Base
{
public:
    ~UnkType_10b5c430();

private:
    int unk_44[4];
    int unk_54[4];
    int unk_64;
    int unk_68;
    int unk_6c;
};

// UnkType_10b5c430::~UnkType_10b5c430
UnkType_10b5c430::~UnkType_10b5c430()
{
    if ( unk_3c )
    {
        for ( int i = 0; i < 4; i++ )
        {
            unk_44[i] = 0;
            unk_54[i] = 0;
        }
        unk_68 = 0;
        unk_6c = 0;
        Unk_10b64690();
        unk_3c = false;
    }
}
