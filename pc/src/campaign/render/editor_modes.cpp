// editor_modes.cpp -- functions at file offsets 0x20eaf0 to 0x20f070.

#include "render_globals.h"
#include "../core/allocator_global.h"

// Constructor at VA 0x10b0eaf0. It installs the class's vtable (VA 0x110ddec0), assigns L"None" and
// L"NONE" to the empty strings at 0x04 and 0x10 through the method at VA 0x10907a00, and sets its
// words: -1 at 0x1c, 1 at 0x20, 0x24, 0x2c, 0x30 and 0x38, 0 at 0x28 and 0x34, 0x100 at 0x54, 0x400
// at 0x58, 100 at 0x5c and 0x20 at 0x60. The class, method and member names are invented.

class UnkType_10b0eaf0_String
{
public:
    // UnkType_10b0eaf0_String::UnkType_10b0eaf0_String
    UnkType_10b0eaf0_String()
        : unk_0(0), unk_4(0), unk_8(0)
    {
    }

    UnkType_10b0eaf0_String& Unk_10907a00(const unsigned short* Other);

private:
    unsigned short* unk_0;
    int unk_4;
    int unk_8;
};

class UnkType_10b0eaf0
{
public:
    UnkType_10b0eaf0();

    virtual void VirtualSlot0();

private:
    UnkType_10b0eaf0_String unk_04;
    UnkType_10b0eaf0_String unk_10;
    int unk_1c;
    int unk_20;
    int unk_24;
    int unk_28;
    int unk_2c;
    int unk_30;
    int unk_34;
    int unk_38;
    char unk_3c[0x54 - 0x3c];
    int unk_54;
    int unk_58;
    int unk_5c;
    int unk_60;
};

// UnkType_10b0eaf0::UnkType_10b0eaf0
UnkType_10b0eaf0::UnkType_10b0eaf0()
{
    unk_04.Unk_10907a00(L"None");
    unk_10.Unk_10907a00(L"NONE");
    unk_1c = -1;
    unk_20 = 1;
    unk_24 = 1;
    unk_28 = 0;
    unk_2c = 1;
    unk_30 = 1;
    unk_34 = 0;
    unk_38 = 1;
    unk_54 = 0x100;
    unk_58 = 0x400;
    unk_5c = 100;
    unk_60 = 0x20;
}

// Constructor at VA 0x10b0eef0. It runs the base class constructor at VA 0x10b0eaf0, installs the
// class's vtable (VA 0x110de0f4), assigns L"Select" and L"SELECT" to the base's strings at 0x04 and
// 0x10 through the method at VA 0x10907a00, sets the words at 0x1c to 8, 0x20 to 0x30 to 0 and 0x34
// to 1, and copies the three floats at VA 0x113169f8 to the base's 0x48 and from there to 0x3c. The
// class, method and member names are invented.

class UnkType_10b0eef0_String
{
public:
    UnkType_10b0eef0_String& Unk_10907a00(const unsigned short* Other);

private:
    unsigned short* unk_0;
    int unk_4;
    int unk_8;
};

class UnkType_10b0eef0_Base
{
public:
    UnkType_10b0eef0_Base();

    virtual void VirtualSlot0();

protected:
    UnkType_10b0eef0_String unk_04;
    UnkType_10b0eef0_String unk_10;
    int unk_1c;
    int unk_20;
    int unk_24;
    int unk_28;
    int unk_2c;
    int unk_30;
    int unk_34;
    int unk_38;
    UnkType_113169f8 unk_3c;
    UnkType_113169f8 unk_48;
    int unk_54;
    int unk_58;
    int unk_5c;
    int unk_60;
};

class UnkType_10b0eef0 : public UnkType_10b0eef0_Base
{
public:
    UnkType_10b0eef0();

    virtual void VirtualSlot0();
};

// UnkType_10b0eef0::UnkType_10b0eef0
UnkType_10b0eef0::UnkType_10b0eef0()
{
    unk_04.Unk_10907a00(L"Select");
    unk_10.Unk_10907a00(L"SELECT");
    unk_2c = 0;
    unk_30 = 0;
    unk_28 = 0;
    unk_20 = 0;
    unk_24 = 0;
    unk_1c = 8;
    unk_34 = 1;
    unk_3c = unk_48 = GUnk_113169f8;
}

// Thiscall method at VA 0x10b0f070. When the object at 0x68 is set, it empties that object's array
// at 0x8f8 (its data reallocated to nothing through slot 1 of the allocator at VA 0x111c88a0). It
// then looks for the 0x64-byte entry of the array at 0x40 whose word at 0x1c equals the given key;
// when one is found it keeps a pointer to it at 0x4c and the key at 0x38. The class, method and
// member names are invented.

class UnkType_10b0f070_Array
{
public:
    // UnkType_10b0f070_Array::Empty
    void Empty(int Slack = 0)
    {
        unk_4 = 0;
        unk_8 = Slack;
        unk_0 = GUnk_111c88a0->Realloc(unk_0, unk_8 * 4, L"FArray");
    }

private:
    void* unk_0;
    int unk_4;
    int unk_8;
};

class UnkType_10b0f070_Owner
{
public:
    char unk_000[0x8f8];
    UnkType_10b0f070_Array unk_8f8;
};

struct UnkType_10b0f070_Entry
{
    char unk_00[0x1c];
    int unk_1c;
    char unk_20[0x64 - 0x20];
};

class UnkType_10b0f070
{
public:
    void Unk_10b0f070(int Key);

private:
    char unk_00[0x38];
    int unk_38;
    int unk_3c;
    UnkType_10b0f070_Entry* unk_40;
    int unk_44;
    int unk_48;
    UnkType_10b0f070_Entry* unk_4c;
    char unk_50[0x68 - 0x50];
    UnkType_10b0f070_Owner* unk_68;
};

// UnkType_10b0f070::Unk_10b0f070
void UnkType_10b0f070::Unk_10b0f070(int Key)
{
    if ( unk_68 )
    {
        unk_68->unk_8f8.Empty();
    }
    for ( int i = 0; i < unk_44; i++ )
    {
        if ( unk_40[i].unk_1c == Key )
        {
            unk_4c = &unk_40[i];
            unk_38 = Key;
            return;
        }
    }
}
