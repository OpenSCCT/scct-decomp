// ai_controller_checks.cpp -- functions at file offsets 0x29a650 to 0x29a8a0.

// Method at VA 0x10b9a650: returns whether the float at 0x430 of the object at 0x78, less the float
// at 0x50 of the object at 0x41c, is below 0.2. The class, member and method names are invented;
// the offsets and the constant are the binary's.

class UnkType_10b9a650_78
{
public:
    char unk_0[0x430];
    float unk_430;
};

class UnkType_10b9a650_41c
{
public:
    char unk_0[0x50];
    float unk_50;
};

class UnkType_10b9a650
{
public:
    int Unk_10b9a650();

private:
    char unk_0[0x78];
    UnkType_10b9a650_78* unk_78;
    char unk_7c[0x41c - 0x7c];
    UnkType_10b9a650_41c* unk_41c;
};

// UnkType_10b9a650::Unk_10b9a650
int UnkType_10b9a650::Unk_10b9a650()
{
    return unk_78->unk_430 - unk_41c->unk_50 < 0.2f;
}

// Method at VA 0x10b9a680 taking an object: returns 1 when the object is set, bit 4 of its word at
// 0x2c is set, and either its word at 0x420 is not positive, its method at VA 0x10cd72b0 accepts a
// name built from L"s_Unconscious" by the constructor at VA 0x10cd4790, or bit 6 of 0x2c is set and
// the object at 0x161c has bit 1 of its word at 0x514 set; otherwise returns 0. The class, member
// and method names are invented; the offsets, the string and the addresses are the binary's.

class UnkType_10b9a680_Name
{
public:
    UnkType_10b9a680_Name(const unsigned short* Text, int Mode);

private:
    int unk_00;
};

class UnkType_10b9a680_161c
{
public:
    unsigned char unk_00[0x514];
    int unk_514;
};

class UnkType_10b9a680_Other
{
public:
    int Unk_10cd72b0(const UnkType_10b9a680_Name& Name);

    unsigned char unk_00[0x2c];
    int unk_2c;
    unsigned char unk_30[0x420 - 0x30];
    int unk_420;
    unsigned char unk_424[0x161c - 0x424];
    UnkType_10b9a680_161c* unk_161c;
};

class UnkType_10b9a680
{
public:
    int Unk_10b9a680(UnkType_10b9a680_Other* Other);
};

// UnkType_10b9a680::Unk_10b9a680
int UnkType_10b9a680::Unk_10b9a680(UnkType_10b9a680_Other* Other)
{
    if ( Other && ( Other->unk_2c & 0x10 ) )
    {
        if ( Other->unk_420 > 0 )
        {
            UnkType_10b9a680_Name Name(L"s_Unconscious", 1);
            if ( !Other->Unk_10cd72b0(Name)
                && !( ( Other->unk_2c & 0x40 ) && Other->unk_161c
                      && ( Other->unk_161c->unk_514 & 2 ) ) )
            {
                return 0;
            }
        }
        return 1;
    }
    return 0;
}

// File offset 0x29a700, VA 0x10b9a700: it returns 1 when its argument is non-null and appears in
// the chain of objects that starts at offset 0x764 of the object at offset 0x78 and is linked
// through offset 0x270; otherwise 0. The class, method and member names are invented; the offset
// and the bytes are the binary's.

class UnkType_10b9a700_Link
{
public:
    unsigned char unk_0[0x270];
    UnkType_10b9a700_Link* unk_270;
};

class UnkType_10b9a700_Owner
{
public:
    unsigned char unk_0[0x764];
    UnkType_10b9a700_Link* unk_764;
};

class UnkType_10b9a700
{
public:
    unsigned char unk_0[0x78];
    UnkType_10b9a700_Owner* unk_78;

    int Unk_10b9a700(UnkType_10b9a700_Link* Other);
};

