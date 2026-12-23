// swinging_door.cpp -- functions at file offsets 0x33c320 to 0x33d730.

// File offset 0x33c320, VA 0x10c3c320: when the method at 0x10befc90 returns 1 for the member at
// 0xe8 of Other and 0, it copies the 12-byte block at 0x578 to 0x510; otherwise it copies the one
// at 0x56c. The class, method, structure, member and parameter names are invented; the offsets and
// the bytes are the binary's.

struct UnkType_10c3c320_Vector
{
    float unk_0;
    float unk_4;
    float unk_8;
};

class UnkType_10c3c320_Other
{
public:
    unsigned char unk_0[0xe8];
    int unk_e8;
};

class UnkType_10c3c320
{
public:
    int Unk_10befc90(int* Value, int Flags);
    void Unk_10c3c320(UnkType_10c3c320_Other* Other);

    unsigned char unk_0[0x510];
    UnkType_10c3c320_Vector unk_510;
    unsigned char unk_51c[0x50];
    UnkType_10c3c320_Vector unk_56c;
    UnkType_10c3c320_Vector unk_578;
};

// UnkType_10c3c320::Unk_10c3c320
void UnkType_10c3c320::Unk_10c3c320(UnkType_10c3c320_Other* Other)
{
    if ( Unk_10befc90(&Other->unk_e8, 0) == 1 )
    {
        unk_510 = unk_578;
    }
    else
    {
        unk_510 = unk_56c;
    }
}

// File offset 0x33c380, VA 0x10c3c380: it returns by value the 12-byte value at offset 0x56c when
// the word its argument points to is 1, else the one at offset 0x578. The class, method and member
// names are invented; the offset and the bytes are the binary's.

struct UnkType_10c3c380_Triple
{
    int unk_0;
    int unk_4;
    int unk_8;
};

class UnkType_10c3c380
{
public:
    unsigned char unk_0[0x56c];
    UnkType_10c3c380_Triple unk_56c;
    UnkType_10c3c380_Triple unk_578;

    UnkType_10c3c380_Triple Unk_10c3c380(const int& Kind) const;
};

// UnkType_10c3c380::Unk_10c3c380
UnkType_10c3c380_Triple UnkType_10c3c380::Unk_10c3c380(const int& Kind) const
{
    if ( Kind == 1 )
    {
        return unk_56c;
    }
    return unk_578;
}

// A member function at VA 0x10c3c400 that calls the member at VA 0x10bf0380 and then clears bit 0
// of the flags at 0x5b4. The class, method and member names are invented; the offsets and addresses
// are the binary's.

class UnkType_10c3c400
{
public:
    void Unk_10bf0380();
    void Unk_10c3c400();

private:
    unsigned char unk_000[0x5b4];
    unsigned int unk_5b4;
};

// UnkType_10c3c400::Unk_10c3c400
void UnkType_10c3c400::Unk_10c3c400()
{
    Unk_10bf0380();
    unk_5b4 &= ~1;
}

// File offset 0x33c420, VA 0x10c3c420: it returns the word at 0x284 of the object at 0x5a8 when bit
// 5 of Other's word at 0x2c and bit 2 of the word at 0x4b8 are set, or bit 6 of Other's word and
// bit 0 of the word at 0x5b4; else, when the word at 0x404 or 0x408 is set, the method at
// 0x10befe30's nonzero result for Other; else that same word at 0x284. The class, method, member,
// local and parameter names are invented; the offsets and the bytes are the binary's.

class UnkType_10c3c420_Other
{
public:
    unsigned char unk_0[0x2c];
    int unk_2c;
};

class UnkType_10c3c420_Target
{
public:
    unsigned char unk_0[0x284];
    int unk_284;
};

class UnkType_10c3c420
{
public:
    int Unk_10befe30(UnkType_10c3c420_Other* Other);
    int Unk_10c3c420(UnkType_10c3c420_Other* Other);

