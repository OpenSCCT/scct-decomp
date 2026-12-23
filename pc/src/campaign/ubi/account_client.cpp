// account_client.cpp -- functions at file offsets 0x615340 to 0x615b80.

// Thiscall method at VA 0x10f15340: calls the method at VA 0x10f15610 with the addresses of nine
// locals; when that returns true, passes them to virtual slot 0 (vtable offset 0x00) of the object
// at 0x10 and returns true, otherwise returns false. The class, method and member names are
// invented; the offsets and addresses are the binary's.

struct UnkType_10f15340_Second
{
    unsigned char unk_00[0x10];
};

struct UnkType_10f15340_Third
{
    unsigned char unk_00[0x24];
};

struct UnkType_10f15340_Fourth
{
    unsigned char unk_00[0x24];
};

struct UnkType_10f15340_Fifth
{
    unsigned char unk_00[0x44];
};

struct UnkType_10f15340_Sixth
{
    unsigned char unk_00[0x84];
};

struct UnkType_10f15340_Seventh
{
    unsigned char unk_00[0xc];
};

struct UnkType_10f15340_Eighth
{
    unsigned char unk_00[0x84];
};

class UnkType_10f15340_Target
{
public:
    virtual void VirtualSlot0(int First, UnkType_10f15340_Second* Second,
                              UnkType_10f15340_Third* Third, UnkType_10f15340_Fourth* Fourth,
                              UnkType_10f15340_Fifth* Fifth, UnkType_10f15340_Sixth* Sixth,
                              UnkType_10f15340_Seventh* Seventh, UnkType_10f15340_Eighth* Eighth,
                              int Ninth);
};

class UnkType_10f15340
{
public:
    bool Unk_10f15340();
    bool Unk_10f15610(int* First, UnkType_10f15340_Second* Second, UnkType_10f15340_Third* Third,
                      UnkType_10f15340_Fourth* Fourth, UnkType_10f15340_Fifth* Fifth,
                      UnkType_10f15340_Sixth* Sixth, UnkType_10f15340_Seventh* Seventh,
                      UnkType_10f15340_Eighth* Eighth, int* Ninth);

private:
    unsigned char unk_00[0x10];
    UnkType_10f15340_Target* unk_10;
};

// UnkType_10f15340::Unk_10f15340
bool UnkType_10f15340::Unk_10f15340()
{
    int First;
    UnkType_10f15340_Second Second;
    UnkType_10f15340_Third Third;
    UnkType_10f15340_Fourth Fourth;
    UnkType_10f15340_Fifth Fifth;
    UnkType_10f15340_Sixth Sixth;
    UnkType_10f15340_Seventh Seventh;
    UnkType_10f15340_Eighth Eighth;
    int Ninth;

    if ( Unk_10f15610(&First, &Second, &Third, &Fourth, &Fifth, &Sixth, &Seventh, &Eighth, &Ninth) )
    {
        unk_10->VirtualSlot0(First, &Second, &Third, &Fourth, &Fifth, &Sixth, &Seventh, &Eighth,
                             Ninth);
        return true;
    }
    return false;
}

// Thiscall method at VA 0x10f153e0: calls the method at VA 0x10f15850 with the addresses of 4
// locals (a value, a 132-byte value, a value, a value); when that returns true, passes them to
// virtual slot 1 (vtable offset 0x4) of the object at 0x10 and returns true, otherwise returns
// false. The class, method and member names are invented; the offsets and addresses are the
// binary's.

struct UnkType_10f153e0_Value1
{
    unsigned char unk_00[0x84];
};

class UnkType_10f153e0_Target
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1(int First, UnkType_10f153e0_Value1* Second, int Third, int Fourth);
};

class UnkType_10f153e0
{
public:
    bool Unk_10f153e0();
    bool Unk_10f15850(int* First, UnkType_10f153e0_Value1* Second, int* Third, int* Fourth);

private:
    unsigned char unk_00[0x10];
    UnkType_10f153e0_Target* unk_10;
};

// UnkType_10f153e0::Unk_10f153e0
bool UnkType_10f153e0::Unk_10f153e0()
{
    int First;
    UnkType_10f153e0_Value1 Second;
    int Third;
    int Fourth;

    if ( Unk_10f15850(&First, &Second, &Third, &Fourth) )
    {
        unk_10->VirtualSlot1(First, &Second, Third, Fourth);
        return true;
    }
    return false;
}

