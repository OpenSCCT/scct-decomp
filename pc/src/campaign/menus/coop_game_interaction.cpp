// coop_game_interaction.cpp -- functions at file offsets 0x220010 to 0x220480.

#include "../core/allocator_global.h"

// A member function at VA 0x10b20010 that walks the array of pointers at 0x98 (count at 0x9c) and
// stores in the pointer at 0x40 each entry whose object, found through it (the member at VA
// 0x10a0e220 of its pointer at 0x04 with its byte at 0x0c, then the member at VA 0x10a45b50 of the
// result's pointer at 0x64), is its argument. It returns true. The class, method and member names
// are invented; the offsets and addresses are the binary's.

class UnkType_10b20010_Owner;

class UnkType_10b20010_Lookup
{
public:
    UnkType_10b20010_Owner* Unk_10a45b50();
};

class UnkType_10b20010_Entry
{
public:
    unsigned char unk_00[0x64];
    UnkType_10b20010_Lookup* unk_64;
};

class UnkType_10b20010_Table
{
public:
    UnkType_10b20010_Entry* Unk_10a0e220(unsigned char Index);
};

class UnkType_10b20010_Item
{
public:
    int unk_00;
    UnkType_10b20010_Table* unk_04;
    int unk_08;
    unsigned char unk_0c;
};

class UnkType_10b20010
{
public:
    bool Unk_10b20010(UnkType_10b20010_Owner* Owner);

private:
    unsigned char unk_00[0x40];
    UnkType_10b20010_Item* unk_40;
    unsigned char unk_44[0x98 - 0x44];
    UnkType_10b20010_Item** unk_98;
    int unk_9c;
};

// UnkType_10b20010::Unk_10b20010
bool UnkType_10b20010::Unk_10b20010(UnkType_10b20010_Owner* Owner)
{
    for ( int i = 0; i < unk_9c; i++ )
    {
        UnkType_10b20010_Item* Item = unk_98[i];
        if ( Item && Item->unk_04->Unk_10a0e220(Item->unk_0c)->unk_64->Unk_10a45b50() == Owner )
        {
            unk_40 = unk_98[i];
        }
    }
    return true;
}

// A member function at VA 0x10b20070 taking three values: it passes what its base's member at VA
// 0x10a0e2a0 returns to its own member at VA 0x10b20010. When the pointer at 0x40 is set and that
// object's member at VA 0x10ad4790 returns non-zero, it clears the object's byte at 0x14 and
// returns 1 when the object's target (what the member at VA 0x10a45b50 of the object at 0x64 of the
// entry its pointer at 0x04 gives for its byte at 0x0c with the member at VA 0x10a0e220 returns)
// has bit 17 of its int at 0x28 set and the object's int at 0xfe0 is set, or when the object's
// pointer at 0xe4 is set and its member at VA 0x10ad4ac0 returns non-zero for the values; otherwise
// it returns what its base's member at VA 0x10a0db60 returns for them. It returns 0 otherwise. The
// class, method, member and parameter names are invented; the offsets and addresses are the
// binary's.

class UnkType_10b20070_Target
{
public:
    unsigned char unk_00[0x28];
    int unk_28;
};

class UnkType_10b20070_Lookup
{
public:
    UnkType_10b20070_Target* Unk_10a45b50();
};

class UnkType_10b20070_Entry
{
public:
    unsigned char unk_00[0x64];
    UnkType_10b20070_Lookup* unk_64;
};

class UnkType_10b20070_Table
{
public:
    UnkType_10b20070_Entry* Unk_10a0e220(unsigned char Index);
};

class UnkType_10b20070_Menu
{
public:
    // guess: the current target (an inline accessor; name invented)
    UnkType_10b20070_Target* GetTarget()
    {
        return unk_004->Unk_10a0e220(unk_00c)->unk_64->Unk_10a45b50();
    }

    int Unk_10ad4790();
    int Unk_10ad4ac0(int First, int Second, int Third);

