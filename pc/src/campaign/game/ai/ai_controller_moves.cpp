// ai_controller_moves.cpp -- functions at file offsets 0x29b8c0 to 0x29cb40.

// File offset 0x29b8c0, VA 0x10b9b8c0: it takes the object at offset 0x9c4 of the object at offset
// 0x41c; when that exists, has bit 0x40 set in its byte at offset 0x2c, and the slot at offset
// 0xa48 is empty, it stores it there, and when the slot at 0xa4c of the object at its offset 0x161c
// is also empty, links that object back to the object at offset 0x41c and sets the word at offset
// 0xa4c to 1. The class, method and member names are invented; the offset and the bytes are the
// binary's.

class UnkType_10b9b8c0;

class UnkType_10b9b8c0_Actor
{
public:
    unsigned char unk_0[0x2c];
    unsigned char unk_2c;
    unsigned char unk_2d[0x9c4 - 0x2d];
    UnkType_10b9b8c0_Actor* unk_9c4;
    unsigned char unk_9c8[0x161c - 0x9c8];
    UnkType_10b9b8c0* unk_161c;
};

class UnkType_10b9b8c0
{
public:
    unsigned char unk_0[0x41c];
    UnkType_10b9b8c0_Actor* unk_41c;
    unsigned char unk_420[0xa48 - 0x420];
    UnkType_10b9b8c0_Actor* unk_a48;
    int unk_a4c;

    void Unk_10b9b8c0();
};

// UnkType_10b9b8c0::Unk_10b9b8c0
void UnkType_10b9b8c0::Unk_10b9b8c0()
{
    UnkType_10b9b8c0_Actor* Other = unk_41c->unk_9c4;
    if ( Other && ( Other->unk_2c & 0x40 ) && !unk_a48 )
    {
        unk_a48 = Other;
        if ( !Other->unk_161c->unk_a4c )
        {
            Other->unk_161c->unk_a48 = unk_41c;
            unk_a4c = 1;
        }
    }
}

// Method at VA 0x10b9bff0 taking three values: asks the method at VA 0x10a58010 of the object at
// 0x518 for a result (starting at -1) with the values and the constants -1, 1, 0, 0, 0x1001; when
// the result is still negative, asks its method at VA 0x10a5c380 with 0, -1, 0, 1 instead; returns
// the result. The class, member and method names are invented; the offsets and the addresses are
// the binary's.

class UnkType_10b9bff0_518
{
public:
    void Unk_10a58010(int First, int Second, int* Result, int Third, int, int, int, int, int);
    void Unk_10a5c380(int First, int Second, int* Result, int Third, int, int, int, int);
};

class UnkType_10b9bff0
{
public:
    int Unk_10b9bff0(int First, int Second, int Third);

private:
    unsigned char unk_00[0x518];
    UnkType_10b9bff0_518* unk_518;
};

// UnkType_10b9bff0::Unk_10b9bff0
int UnkType_10b9bff0::Unk_10b9bff0(int First, int Second, int Third)
{
    int Result = -1;
    unk_518->Unk_10a58010(First, Second, &Result, Third, -1, 1, 0, 0, 0x1001);
    if ( Result < 0 )
    {
        unk_518->Unk_10a5c380(First, Second, &Result, Third, 0, -1, 0, 1);
    }
    return Result;
}

// Method at VA 0x10b9c560: when bit 1 of the word at 0x538 of the object at 0x6ec of the object at
// 0x41c is set, clears the counter at 0x990 and returns 2; otherwise passes the counter as a float
// and 10 to the method at VA 0x10cee590, increments the counter and returns 0 when the result is
// below 7, and decrements it and returns 2 otherwise. The class, member and method names are
// invented; the offsets and the address are the binary's.

class UnkType_10b9c560_6ec
{
public:
    unsigned char unk_00[0x538];
    int unk_538;
};

class UnkType_10b9c560_41c
{
public:
    unsigned char unk_00[0x6ec];
    UnkType_10b9c560_6ec* unk_6ec;
};

class UnkType_10b9c560
{
public:
    int Unk_10b9c560();
    float Unk_10cee590(float Value, float Limit);

private:
    unsigned char unk_00[0x41c];
    UnkType_10b9c560_41c* unk_41c;
    unsigned char unk_420[0x990 - 0x420];
    int unk_990;
};

// UnkType_10b9c560::Unk_10b9c560
int UnkType_10b9c560::Unk_10b9c560()
{
    if ( unk_41c->unk_6ec->unk_538 & 2 )
    {
        unk_990 = 0;
        return 2;
    }
    if ( Unk_10cee590((float)unk_990, 10.0f) < 7.0f )
    {
        unk_990++;
        return 0;
    }
    unk_990--;
    return 2;
}

// Method at VA 0x10b9c870: makes two function-local static names on first use (L"s_Jump" and
// L"begin", through the name constructor at VA 0x10cd4790 with 2), passes the first and 0 to this
// object's virtual slot 12 (vtable offset 0x30) and the second, 0 and 0 to its virtual slot 13
// (vtable offset 0x34), and returns 1. The class, member and method names are invented; the slots,
// the strings and the address are the binary's.

class UnkType_10b9c870_Name
{
public:
    UnkType_10b9c870_Name(const unsigned short* Text, int FindType);

private:
    int unk_00;
};

class UnkType_10b9c870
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
    virtual void VirtualSlot12(UnkType_10b9c870_Name Name, int Value);
    virtual void VirtualSlot13(UnkType_10b9c870_Name Name, int Value, int Second);

    int Unk_10b9c870();
};

// UnkType_10b9c870::Unk_10b9c870
int UnkType_10b9c870::Unk_10b9c870()
{
    static UnkType_10b9c870_Name Jump(L"s_Jump", 2);
    static UnkType_10b9c870_Name Begin(L"begin", 2);
    VirtualSlot12(Jump, 0);
    VirtualSlot13(Begin, 0, 0);
    return 1;
}

// File offset 0x29cb40, VA 0x10b9cb40: it returns 0 when its argument is null or lacks bit 0x1 in
// its byte at offset 0x418, when the object at offset 0x42c exists and has a nonzero word at offset
// 0x790 or bit 0x10 in its byte at offset 0x410, or when the byte at offset 0x868 is nonzero;
// otherwise 1. The class, method and member names are invented; the offset and the bytes are the
// binary's.

class UnkType_10b9cb40_Item
{
public:
    unsigned char unk_0[0x410];
    unsigned char unk_410;
    unsigned char unk_411[0x418 - 0x411];
    unsigned char unk_418;
    unsigned char unk_419[0x790 - 0x419];
    int unk_790;
};

class UnkType_10b9cb40
{
public:
    unsigned char unk_0[0x42c];
    UnkType_10b9cb40_Item* unk_42c;
    unsigned char unk_430[0x868 - 0x430];
    unsigned char unk_868;

    int Unk_10b9cb40(UnkType_10b9cb40_Item* Other);
};

// UnkType_10b9cb40::Unk_10b9cb40
int UnkType_10b9cb40::Unk_10b9cb40(UnkType_10b9cb40_Item* Other)
{
    int Result = 1;
    if ( !Other )
    {
        return 0;
    }
    if ( Other->unk_418 & 1 )
    {
        if ( unk_42c && ( unk_42c->unk_790 || ( unk_42c->unk_410 & 0x10 ) ) )
        {
            Result = 0;
        }
        if ( unk_868 )
        {
            Result = 0;
        }
    }
    else
    {
        Result = 0;
    }
    return Result;
}
