// echelon_pawn_state.cpp -- functions at file offsets 0x27c050 to 0x28cfe0.

#include "pawn_globals.h"

// Method at VA 0x10b7c050: when flag 8 at 0x748 is set, moves the float at 0x96c toward the float
// at 0x970 by the float at 0x974 times the float at 0x75c of the object at 0x78, stopping on it;
// once it is there and flag 0x10 is set, clears flag 8 and calls the method at VA 0x109d5310 of the
// object at 0x64 with 15 and 0. The class, member, method and local names are invented; the
// offsets, the constants and the address are the binary's.

class UnkType_10b7c050_Timer
{
public:
    char unk_0[0x75c];
    float unk_75c;
};

class UnkType_10b7c050_Notify
{
public:
    void Unk_109d5310(int Event, int Value);
};

class UnkType_10b7c050
{
public:
    void Unk_10b7c050();

private:
    char unk_0[0x64];
    UnkType_10b7c050_Notify* unk_64;
    char unk_68[0x78 - 0x68];
    UnkType_10b7c050_Timer* unk_78;
    char unk_7c[0x748 - 0x7c];
    unsigned int unk_748_0 : 3;
    unsigned int unk_748_3 : 1;
    unsigned int unk_748_4 : 1;
    char unk_74c[0x96c - 0x74c];
    float unk_96c;
    float unk_970;
    float unk_974;
};

// UnkType_10b7c050::Unk_10b7c050
void UnkType_10b7c050::Unk_10b7c050()
{
    if ( unk_748_3 )
    {
        float Current = unk_96c;
        bool bReached = Current == unk_970;

        if ( Current < unk_970 )
        {
            Current += unk_78->unk_75c * unk_974;
            if ( Current > unk_970 )
            {
                Current = unk_970;
                bReached = true;
            }
        }
        else if ( Current > unk_970 )
        {
            Current -= unk_78->unk_75c * unk_974;
            if ( Current < unk_970 )
            {
                Current = unk_970;
                bReached = true;
            }
        }
        unk_96c = Current;
        if ( bReached && unk_748_4 )
        {
            unk_748_3 = 0;
            unk_64->Unk_109d5310(15, 0);
        }
    }
}

// Method at VA 0x10b7c110: returns the mean of the ten floats at 0x780 (their sum times 0.1). The
// class, member and method names are invented; the offsets and the constant are the binary's.

class UnkType_10b7c110
{
public:
    float Unk_10b7c110();

private:
    char unk_0[0x780];
    float unk_780[10];
};

// UnkType_10b7c110::Unk_10b7c110
float UnkType_10b7c110::Unk_10b7c110()
{
    float Sum = 0.0f;
    int i;

    for ( i = 0; i < 10; i++ )
    {
        Sum += unk_780[i];
    }
    return Sum * 0.1f;
}

// File offset 0x27c160, VA 0x10b7c160: it stores its float argument in the ten-entry array at
// offset 0x780 at the index held in the byte at offset 0x77c, then advances that index, wrapping to
// 0 at 10. The class, method and member names are invented; the offset and the bytes are the
// binary's.

class UnkType_10b7c160
{
public:
    unsigned char unk_0[0x77c];
    unsigned char unk_77c;
    unsigned char unk_77d[3];
    float unk_780[10];

    void Unk_10b7c160(float Value);
};

// UnkType_10b7c160::Unk_10b7c160
void UnkType_10b7c160::Unk_10b7c160(float Value)
{
    unk_780[unk_77c] = Value;
    unk_77c++;
    if ( unk_77c >= 10 )
    {
        unk_77c = 0;
    }
}

// Method at VA 0x10b7eed0 taking four arguments, of which it reads two: when the object at 0x48 of
// the object at 0x38 of the object at 0x7c is set and the first argument is set, passes this
// object, both arguments and four zeros to virtual slot 31 (vtable offset 0x7c) of the former,
// reads a float from virtual slot 24 (vtable offset 0x60) of the first argument, passes the first
// argument to this object's virtual slot 201 (vtable offset 0x324) when bit 6 of the word at 0x2c
// is set, and returns the float; otherwise returns -1. The class, member and method names are
// invented; the offsets and the slots are the binary's.

