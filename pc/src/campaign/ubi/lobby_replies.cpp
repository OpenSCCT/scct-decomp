// lobby_replies.cpp -- functions at file offsets 0x6084c0 to 0x60ea50.

// Thiscall method at VA 0x10f084c0: calls the method at VA 0x10f049d0 with the constant 0x15, then
// returns whether the method at VA 0x10f04a10, called with 0x15 and its own two arguments, returns
// true. The class, method and parameter names are invented; the addresses and the constant are the
// binary's.

class UnkType_10f084c0
{
public:
    bool Unk_10f084c0(unsigned char* First, int Second);
    void Unk_10f049d0(int Code);
    bool Unk_10f04a10(int Code, unsigned char* First, int Second);
};

// UnkType_10f084c0::Unk_10f084c0
bool UnkType_10f084c0::Unk_10f084c0(unsigned char* First, int Second)
{
    Unk_10f049d0(0x15);
    return Unk_10f04a10(0x15, First, Second) ? true : false;
}

// Thiscall method at VA 0x10f0c550: calls the method at VA 0x10f084c0 with the addresses of two
// locals; when that returns true, passes them to virtual slot 0 (vtable offset 0x00) of the object
// at 0x14 and returns true, otherwise returns false. The class, method and member names are
// invented; the offsets and addresses are the binary's.

class UnkType_10f0c550_Target
{
public:
    virtual void VirtualSlot0(int First, int Second);
};

class UnkType_10f0c550
{
public:
    bool Unk_10f0c550();
    bool Unk_10f084c0(int* First, int* Second);

private:
    unsigned char unk_00[0x14];
    UnkType_10f0c550_Target* unk_14;
};

// UnkType_10f0c550::Unk_10f0c550
bool UnkType_10f0c550::Unk_10f0c550()
{
    int First;
    int Second;

    if ( Unk_10f084c0(&First, &Second) )
    {
        unk_14->VirtualSlot0(First, Second);
        return true;
    }
    return false;
}

// Thiscall method at VA 0x10f0d500: calls the method at VA 0x10f087a0 with the addresses of three
// locals; when that returns true, passes them to virtual slot 10 (vtable offset 0x28) of the object
// at 0x14 and returns true, otherwise returns false. The class, method and member names are
// invented; the offsets and addresses are the binary's.

class UnkType_10f0d500_Target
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
    virtual void VirtualSlot10(int First, int Second, int Third);
};

class UnkType_10f0d500
{
public:
    bool Unk_10f0d500();
    bool Unk_10f087a0(int* First, int* Second, int* Third);

private:
    unsigned char unk_00[0x14];
    UnkType_10f0d500_Target* unk_14;
};

// UnkType_10f0d500::Unk_10f0d500
bool UnkType_10f0d500::Unk_10f0d500()
{
    int First;
    int Second;
    int Third;

    if ( Unk_10f087a0(&First, &Second, &Third) )
    {
        unk_14->VirtualSlot10(First, Second, Third);
        return true;
    }
    return false;
}

// Thiscall method at VA 0x10f0d550: calls the method at VA 0x10f09560 with the addresses of 5
// locals (a value, a value, a 36-byte value, a value, a value); when that returns true, passes them
// to virtual slot 3 (vtable offset 0xc) of the object at 0x14 and returns true, otherwise returns
// false. The class, method and member names are invented; the offsets and addresses are the
// binary's.

struct UnkType_10f0d550_Value2
{
    unsigned char unk_00[0x24];
};

class UnkType_10f0d550_Target
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3(int First, int Second, UnkType_10f0d550_Value2* Third, int Fourth, int Fifth);
};

class UnkType_10f0d550
{
public:
    bool Unk_10f0d550();
    bool Unk_10f09560(int* First, int* Second, UnkType_10f0d550_Value2* Third, int* Fourth, int* Fifth);

private:
    unsigned char unk_00[0x14];
    UnkType_10f0d550_Target* unk_14;
};

// UnkType_10f0d550::Unk_10f0d550
bool UnkType_10f0d550::Unk_10f0d550()
{
    int First;
    int Second;
    UnkType_10f0d550_Value2 Third;
    int Fourth;
    int Fifth;

    if ( Unk_10f09560(&First, &Second, &Third, &Fourth, &Fifth) )
    {
        unk_14->VirtualSlot3(First, Second, &Third, Fourth, Fifth);
        return true;
    }
    return false;
}

