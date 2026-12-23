// echelon_pawn.cpp -- virtual function 203 of AEPawn.

#include "pawn_globals.h"

// Method at VA 0x10b7e600 taking two arguments: when the object at 0x184 is set and its chain of
// pointers (from 0x24, following 0x28) reaches the object the global at VA 0x111f8ae8 holds (filled
// in first from L"Engine" by the function at VA 0x10a031a0 followed by the function at VA
// 0x109d0630), passes both arguments to the method at VA 0x109ee4a0 of what that object's virtual
// slot 33 (vtable offset 0x84) returns for this object. The class, member and method names are
// invented; the offsets, the slot, the string and the addresses are the binary's.

UnkType_111f8ae8* Unk_10a031a0(const unsigned short* Package);

void Unk_109d0630();

class UnkType_10b7e600;

class UnkType_10b7e600_Result
{
public:
    void Unk_109ee4a0(int First, int Second);
};

class UnkType_10b7e600_184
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
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual UnkType_10b7e600_Result* VirtualSlot33(UnkType_10b7e600* Owner);

    int UnkInheritsFrom(UnkType_111f8ae8* Target)
    {
        for ( UnkType_111f8ae8* Link = unk_24; Link; Link = Link->unk_28 )
        {
            if ( Link == Target )
            {
                return 1;
            }
        }
        return Target == 0;
    }

    unsigned char unk_04[0x24 - 0x04];
    UnkType_111f8ae8* unk_24;
};

class UnkType_10b7e600
{
public:
    void Unk_10b7e600(int First, int Second);

    static UnkType_111f8ae8* UnkLazyTarget()
    {
        if ( !GUnk_111f8ae8 )
        {
            GUnk_111f8ae8 = Unk_10a031a0(L"Engine");
            Unk_109d0630();
        }
        return GUnk_111f8ae8;
    }

private:
    unsigned char unk_00[0x184];
    UnkType_10b7e600_184* unk_184;
};

// UnkType_10b7e600::Unk_10b7e600
void UnkType_10b7e600::Unk_10b7e600(int First, int Second)
{
    if ( unk_184 && unk_184->UnkInheritsFrom(UnkLazyTarget()) )
    {
        UnkType_10b7e600_Result* Result = unk_184->VirtualSlot33(this);
        Result->Unk_109ee4a0(First, Second);
    }
}

// File offset 0x27ef90, VA 0x10b7ef90: Unless bit 0x20 of the flags at offset 0x2c is set while the
// object at offset 0x78 exists and lacks bit 0x1 in its byte at offset 0x5cc, it takes a non-null
// argument whose word at offset 0x3c is zero: it sets bit field 17 of the word at offset 0x2b0,
// stores the argument at offset 0x984, clears the words at 0x988 and 0x98c and bit field 30 of the
// word at offset 0x748. The class, method and member names are invented; the offset and the bytes
// are the binary's.

class UnkType_10b7ef90_Item
{
public:
    unsigned char unk_0[0x3c];
    int unk_3c;
};

class UnkType_10b7ef90_Owner
{
public:
    unsigned char unk_0[0x5cc];
    unsigned char unk_5cc;
};

class UnkType_10b7ef90
{
public:
    unsigned char unk_0[0x2c];
    int unk_2c;
    unsigned char unk_30[0x78 - 0x30];
    UnkType_10b7ef90_Owner* unk_78;
    unsigned char unk_7c[0x2b0 - 0x7c];
    unsigned int unk_2b0_0 : 17;
    unsigned int unk_2b0_17 : 1;
    unsigned char unk_2b4[0x748 - 0x2b4];
    unsigned int unk_748_0 : 30;
    unsigned int unk_748_30 : 1;
    unsigned char unk_74c[0x984 - 0x74c];
    UnkType_10b7ef90_Item* unk_984;
    int unk_988;
    int unk_98c;

    void Unk_10b7ef90(UnkType_10b7ef90_Item* Item);
};

// UnkType_10b7ef90::Unk_10b7ef90
void UnkType_10b7ef90::Unk_10b7ef90(UnkType_10b7ef90_Item* Item)
{
    if ( ( !( unk_2c & 0x20 ) || !unk_78 || ( unk_78->unk_5cc & 1 ) ) && Item && !Item->unk_3c )
    {
        unk_2b0_17 = 1;
        unk_984 = Item;
        unk_988 = 0;
        unk_748_30 = 0;
        unk_98c = 0;
    }
}

// Method at VA 0x10b84ee0: passes this object to virtual slot 33 (vtable offset 0x84) of the object
// at 0x184, looks the word at 0x64 up with the function at VA 0x109353f0, and returns 1 when the
// result's method at VA 0x109d5380 returns more than 0.0001 for any of 2, 3 and 5; otherwise
// returns 0. The class, member and method names are invented; the offsets, the slot and the
// addresses are the binary's.

class UnkType_10b84ee0;

class UnkType_10b84ee0_184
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
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33(UnkType_10b84ee0* Owner);
};

class UnkType_10b84ee0_Found
{
public:
    float Unk_109d5380(int Index);
};

UnkType_10b84ee0_Found* Unk_109353f0(int Key);

class UnkType_10b84ee0
{
public:
    int Unk_10b84ee0();

private:
    unsigned char unk_00[0x64];
    int unk_64;
    unsigned char unk_68[0x184 - 0x68];
    UnkType_10b84ee0_184* unk_184;
};

// UnkType_10b84ee0::Unk_10b84ee0
int UnkType_10b84ee0::Unk_10b84ee0()
{
    unk_184->VirtualSlot33(this);
    UnkType_10b84ee0_Found* Found = Unk_109353f0(unk_64);
    if ( Found->Unk_109d5380(2) > 0.0001f || Found->Unk_109d5380(3) > 0.0001f
        || Found->Unk_109d5380(5) > 0.0001f )
    {
        return 1;
    }
    return 0;
}