// Thiscall method at VA 0x10f15480: calls the method at VA 0x10f15aa0 with the addresses of two
// locals; when that returns true, passes them to virtual slot 3 (vtable offset 0xc) of the object
// at 0x10 and returns true, otherwise returns false. The class, method and member names are
// invented; the offsets and addresses are the binary's.

class UnkType_10f15480_Target
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3(int First, int Second);
};

class UnkType_10f15480
{
public:
    bool Unk_10f15480();
    bool Unk_10f15aa0(int* First, int* Second);

private:
    unsigned char unk_00[0x10];
    UnkType_10f15480_Target* unk_10;
};

// UnkType_10f15480::Unk_10f15480
bool UnkType_10f15480::Unk_10f15480()
{
    int First;
    int Second;

    if ( Unk_10f15aa0(&First, &Second) )
    {
        unk_10->VirtualSlot3(First, Second);
        return true;
    }
    return false;
}

// Thiscall method at VA 0x10f154c0: calls the method at VA 0x10f15ad0 with the addresses of two
// locals; when that returns true, passes them to virtual slot 4 (vtable offset 0x10) of the object
// at 0x10 and returns true, otherwise returns false. The class, method and member names are
// invented; the offsets and addresses are the binary's.

struct UnkType_10f154c0_Second
{
    unsigned char unk_00[0x404];
};

class UnkType_10f154c0_Target
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4(int First, UnkType_10f154c0_Second* Second);
};

class UnkType_10f154c0
{
public:
    bool Unk_10f154c0();
    bool Unk_10f15ad0(int* First, UnkType_10f154c0_Second* Second);

private:
    unsigned char unk_00[0x10];
    UnkType_10f154c0_Target* unk_10;
};

// UnkType_10f154c0::Unk_10f154c0
bool UnkType_10f154c0::Unk_10f154c0()
{
    int First;
    UnkType_10f154c0_Second Second;

    if ( Unk_10f15ad0(&First, &Second) )
    {
        unk_10->VirtualSlot4(First, &Second);
        return true;
    }
    return false;
}

// Thiscall method at VA 0x10f15510: calls the method at VA 0x10f15b50 with the addresses of two
// locals; when that returns true, passes them to virtual slot 6 (vtable offset 0x18) of the object
// at 0x10 and returns true, otherwise returns false. The class, method and member names are
// invented; the offsets and addresses are the binary's.

class UnkType_10f15510_Target
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6(int First, int Second);
};

class UnkType_10f15510
{
public:
    bool Unk_10f15510();
    bool Unk_10f15b50(int* First, int* Second);

private:
    unsigned char unk_00[0x10];
    UnkType_10f15510_Target* unk_10;
};

// UnkType_10f15510::Unk_10f15510
bool UnkType_10f15510::Unk_10f15510()
{
    int First;
    int Second;

    if ( Unk_10f15b50(&First, &Second) )
    {
        unk_10->VirtualSlot6(First, Second);
        return true;
    }
    return false;
}

// Thiscall method at VA 0x10f15550: calls the method at VA 0x10f15b80 with the addresses of two
// locals; when that returns true, passes them to virtual slot 7 (vtable offset 0x1c) of the object
// at 0x10 and returns true, otherwise returns false. The class, method and member names are
// invented; the offsets and addresses are the binary's.

class UnkType_10f15550_Target
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7(int First, int Second);
};

class UnkType_10f15550
{
public:
    bool Unk_10f15550();
    bool Unk_10f15b80(int* First, int* Second);

private:
    unsigned char unk_00[0x10];
    UnkType_10f15550_Target* unk_10;
};

// UnkType_10f15550::Unk_10f15550
bool UnkType_10f15550::Unk_10f15550()
{
    int First;
    int Second;

    if ( Unk_10f15b80(&First, &Second) )
    {
        unk_10->VirtualSlot7(First, Second);
        return true;
    }
    return false;
}

// Thiscall method at VA 0x10f15590: calls the method at VA 0x10f15bb0 with the addresses of four
// locals; when that returns true, passes them to virtual slot 8 (vtable offset 0x20) of the object
// at 0x10 and returns true, otherwise returns false. The class, method and member names are
// invented; the offsets and addresses are the binary's.

