// friends_client.cpp -- functions at file offsets 0x612630 to 0x614400.

// Thiscall method at VA 0x10f12630: calls the method at VA 0x10f11610 with the constant 0x4e, then
// returns whether the method at VA 0x10f11670, called with 0x4e and its own two arguments, returns
// true. The class, method and parameter names are invented; the addresses and the constant are the
// binary's.

class UnkType_10f12630
{
public:
    bool Unk_10f12630(unsigned char* First, int Second);
    void Unk_10f11610(int Code);
    bool Unk_10f11670(int Code, unsigned char* First, int Second);
};

// UnkType_10f12630::Unk_10f12630
bool UnkType_10f12630::Unk_10f12630(unsigned char* First, int Second)
{
    Unk_10f11610(0x4e);
    return Unk_10f11670(0x4e, First, Second) ? true : false;
}

// Thiscall method at VA 0x10f12ee0: calls the method at VA 0x10f11610 with the constant 0x85, then
// returns whether the method at VA 0x10f11670, called with 0x85 and its own two arguments, returns
// true. The class, method and parameter names are invented; the addresses and the constant are the
// binary's.

class UnkType_10f12ee0
{
public:
    bool Unk_10f12ee0(unsigned char* First, int Second);
    void Unk_10f11610(int Code);
    bool Unk_10f11670(int Code, unsigned char* First, int Second);
};

// UnkType_10f12ee0::Unk_10f12ee0
bool UnkType_10f12ee0::Unk_10f12ee0(unsigned char* First, int Second)
{
    Unk_10f11610(0x85);
    return Unk_10f11670(0x85, First, Second) ? true : false;
}

// Thiscall method at VA 0x10f12f10: calls the method at VA 0x10f11610 with the constant 0x51, then
// returns whether the method at VA 0x10f11670, called with 0x51 and its own two arguments, returns
// true. The class, method and parameter names are invented; the addresses and the constant are the
// binary's.

class UnkType_10f12f10
{
public:
    bool Unk_10f12f10(unsigned char* First, int Second);
    void Unk_10f11610(int Code);
    bool Unk_10f11670(int Code, unsigned char* First, int Second);
};

// UnkType_10f12f10::Unk_10f12f10
bool UnkType_10f12f10::Unk_10f12f10(unsigned char* First, int Second)
{
    Unk_10f11610(0x51);
    return Unk_10f11670(0x51, First, Second) ? true : false;
}

// Thiscall method at VA 0x10f13640: calls the method at VA 0x10f12630 with the addresses of two
// locals; when that returns true, passes them to virtual slot 0 (vtable offset 0x00) of the object
// at 0x10 and returns true, otherwise returns false. The class, method and member names are
// invented; the offsets and addresses are the binary's.

class UnkType_10f13640_Target
{
public:
    virtual void VirtualSlot0(int First, int Second);
};

class UnkType_10f13640
{
public:
    bool Unk_10f13640();
    bool Unk_10f12630(int* First, int* Second);

private:
    unsigned char unk_00[0x10];
    UnkType_10f13640_Target* unk_10;
};

// UnkType_10f13640::Unk_10f13640
bool UnkType_10f13640::Unk_10f13640()
{
    int First;
    int Second;

    if ( Unk_10f12630(&First, &Second) )
    {
        unk_10->VirtualSlot0(First, Second);
        return true;
    }
    return false;
}

// Thiscall method at VA 0x10f13770: calls the method at VA 0x10f12810 with the addresses of three
// locals; when that returns true, passes them to virtual slot 8 (vtable offset 0x20) of the object
// at 0x10 and returns true, otherwise returns false. The class, method and member names are
// invented; the offsets and addresses are the binary's.

struct UnkType_10f13770_Third
{
    unsigned char unk_00[0x10];
};

class UnkType_10f13770_Target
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
    virtual void VirtualSlot8(int First, int Second, UnkType_10f13770_Third* Third);
};

class UnkType_10f13770
{
public:
    bool Unk_10f13770();
    bool Unk_10f12810(int* First, int* Second, UnkType_10f13770_Third* Third);

private:
    unsigned char unk_00[0x10];
    UnkType_10f13770_Target* unk_10;
};