// Thiscall method at VA 0x10f0db40: calls the method at VA 0x10f091c0 with the addresses of two
// locals; when that returns true, passes them to virtual slot 11 (vtable offset 0x2c) of the object
// at 0x14 and returns true, otherwise returns false. The class, method and member names are
// invented; the offsets and addresses are the binary's.

class UnkType_10f0db40_Target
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

class UnkType_10f0db40
{
public:
    bool Unk_10f0db40();
    bool Unk_10f091c0(int* First, int* Second);

private:
    unsigned char unk_00[0x14];
    UnkType_10f0db40_Target* unk_14;
};

// UnkType_10f0db40::Unk_10f0db40
bool UnkType_10f0db40::Unk_10f0db40()
{
    int First;
    int Second;

    if ( Unk_10f091c0(&First, &Second) )
    {
        unk_14->VirtualSlot11(First, Second);
        return true;
    }
    return false;
}

// Thiscall method at VA 0x10f0db80: calls the method at VA 0x10f09730 with the addresses of four
// locals; when that returns true, passes them to virtual slot 14 (vtable offset 0x38) of the object
// at 0x14 and returns true, otherwise returns false. The class, method and member names are
// invented; the offsets and addresses are the binary's.

class UnkType_10f0db80_Target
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
    virtual void VirtualSlot14(int First, int Second, int Third, int Fourth);
};

class UnkType_10f0db80
{
public:
    bool Unk_10f0db80();
    bool Unk_10f09730(int* First, int* Second, int* Third, int* Fourth);

private:
    unsigned char unk_00[0x14];
    UnkType_10f0db80_Target* unk_14;
};

// UnkType_10f0db80::Unk_10f0db80
bool UnkType_10f0db80::Unk_10f0db80()
{
    int First;
    int Second;
    int Third;
    int Fourth;

    if ( Unk_10f09730(&First, &Second, &Third, &Fourth) )
    {
        unk_14->VirtualSlot14(First, Second, Third, Fourth);
        return true;
    }
    return false;
}

// Thiscall method at VA 0x10f0dbd0: calls the method at VA 0x10f09b20 with the addresses of 5
// locals (a value, a value, a 16-byte value, a value, a value); when that returns true, passes them
// to virtual slot 15 (vtable offset 0x3c) of the object at 0x14 and returns true, otherwise returns
// false. The class, method and member names are invented; the offsets and addresses are the
// binary's.

struct UnkType_10f0dbd0_Value2
{
    unsigned char unk_00[0x10];
};

class UnkType_10f0dbd0_Target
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
    virtual void VirtualSlot15(int First, int Second, UnkType_10f0dbd0_Value2* Third, int Fourth, int Fifth);
};

class UnkType_10f0dbd0
{
public:
    bool Unk_10f0dbd0();
    bool Unk_10f09b20(int* First, int* Second, UnkType_10f0dbd0_Value2* Third, int* Fourth, int* Fifth);

private:
    unsigned char unk_00[0x14];
    UnkType_10f0dbd0_Target* unk_14;
};

// UnkType_10f0dbd0::Unk_10f0dbd0
bool UnkType_10f0dbd0::Unk_10f0dbd0()
{
    int First;
    int Second;
    UnkType_10f0dbd0_Value2 Third;
    int Fourth;
    int Fifth;

    if ( Unk_10f09b20(&First, &Second, &Third, &Fourth, &Fifth) )
    {
        unk_14->VirtualSlot15(First, Second, &Third, Fourth, Fifth);
        return true;
    }
    return false;
}

// Thiscall method at VA 0x10f0de30: calls the method at VA 0x10f09d20 with the addresses of 5
// locals (a value, a value, a 16-byte value, a value, a value); when that returns true, passes them
// to virtual slot 19 (vtable offset 0x4c) of the object at 0x14 and returns true, otherwise returns
// false. The class, method and member names are invented; the offsets and addresses are the
// binary's.

struct UnkType_10f0de30_Value2
{
    unsigned char unk_00[0x10];
};

class UnkType_10f0de30_Target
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
    virtual void VirtualSlot19(int First, int Second, UnkType_10f0de30_Value2* Third, int Fourth, int Fifth);
};

class UnkType_10f0de30
{
public:
    bool Unk_10f0de30();
    bool Unk_10f09d20(int* First, int* Second, UnkType_10f0de30_Value2* Third, int* Fourth, int* Fifth);

private:
    unsigned char unk_00[0x14];
    UnkType_10f0de30_Target* unk_14;
};