    unsigned char unk_0[0x404];
    int unk_404;
    int unk_408;
    unsigned char unk_40c[0xac];
    int unk_4b8;
    unsigned char unk_4bc[0xec];
    UnkType_10c3c420_Target* unk_5a8;
    unsigned char unk_5ac[0x8];
    int unk_5b4;
};

// UnkType_10c3c420::Unk_10c3c420
int UnkType_10c3c420::Unk_10c3c420(UnkType_10c3c420_Other* Other)
{
    int Result;

    if ( (Other->unk_2c & 0x20) && (unk_4b8 & 4) )
    {
        return unk_5a8->unk_284;
    }
    if ( (Other->unk_2c & 0x40) && (unk_5b4 & 1) )
    {
        return unk_5a8->unk_284;
    }
    if ( unk_404 != 0 || unk_408 != 0 )
    {
        Result = Unk_10befe30(Other);
        if ( Result != 0 )
        {
            return Result;
        }
    }
    return unk_5a8->unk_284;
}

// File offset 0x33c6d0, VA 0x10c3c6d0: when the object at 0x40c is set, it passes Value to that
// object's virtual slot 195 with the object's own link at 0x40c cleared for the call when it points
// back here, and returns 0 when that fails. It then returns whether virtual slot 190 for Value
// equals the word at 0x284 of the object at 0x5a8. The class, method, member, local and parameter
// names are invented; the offsets, the slots and the bytes are the binary's.

class UnkType_10c3c6d0_Owner
{
public:
    unsigned char unk_0[0x284];
    int unk_284;
};

class UnkType_10c3c6d0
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
    virtual int VirtualSlot190(int Value);
    virtual void VirtualSlot191();
    virtual void VirtualSlot192();
    virtual void VirtualSlot193();
    virtual void VirtualSlot194();
    virtual int VirtualSlot195(int Value);
    int Unk_10c3c6d0(int Value);

    unsigned char unk_4[0x408];
    UnkType_10c3c6d0* unk_40c;
    unsigned char unk_410[0x198];
    UnkType_10c3c6d0_Owner* unk_5a8;
};

// UnkType_10c3c6d0::Unk_10c3c6d0
int UnkType_10c3c6d0::Unk_10c3c6d0(int Value)
{
    if ( unk_40c != 0 )
    {
        UnkType_10c3c6d0* Saved = unk_40c->unk_40c;
        int Result;

        if ( Saved == this )
        {
            unk_40c->unk_40c = 0;
        }
        Result = unk_40c->VirtualSlot195(Value);
        unk_40c->unk_40c = Saved;
        if ( !Result )
        {
            return 0;
        }
    }
    return VirtualSlot190(Value) == unk_5a8->unk_284;
}

// A member function at VA 0x10c3c740 that calls the member at VA 0x10bef850 and then, when the
// pointer at 0x40c is not null, clears the byte at 0x400 of its object. The class, method and
// member names are invented; the offsets and addresses are the binary's.

class UnkType_10c3c740_Item
{
public:
    unsigned char unk_000[0x400];
    unsigned char unk_400;
};

class UnkType_10c3c740
{
public:
    void Unk_10bef850();
    void Unk_10c3c740();

private:
    unsigned char unk_000[0x40c];
    UnkType_10c3c740_Item* unk_40c;
};

// UnkType_10c3c740::Unk_10c3c740
void UnkType_10c3c740::Unk_10c3c740()
{
    Unk_10bef850();
    if ( unk_40c )
    {
        unk_40c->unk_400 = 0;
    }
}

// A member function at VA 0x10c3d730 that calls the member at VA 0x10c3d5f0 and then passes its
// argument to the member at VA 0x10bef740. The class, method and parameter names are invented; the
// addresses are the binary's.

class UnkType_10c3d730
{
public:
    void Unk_10bef740(int Value);
    void Unk_10c3d5f0();
    void Unk_10c3d730(int Value);
};

// UnkType_10c3d730::Unk_10c3d730
void UnkType_10c3d730::Unk_10c3d730(int Value)
{
    Unk_10c3d5f0();
    Unk_10bef740(Value);
}
