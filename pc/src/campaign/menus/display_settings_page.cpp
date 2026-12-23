// display_settings_page.cpp -- functions at file offsets 0x25e1c0 to 0x25f840.

#include "../core/allocator_global.h"

// A member function at VA 0x10b5e1c0: it calls its own member at VA 0x10b645c0, then passes the
// object the pointer at 0x38 refers to with "A_PressBouton", "B_Advanced", "L_Brightness",
// "L_Contrast" and "L_Resolution", each with a section, key and package of localized text and 1, to
// the free function at VA 0x10b721a0. guess: sets the localized text of five controls. The class,
// method, member and parameter names are invented; the offsets, addresses and strings are the
// binary's.

class UnkType_10b5e1c0_Page;

void __cdecl Unk_10b721a0(UnkType_10b5e1c0_Page* Page, const char* Name,
                          const unsigned short* Section, const unsigned short* Key,
                          const unsigned short* Package, int Flags);

class UnkType_10b5e1c0
{
public:
    void Unk_10b645c0();
    void Unk_10b5e1c0();

private:
    unsigned char unk_00[0x38];
    UnkType_10b5e1c0_Page* unk_38;
};

// UnkType_10b5e1c0::Unk_10b5e1c0
void UnkType_10b5e1c0::Unk_10b5e1c0()
{
    Unk_10b645c0();
    Unk_10b721a0(unk_38, "A_PressBouton", L"MenuSettings", L"Display", L"Localization\\PreGame_PC",
                 1);
    Unk_10b721a0(unk_38, "B_Advanced", L"MenuSettings", L"Advanced", L"Localization\\PreGame_PC",
                 1);
    Unk_10b721a0(unk_38, "L_Brightness", L"MenuSettings", L"Brightness",
                 L"Localization\\PreGame_PC", 1);
    Unk_10b721a0(unk_38, "L_Contrast", L"MenuSettings", L"Contrast", L"Localization\\PreGame_PC",
                 1);
    Unk_10b721a0(unk_38, "L_Resolution", L"MenuSettings", L"Resolution",
                 L"Localization\\PreGame_PC", 1);
}

// A member function at VA 0x10b5e970 of an array of 0x14-byte elements taking an index and a count:
// it destroys each element in that range (the element's array at 0x08 removes all its 4-byte items
// with the member at VA 0x10929170, frees its block through virtual slot 2 of the allocator the
// global at VA 0x111c88a0 points to and is cleared), then passes the index, the count and the
// element size to the member at VA 0x10b5e610. guess: removes elements from the array. The class,
// method and member names are invented; the offsets, sizes, addresses and slot are the binary's.

class UnkType_10b5e970_Items
{
public:
    void Unk_10929170(int Index, int Count, int Size);

    // guess: removes the items and frees the block (an inline destructor)
    ~UnkType_10b5e970_Items()
    {
        Unk_10929170(0, unk_04, 4);
        if ( unk_00 )
        {
            GUnk_111c88a0->Free(unk_00);
        }
        unk_00 = 0;
        unk_08 = 0;
        unk_04 = 0;
    }

private:
    void* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_10b5e970_Element
{
private:
    int unk_00;
    int unk_04;
    UnkType_10b5e970_Items unk_08;
};

class UnkType_10b5e970
{
public:
    void Unk_10b5e610(int Index, int Count, int Size);
    void Unk_10b5e970(int Index, int Count);

private:
    UnkType_10b5e970_Element* unk_00;
    int unk_04;
    int unk_08;
};

// UnkType_10b5e970::Unk_10b5e970
void UnkType_10b5e970::Unk_10b5e970(int Index, int Count)
{
    for ( int i = Index; i < Index + Count; i++ )
    {
        ( &unk_00[i] )->~UnkType_10b5e970_Element();
    }
    Unk_10b5e610(Index, Count, sizeof(UnkType_10b5e970_Element));
}

// The constructor at VA 0x10b5f570 taking an int: it runs the base constructor at VA 0x10b64560
// with the int, clears the ints at 0x44 to 0x70, installs the class's virtual tables at 0x00, 0x08
// and 0x10 and clears the ints at 0x74 to 0x7c. The class and member names are invented; the
// offsets and addresses are the binary's.

class UnkType_10b5f570_Face0
{
public:
    virtual void VirtualSlot0();

private:
    int unk_04;
};

class UnkType_10b5f570_Face8
{
public:
    virtual void VirtualSlot0();

private:
    int unk_04;
};

class UnkType_10b5f570_Face10
{
public:
    virtual void VirtualSlot0();
};

class UnkType_10b5f570_Base : public UnkType_10b5f570_Face0,
                             public UnkType_10b5f570_Face8,
                             public UnkType_10b5f570_Face10
{
public:
    UnkType_10b5f570_Base(int Value);

private:
    unsigned char unk_14[0x44 - 0x14];
};

class UnkType_10b5f570 : public UnkType_10b5f570_Base
{
public:
    UnkType_10b5f570(int Value);

private:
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
    int unk_74[3];
};

// UnkType_10b5f570::UnkType_10b5f570
UnkType_10b5f570::UnkType_10b5f570(int Value)
    : UnkType_10b5f570_Base(Value),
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
      unk_70(0)
{
    for ( int i = 0; i < 3; i++ )
    {
        unk_74[i] = 0;
    }
}

// A member function at VA 0x10b5f840: when the byte at 0x3c is already set it returns true;
// otherwise, when the member at VA 0x10b64590 accepts its argument, it clears bit 0 of the byte at
// 0x18 of the objects the pointers at 0x5c, 0x6c and 0x70 refer to, sets the byte at 0xb6 of the
// object the pointer at 0x60 refers to and takes the result of the member at VA 0x10b5f6c0. It
// stores and returns that result. The class, method and member names are invented; the offsets and
// addresses are the binary's.

class UnkType_10b5f840_Item
{
public:
    unsigned char unk_00[0x18];
    unsigned char unk_18;
};

class UnkType_10b5f840_Target
{
public:
    unsigned char unk_00[0xb6];
    bool unk_b6;
};

class UnkType_10b5f840
{
public:
    bool Unk_10b64590(int Value);
    bool Unk_10b5f6c0();
    bool Unk_10b5f840(int Value);

private:
    unsigned char unk_00[0x3c];
    bool unk_3c;
    unsigned char unk_3d[0x5c - 0x3d];
    UnkType_10b5f840_Item* unk_5c;
    UnkType_10b5f840_Target* unk_60;
    unsigned char unk_64[0x6c - 0x64];
    UnkType_10b5f840_Item* unk_6c;
    UnkType_10b5f840_Item* unk_70;
};

// UnkType_10b5f840::Unk_10b5f840
bool UnkType_10b5f840::Unk_10b5f840(int Value)
{
    if ( unk_3c )
    {
        return true;
    }
    bool Result = false;
    if ( Unk_10b64590(Value) )
    {
        unk_5c->unk_18 &= ~1;
        unk_6c->unk_18 &= ~1;
        unk_70->unk_18 &= ~1;
        unk_60->unk_b6 = true;
        Result = Unk_10b5f6c0();
    }
    unk_3c = Result;
    return Result;
}