// UnkType_10f0de30::Unk_10f0de30
bool UnkType_10f0de30::Unk_10f0de30()
{
    int First;
    int Second;
    UnkType_10f0de30_Value2 Third;
    int Fourth;
    int Fifth;

    if ( Unk_10f09d20(&First, &Second, &Third, &Fourth, &Fifth) )
    {
        unk_14->VirtualSlot19(First, Second, &Third, Fourth, Fifth);
        return true;
    }
    return false;
}

// Thiscall method at VA 0x10f0de90: calls the method at VA 0x10f09f20 with the addresses of three
// locals; when that returns true, passes them to virtual slot 18 (vtable offset 0x48) of the object
// at 0x14 and returns true, otherwise returns false. The class, method and member names are
// invented; the offsets and addresses are the binary's.

struct UnkType_10f0de90_Third
{
    unsigned char unk_00[0x404];
};

class UnkType_10f0de90_Target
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
    virtual void VirtualSlot18(int First, int Second, UnkType_10f0de90_Third* Third);
};

class UnkType_10f0de90
{
public:
    bool Unk_10f0de90();
    bool Unk_10f09f20(int* First, int* Second, UnkType_10f0de90_Third* Third);

private:
    unsigned char unk_00[0x14];
    UnkType_10f0de90_Target* unk_14;
};

// UnkType_10f0de90::Unk_10f0de90
bool UnkType_10f0de90::Unk_10f0de90()
{
    int First;
    int Second;
    UnkType_10f0de90_Third Third;

    if ( Unk_10f09f20(&First, &Second, &Third) )
    {
        unk_14->VirtualSlot18(First, Second, &Third);
        return true;
    }
    return false;
}

// Thiscall method at VA 0x10f0dee0: calls the method at VA 0x10f0a280 with the addresses of 5
// locals (a value, a value, a value, a value, a value); when that returns true, passes them to
// virtual slot 20 (vtable offset 0x50) of the object at 0x14 and returns true, otherwise returns
// false. The class, method and member names are invented; the offsets and addresses are the
// binary's.

class UnkType_10f0dee0_Target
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
    virtual void VirtualSlot20(int First, int Second, int Third, int Fourth, int Fifth);
};

class UnkType_10f0dee0
{
public:
    bool Unk_10f0dee0();
    bool Unk_10f0a280(int* First, int* Second, int* Third, int* Fourth, int* Fifth);

private:
    unsigned char unk_00[0x14];
    UnkType_10f0dee0_Target* unk_14;
};

// UnkType_10f0dee0::Unk_10f0dee0
bool UnkType_10f0dee0::Unk_10f0dee0()
{
    int First;
    int Second;
    int Third;
    int Fourth;
    int Fifth;

    if ( Unk_10f0a280(&First, &Second, &Third, &Fourth, &Fifth) )
    {
        unk_14->VirtualSlot20(First, Second, Third, Fourth, Fifth);
        return true;
    }
    return false;
}

// Thiscall method at VA 0x10f0e0b0: calls the method at VA 0x10f0a430 with the addresses of four
// locals; when that returns true, passes them to virtual slot 22 (vtable offset 0x58) of the object
// at 0x14 and returns true, otherwise returns false. The class, method and member names are
// invented; the offsets and addresses are the binary's.

class UnkType_10f0e0b0_Target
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
    virtual void VirtualSlot22(int First, int Second, int Third, int Fourth);
};

class UnkType_10f0e0b0
{
public:
    bool Unk_10f0e0b0();
    bool Unk_10f0a430(int* First, int* Second, int* Third, int* Fourth);

private:
    unsigned char unk_00[0x14];
    UnkType_10f0e0b0_Target* unk_14;
};

// UnkType_10f0e0b0::Unk_10f0e0b0
bool UnkType_10f0e0b0::Unk_10f0e0b0()
{
    int First;
    int Second;
    int Third;
    int Fourth;

    if ( Unk_10f0a430(&First, &Second, &Third, &Fourth) )
    {
        unk_14->VirtualSlot22(First, Second, Third, Fourth);
        return true;
    }
    return false;
}

// Thiscall method at VA 0x10f0e100: calls the method at VA 0x10f0a0d0 with the addresses of three
// locals; when that returns true, passes them to virtual slot 23 (vtable offset 0x5c) of the object
// at 0x14 and returns true, otherwise returns false. The class, method and member names are
// invented; the offsets and addresses are the binary's.

