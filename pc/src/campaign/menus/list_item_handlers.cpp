// list_item_handlers.cpp -- functions at file offsets 0x275e30 to 0x278530.

#include <vector>
#include "../core/allocator_global.h"

// Method at VA 0x10b75e30 taking an object and a value: when the object is set and its vector of
// 60-byte entries at 0x68 holds any (count taken as a short), takes the entry at the short index at
// 0xa8 and, when that entry's member at 0x1c is set, stores the object at 0x10 and the value at
// 0x14 and calls the member's virtual slot 6 (vtable offset 0x18). The vector never allocates here,
// so the default allocator stands in. The class, member and method names are invented; the offsets,
// the slot and the vector of the compiler's library are the binary's.

class UnkType_10b75e30_Handler
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
};

class UnkType_10b75e30_Entry
{
public:
    unsigned char unk_00[0x1c];
    UnkType_10b75e30_Handler* unk_1c;
    unsigned char unk_20[0x3c - 0x20];
};

class UnkType_10b75e30_Object
{
public:
    unsigned char unk_00[0x68];
    std::vector<UnkType_10b75e30_Entry> unk_68;
    unsigned char unk_78[0xa8 - 0x78];
    short unk_a8;
};

class UnkType_10b75e30
{
public:
    void Unk_10b75e30(UnkType_10b75e30_Object* Object, int Value);

private:
    unsigned char unk_00[0x10];
    UnkType_10b75e30_Object* unk_10;
    int unk_14;
};

// UnkType_10b75e30::Unk_10b75e30
void UnkType_10b75e30::Unk_10b75e30(UnkType_10b75e30_Object* Object, int Value)
{
    if ( Object && (short)Object->unk_68.size() )
    {
        UnkType_10b75e30_Handler* Handler = Object->unk_68[Object->unk_a8].unk_1c;
        if ( Handler )
        {
            unk_10 = Object;
            unk_14 = Value;
            Handler->VirtualSlot6();
        }
    }
}

// Function at VA 0x10b75e90 taking an object: when it is set, for every 60-byte entry of its vector
// at 0x68 (count and index taken as shorts) whose handler at 0x1c is set, while its vector of
// pointers at 0x78 holds more than one (count taken as a char), passes the entry's index, 1 and the
// text of the string the method at VA 0x10ad6950 makes from the string the handler's virtual slot
// 13 (vtable offset 0x34) returns (L"" when empty) to the object's method at VA 0x10d2dca0; both
// temporary strings are destroyed through the destructor at VA 0x1090ba70. The vectors never
// allocate here, so the default allocator stands in. The class, member and function names are
// invented; the offsets, the slot and the addresses are the binary's.

class UnkType_10b75e90_String
{
public:
    ~UnkType_10b75e90_String();

    const unsigned short* operator*() const
    {
        return unk_04 ? unk_00 : L"";
    }

    UnkType_10b75e90_String Unk_10ad6950() const;

private:
    unsigned short* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_10b75e90_Handler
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
    virtual UnkType_10b75e90_String VirtualSlot13();
};

class UnkType_10b75e90_Entry
{
public:
    unsigned char unk_00[0x1c];
    UnkType_10b75e90_Handler* unk_1c;
    unsigned char unk_20[0x3c - 0x20];
};

class UnkType_10b75e90_Item;

class UnkType_10b75e90_Object
{
public:
    void Unk_10d2dca0(int Index, int Flag, const unsigned short* Text);

    unsigned char unk_00[0x68];
    std::vector<UnkType_10b75e90_Entry> unk_68;
    std::vector<UnkType_10b75e90_Item*> unk_78;
};

// Unk_10b75e90
void Unk_10b75e90(UnkType_10b75e90_Object* Object)
{
    if ( !Object )
    {
        return;
    }
    for ( int Index = 0; Index < (short)Object->unk_68.size(); Index++ )
    {
        UnkType_10b75e90_Handler* Handler = Object->unk_68[(short)Index].unk_1c;
        if ( Handler && (char)Object->unk_78.size() > 1 )
        {
            UnkType_10b75e90_String Name = Handler->VirtualSlot13();
            Object->Unk_10d2dca0(Index, 1, *Name.Unk_10ad6950());
        }
    }
}