class UnkType_10b7eed0;

class UnkType_10b7eed0_Other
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
    virtual float VirtualSlot24();
};

class UnkType_10b7eed0_48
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
    virtual void VirtualSlot31(UnkType_10b7eed0* Owner, UnkType_10b7eed0_Other* Other, int Value,
                               int, int, int, int);
};

class UnkType_10b7eed0_38
{
public:
    unsigned char unk_00[0x48];
    UnkType_10b7eed0_48* unk_48;
};

class UnkType_10b7eed0_7c
{
public:
    unsigned char unk_00[0x38];
    UnkType_10b7eed0_38* unk_38;
};

class UnkType_10b7eed0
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
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual void VirtualSlot87();
    virtual void VirtualSlot88();
    virtual void VirtualSlot89();
    virtual void VirtualSlot90();
    virtual void VirtualSlot91();
    virtual void VirtualSlot92();
    virtual void VirtualSlot93();
    virtual void VirtualSlot94();
    virtual void VirtualSlot95();
    virtual void VirtualSlot96();
    virtual void VirtualSlot97();
    virtual void VirtualSlot98();
    virtual void VirtualSlot99();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual void VirtualSlot103();
    virtual void VirtualSlot104();
    virtual void VirtualSlot105();
    virtual void VirtualSlot106();
    virtual void VirtualSlot107();
    virtual void VirtualSlot108();
    virtual void VirtualSlot109();
    virtual void VirtualSlot110();
    virtual void VirtualSlot111();
    virtual void VirtualSlot112();
    virtual void VirtualSlot113();
    virtual void VirtualSlot114();
    virtual void VirtualSlot115();
    virtual void VirtualSlot116();
    virtual void VirtualSlot117();
    virtual void VirtualSlot118();
    virtual void VirtualSlot119();
    virtual void VirtualSlot120();
    virtual void VirtualSlot121();
    virtual void VirtualSlot122();
    virtual void VirtualSlot123();
    virtual void VirtualSlot124();
    virtual void VirtualSlot125();
    virtual void VirtualSlot126();
    virtual void VirtualSlot127();
    virtual void VirtualSlot128();
    virtual void VirtualSlot129();
    virtual void VirtualSlot130();
    virtual void VirtualSlot131();
    virtual void VirtualSlot132();
    virtual void VirtualSlot133();
    virtual void VirtualSlot134();
    virtual void VirtualSlot135();
    virtual void VirtualSlot136();
    virtual void VirtualSlot137();
    virtual void VirtualSlot138();
    virtual void VirtualSlot139();
    virtual void VirtualSlot140();
    virtual void VirtualSlot141();
    virtual void VirtualSlot142();
    virtual void VirtualSlot143();
    virtual void VirtualSlot144();
    virtual void VirtualSlot145();
    virtual void VirtualSlot146();
    virtual void VirtualSlot147();
    virtual void VirtualSlot148();
    virtual void VirtualSlot149();
    virtual void VirtualSlot150();
    virtual void VirtualSlot151();
    virtual void VirtualSlot152();
    virtual void VirtualSlot153();
    virtual void VirtualSlot154();
    virtual void VirtualSlot155();
    virtual void VirtualSlot156();
    virtual void VirtualSlot157();
    virtual void VirtualSlot158();
    virtual void VirtualSlot159();
    virtual void VirtualSlot160();
    virtual void VirtualSlot161();
    virtual void VirtualSlot162();
    virtual void VirtualSlot163();
    virtual void VirtualSlot164();
    virtual void VirtualSlot165();
    virtual void VirtualSlot166();
    virtual void VirtualSlot167();
    virtual void VirtualSlot168();
    virtual void VirtualSlot169();
    virtual void VirtualSlot170();
    virtual void VirtualSlot171();
    virtual void VirtualSlot172();
    virtual void VirtualSlot173();
    virtual void VirtualSlot174();
    virtual void VirtualSlot175();
    virtual void VirtualSlot176();
    virtual void VirtualSlot177();
    virtual void VirtualSlot178();
    virtual void VirtualSlot179();
    virtual void VirtualSlot180();
    virtual void VirtualSlot181();
    virtual void VirtualSlot182();
    virtual void VirtualSlot183();
    virtual void VirtualSlot184();
    virtual void VirtualSlot185();
    virtual void VirtualSlot186();
    virtual void VirtualSlot187();
    virtual void VirtualSlot188();
    virtual void VirtualSlot189();
    virtual void VirtualSlot190();
    virtual void VirtualSlot191();
    virtual void VirtualSlot192();
    virtual void VirtualSlot193();
    virtual void VirtualSlot194();
    virtual void VirtualSlot195();
    virtual void VirtualSlot196();
    virtual void VirtualSlot197();
    virtual void VirtualSlot198();
    virtual void VirtualSlot199();
    virtual void VirtualSlot200();
    virtual void VirtualSlot201(UnkType_10b7eed0_Other* Other);

    float Unk_10b7eed0(UnkType_10b7eed0_Other* Other, int Value, int Third, int Fourth);