// UnkType_10b9a700::Unk_10b9a700
int UnkType_10b9a700::Unk_10b9a700(UnkType_10b9a700_Link* Other)
{
    if ( Other )
    {
        for ( UnkType_10b9a700_Link* Link = unk_78->unk_764; Link; Link = Link->unk_270 )
        {
            if ( Other == Link )
            {
                return 1;
            }
        }
    }
    return 0;
}

// Method at VA 0x10b9a730 taking an object and a value: makes a function-local static name
// L"s_Ledge" on first use (through the name constructor at VA 0x10cd4790 with 2); when the object's
// member at 0x2b4 is set, that member's method at VA 0x10cd72b0 accepts the name, and the float at
// 0xf0 of the object at 0x41c exceeds the object's float at 0xf0 by more than 35, passes the value
// to the object's virtual slot 198 (vtable offset 0x318), otherwise to its virtual slot 197 (vtable
// offset 0x314). The class, member and method names are invented; the offsets, the slots, the
// string and the addresses are the binary's.

class UnkType_10b9a730_Name
{
public:
    UnkType_10b9a730_Name(const unsigned short* Text, int FindType);

private:
    int unk_00;
};

class UnkType_10b9a730_2b4
{
public:
    int Unk_10cd72b0(const UnkType_10b9a730_Name& Name);
};

class UnkType_10b9a730_Other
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
    virtual void VirtualSlot197(int Value);
    virtual void VirtualSlot198(int Value);

    unsigned char unk_04[0xf0 - 0x04];
    float unk_f0;
    unsigned char unk_f4[0x2b4 - 0xf4];
    UnkType_10b9a730_2b4* unk_2b4;
};

class UnkType_10b9a730_41c
{
public:
    unsigned char unk_00[0xf0];
    float unk_f0;
};

class UnkType_10b9a730
{
public:
    void Unk_10b9a730(UnkType_10b9a730_Other* Other, int Value);

private:
    unsigned char unk_00[0x41c];
    UnkType_10b9a730_41c* unk_41c;
};

// UnkType_10b9a730::Unk_10b9a730
void UnkType_10b9a730::Unk_10b9a730(UnkType_10b9a730_Other* Other, int Value)
{
    static UnkType_10b9a730_Name Ledge(L"s_Ledge", 2);
    if ( Other->unk_2b4 && Other->unk_2b4->Unk_10cd72b0(Ledge)
        && unk_41c->unk_f0 - Other->unk_f0 > 35.0f )
    {
        Other->VirtualSlot198(Value);
        return;
    }
    Other->VirtualSlot197(Value);
}

// File offset 0x29a8a0, VA 0x10b9a8a0: it follows the pointer at offset 0x4d0 and then the one at
// 0x28 of that object, and returns the second object when its byte at 0x28 is 2 and its flags at
// 0xc8 have bit 0x10000 set and none of 0x15; otherwise null. The class, method and member names
// are invented; the offset and the bytes are the binary's.

class UnkType_10b9a8a0;

class UnkOwner_10b9a8a0
{
public:
    unsigned char unk_0[0x28];
    UnkType_10b9a8a0* unk_28;
};

class UnkType_10b9a8a0
{
public:
    unsigned char unk_0[0x28];
    unsigned char unk_28;
    unsigned char unk_29[0xc8 - 0x29];
    int unk_c8;
    unsigned char unk_cc[0x4d0 - 0xcc];
    UnkOwner_10b9a8a0* unk_4d0;

    UnkType_10b9a8a0* Unk_10b9a8a0();
};

// UnkType_10b9a8a0::Unk_10b9a8a0
UnkType_10b9a8a0* UnkType_10b9a8a0::Unk_10b9a8a0()
{
    if ( unk_4d0 )
    {
        UnkType_10b9a8a0* Other = unk_4d0->unk_28;
        if ( Other && Other->unk_28 == 2 && ( Other->unk_c8 & 0x10000 )
            && !( Other->unk_c8 & 0x15 ) )
        {
            return Other;
        }
    }
    return 0;
}
