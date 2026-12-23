// settings_page.cpp -- functions at file offsets 0x2645c0 to 0x264790.

#include "menus_globals.h"

// A member function at VA 0x10b645c0: it passes the object the pointer at 0x38 refers to with
// "L_Title", "B_Controls", "B_Display" and "B_Sounds", each with a section, key and package of
// localized text and 1, to the free function at VA 0x10b721a0, and with the globals at VA
// 0x1122e428 and 0x1122e42c likewise to the free function at VA 0x10b71f10. guess: sets the
// localized text of the settings menu. The class, method, member, parameter and global names are
// invented; the offsets, addresses and strings are the binary's.

class UnkType_10b645c0_Page;

void __cdecl Unk_10b71f10(UnkType_10b645c0_Page* Page, int Name, const unsigned short* Section,
                          const unsigned short* Key, const unsigned short* Package, int Flags);

void __cdecl Unk_10b721a0(UnkType_10b645c0_Page* Page, const char* Name,
                          const unsigned short* Section, const unsigned short* Key,
                          const unsigned short* Package, int Flags);

class UnkType_10b645c0
{
public:
    void Unk_10b645c0();

private:
    unsigned char unk_00[0x38];
    UnkType_10b645c0_Page* unk_38;
};

// UnkType_10b645c0::Unk_10b645c0
void UnkType_10b645c0::Unk_10b645c0()
{
    Unk_10b721a0(unk_38, "L_Title", L"MenuSettings", L"Title", L"Localization\\PreGame_PC", 1);
    Unk_10b71f10(unk_38, GUnk_1122e428, L"MenuSettings", L"Save", L"Localization\\PreGame_PC", 1);
    Unk_10b71f10(unk_38, GUnk_1122e42c, L"MenuSettings", L"Reset", L"Localization\\PreGame_PC", 1);
    Unk_10b721a0(unk_38, "B_Controls", L"MenuSettings", L"Controls", L"Localization\\PreGame_PC",
                 1);
    Unk_10b721a0(unk_38, "B_Display", L"MenuSettings", L"Display", L"Localization\\PreGame_PC", 1);
    Unk_10b721a0(unk_38, "B_Sounds", L"MenuSettings", L"Sounds", L"Localization\\PreGame_PC", 1);
}

// A member function at VA 0x10b64790 taking an event: it returns true when the member at VA
// 0x10b65920 handles the event. Otherwise, when the event's int at 0x04 equals the global at VA
// 0x1122e428 it calls virtual slot 20 of the object the pointer at 0x14 refers to, and when it
// equals the global at VA 0x1122e42c it calls its own virtual slot 22; it stores in the byte at
// 0x14 of the object at 0x14 whether either happened and returns that. The class, method, member,
// parameter and global names are invented; the offsets, addresses and slots are the binary's.

class UnkType_10b64790_Event
{
public:
    int unk_00;
    int unk_04;
};

class UnkType_10b64790_Owner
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

private:
    unsigned char unk_04[0x14 - 0x04];

public:
    bool unk_14;
};

class UnkType_10b64790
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

    bool Unk_10b65920(UnkType_10b64790_Event* Event);
    bool Unk_10b64790(UnkType_10b64790_Event* Event);

private:
    unsigned char unk_04[0x14 - 0x04];
    UnkType_10b64790_Owner* unk_14;
};

// UnkType_10b64790::Unk_10b64790
bool UnkType_10b64790::Unk_10b64790(UnkType_10b64790_Event* Event)
{
    if ( Unk_10b65920(Event) )
    {
        return true;
    }
    bool Result = false;
    if ( Event->unk_04 == GUnk_1122e428 )
    {
        unk_14->VirtualSlot20();
        Result = true;
    }
    else if ( Event->unk_04 == GUnk_1122e42c )
    {
        VirtualSlot22();
        Result = true;
    }
    unk_14->unk_14 = Result;
    return Result;
}