private:
    unsigned char unk_04[0x2c - 0x04];
    int unk_2c;
    unsigned char unk_30[0x7c - 0x30];
    UnkType_10b7eed0_7c* unk_7c;
};

// UnkType_10b7eed0::Unk_10b7eed0
float UnkType_10b7eed0::Unk_10b7eed0(UnkType_10b7eed0_Other* Other, int Value, int Third,
                                     int Fourth)
{
    UnkType_10b7eed0_48* Handler = unk_7c->unk_38->unk_48;
    if ( Handler && Other )
    {
        Handler->VirtualSlot31(this, Other, Value, 0, 0, 0, 0);
        float Result = Other->VirtualSlot24();
        if ( unk_2c & 0x40 )
        {
            VirtualSlot201(Other);
        }
        return Result;
    }
    return -1.0f;
}

// Method at VA 0x10b80220 taking a float: when the object at 0x184 is set and its virtual slot 33
// (vtable offset 0x84) returns an object for this one, stores the double at 0xc4 of the object at
// 0x7c as a float at 0x7b4 and, unless that object's method at VA 0x109d53b0 returns 0 for 9, calls
// its method at VA 0x109d5740 with 9, 0, the float and 1; in every case clears bit 20 of the word
// at 0x744. The class, member and method names are invented; the offsets, the slot and the
// addresses are the binary's.

class UnkType_10b80220;

class UnkType_10b80220_Found
{
public:
    float Unk_109d53b0(int Channel);
    void Unk_109d5740(int Channel, int Mode, float Rate, int Flag);
};

class UnkType_10b80220_184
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
    virtual UnkType_10b80220_Found* VirtualSlot33(UnkType_10b80220* Owner);
};

#pragma pack(push, 4)

class UnkType_10b80220_7c
{
public:
    unsigned char unk_00[0xc4];
    double unk_c4;
};

#pragma pack(pop)

class UnkType_10b80220
{
public:
    void Unk_10b80220(float Rate);

private:
    unsigned char unk_00[0x7c];
    UnkType_10b80220_7c* unk_7c;
    unsigned char unk_80[0x184 - 0x80];
    UnkType_10b80220_184* unk_184;
    unsigned char unk_188[0x744 - 0x188];
    unsigned int unk_744;
    unsigned char unk_748[0x7b4 - 0x748];
    float unk_7b4;
};

// UnkType_10b80220::Unk_10b80220
void UnkType_10b80220::Unk_10b80220(float Rate)
{
    if ( unk_184 )
    {
        UnkType_10b80220_Found* Found = unk_184->VirtualSlot33(this);
        if ( Found )
        {
            unk_7b4 = (float)unk_7c->unk_c4;
            if ( Found->Unk_109d53b0(9) != 0.0f )
            {
                Found->Unk_109d5740(9, 0, Rate, 1);
            }
        }
    }
    unk_744 &= ~0x100000;
}