// UnkType_10f13770::Unk_10f13770
bool UnkType_10f13770::Unk_10f13770()
{
    int First;
    int Second;
    UnkType_10f13770_Third Third;

    if ( Unk_10f12810(&First, &Second, &Third) )
    {
        unk_10->VirtualSlot8(First, Second, &Third);
        return true;
    }
    return false;
}

// Thiscall method at VA 0x10f13820: calls the method at VA 0x10f12ca0 with the addresses of three
// locals; when that returns true, passes them to virtual slot 10 (vtable offset 0x28) of the object
// at 0x10 and returns true, otherwise returns false. The class, method and member names are
// invented; the offsets and addresses are the binary's.

struct UnkType_10f13820_Third
{
    unsigned char unk_00[0x10];
};

class UnkType_10f13820_Target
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
    virtual void VirtualSlot10(int First, int Second, UnkType_10f13820_Third* Third);
};

class UnkType_10f13820
{
public:
    bool Unk_10f13820();
    bool Unk_10f12ca0(int* First, int* Second, UnkType_10f13820_Third* Third);

private:
    unsigned char unk_00[0x10];
    UnkType_10f13820_Target* unk_10;
};

// UnkType_10f13820::Unk_10f13820
bool UnkType_10f13820::Unk_10f13820()
{
    int First;
    int Second;
    UnkType_10f13820_Third Third;

    if ( Unk_10f12ca0(&First, &Second, &Third) )
    {
        unk_10->VirtualSlot10(First, Second, &Third);
        return true;
    }
    return false;
}

// Thiscall method at VA 0x10f13870: calls the method at VA 0x10f12ee0 with the addresses of two
// locals; when that returns true, passes them to virtual slot 11 (vtable offset 0x2c) of the object
// at 0x10 and returns true, otherwise returns false. The class, method and member names are
// invented; the offsets and addresses are the binary's.

class UnkType_10f13870_Target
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
    virtual void VirtualSlot11(int First, int Second);
};

class UnkType_10f13870
{
public:
    bool Unk_10f13870();
    bool Unk_10f12ee0(int* First, int* Second);

private:
    unsigned char unk_00[0x10];
    UnkType_10f13870_Target* unk_10;
};

// UnkType_10f13870::Unk_10f13870
bool UnkType_10f13870::Unk_10f13870()
{
    int First;
    int Second;

    if ( Unk_10f12ee0(&First, &Second) )
    {
        unk_10->VirtualSlot11(First, Second);
        return true;
    }
    return false;
}

// Thiscall method at VA 0x10f138b0: calls the method at VA 0x10f12f10 with the addresses of two
// locals; when that returns true, passes them to virtual slot 12 (vtable offset 0x30) of the object
// at 0x10 and returns true, otherwise returns false. The class, method and member names are
// invented; the offsets and addresses are the binary's.

class UnkType_10f138b0_Target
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
    virtual void VirtualSlot12(int First, int Second);
};

class UnkType_10f138b0
{
public:
    bool Unk_10f138b0();
    bool Unk_10f12f10(int* First, int* Second);

private:
    unsigned char unk_00[0x10];
    UnkType_10f138b0_Target* unk_10;
};

// UnkType_10f138b0::Unk_10f138b0
bool UnkType_10f138b0::Unk_10f138b0()
{
    int First;
    int Second;

    if ( Unk_10f12f10(&First, &Second) )
    {
        unk_10->VirtualSlot12(First, Second);
        return true;
    }
    return false;
}

// Thiscall method at VA 0x10f138f0: calls the method at VA 0x10f12f40 with the addresses of six
// locals; when that returns true, passes them to virtual slot 13 (vtable offset 0x34) of the object
// at 0x10 and returns true, otherwise returns false. The class, method and member names are
// invented; the offsets and addresses are the binary's.

struct UnkType_10f138f0_First
{
    unsigned char unk_00[0x10];
};

struct UnkType_10f138f0_Third
{
    unsigned char unk_00[0x24];
};

struct UnkType_10f138f0_Sixth
{
    unsigned char unk_00[0x84];
};

class UnkType_10f138f0_Target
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
    virtual void VirtualSlot13(UnkType_10f138f0_First* First, int Second,
                               UnkType_10f138f0_Third* Third, int Fourth, int Fifth,
                               UnkType_10f138f0_Sixth* Sixth);
};

