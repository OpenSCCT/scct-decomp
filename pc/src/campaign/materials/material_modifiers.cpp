// material_modifiers.cpp -- virtual function 27 of UFinalBlend.

// Method at VA 0x1096a430 taking six arguments: sets the value its third argument points to to 1
// when bit 1 of the value at 0x58 is set, and when bit 0 is set sets the value its fourth argument
// points to to 1 and copies the byte at 0x5c to the byte its fifth argument points to; then returns
// virtual slot 27 (vtable offset 0x6c) of the object at 0x48 called with all six arguments, or 0
// when there is none. The class, member and method names are invented; the offsets, the bits and
// the slot are the binary's.

class UnkType_1096a430_48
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
    virtual int VirtualSlot27(int Arg0, int Arg1, int* Arg2, int* Arg3, unsigned char* Arg4,
                              int Arg5);
};

class UnkType_1096a430
{
public:
    int Unk_1096a430(int Arg0, int Arg1, int* Arg2, int* Arg3, unsigned char* Arg4, int Arg5);

private:
    unsigned char unk_00[0x48];
    UnkType_1096a430_48* unk_48;
    unsigned char unk_4c[0x58 - 0x4c];
    unsigned char unk_58;
    unsigned char unk_59[3];
    unsigned char unk_5c;
};

// UnkType_1096a430::Unk_1096a430
int UnkType_1096a430::Unk_1096a430(int Arg0, int Arg1, int* Arg2, int* Arg3, unsigned char* Arg4,
                                   int Arg5)
{
    if ( unk_58 & 2 )
    {
        *Arg2 = 1;
    }
    if ( unk_58 & 1 )
    {
        *Arg3 = 1;
        *Arg4 = unk_5c;
    }
    if ( unk_48 )
    {
        return unk_48->VirtualSlot27(Arg0, Arg1, Arg2, Arg3, Arg4, Arg5);
    }
    return 0;
}

// Method at VA 0x1096aa90: passes its argument to virtual slot 28 (vtable offset 0x70) of each of
// the three objects at 0x4c-0x54 that exist. The class, member and method names are invented; the
// offsets and the slot are the binary's.

class UnkType_1096aa90_Item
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
    virtual void VirtualSlot28(int Value);
};

class UnkType_1096aa90
{
public:
    void Unk_1096aa90(int Value);

private:
    unsigned char unk_00[0x4c];
    UnkType_1096aa90_Item* unk_4c;
    UnkType_1096aa90_Item* unk_50;
    UnkType_1096aa90_Item* unk_54;
};

// UnkType_1096aa90::Unk_1096aa90
void UnkType_1096aa90::Unk_1096aa90(int Value)
{
    if ( unk_4c )
    {
        unk_4c->VirtualSlot28(Value);
    }
    if ( unk_50 )
    {
        unk_50->VirtualSlot28(Value);
    }
    if ( unk_54 )
    {
        unk_54->VirtualSlot28(Value);
    }
}

// Method at VA 0x1096aad0: passes its argument to virtual slot 29 (vtable offset 0x74) of each of
// the three objects at 0x4c-0x54 that exist. The class, member and method names are invented; the
// offsets and the slot are the binary's.

class UnkType_1096aad0_Item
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
    virtual void VirtualSlot29(int Value);
};

class UnkType_1096aad0
{
public:
    void Unk_1096aad0(int Value);

private:
    unsigned char unk_00[0x4c];
    UnkType_1096aad0_Item* unk_4c;
    UnkType_1096aad0_Item* unk_50;
    UnkType_1096aad0_Item* unk_54;
};

// UnkType_1096aad0::Unk_1096aad0
void UnkType_1096aad0::Unk_1096aad0(int Value)
{
    if ( unk_4c )
    {
        unk_4c->VirtualSlot29(Value);
    }
    if ( unk_50 )
    {
        unk_50->VirtualSlot29(Value);
    }
    if ( unk_54 )
    {
        unk_54->VirtualSlot29(Value);
    }
}

// Destructor at VA 0x1096ab50 of a class whose vtable is at VA 0x110bf700: calls the method at VA
// 0x10cd7a30, then runs the destructor of the base class whose vtable is at VA 0x110bf2a8, each of
// which calls that method again, before the base destructor at VA 0x10cdc460. The class and method
// names are invented; the addresses are the binary's.

class UnkType_1096ab50_Base
{
public:
    virtual ~UnkType_1096ab50_Base();
    void Unk_10cd7a30();
};

class UnkType_110bf2a8 : public UnkType_1096ab50_Base
{
public:
    virtual ~UnkType_110bf2a8()
    {
        Unk_10cd7a30();
    }
};

class UnkType_1096ab50 : public UnkType_110bf2a8
{
public:
    virtual ~UnkType_1096ab50();
};

// UnkType_1096ab50::~UnkType_1096ab50
UnkType_1096ab50::~UnkType_1096ab50()
{
    Unk_10cd7a30();
}

// Method at VA 0x1096b400: passes its argument to virtual slot 29 (vtable offset 0x74) of each of
// the four objects at 0x48-0x54 that exist. The class, member and method names are invented; the
// offsets and the slot are the binary's.

class UnkType_1096b400_Item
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
    virtual void VirtualSlot29(int Value);
};