class UnkType_10f0e100_Target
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
    virtual void VirtualSlot23(int First, int Second, int Third);
};

class UnkType_10f0e100
{
public:
    bool Unk_10f0e100();
    bool Unk_10f0a0d0(int* First, int* Second, int* Third);

private:
    unsigned char unk_00[0x14];
    UnkType_10f0e100_Target* unk_14;
};

// UnkType_10f0e100::Unk_10f0e100
bool UnkType_10f0e100::Unk_10f0e100()
{
    int First;
    int Second;
    int Third;

    if ( Unk_10f0a0d0(&First, &Second, &Third) )
    {
        unk_14->VirtualSlot23(First, Second, Third);
        return true;
    }
    return false;
}

// Thiscall method at VA 0x10f0e150: calls the method at VA 0x10f0a650 with the addresses of three
// locals; when that returns true, passes them to virtual slot 24 (vtable offset 0x60) of the object
// at 0x14 and returns true, otherwise returns false. Before the call Third is set to zero. The
// class, method and member names are invented; the offsets and addresses are the binary's.

class UnkType_10f0e150_Target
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
    virtual void VirtualSlot24(int First, int Second, int Third);
};

class UnkType_10f0e150
{
public:
    bool Unk_10f0e150();
    bool Unk_10f0a650(int* First, int* Second, int* Third);

private:
    unsigned char unk_00[0x14];
    UnkType_10f0e150_Target* unk_14;
};

// UnkType_10f0e150::Unk_10f0e150
bool UnkType_10f0e150::Unk_10f0e150()
{
    int First;
    int Second;
    int Third = 0;

    if ( Unk_10f0a650(&First, &Second, &Third) )
    {
        unk_14->VirtualSlot24(First, Second, Third);
        return true;
    }
    return false;
}

// Thiscall method at VA 0x10f0e1a0: calls the method at VA 0x10f0a800 with the addresses of four
// locals; when that returns true, passes them to virtual slot 25 (vtable offset 0x64) of the object
// at 0x14 and returns true, otherwise returns false. The class, method and member names are
// invented; the offsets and addresses are the binary's.

class UnkType_10f0e1a0_Target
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
    virtual void VirtualSlot25(int First, int Second, int Third, int Fourth);
};

class UnkType_10f0e1a0
{
public:
    bool Unk_10f0e1a0();
    bool Unk_10f0a800(int* First, int* Second, int* Third, int* Fourth);

private:
    unsigned char unk_00[0x14];
    UnkType_10f0e1a0_Target* unk_14;
};

// UnkType_10f0e1a0::Unk_10f0e1a0
bool UnkType_10f0e1a0::Unk_10f0e1a0()
{
    int First;
    int Second;
    int Third;
    int Fourth;

    if ( Unk_10f0a800(&First, &Second, &Third, &Fourth) )
    {
        unk_14->VirtualSlot25(First, Second, Third, Fourth);
        return true;
    }
    return false;
}

// Thiscall method at VA 0x10f0e1f0: calls the method at VA 0x10f0aa20 with the addresses of three
// locals; when that returns true, passes them to virtual slot 26 (vtable offset 0x68) of the object
// at 0x14 and returns true, otherwise returns false. The class, method and member names are
// invented; the offsets and addresses are the binary's.

class UnkType_10f0e1f0_Target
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
    virtual void VirtualSlot26(int First, int Second, int Third);
};

class UnkType_10f0e1f0
{
public:
    bool Unk_10f0e1f0();
    bool Unk_10f0aa20(int* First, int* Second, int* Third);

private:
    unsigned char unk_00[0x14];
    UnkType_10f0e1f0_Target* unk_14;
};

// UnkType_10f0e1f0::Unk_10f0e1f0
bool UnkType_10f0e1f0::Unk_10f0e1f0()
{
    int First;
    int Second;
    int Third;

    if ( Unk_10f0aa20(&First, &Second, &Third) )
    {
        unk_14->VirtualSlot26(First, Second, Third);
        return true;
    }
    return false;
}

// Thiscall method at VA 0x10f0e250: calls the method at VA 0x10f0ae70 with the addresses of four
// locals; when that returns true, passes them to virtual slot 28 (vtable offset 0x70) of the object
// at 0x14 and returns true, otherwise returns false. The class, method and member names are
// invented; the offsets and addresses are the binary's.

class UnkType_10f0e250_Target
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
    virtual void VirtualSlot28(int First, int Second, int Third, int Fourth);
};