    int unk_000;
    UnkType_10b20070_Table* unk_004;
    int unk_008;
    unsigned char unk_00c;
    unsigned char unk_00d[0x14 - 0x0d];
    bool unk_014;
    unsigned char unk_015[0xe4 - 0x15];
    void* unk_0e4;
    unsigned char unk_0e8[0xfe0 - 0xe8];
    int unk_fe0;
};

class UnkType_10b20070_Base
{
public:
    int Unk_10a0db60(int First, int Second, int Third);
    int Unk_10a0e2a0();
};

class UnkType_10b20070 : public UnkType_10b20070_Base
{
public:
    void Unk_10b20010(int Value);
    int Unk_10b20070(int First, int Second, int Third);

private:
    unsigned char unk_00[0x40];
    UnkType_10b20070_Menu* unk_40;
};

// UnkType_10b20070::Unk_10b20070
int UnkType_10b20070::Unk_10b20070(int First, int Second, int Third)
{
    Unk_10b20010(Unk_10a0e2a0());
    UnkType_10b20070_Menu* Menu = unk_40;
    if ( Menu && Menu->Unk_10ad4790() )
    {
        Menu->unk_014 = false;
        if ( (Menu->GetTarget()->unk_28 & 0x20000) && Menu->unk_fe0 )
        {
            return 1;
        }
        if ( Menu->unk_0e4 && Menu->Unk_10ad4ac0(First, Second, Third) )
        {
            return 1;
        }
        return Unk_10a0db60(First, Second, Third);
    }
    return 0;
}

// A member function at VA 0x10b201a0 that passes the result of the member at VA 0x10a0e2a0 to the
// member at VA 0x10b20010 and then its argument to the member at VA 0x10a0db20. The class, method
// and parameter names are invented; the addresses are the binary's.

class UnkType_10b201a0
{
public:
    int Unk_10a0e2a0();
    void Unk_10b20010(int Value);
    void Unk_10a0db20(int Value);
    void Unk_10b201a0(int Value);
};

// UnkType_10b201a0::Unk_10b201a0
void UnkType_10b201a0::Unk_10b201a0(int Value)
{
    Unk_10b20010(Unk_10a0e2a0());
    Unk_10a0db20(Value);
}

// A member function at VA 0x10b20480: from the last element to the first, it calls virtual slot 2
// of each object the array at 0x98 points to and deletes it through its virtual destructor; then it
// empties the array (its block is reallocated to no bytes through virtual slot 1 of the allocator
// the global at VA 0x111c88a0 points to, tagged L"FArray::INT"), clears the int at 0x40, calls the
// member at VA 0x10a0da80 and returns 1. The class, method and member names are invented; the
// offsets, addresses, string and slots are the binary's.

class UnkType_10b20480_Item
{
public:
    virtual ~UnkType_10b20480_Item();
    virtual void Realloc();
    virtual void Free();
};

class UnkType_10b20480_Items
{
public:
    // guess: removes every element and frees the block (an inline helper; name invented)
    void Empty()
    {
        unk_04 = 0;
        unk_08 = 0;
        unk_00 = (UnkType_10b20480_Item**)GUnk_111c88a0->Realloc(unk_00, 0, L"FArray::INT");
    }

    UnkType_10b20480_Item** unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_10b20480
{
public:
    void Unk_10a0da80();
    int Unk_10b20480();

private:
    unsigned char unk_00[0x40];
    int unk_40;
    unsigned char unk_44[0x98 - 0x44];
    UnkType_10b20480_Items unk_98;
};

// UnkType_10b20480::Unk_10b20480
int UnkType_10b20480::Unk_10b20480()
{
    for ( int i = unk_98.unk_04 - 1; i >= 0; i-- )
    {
        UnkType_10b20480_Item* Item = unk_98.unk_00[i];
        if ( Item )
        {
            Item->Free();
            delete Item;
        }
    }
    unk_98.Empty();
    unk_40 = 0;
    Unk_10a0da80();
    return 1;
}