class UnkType_10f138f0
{
public:
    bool Unk_10f138f0();
    bool Unk_10f12f40(UnkType_10f138f0_First* First, int* Second, UnkType_10f138f0_Third* Third,
                      int* Fourth, int* Fifth, UnkType_10f138f0_Sixth* Sixth);

private:
    unsigned char unk_00[0x10];
    UnkType_10f138f0_Target* unk_10;
};

// UnkType_10f138f0::Unk_10f138f0
bool UnkType_10f138f0::Unk_10f138f0()
{
    UnkType_10f138f0_First First;
    int Second;
    UnkType_10f138f0_Third Third;
    int Fourth;
    int Fifth;
    UnkType_10f138f0_Sixth Sixth;

    if ( Unk_10f12f40(&First, &Second, &Third, &Fourth, &Fifth, &Sixth) )
    {
        unk_10->VirtualSlot13(&First, Second, &Third, Fourth, Fifth, &Sixth);
        return true;
    }
    return false;
}

// Thiscall method at VA 0x10f13960: calls the method at VA 0x10f13070 with the addresses of five
// locals; when that returns true, passes them to virtual slot 14 (vtable offset 0x38) of the object
// at 0x10 and returns true, otherwise returns false. The class, method and member names are
// invented; the offsets and addresses are the binary's.

struct UnkType_10f13960_Third
{
    unsigned char unk_00[0x10];
};

struct UnkType_10f13960_Fifth
{
    unsigned char unk_00[0x84];
};

class UnkType_10f13960_Target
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
    virtual void VirtualSlot14(int First, int Second, UnkType_10f13960_Third* Third, int Fourth,
                               UnkType_10f13960_Fifth* Fifth);
};

class UnkType_10f13960
{
public:
    bool Unk_10f13960();
    bool Unk_10f13070(int* First, int* Second, UnkType_10f13960_Third* Third, int* Fourth,
                      UnkType_10f13960_Fifth* Fifth);

private:
    unsigned char unk_00[0x10];
    UnkType_10f13960_Target* unk_10;
};

// UnkType_10f13960::Unk_10f13960
bool UnkType_10f13960::Unk_10f13960()
{
    int First;
    int Second;
    UnkType_10f13960_Third Third;
    int Fourth;
    UnkType_10f13960_Fifth Fifth;

    if ( Unk_10f13070(&First, &Second, &Third, &Fourth, &Fifth) )
    {
        unk_10->VirtualSlot14(First, Second, &Third, Fourth, &Fifth);
        return true;
    }
    return false;
}

// Thiscall method at VA 0x10f139d0: calls the method at VA 0x10f13290 with the addresses of five
// locals; when that returns true, passes them to virtual slot 15 (vtable offset 0x3c) of the object
// at 0x10 and returns true, otherwise returns false. The class, method and member names are
// invented; the offsets and addresses are the binary's.

struct UnkType_10f139d0_Third
{
    unsigned char unk_00[0x10];
};

struct UnkType_10f139d0_Fourth
{
    unsigned char unk_00[0x24];
};

struct UnkType_10f139d0_Fifth
{
    unsigned char unk_00[0x400];
};

class UnkType_10f139d0_Target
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
    virtual void VirtualSlot15(int First, int Second, UnkType_10f139d0_Third* Third,
                               UnkType_10f139d0_Fourth* Fourth, UnkType_10f139d0_Fifth* Fifth);
};

class UnkType_10f139d0
{
public:
    bool Unk_10f139d0();
    bool Unk_10f13290(int* First, int* Second, UnkType_10f139d0_Third* Third,
                      UnkType_10f139d0_Fourth* Fourth, UnkType_10f139d0_Fifth* Fifth);

private:
    unsigned char unk_00[0x10];
    UnkType_10f139d0_Target* unk_10;
};

// UnkType_10f139d0::Unk_10f139d0
bool UnkType_10f139d0::Unk_10f139d0()
{
    int First;
    int Second;
    UnkType_10f139d0_Third Third;
    UnkType_10f139d0_Fourth Fourth;
    UnkType_10f139d0_Fifth Fifth;

    if ( Unk_10f13290(&First, &Second, &Third, &Fourth, &Fifth) )
    {
        unk_10->VirtualSlot15(First, Second, &Third, &Fourth, &Fifth);
        return true;
    }
    return false;
}

