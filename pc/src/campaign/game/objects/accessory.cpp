// accessory.cpp -- functions at file offsets 0x2e9b30 to 0x2ef2a0.

// File offset 0x2e9b30, VA 0x10be9b30: it walks the chain of objects linked through offset 0xa8,
// starting at its argument, and returns 1 when one of them has bit 4 set in the flags at offset
// 0x2c, else 0. It does not read its this pointer. The class, method and member names are invented;
// the offset and the bytes are the binary's.

class UnkType_10be9b30
{
public:
    unsigned char unk_0[0x2c];
    int unk_2c;
    unsigned char unk_30[0xa8 - 0x30];
    UnkType_10be9b30* unk_a8;

    int Unk_10be9b30(UnkType_10be9b30* First);
};

// UnkType_10be9b30::Unk_10be9b30
int UnkType_10be9b30::Unk_10be9b30(UnkType_10be9b30* First)
{
    for ( UnkType_10be9b30* Link = First; Link; Link = Link->unk_a8 )
    {
        if ( Link->unk_2c & 4 )
        {
            return 1;
        }
    }
    return 0;
}

// File offset 0x2e9b60, VA 0x10be9b60: it walks the chain of objects linked through offset 0xa8,
// starting at its argument, and returns 1 when one of them has bit 0x10 set in the flags at offset
// 0x2c, else 0. It does not read its this pointer. The class, method and member names are invented;
// the offset and the bytes are the binary's.

class UnkType_10be9b60
{
public:
    unsigned char unk_0[0x2c];
    int unk_2c;
    unsigned char unk_30[0xa8 - 0x30];
    UnkType_10be9b60* unk_a8;

    int Unk_10be9b60(UnkType_10be9b60* First);
};

// UnkType_10be9b60::Unk_10be9b60
int UnkType_10be9b60::Unk_10be9b60(UnkType_10be9b60* First)
{
    for ( UnkType_10be9b60* Link = First; Link; Link = Link->unk_a8 )
    {
        if ( Link->unk_2c & 0x10 )
        {
            return 1;
        }
    }
    return 0;
}

// Method at VA 0x10be9b90 taking an object and a value: copies the word at 0x84 into the object
// when bit 15 of its word at 0x2c is set; then, when bits 0 and 1 of the word at 0x310 are both
// set, passes the word at 0x314, the address of a zeroed local, the address of the 12 bytes at 0xe8
// and the value to virtual slot 169 (vtable offset 0x2a4). The class, member and method names are
// invented; the offsets and the slot are the binary's.

class UnkType_10be9b90_Other
{
public:
    unsigned char unk_00[0x2c];
    int unk_2c;
    unsigned char unk_30[0x84 - 0x30];
    int unk_84;
};

class UnkType_10be9b90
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
    virtual void VirtualSlot169(int Handle, int* Out, int* Location, int Value);

    void Unk_10be9b90(UnkType_10be9b90_Other* Other, int Value);

private:
    unsigned char unk_04[0x84 - 0x04];
    int unk_84;
    unsigned char unk_88[0xe8 - 0x88];
    int unk_e8[3];
    unsigned char unk_f4[0x310 - 0xf4];
    int unk_310;
    int unk_314;
};

// UnkType_10be9b90::Unk_10be9b90
void UnkType_10be9b90::Unk_10be9b90(UnkType_10be9b90_Other* Other, int Value)
{
    if ( Other->unk_2c & 0x8000 )
    {
        Other->unk_84 = unk_84;
    }
    if ( ( unk_310 & 1 ) && ( unk_310 & 2 ) )
    {
        int Out = 0;
        VirtualSlot169(unk_314, &Out, unk_e8, Value);
    }
}

// Free function at VA 0x10be9d70: returns Value times 5 up to 40, times 10 up to 80 and times 20
// above that. The function and parameter names are invented; the constants are the binary's.

// Unk_10be9d70
float Unk_10be9d70(float Value)
{
    if ( Value <= 40.0f )
    {
        return Value * 5.0f;
    }
    if ( Value <= 80.0f )
    {
        return Value * 10.0f;
    }
    return Value * 20.0f;
}

// A member function at VA 0x10bef2a0 that passes its two arguments to the member at VA 0x10beafa0
// and then copies the byte at 0x08 of the object its second argument points to into the byte at
// 0x3fc. The class, method and member names are invented; the offsets and addresses are the
// binary's.

class UnkType_10bef2a0_Item
{
public:
    int unk_00;
    int unk_04;
    unsigned char unk_08;
};

class UnkType_10bef2a0
{
public:
    void Unk_10beafa0(int Value, UnkType_10bef2a0_Item* Item);
    void Unk_10bef2a0(int Value, UnkType_10bef2a0_Item* Item);

private:
    unsigned char unk_000[0x3fc];
    unsigned char unk_3fc;
};

// UnkType_10bef2a0::Unk_10bef2a0
void UnkType_10bef2a0::Unk_10bef2a0(int Value, UnkType_10bef2a0_Item* Item)
{
    Unk_10beafa0(Value, Item);
    unk_3fc = Item->unk_08;
}