class UnkType_10f0e250
{
public:
    bool Unk_10f0e250();
    bool Unk_10f0ae70(int* First, int* Second, int* Third, int* Fourth);

private:
    unsigned char unk_00[0x14];
    UnkType_10f0e250_Target* unk_14;
};

// UnkType_10f0e250::Unk_10f0e250
bool UnkType_10f0e250::Unk_10f0e250()
{
    int First;
    int Second;
    int Third;
    int Fourth;

    if ( Unk_10f0ae70(&First, &Second, &Third, &Fourth) )
    {
        unk_14->VirtualSlot28(First, Second, Third, Fourth);
        return true;
    }
    return false;
}

// Thiscall method at VA 0x10f0e2a0: calls the method at VA 0x10f0b090 with the addresses of four
// locals; when that returns true, passes them to virtual slot 29 (vtable offset 0x74) of the object
// at 0x14 and returns true, otherwise returns false. The class, method and member names are
// invented; the offsets and addresses are the binary's.

class UnkType_10f0e2a0_Target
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
    virtual void VirtualSlot29(int First, int Second, int Third, int Fourth);
};

class UnkType_10f0e2a0
{
public:
    bool Unk_10f0e2a0();
    bool Unk_10f0b090(int* First, int* Second, int* Third, int* Fourth);

private:
    unsigned char unk_00[0x14];
    UnkType_10f0e2a0_Target* unk_14;
};

// UnkType_10f0e2a0::Unk_10f0e2a0
bool UnkType_10f0e2a0::Unk_10f0e2a0()
{
    int First;
    int Second;
    int Third;
    int Fourth;

    if ( Unk_10f0b090(&First, &Second, &Third, &Fourth) )
    {
        unk_14->VirtualSlot29(First, Second, Third, Fourth);
        return true;
    }
    return false;
}

// Thiscall method at VA 0x10f0e640: calls the method at VA 0x10f0b520 with the addresses of four
// values; when that returns true, passes the four values to virtual slot 32 (vtable offset 0x80) of
// the object at 0x14 and returns true, otherwise returns false. The class, method and member names
// are invented; the offsets and addresses are the binary's.

class UnkType_10f0e640_Target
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
    virtual void VirtualSlot32(int First, int Second, int Third, int Fourth);
};

class UnkType_10f0e640
{
public:
    bool Unk_10f0e640();
    bool Unk_10f0b520(int* First, int* Second, int* Third, int* Fourth);

private:
    unsigned char unk_00[0x14];
    UnkType_10f0e640_Target* unk_14;
};

// UnkType_10f0e640::Unk_10f0e640
bool UnkType_10f0e640::Unk_10f0e640()
{
    int First;
    int Second;
    int Third;
    int Fourth;

    if ( Unk_10f0b520(&First, &Second, &Third, &Fourth) )
    {
        unk_14->VirtualSlot32(First, Second, Third, Fourth);
        return true;
    }
    return false;
}

// Thiscall method at VA 0x10f0e6a0: calls the method at VA 0x10f0b740 with the addresses of five
// locals; when that returns true, passes them to virtual slot 33 (vtable offset 0x84) of the object
// at 0x14 and returns true, otherwise returns false. The class, method and member names are
// invented; the offsets and addresses are the binary's.

struct UnkType_10f0e6a0_Fifth
{
    unsigned char unk_00[0x10];
};

class UnkType_10f0e6a0_Target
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
    virtual void VirtualSlot33(int First, int Second, int Third, int Fourth,
                               UnkType_10f0e6a0_Fifth* Fifth);
};

class UnkType_10f0e6a0
{
public:
    bool Unk_10f0e6a0();
    bool Unk_10f0b740(int* First, int* Second, int* Third, int* Fourth,
                      UnkType_10f0e6a0_Fifth* Fifth);

private:
    unsigned char unk_00[0x14];
    UnkType_10f0e6a0_Target* unk_14;
};

// UnkType_10f0e6a0::Unk_10f0e6a0
bool UnkType_10f0e6a0::Unk_10f0e6a0()
{
    int First;
    int Second;
    int Third;
    int Fourth;
    UnkType_10f0e6a0_Fifth Fifth;

    if ( Unk_10f0b740(&First, &Second, &Third, &Fourth, &Fifth) )
    {
        unk_14->VirtualSlot33(First, Second, Third, Fourth, &Fifth);
        return true;
    }
    return false;
}

