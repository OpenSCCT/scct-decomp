// offline_online_page.cpp -- functions at file offsets 0x24b8b0 to 0x24b970.

#include "menus_globals.h"

// A member function at VA 0x10b4b8b0: when the byte at 0x3c is already set it returns true;
// otherwise, when the member at VA 0x10b65b30 accepts its argument, it sets the byte at 0xb6 of the
// object the pointer at 0x48 refers to and passes the argument to virtual slot 13 of the objects
// the pointers at 0x4c and 0x50 refer to; when both accept it, it sets the byte at 0x3c and returns
// true, otherwise false. The class, method and member names are invented; the offsets, addresses
// and slot are the binary's.

class UnkType_10b4b8b0_Flags
{
public:
    unsigned char unk_00[0xb6];
    bool unk_b6;
};

class UnkType_10b4b8b0_Item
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
    virtual bool VirtualSlot13(int Value);
};

class UnkType_10b4b8b0
{
public:
    bool Unk_10b65b30(int Value);
    bool Unk_10b4b8b0(int Value);

private:
    unsigned char unk_00[0x3c];
    bool unk_3c;
    unsigned char unk_3d[0x48 - 0x3d];
    UnkType_10b4b8b0_Flags* unk_48;
    UnkType_10b4b8b0_Item* unk_4c;
    UnkType_10b4b8b0_Item* unk_50;
};

// UnkType_10b4b8b0::Unk_10b4b8b0
bool UnkType_10b4b8b0::Unk_10b4b8b0(int Value)
{
    if ( unk_3c )
    {
        return true;
    }
    if ( !Unk_10b65b30(Value) )
    {
        return false;
    }
    unk_48->unk_b6 = true;
    if ( !unk_4c->VirtualSlot13(Value) )
    {
        return false;
    }
    if ( !unk_50->VirtualSlot13(Value) )
    {
        return false;
    }
    unk_3c = true;
    return true;
}

// A member function at VA 0x10b4b910 taking an int it does not read and a float: when the byte at
// 0x54 is 1, it lowers the float at 0x50 by the float argument while that float is above zero; once
// it is not, it passes the pointer at 0x38, 0, 0 and 0 to the member at VA 0x10ad5820 of the object
// the pointer at 0x0c refers to, clears the bytes at 0x54 and 0x4c, sets the global at VA
// 0x111f55dc to 1 and calls virtual slot 15 of the object the pointer at 0x48 refers to with 1. It
// returns false. guess: counts down a delay. The class, method, member, parameter and global names
// are invented; the offsets, addresses and slot are the binary's.

class UnkType_10b4b910_Page;

class UnkType_10b4b910_Menu
{
public:
    void Unk_10ad5820(UnkType_10b4b910_Page* Page, int First, int Second, int Third);
};

class UnkType_10b4b910_Target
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
    virtual void VirtualSlot15(int Value);
};

class UnkType_10b4b910
{
public:
    bool Unk_10b4b910(int Unused, float Delta);

private:
    unsigned char unk_00[0x0c];
    UnkType_10b4b910_Menu* unk_0c;
    unsigned char unk_10[0x38 - 0x10];
    UnkType_10b4b910_Page* unk_38;
    unsigned char unk_3c[0x48 - 0x3c];
    UnkType_10b4b910_Target* unk_48;
    bool unk_4c;
    float unk_50;
    unsigned char unk_54;
};

// UnkType_10b4b910::Unk_10b4b910
bool UnkType_10b4b910::Unk_10b4b910(int Unused, float Delta)
{
    if ( unk_54 == 1 )
    {
        if ( 0.0f < unk_50 )
        {
            unk_50 -= Delta;
            return false;
        }
        unk_0c->Unk_10ad5820(unk_38, 0, 0, 0);
        unk_54 = 0;
        unk_4c = false;
        GUnk_111f55dc = 1;
        unk_48->VirtualSlot15(1);
    }
    return false;
}

// A member function at VA 0x10b4b970 that clears the byte at 0x54, sets the global at VA 0x111f55dc
// to 1 and calls virtual slot 15 of the object the pointer at 0x50 refers to with 1. The class,
// method, member and global names are invented; the offsets, addresses and slot are the binary's.

class UnkType_10b4b970_Item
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
    virtual void VirtualSlot15(int Value);
};

class UnkType_10b4b970
{
public:
    void Unk_10b4b970();

private:
    unsigned char unk_00[0x50];
    UnkType_10b4b970_Item* unk_50;
    unsigned char unk_54;
};

// UnkType_10b4b970::Unk_10b4b970
void UnkType_10b4b970::Unk_10b4b970()
{
    unk_54 = 0;
    GUnk_111f55dc = 1;
    unk_50->VirtualSlot15(1);
}
