// level_info.cpp -- functions at file offsets 0x8e7d0 to 0x1a8340.

#include "actor_globals.h"
#include "../level/level_globals.h"

// Method at VA 0x1098e7d0: returns 1 when the method at VA 0x10aa7d00 or the method at VA
// 0x10aa7d20 returns nonzero, otherwise 0. The class and method names are invented; the addresses
// are the binary's.

class UnkType_1098e7d0
{
public:
    int Unk_1098e7d0();
    int Unk_10aa7d00();
    int Unk_10aa7d20();
};

// UnkType_1098e7d0::Unk_1098e7d0
int UnkType_1098e7d0::Unk_1098e7d0()
{
    return Unk_10aa7d00() || Unk_10aa7d20();
}

// Method at VA 0x1098fc90: takes the float that virtual slot 77 (vtable offset 0x134) of the object
// reached through the pointers at 0x7c, 0x38 and 0x48 returns for the byte at 0x4f; when the float
// at 0xa0 is nonzero and the float at 0x430 of the object at 0x78 minus the float at 0x344 is below
// it, returns that float scaled by the ratio of the two, and otherwise returns it unchanged. The
// class, member and method names are invented; the offsets and the slot are the binary's.

class UnkType_1098fc90_48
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
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual float VirtualSlot77(unsigned char Value);
};

class UnkType_1098fc90_38
{
public:
    unsigned char unk_00[0x48];
    UnkType_1098fc90_48* unk_48;
};

class UnkType_1098fc90_7c
{
public:
    unsigned char unk_00[0x38];
    UnkType_1098fc90_38* unk_38;
};

class UnkType_1098fc90_78
{
public:
    unsigned char unk_000[0x430];
    float unk_430;
};

class UnkType_1098fc90
{
public:
    float Unk_1098fc90();

private:
    unsigned char unk_000[0x4f];
    unsigned char unk_04f;
    unsigned char unk_050[0x78 - 0x50];
    UnkType_1098fc90_78* unk_078;
    UnkType_1098fc90_7c* unk_07c;
    unsigned char unk_080[0xa0 - 0x80];
    float unk_0a0;
    unsigned char unk_0a4[0x344 - 0xa4];
    float unk_344;
};

// UnkType_1098fc90::Unk_1098fc90
float UnkType_1098fc90::Unk_1098fc90()
{
    float Value = unk_07c->unk_38->unk_48->VirtualSlot77(unk_04f);
    if ( unk_0a0 != 0.0f )
    {
        float Elapsed = unk_078->unk_430 - unk_344;
        if ( Elapsed < unk_0a0 )
        {
            return Value * ( Elapsed / unk_0a0 );
        }
    }
    return Value;
}

// Method at VA 0x10990b80: when the global at VA 0x11232794 is set and the pointer at 0x78 is set,
// sets the global at VA 0x11232790 and bit 2 of the flags at 0x4a4 of the object at 0x78, calls
// virtual slot 4 with the result of the method at VA 0x10cd92d0 (called with the global at VA
// 0x111fa120 and three zeros), then clears the bit and the global again. The class, member and
// method names are invented; the offsets, the slot and the addresses are the binary's.

class UnkType_10990b80_Other
{
public:
    unsigned char unk_00[0x4a4];
    unsigned int unk_4a4;
};

class UnkType_10990b80
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4(int Value);

    void Unk_10990b80();
    int Unk_10cd92d0(int Name, int Arg1, int Arg2, int Arg3);

private:
    unsigned char unk_04[0x78 - 0x04];
    UnkType_10990b80_Other* unk_78;
};

// UnkType_10990b80::Unk_10990b80
void UnkType_10990b80::Unk_10990b80()
{
    if ( GUnk_11232794 && unk_78 )
    {
        GUnk_11232790 = 1;
        unk_78->unk_4a4 |= 2;
        VirtualSlot4(Unk_10cd92d0(GUnk_111fa120, 0, 0, 0));
        unk_78->unk_4a4 &= ~2;
        GUnk_11232790 = 0;
    }
}

// Method at VA 0x10991550 taking one argument: stores it at 0x394 and passes it to the function at
// VA 0x10990c40; when that returns an object, calls virtual slot 4 with the result of the method at
// VA 0x10cd92d0 (called with the global at VA 0x111fa058 and three zeros), then converts the
// integers at 0x8c and 0x90 of the object to the floats at 0x3d0 and 0x3d4. The class, member and
// method names are invented; the offsets, the slot and the addresses are the binary's.