// Method at VA 0x10b802d0 taking one argument: when the object at 0x184 is set and its chain of
// pointers (from 0x24, following 0x28) reaches the object the global at VA 0x111f8ae8 holds (filled
// in first from L"Engine" by the function at VA 0x10a031a0 followed by the function at VA
// 0x109d0630), passes the argument on to the method at VA 0x10ad00c0 of the object at 0x15d0 when
// that is set. The class, member and method names are invented; the offsets, the string and the
// addresses are the binary's.

UnkType_111f8ae8* Unk_10a031a0(const unsigned short* Package);

void Unk_109d0630();

class UnkType_10b802d0_184
{
public:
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

    unsigned char unk_00[0x24];
    UnkType_111f8ae8* unk_24;
};

class UnkType_10b802d0_15d0
{
public:
    void Unk_10ad00c0(int Value);
};

class UnkType_10b802d0
{
public:
    void Unk_10b802d0(int Value);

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
    UnkType_10b802d0_184* unk_184;
    unsigned char unk_188[0x15d0 - 0x188];
    UnkType_10b802d0_15d0* unk_15d0;
};

// UnkType_10b802d0::Unk_10b802d0
void UnkType_10b802d0::Unk_10b802d0(int Value)
{
    if ( unk_184 && unk_184->UnkInheritsFrom(UnkLazyTarget()) && unk_15d0 )
    {
        unk_15d0->Unk_10ad00c0(Value);
    }
}

// Method at VA 0x10b80600: makes two function-local static names on first use (L"BF L Eye" and L"BF
// R Eye", through the name constructor at VA 0x10cd4790 with 2); when the object at 0x184 is set,
// its chain of pointers (from 0x24, following 0x28) reaches the object the global at VA 0x111f8ae8
// holds (filled in first from L"Engine" by the function at VA 0x10a031a0 followed by the function
// at VA 0x109d0630), and the object at 0x64 is set, passes each name with the three words made of
// the word at 0x93c, 0 and the word at 0x940, then 0, 1.0, 1.0, 1.0 and 0, to that object's method
// at VA 0x109d16e0. The class, member and method names are invented; the offsets, the strings, the
// constants and the addresses are the binary's.

class UnkType_10b80600_Name
{
public:
    UnkType_10b80600_Name(const unsigned short* Text, int FindType);

private:
    int unk_00;
};

class UnkType_10b80600_Rotator
{
public:
    UnkType_10b80600_Rotator(int First, int Second, int Third)
        : unk_00(First), unk_04(Second), unk_08(Third)
    {
    }

    int unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_10b80600_184
{
public:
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

    unsigned char unk_00[0x24];
    UnkType_111f8ae8* unk_24;
};

class UnkType_10b80600_64
{
public:
    void Unk_109d16e0(UnkType_10b80600_Name Name, UnkType_10b80600_Rotator Rotation, int Space,
                      float First, float Second, float Third, int Last);
};

class UnkType_10b80600
{
public:
    void Unk_10b80600();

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
    unsigned char unk_00[0x64];
    UnkType_10b80600_64* unk_64;
    unsigned char unk_68[0x184 - 0x68];
    UnkType_10b80600_184* unk_184;
    unsigned char unk_188[0x93c - 0x188];
    int unk_93c;
    int unk_940;
};

// UnkType_10b80600::Unk_10b80600
void UnkType_10b80600::Unk_10b80600()
{
    static UnkType_10b80600_Name LeftEye(L"BF L Eye", 2);
    static UnkType_10b80600_Name RightEye(L"BF R Eye", 2);
    if ( unk_184 && unk_184->UnkInheritsFrom(UnkLazyTarget()) && unk_64 )
    {
        unk_64->Unk_109d16e0(LeftEye, UnkType_10b80600_Rotator(unk_93c, 0, unk_940), 0,
                             1.0f, 1.0f, 1.0f, 0);
        unk_64->Unk_109d16e0(RightEye, UnkType_10b80600_Rotator(unk_93c, 0, unk_940), 0,
                             1.0f, 1.0f, 1.0f, 0);
    }
}

// File offset 0x281be0, VA 0x10b81be0: it returns 1 when a non-null entry of the pointer array at
// offset 0x11c (count at 0x120) has bit 0x8000 set in its flags at offset 0x2c and bit 0x8000000 in
// its flags at offset 0x28, is not the object at offset 0x6ec, and has a word other than -1 at
// offset 0x144; otherwise 0. The class, method and member names are invented; the offset and the
// bytes are the binary's.

class UnkType_10b81be0_Item
{
public:
    unsigned char unk_0[0x28];
    int unk_28;
    int unk_2c;
    unsigned char unk_30[0x144 - 0x30];
    int unk_144;
};

class UnkType_10b81be0
{
public:
    unsigned char unk_0[0x11c];
    UnkType_10b81be0_Item** unk_11c;
    int unk_120;
    unsigned char unk_124[0x6ec - 0x124];
    UnkType_10b81be0_Item* unk_6ec;

