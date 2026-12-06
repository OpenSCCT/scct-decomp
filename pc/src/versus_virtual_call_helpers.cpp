// versus_virtual_call_helpers.cpp -- small Versus functions that only call through vtables.
// Every class, function and member name here is an invented placeholder; the offsets, slot
// numbers and constants are the binary's.

class UnkType_10b17ee0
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
    virtual void VirtualSlot29(UnkType_10b17ee0* Object, int Value);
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

    void Unk_10b17ee0(int Value);
};

// UnkType_10b17ee0::Unk_10b17ee0: calls its own virtual slot 29 with itself and Value, then
// slots 40 and 11.
void UnkType_10b17ee0::Unk_10b17ee0(int Value)
{
    VirtualSlot29(this, Value);
    VirtualSlot40();
    VirtualSlot11();
}

class UnkType_10b19260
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

    unsigned char unk_4[0x54];
    int unk_58;

    void Unk_10b19260();
};

// UnkType_10b19260::Unk_10b19260: sets unk_58 to 1, then calls its own virtual slots 39, 40
// and 11.
void UnkType_10b19260::Unk_10b19260()
{
    unk_58 = 1;
    VirtualSlot39();
    VirtualSlot40();
    VirtualSlot11();
}

class UnkArgument_10b1b530
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7(int* Value);
};

class UnkResult_10b1b530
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
    virtual void VirtualSlot8(UnkArgument_10b1b530* Argument);
};

class UnkType_10b1b530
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
    virtual UnkResult_10b1b530* VirtualSlot58();

    unsigned char unk_4[4];
    int unk_8;

    void Unk_10b1b530(UnkArgument_10b1b530* Argument);
};

// UnkType_10b1b530::Unk_10b1b530: passes the address of unk_8 to virtual slot 7 of Argument,
// then Argument to virtual slot 8 of the object its own slot 58 returns.
// guess: serialization, with Argument as the archive.
void UnkType_10b1b530::Unk_10b1b530(UnkArgument_10b1b530* Argument)
{
    Argument->VirtualSlot7(&unk_8);
    VirtualSlot58()->VirtualSlot8(Argument);
}

class UnkObject_10b42b40
{
public:
    virtual ~UnkObject_10b42b40();
};

class UnkType_10b42b40
{
public:
    unsigned char unk_0[0xc];
    int unk_c;
    UnkObject_10b42b40* unk_10;
    unsigned char unk_14[0xc];
    int unk_20;

    bool Unk_10b42b40();
};

// UnkType_10b42b40::Unk_10b42b40: deletes the object at unk_10 when it is set, clears unk_c
// and unk_20, and returns true.
bool UnkType_10b42b40::Unk_10b42b40()
{
    if (unk_10) {
        delete unk_10;
        unk_10 = 0;
    }
    unk_c = 0;
    unk_20 = 0;
    return true;
}

class UnkType_10b631c0
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual bool VirtualSlot5(int Value);

    unsigned char unk_4[4];
    unsigned char unk_8;
};

// Unk_10b631c0: false for a null Object or one whose unk_8 is 1; otherwise calls its virtual
// slot 4 and returns what slot 5 returns for Value.
bool __stdcall Unk_10b631c0(UnkType_10b631c0* Object, int Value)
{
    if (!Object || Object->unk_8 == 1) {
        return false;
    }
    Object->VirtualSlot4();
    return Object->VirtualSlot5(Value);
}

class UnkType_10b638d0
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual bool VirtualSlot7(int Second, int Third, int Fourth);
};

// Unk_10b638d0: false for a null Object; otherwise its virtual slot 7 with the other arguments.
bool __stdcall Unk_10b638d0(UnkType_10b638d0* Object, int Second, int Third, int Fourth)
{
    if (!Object) {
        return false;
    }
    return Object->VirtualSlot7(Second, Third, Fourth);
}