class UnkType_10991550_Info
{
public:
    unsigned char unk_00[0x8c];
    int unk_8c;
    int unk_90;
};

UnkType_10991550_Info* Unk_10990c40(int Key);

class UnkType_10991550
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4(int Value);

    void Unk_10991550(int Key);
    int Unk_10cd92d0(int Name, int Arg1, int Arg2, int Arg3);

private:
    unsigned char unk_04[0x394 - 0x04];
    int unk_394;
    unsigned char unk_398[0x3d0 - 0x398];
    float unk_3d0;
    float unk_3d4;
};

// UnkType_10991550::Unk_10991550
void UnkType_10991550::Unk_10991550(int Key)
{
    unk_394 = Key;
    UnkType_10991550_Info* Info = Unk_10990c40(Key);
    if ( Info )
    {
        VirtualSlot4(Unk_10cd92d0(GUnk_111fa058, 0, 0, 0));
        unk_3d0 = Info->unk_8c;
        unk_3d4 = Info->unk_90;
    }
}

// Returns 1 when the pointer at offset 0x4c4 of this is set and bit 0x01 of the byte at offset 0x2c
// of the object it points to is set, otherwise 0. File offset 0x1a7d00, VA 0x10aa7d00. The class
// and method names are invented; the offsets are the binary's, and the pointee type is a guess.

class UnkTarget_10aa7d00;

class UnkType_10aa7d00
{
public:
    int UnkMethod_10aa7d00();

private:
    unsigned char unk_00[0x4c4];    // not read by this function
    UnkTarget_10aa7d00 *unk_4c4;    // guess: pointer to another object
};

class UnkTarget_10aa7d00
{
public:
    unsigned char unk_00[0x2c];     // not read by this function
    unsigned char unk_2c;
};

// UnkType_10aa7d00::UnkMethod_10aa7d00
int UnkType_10aa7d00::UnkMethod_10aa7d00()
{
    if ( unk_4c4 && ( unk_4c4->unk_2c & 1 ) )
    {
        return 1;
    }
    return 0;
}

// Returns 1 when the pointer at offset 0x4c4 of this is set and bit 0x01 of the byte at offset 0x44
// of the object it points to is set, otherwise 0. File offset 0x1a7d20, VA 0x10aa7d20. The class
// and method names are invented; the offsets are the binary's, and the pointee type is a guess.

class UnkTarget_10aa7d20;

class UnkType_10aa7d20
{
public:
    int UnkMethod_10aa7d20();

private:
    unsigned char unk_00[0x4c4];    // not read by this function
    UnkTarget_10aa7d20 *unk_4c4;    // guess: pointer to another object
};

class UnkTarget_10aa7d20
{
public:
    unsigned char unk_00[0x44];     // not read by this function
    unsigned char unk_44;
};

// UnkType_10aa7d20::UnkMethod_10aa7d20
int UnkType_10aa7d20::UnkMethod_10aa7d20()
{
    if ( unk_4c4 && ( unk_4c4->unk_44 & 1 ) )
    {
        return 1;
    }
    return 0;
}

// File offset 0x1a8340, VA 0x10aa8340: Unless bit 4 of the byte at offset 0x28 is set, it stores at
// offset 0xac a 12-byte record built from the pointer at offset 0x78, -1 and a zero byte. Its two
// arguments are never read. The class, method and member names are invented; the offset and the
// bytes are the binary's.

struct UnkType_10aa8340_Record
{
    void* unk_0;
    int unk_4;
    unsigned char unk_8;

    UnkType_10aa8340_Record(void* First, int Second, unsigned char Third)
        : unk_0(First), unk_4(Second), unk_8(Third)
    {
    }
};

class UnkType_10aa8340
{
public:
    unsigned char unk_0[0x28];
    unsigned char unk_28;
    unsigned char unk_29[0x78 - 0x29];
    void* unk_78;
    unsigned char unk_7c[0xac - 0x7c];
    UnkType_10aa8340_Record unk_ac;

    void Unk_10aa8340(int First, int Second);
};

// UnkType_10aa8340::Unk_10aa8340
void UnkType_10aa8340::Unk_10aa8340(int First, int Second)
{
    if ( !( unk_28 & 4 ) )
    {
        unk_ac = UnkType_10aa8340_Record(unk_78, -1, 0);
    }
}