    int Unk_10b81be0();
};

// UnkType_10b81be0::Unk_10b81be0
int UnkType_10b81be0::Unk_10b81be0()
{
    for ( int i = 0; i < unk_120; i++ )
    {
        UnkType_10b81be0_Item* Item = unk_11c[i];
        if ( Item && ( Item->unk_2c & 0x8000 ) && ( Item->unk_28 & 0x8000000 ) && Item != unk_6ec
            && Item->unk_144 != -1 )
        {
            return 1;
        }
    }
    return 0;
}

// Method at VA 0x10b83020 taking three values, of which it reads the third: returns 1 when bit 25
// of the word at 0x748 is clear, the word at 0x6ec and the object at 0x184 are set, that object's
// method at VA 0x10907890 accepts what the method at VA 0x10906db0 returns, the function at VA
// 0x109353f0 finds something for what the object's virtual slot 33 (vtable offset 0x84) returns for
// this one, and either the third value is set or the found object's virtual slot 60 (vtable offset
// 0xf0) rejects 0; otherwise returns 0. The class, member and method names are invented; the
// offsets, the slots and the addresses are the binary's.

class UnkType_10b83020;

class UnkType_10b83020_Found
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
    virtual int VirtualSlot60(int Value);
};

UnkType_10b83020_Found* Unk_109353f0(int Key);

class UnkType_10b83020_184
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
    virtual int VirtualSlot33(UnkType_10b83020* Owner);

    int Unk_10907890(int Value);
};

class UnkType_10b83020
{
public:
    int Unk_10b83020(int First, int Second, int Third);
    int Unk_10906db0();

private:
    unsigned char unk_00[0x184];
    UnkType_10b83020_184* unk_184;
    unsigned char unk_188[0x6ec - 0x188];
    int unk_6ec;
    unsigned char unk_6f0[0x748 - 0x6f0];
    int unk_748;
};

// UnkType_10b83020::Unk_10b83020
int UnkType_10b83020::Unk_10b83020(int First, int Second, int Third)
{
    if ( !( unk_748 & 0x2000000 ) && unk_6ec && unk_184
        && unk_184->Unk_10907890(Unk_10906db0()) )
    {
        UnkType_10b83020_Found* Found = Unk_109353f0(unk_184->VirtualSlot33(this));
        if ( Found && ( Third || !Found->VirtualSlot60(0) ) )
        {
            return 1;
        }
    }
    return 0;
}

// Method at VA 0x10b8cfe0 taking an index: when the pointer at 0x2c8 + 4 * index is set, and its
// object at 0x41c is not both flagged (bit 1 of 0x424) and accepted by virtual slot 175 (vtable
// offset 0x2bc), stores 1 in its byte at 0x8e8, -1 at 0x8e4 and 0 at 0x8ec and 0x8f0. The class,
// member and method names are invented; the offsets and the slot are the binary's.