// Thiscall method at VA 0x10f14350: calls the method at VA 0x10f13e50 with the addresses of two
// locals; when that returns true, passes them to virtual slot 3 (vtable offset 0xc) of the object
// at 0x10 and returns true, otherwise returns false. The class, method and member names are
// invented; the offsets and addresses are the binary's.

struct UnkType_10f14350_Second
{
    unsigned char unk_00[0x10];
};

class UnkType_10f14350_Target
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3(int First, UnkType_10f14350_Second* Second);
};

class UnkType_10f14350
{
public:
    bool Unk_10f14350();
    bool Unk_10f13e50(int* First, UnkType_10f14350_Second* Second);

private:
    unsigned char unk_00[0x10];
    UnkType_10f14350_Target* unk_10;
};

// UnkType_10f14350::Unk_10f14350
bool UnkType_10f14350::Unk_10f14350()
{
    int First;
    UnkType_10f14350_Second Second;

    if ( Unk_10f13e50(&First, &Second) )
    {
        unk_10->VirtualSlot3(First, &Second);
        return true;
    }
    return false;
}

// Thiscall method at VA 0x10f14390: calls the method at VA 0x10f14080 with the addresses of two
// locals; when that returns true, passes them to virtual slot 4 (vtable offset 0x10) of the object
// at 0x10 and returns true, otherwise returns false. The class, method and member names are
// invented; the offsets and addresses are the binary's.

struct UnkType_10f14390_Second
{
    unsigned char unk_00[0x10];
};

class UnkType_10f14390_Target
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4(int First, UnkType_10f14390_Second* Second);
};

class UnkType_10f14390
{
public:
    bool Unk_10f14390();
    bool Unk_10f14080(int* First, UnkType_10f14390_Second* Second);

private:
    unsigned char unk_00[0x10];
    UnkType_10f14390_Target* unk_10;
};

// UnkType_10f14390::Unk_10f14390
bool UnkType_10f14390::Unk_10f14390()
{
    int First;
    UnkType_10f14390_Second Second;

    if ( Unk_10f14080(&First, &Second) )
    {
        unk_10->VirtualSlot4(First, &Second);
        return true;
    }
    return false;
}

// Thiscall method at VA 0x10f143d0: calls the method at VA 0x10f142a0 with the address of one
// local; when that returns true, passes it to virtual slot 5 (vtable offset 0x14) of the object at
// 0x10 and returns true, otherwise returns false. The class, method and member names are invented;
// the offsets and addresses are the binary's.

class UnkType_10f143d0_Target
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5(int First);
};

class UnkType_10f143d0
{
public:
    bool Unk_10f143d0();
    bool Unk_10f142a0(int* First);

private:
    unsigned char unk_00[0x10];
    UnkType_10f143d0_Target* unk_10;
};

// UnkType_10f143d0::Unk_10f143d0
bool UnkType_10f143d0::Unk_10f143d0()
{
    int First;

    if ( Unk_10f142a0(&First) )
    {
        unk_10->VirtualSlot5(First);
        return true;
    }
    return false;
}

// Thiscall method at VA 0x10f14400: calls the method at VA 0x10f14310 with the address of one
// local; when that returns true, passes it to virtual slot 6 (vtable offset 0x18) of the object at
// 0x10 and returns true, otherwise returns false. The class, method and member names are invented;
// the offsets and addresses are the binary's.

struct UnkType_10f14400_First
{
    unsigned char unk_00[0x10];
};

class UnkType_10f14400_Target
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6(UnkType_10f14400_First* First);
};

class UnkType_10f14400
{
public:
    bool Unk_10f14400();
    bool Unk_10f14310(UnkType_10f14400_First* First);

private:
    unsigned char unk_00[0x10];
    UnkType_10f14400_Target* unk_10;
};

// UnkType_10f14400::Unk_10f14400
bool UnkType_10f14400::Unk_10f14400()
{
    UnkType_10f14400_First First;

    if ( Unk_10f14310(&First) )
    {
        unk_10->VirtualSlot6(&First);
        return true;
    }
    return false;
}