// Method at VA 0x10b76ad0: when the object at 0x30 is set, copies that object's short at 0xa8 to
// the word at 0x24 when its vector of 60-byte entries at 0x68 holds any, frees the pointer at 0x1c
// of every entry through slot 2 of the allocator at VA 0x111c88a0 (with the count and the index
// taken as shorts), then calls the object's method at VA 0x10d2f530. The vector never allocates
// here, so the default allocator stands in. The class, member and method names are invented; the
// offsets and the addresses are the binary's.

class UnkType_10b76ad0_Entry
{
public:
    unsigned char unk_00[0x1c];
    void* unk_1c;
    unsigned char unk_20[0x3c - 0x20];
};

class UnkType_10b76ad0_30
{
public:
    void Unk_10d2f530();

    unsigned char unk_00[0x68];
    std::vector<UnkType_10b76ad0_Entry> unk_68;
    unsigned char unk_78[0xa8 - 0x78];
    short unk_a8;
};

class UnkType_10b76ad0
{
public:
    void Unk_10b76ad0();

private:
    unsigned char unk_00[0x24];
    int unk_24;
    unsigned char unk_28[0x30 - 0x28];
    UnkType_10b76ad0_30* unk_30;
};

// UnkType_10b76ad0::Unk_10b76ad0
void UnkType_10b76ad0::Unk_10b76ad0()
{
    if ( unk_30 )
    {
        if ( (short)unk_30->unk_68.size() > 0 )
        {
            unk_24 = unk_30->unk_a8;
        }
        for ( int Index = 0; Index < (short)unk_30->unk_68.size(); Index++ )
        {
            GUnk_111c88a0->Free(unk_30->unk_68[(short)Index].unk_1c);
        }
        unk_30->Unk_10d2f530();
    }
}

// Method at VA 0x10b78530: when the object at 0x24 is set, deletes the member at 0x1c of every
// 60-byte entry of that object's vector at 0x68 that has one (its two strings at 0x0c and 0x00
// destroyed through the destructor at VA 0x1090ba70, its memory freed through slot 2 of the
// allocator at VA 0x111c88a0), with the count and the index taken as shorts, then calls the
// object's method at VA 0x10d2f530. The vector never allocates here, so the default allocator
// stands in. The class, member and method names are invented; the offsets and the addresses are the
// binary's.

// operator delete
inline void operator delete(void* Original)
{
    GUnk_111c88a0->Free(Original);
}

class UnkType_10b78530_String
{
public:
    ~UnkType_10b78530_String();

private:
    unsigned short* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_10b78530_Data
{
public:
    UnkType_10b78530_String unk_00;
    UnkType_10b78530_String unk_0c;
};

class UnkType_10b78530_Entry
{
public:
    unsigned char unk_00[0x1c];
    UnkType_10b78530_Data* unk_1c;
    unsigned char unk_20[0x3c - 0x20];
};

class UnkType_10b78530_24
{
public:
    void Unk_10d2f530();

    unsigned char unk_00[0x68];
    std::vector<UnkType_10b78530_Entry> unk_68;
};

class UnkType_10b78530
{
public:
    void Unk_10b78530();

private:
    unsigned char unk_00[0x24];
    UnkType_10b78530_24* unk_24;
};

// UnkType_10b78530::Unk_10b78530
void UnkType_10b78530::Unk_10b78530()
{
    if ( unk_24 )
    {
        for ( int Index = 0; Index < (short)unk_24->unk_68.size(); Index++ )
        {
            UnkType_10b78530_Data* Data = unk_24->unk_68[(short)Index].unk_1c;
            if ( Data )
            {
                delete Data;
            }
        }
        unk_24->Unk_10d2f530();
    }
}