class UnkType_10b8cfe0_41c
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
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual void VirtualSlot87();
    virtual void VirtualSlot88();
    virtual void VirtualSlot89();
    virtual void VirtualSlot90();
    virtual void VirtualSlot91();
    virtual void VirtualSlot92();
    virtual void VirtualSlot93();
    virtual void VirtualSlot94();
    virtual void VirtualSlot95();
    virtual void VirtualSlot96();
    virtual void VirtualSlot97();
    virtual void VirtualSlot98();
    virtual void VirtualSlot99();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual void VirtualSlot103();
    virtual void VirtualSlot104();
    virtual void VirtualSlot105();
    virtual void VirtualSlot106();
    virtual void VirtualSlot107();
    virtual void VirtualSlot108();
    virtual void VirtualSlot109();
    virtual void VirtualSlot110();
    virtual void VirtualSlot111();
    virtual void VirtualSlot112();
    virtual void VirtualSlot113();
    virtual void VirtualSlot114();
    virtual void VirtualSlot115();
    virtual void VirtualSlot116();
    virtual void VirtualSlot117();
    virtual void VirtualSlot118();
    virtual void VirtualSlot119();
    virtual void VirtualSlot120();
    virtual void VirtualSlot121();
    virtual void VirtualSlot122();
    virtual void VirtualSlot123();
    virtual void VirtualSlot124();
    virtual void VirtualSlot125();
    virtual void VirtualSlot126();
    virtual void VirtualSlot127();
    virtual void VirtualSlot128();
    virtual void VirtualSlot129();
    virtual void VirtualSlot130();
    virtual void VirtualSlot131();
    virtual void VirtualSlot132();
    virtual void VirtualSlot133();
    virtual void VirtualSlot134();
    virtual void VirtualSlot135();
    virtual void VirtualSlot136();
    virtual void VirtualSlot137();
    virtual void VirtualSlot138();
    virtual void VirtualSlot139();
    virtual void VirtualSlot140();
    virtual void VirtualSlot141();
    virtual void VirtualSlot142();
    virtual void VirtualSlot143();
    virtual void VirtualSlot144();
    virtual void VirtualSlot145();
    virtual void VirtualSlot146();
    virtual void VirtualSlot147();
    virtual void VirtualSlot148();
    virtual void VirtualSlot149();
    virtual void VirtualSlot150();
    virtual void VirtualSlot151();
    virtual void VirtualSlot152();
    virtual void VirtualSlot153();
    virtual void VirtualSlot154();
    virtual void VirtualSlot155();
    virtual void VirtualSlot156();
    virtual void VirtualSlot157();
    virtual void VirtualSlot158();
    virtual void VirtualSlot159();
    virtual void VirtualSlot160();
    virtual void VirtualSlot161();
    virtual void VirtualSlot162();
    virtual void VirtualSlot163();
    virtual void VirtualSlot164();
    virtual void VirtualSlot165();
    virtual void VirtualSlot166();
    virtual void VirtualSlot167();
    virtual void VirtualSlot168();
    virtual void VirtualSlot169();
    virtual void VirtualSlot170();
    virtual void VirtualSlot171();
    virtual void VirtualSlot172();
    virtual void VirtualSlot173();
    virtual void VirtualSlot174();
    virtual int VirtualSlot175();

    unsigned char unk_04[0x424 - 0x04];
    int unk_424;
};

class UnkType_10b8cfe0_Item
{
public:
    unsigned char unk_00[0x41c];
    UnkType_10b8cfe0_41c* unk_41c;
    unsigned char unk_420[0x8e4 - 0x420];
    int unk_8e4;
    unsigned char unk_8e8;
    unsigned char unk_8e9[0x8ec - 0x8e9];
    int unk_8ec;
    int unk_8f0;
};

class UnkType_10b8cfe0
{
public:
    void Unk_10b8cfe0(int Index);

private:
    unsigned char unk_00[0x2c8];
    UnkType_10b8cfe0_Item* unk_2c8[1];
};

// UnkType_10b8cfe0::Unk_10b8cfe0
void UnkType_10b8cfe0::Unk_10b8cfe0(int Index)
{
    UnkType_10b8cfe0_Item* Item = unk_2c8[Index];
    if ( Item )
    {
        UnkType_10b8cfe0_41c* Other = Item->unk_41c;
        if ( !Other || !( Other->unk_424 & 2 ) || !Other->VirtualSlot175() )
        {
            Item->unk_8e8 = 1;
            Item->unk_8e4 = -1;
            Item->unk_8ec = 0;
            Item->unk_8f0 = 0;
        }
    }
}