class UnkType_1096b400
{
public:
    void Unk_1096b400(int Value);

private:
    unsigned char unk_00[0x48];
    UnkType_1096b400_Item* unk_48;
    UnkType_1096b400_Item* unk_4c;
    UnkType_1096b400_Item* unk_50;
    UnkType_1096b400_Item* unk_54;
};

// UnkType_1096b400::Unk_1096b400
void UnkType_1096b400::Unk_1096b400(int Value)
{
    if ( unk_48 )
    {
        unk_48->VirtualSlot29(Value);
    }
    if ( unk_4c )
    {
        unk_4c->VirtualSlot29(Value);
    }
    if ( unk_50 )
    {
        unk_50->VirtualSlot29(Value);
    }
    if ( unk_54 )
    {
        unk_54->VirtualSlot29(Value);
    }
}

// Method at VA 0x1096b450: passes its argument to virtual slot 28 (vtable offset 0x70) of each of
// the four objects at 0x48-0x54 that exist. The class, member and method names are invented; the
// offsets and the slot are the binary's.

class UnkType_1096b450_Item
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
    virtual void VirtualSlot28(int Value);
};

class UnkType_1096b450
{
public:
    void Unk_1096b450(int Value);

private:
    unsigned char unk_00[0x48];
    UnkType_1096b450_Item* unk_48;
    UnkType_1096b450_Item* unk_4c;
    UnkType_1096b450_Item* unk_50;
    UnkType_1096b450_Item* unk_54;
};

// UnkType_1096b450::Unk_1096b450
void UnkType_1096b450::Unk_1096b450(int Value)
{
    if ( unk_48 )
    {
        unk_48->VirtualSlot28(Value);
    }
    if ( unk_4c )
    {
        unk_4c->VirtualSlot28(Value);
    }
    if ( unk_50 )
    {
        unk_50->VirtualSlot28(Value);
    }
    if ( unk_54 )
    {
        unk_54->VirtualSlot28(Value);
    }
}

// Method at VA 0x1096b500: passes its argument to virtual slot 29 (vtable offset 0x74) of each of
// the seven objects at 0x48 to 0x60 that exist. The class, member and method names are invented;
// the offsets and the slot are the binary's.

class UnkType_1096b500_Item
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
    virtual void VirtualSlot29(int Value);
};

class UnkType_1096b500
{
public:
    void Unk_1096b500(int Value);

private:
    unsigned char unk_00[0x48];
    UnkType_1096b500_Item* unk_48;
    UnkType_1096b500_Item* unk_4c;
    UnkType_1096b500_Item* unk_50;
    UnkType_1096b500_Item* unk_54;
    UnkType_1096b500_Item* unk_58;
    UnkType_1096b500_Item* unk_5c;
    UnkType_1096b500_Item* unk_60;
};

// UnkType_1096b500::Unk_1096b500
void UnkType_1096b500::Unk_1096b500(int Value)
{
    if ( unk_48 )
    {
        unk_48->VirtualSlot29(Value);
    }
    if ( unk_4c )
    {
        unk_4c->VirtualSlot29(Value);
    }
    if ( unk_50 )
    {
        unk_50->VirtualSlot29(Value);
    }
    if ( unk_54 )
    {
        unk_54->VirtualSlot29(Value);
    }
    if ( unk_58 )
    {
        unk_58->VirtualSlot29(Value);
    }
    if ( unk_5c )
    {
        unk_5c->VirtualSlot29(Value);
    }
    if ( unk_60 )
    {
        unk_60->VirtualSlot29(Value);
    }
}

// Method at VA 0x1096beb0: returns the larger of what virtual slot 25 (vtable offset 0x64) returns
// for the objects at 0x50 and 0x4c, taking 0 for one that does not exist. The class, member and
// method names are invented; the offsets and the slot are the binary's.

class UnkType_1096beb0_Item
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
    virtual int VirtualSlot25();
};

class UnkType_1096beb0
{
public:
    int Unk_1096beb0();

private:
    unsigned char unk_00[0x4c];
    UnkType_1096beb0_Item* unk_4c;
    UnkType_1096beb0_Item* unk_50;
};

// UnkType_1096beb0::Unk_1096beb0
int UnkType_1096beb0::Unk_1096beb0()
{
    int First = unk_50 ? unk_50->VirtualSlot25() : 0;
    int Second = unk_4c ? unk_4c->VirtualSlot25() : 0;
    return Second < First ? First : Second;
}

// Method at VA 0x1096bef0: returns the larger of what virtual slot 26 (vtable offset 0x68) returns
// for the objects at 0x50 and 0x4c, taking 0 for one that does not exist. The class, member and
// method names are invented; the offsets and the slot are the binary's.

class UnkType_1096bef0_Item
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
    virtual int VirtualSlot26();
};

class UnkType_1096bef0
{
public:
    int Unk_1096bef0();

private:
    unsigned char unk_00[0x4c];
    UnkType_1096bef0_Item* unk_4c;
    UnkType_1096bef0_Item* unk_50;
};

// UnkType_1096bef0::Unk_1096bef0
int UnkType_1096bef0::Unk_1096bef0()
{
    int First = unk_50 ? unk_50->VirtualSlot26() : 0;
    int Second = unk_4c ? unk_4c->VirtualSlot26() : 0;
    return Second < First ? First : Second;
}