struct UnkType_10f15590_Second
{
    unsigned char unk_00[0x204];
};

struct UnkType_10f15590_Third
{
    unsigned char unk_00[0x204];
};

class UnkType_10f15590_Target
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
    virtual void VirtualSlot8(int First, UnkType_10f15590_Second* Second,
                              UnkType_10f15590_Third* Third, int Fourth);
};

class UnkType_10f15590
{
public:
    bool Unk_10f15590();
    bool Unk_10f15bb0(int* First, UnkType_10f15590_Second* Second, UnkType_10f15590_Third* Third,
                      int* Fourth);

private:
    unsigned char unk_00[0x10];
    UnkType_10f15590_Target* unk_10;
};

// UnkType_10f15590::Unk_10f15590
bool UnkType_10f15590::Unk_10f15590()
{
    int First;
    UnkType_10f15590_Second Second;
    UnkType_10f15590_Third Third;
    int Fourth;

    if ( Unk_10f15bb0(&First, &Second, &Third, &Fourth) )
    {
        unk_10->VirtualSlot8(First, &Second, &Third, Fourth);
        return true;
    }
    return false;
}

// Thiscall method at VA 0x10f15a70: calls the method at VA 0x10f14470 with the constant 0x66, then
// returns whether the method at VA 0x10f144d0, called with 0x66 and its own two arguments, returns
// true. The class, method and parameter names are invented; the addresses and the constant are the
// binary's.

class UnkType_10f15a70
{
public:
    bool Unk_10f15a70(unsigned char* First, int Second);
    void Unk_10f14470(int Code);
    bool Unk_10f144d0(int Code, unsigned char* First, int Second);
};

// UnkType_10f15a70::Unk_10f15a70
bool UnkType_10f15a70::Unk_10f15a70(unsigned char* First, int Second)
{
    Unk_10f14470(0x66);
    return Unk_10f144d0(0x66, First, Second) ? true : false;
}

// Thiscall method at VA 0x10f15aa0: calls the method at VA 0x10f14470 with the constant 0x4d, then
// returns whether the method at VA 0x10f144d0, called with 0x4d and its own two arguments, returns
// true. The class, method and parameter names are invented; the addresses and the constant are the
// binary's.

class UnkType_10f15aa0
{
public:
    bool Unk_10f15aa0(unsigned char* First, int Second);
    void Unk_10f14470(int Code);
    bool Unk_10f144d0(int Code, unsigned char* First, int Second);
};

// UnkType_10f15aa0::Unk_10f15aa0
bool UnkType_10f15aa0::Unk_10f15aa0(unsigned char* First, int Second)
{
    Unk_10f14470(0x4d);
    return Unk_10f144d0(0x4d, First, Second) ? true : false;
}

// Thiscall method at VA 0x10f15b50: calls the method at VA 0x10f14470 with the constant 0x01, then
// returns whether the method at VA 0x10f144d0, called with 0x01 and its own two arguments, returns
// true. The class, method and parameter names are invented; the addresses and the constant are the
// binary's.

class UnkType_10f15b50
{
public:
    bool Unk_10f15b50(unsigned char* First, int Second);
    void Unk_10f14470(int Code);
    bool Unk_10f144d0(int Code, unsigned char* First, int Second);
};

// UnkType_10f15b50::Unk_10f15b50
bool UnkType_10f15b50::Unk_10f15b50(unsigned char* First, int Second)
{
    Unk_10f14470(0x01);
    return Unk_10f144d0(0x01, First, Second) ? true : false;
}

// Thiscall method at VA 0x10f15b80: calls the method at VA 0x10f14470 with the constant 0x62, then
// returns whether the method at VA 0x10f144d0, called with 0x62 and its own two arguments, returns
// true. The class, method and parameter names are invented; the addresses and the constant are the
// binary's.

class UnkType_10f15b80
{
public:
    bool Unk_10f15b80(unsigned char* First, int Second);
    void Unk_10f14470(int Code);
    bool Unk_10f144d0(int Code, unsigned char* First, int Second);
};

// UnkType_10f15b80::Unk_10f15b80
bool UnkType_10f15b80::Unk_10f15b80(unsigned char* First, int Second)
{
    Unk_10f14470(0x62);
    return Unk_10f144d0(0x62, First, Second) ? true : false;
}
