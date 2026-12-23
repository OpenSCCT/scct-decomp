// lobby_events.cpp -- functions at file offsets 0x60d5b0 to 0x60e960.

// Thiscall method at VA 0x10f0d5b0: calls the method at VA 0x10f08ba0 with the addresses of five
// locals; when that returns true, passes them to virtual slot 5 (vtable offset 0x14) of the object
// at 0x14 and returns true, otherwise returns false. Before the call Third is zero-filled. The
// class, method and member names are invented; the offsets and addresses are the binary's.

extern "C" void* __cdecl memset(void* Dest, int Value, unsigned int Count);
#pragma intrinsic(memset)

class UnkType_10f0d5b0_Target
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5(int First, int Second, char* Third, int Fourth, int Fifth);
};

class UnkType_10f0d5b0
{
public:
    bool Unk_10f0d5b0();
    bool Unk_10f08ba0(int* First, int* Second, char* Third, int* Fourth, int* Fifth);

private:
    unsigned char unk_00[0x14];
    UnkType_10f0d5b0_Target* unk_14;
};

// UnkType_10f0d5b0::Unk_10f0d5b0
bool UnkType_10f0d5b0::Unk_10f0d5b0()
{
    int First;
    int Second;
    char Third[0x81];
    int Fourth;
    int Fifth;

    memset(Third, 0, sizeof(Third));

    if ( Unk_10f08ba0(&First, &Second, Third, &Fourth, &Fifth) )
    {
        unk_14->VirtualSlot5(First, Second, Third, Fourth, Fifth);
        return true;
    }
    return false;
}

// Thiscall method at VA 0x10f0d630: calls the method at VA 0x10f08970 with the addresses of five
// locals; when that returns true, passes them to virtual slot 4 (vtable offset 0x10) of the object
// at 0x14 and returns true, otherwise returns false. Before the call Third is zero-filled. The
// class, method and member names are invented; the offsets and addresses are the binary's.

#pragma intrinsic(memset)

class UnkType_10f0d630_Target
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4(int First, int Second, char* Third, int Fourth, int Fifth);
};

class UnkType_10f0d630
{
public:
    bool Unk_10f0d630();
    bool Unk_10f08970(int* First, int* Second, char* Third, int* Fourth, int* Fifth);

private:
    unsigned char unk_00[0x14];
    UnkType_10f0d630_Target* unk_14;
};

// UnkType_10f0d630::Unk_10f0d630
bool UnkType_10f0d630::Unk_10f0d630()
{
    int First;
    int Second;
    char Third[0x81];
    int Fourth;
    int Fifth;

    memset(Third, 0, sizeof(Third));

    if ( Unk_10f08970(&First, &Second, Third, &Fourth, &Fifth) )
    {
        unk_14->VirtualSlot4(First, Second, Third, Fourth, Fifth);
        return true;
    }
    return false;
}

// Thiscall method at VA 0x10f0dc30: calls the method at VA 0x10f09950 with the addresses of five
// locals; when that returns true, passes them to virtual slot 16 (vtable offset 0x40) of the object
// at 0x14 and returns true, otherwise returns false. Before the call Fourth and Fifth are
// zero-filled. The class, method and member names are invented; the offsets and addresses are the
// binary's.

struct UnkType_10f0dc30_Third
{
    unsigned char unk_00[0x10];
};

#pragma intrinsic(memset)

class UnkType_10f0dc30_Target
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
    virtual void VirtualSlot16(int First, int Second, UnkType_10f0dc30_Third* Third, char* Fourth,
                               char* Fifth);
};

class UnkType_10f0dc30
{
public:
    bool Unk_10f0dc30();
    bool Unk_10f09950(int* First, int* Second, UnkType_10f0dc30_Third* Third, char* Fourth,
                      char* Fifth);

private:
    unsigned char unk_00[0x14];
    UnkType_10f0dc30_Target* unk_14;
};

// UnkType_10f0dc30::Unk_10f0dc30
bool UnkType_10f0dc30::Unk_10f0dc30()
{
    int First;
    int Second;
    UnkType_10f0dc30_Third Third;
    char Fourth[0x81];
    char Fifth[0x81];

    memset(Fourth, 0, sizeof(Fourth));
    memset(Fifth, 0, sizeof(Fifth));

    if ( Unk_10f09950(&First, &Second, &Third, Fourth, Fifth) )
    {
        unk_14->VirtualSlot16(First, Second, &Third, Fourth, Fifth);
        return true;
    }
    return false;
}

// Thiscall method at VA 0x10f0e960: calls the method at VA 0x10f0bb60 with the addresses of three
// locals; when that returns true, passes them to virtual slot 36 (vtable offset 0x90) of the object
// at 0x14 and returns true, otherwise returns false. Before the call Third is zero-filled. The
// class, method and member names are invented; the offsets and addresses are the binary's.

#pragma intrinsic(memset)

class UnkType_10f0e960_Target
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
    virtual void VirtualSlot36(int First, int Second, char* Third);
};

class UnkType_10f0e960
{
public:
    bool Unk_10f0e960();
    bool Unk_10f0bb60(int* First, int* Second, char* Third);

private:
    unsigned char unk_00[0x14];
    UnkType_10f0e960_Target* unk_14;
};

// UnkType_10f0e960::Unk_10f0e960
bool UnkType_10f0e960::Unk_10f0e960()
{
    int First;
    int Second;
    char Third[0x81];

    memset(Third, 0, sizeof(Third));

    if ( Unk_10f0bb60(&First, &Second, Third) )
    {
        unk_14->VirtualSlot36(First, Second, Third);
        return true;
    }
    return false;
}