// Thiscall method at VA 0x10f0e700: calls the method at VA 0x10f0b940 with the addresses of five
// locals; when that returns true, passes them to virtual slot 34 (vtable offset 0x88) of the object
// at 0x14 and returns true, otherwise returns false. The class, method and member names are
// invented; the offsets and addresses are the binary's.

struct UnkType_10f0e700_Fifth
{
    unsigned char unk_00[0x10];
};

class UnkType_10f0e700_Target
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
    virtual void VirtualSlot34(int First, int Second, int Third, int Fourth,
                               UnkType_10f0e700_Fifth* Fifth);
};

class UnkType_10f0e700
{
public:
    bool Unk_10f0e700();
    bool Unk_10f0b940(int* First, int* Second, int* Third, int* Fourth,
                      UnkType_10f0e700_Fifth* Fifth);

private:
    unsigned char unk_00[0x14];
    UnkType_10f0e700_Target* unk_14;
};

// UnkType_10f0e700::Unk_10f0e700
bool UnkType_10f0e700::Unk_10f0e700()
{
    int First;
    int Second;
    int Third;
    int Fourth;
    UnkType_10f0e700_Fifth Fifth;

    if ( Unk_10f0b940(&First, &Second, &Third, &Fourth, &Fifth) )
    {
        unk_14->VirtualSlot34(First, Second, Third, Fourth, &Fifth);
        return true;
    }
    return false;
}

// Thiscall method at VA 0x10f0e9d0: calls the method at VA 0x10f0bd50 with the addresses of two
// locals; when that returns true, passes them to virtual slot 37 (vtable offset 0x94) of the object
// at 0x14 and returns true, otherwise returns false. The class, method and member names are
// invented; the offsets and addresses are the binary's.

class UnkType_10f0e9d0_Target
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
    virtual void VirtualSlot37(int First, int Second);
};

class UnkType_10f0e9d0
{
public:
    bool Unk_10f0e9d0();
    bool Unk_10f0bd50(int* First, int* Second);

private:
    unsigned char unk_00[0x14];
    UnkType_10f0e9d0_Target* unk_14;
};

// UnkType_10f0e9d0::Unk_10f0e9d0
bool UnkType_10f0e9d0::Unk_10f0e9d0()
{
    int First;
    int Second;

    if ( Unk_10f0bd50(&First, &Second) )
    {
        unk_14->VirtualSlot37(First, Second);
        return true;
    }
    return false;
}

// Thiscall method at VA 0x10f0ea10: calls the method at VA 0x10f0bf20 with the address of one
// local; when that returns true, passes it to virtual slot 38 (vtable offset 0x98) of the object at
// 0x14 and returns true, otherwise returns false. Before the call First is set to zero. The class,
// method and member names are invented; the offsets and addresses are the binary's.

class UnkType_10f0ea10_Target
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
    virtual void VirtualSlot38(int First);
};

class UnkType_10f0ea10
{
public:
    bool Unk_10f0ea10();
    bool Unk_10f0bf20(int* First);

private:
    unsigned char unk_00[0x14];
    UnkType_10f0ea10_Target* unk_14;
};

// UnkType_10f0ea10::Unk_10f0ea10
bool UnkType_10f0ea10::Unk_10f0ea10()
{
    int First = 0;

    if ( Unk_10f0bf20(&First) )
    {
        unk_14->VirtualSlot38(First);
        return true;
    }
    return false;
}

// Thiscall method at VA 0x10f0ea50: calls the method at VA 0x10f0bf50 with the addresses of two
// locals; when that returns true, passes them to virtual slot 39 (vtable offset 0x9c) of the object
// at 0x14 and returns true, otherwise returns false. The class, method and member names are
// invented; the offsets and addresses are the binary's.

class UnkType_10f0ea50_Target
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
    virtual void VirtualSlot39(int First, int Second);
};

class UnkType_10f0ea50
{
public:
    bool Unk_10f0ea50();
    bool Unk_10f0bf50(int* First, int* Second);

private:
    unsigned char unk_00[0x14];
    UnkType_10f0ea50_Target* unk_14;
};

// UnkType_10f0ea50::Unk_10f0ea50
bool UnkType_10f0ea50::Unk_10f0ea50()
{
    int First;
    int Second;

    if ( Unk_10f0bf50(&First, &Second) )
    {
        unk_14->VirtualSlot39(First, Second);
        return true;
    }
    return false;
}
