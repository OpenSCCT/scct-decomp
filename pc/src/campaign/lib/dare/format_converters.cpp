// format_converters.cpp -- functions at file offsets 0x7683c0 to 0x768dc0.

// File offset 0x7683c0, VA 0x110683c0: a constructor: it runs the base constructor at VA 0x1105ee30
// and installs the vtable at VA 0x11176680. The class names are invented; the offset and the
// addresses are the binary's.

class UnkType_1105ee30
{
public:
    UnkType_1105ee30();
    virtual ~UnkType_1105ee30();
};

class UnkType_110683c0 : public UnkType_1105ee30
{
public:
    UnkType_110683c0();
    virtual ~UnkType_110683c0();
};

// UnkType_110683c0::UnkType_110683c0
UnkType_110683c0::UnkType_110683c0()
{
}

// File offset 0x768470, VA 0x11068470: it passes its argument to the method at VA 0x1105ef10 and,
// when that returns nonzero, stores 2 in the word at 0x10. The class, method and member names are
// invented; the offsets and the callee's address are the binary's.

class UnkType_11068470
{
public:
    int Unk_1105ef10(void* Arg);
    void Unk_11068470(void* Arg);

    unsigned char unk_0[0x10];
    int unk_10;
};

// UnkType_11068470::Unk_11068470
void UnkType_11068470::Unk_11068470(void* Arg)
{
    if ( Unk_1105ef10(Arg) )
    {
        unk_10 = 2;
    }
}

// File offset 0x7684d0, VA 0x110684d0: Given a pointer to an object pointer, it deletes the object
// through its virtual destructor (vtable slot 16, called with the deleting flag 1) when the pointer
// is set, and clears the pointer. It has no this pointer. The class and function names are
// invented; the offset and the slot are the binary's.

class UnkType_110684d0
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
    virtual ~UnkType_110684d0();
};

// Unk_110684d0
void Unk_110684d0(UnkType_110684d0** Object)
{
    if ( *Object != 0 )
    {
        delete *Object;
        *Object = 0;
    }
}

// File offset 0x7684f0, VA 0x110684f0: a constructor: it runs the base constructor at VA
// 0x1105ee30, zeroes the words at 0x24, 0x2c, 0x28 and 0x8, installs the vtable at VA 0x111766d8
// and stores the address of the function at VA 0x110684d0 at 0x20. The class names are invented;
// the offsets and the addresses are the binary's.

void Unk_110684d0(void* Object);

class UnkType_110684f0_Base
{
public:
    UnkType_110684f0_Base();
    virtual ~UnkType_110684f0_Base();

    int unk_4;
    int unk_8;
    unsigned char unk_c[0x20 - 0xc];
};

class UnkType_110684f0 : public UnkType_110684f0_Base
{
public:
    UnkType_110684f0();
    virtual ~UnkType_110684f0();

    void (*unk_20)(void* Object);
    int unk_24;
    int unk_28;
    int unk_2c;
};

// UnkType_110684f0::UnkType_110684f0
UnkType_110684f0::UnkType_110684f0()
{
    unk_24 = 0;
    unk_2c = 0;
    unk_28 = 0;
    unk_8 = 0;
    unk_20 = Unk_110684d0;
}

// File offset 0x768580, VA 0x11068580: Given a pointer to an object pointer, it deletes the object
// through its virtual destructor (vtable slot 16, called with the deleting flag 1) when the pointer
// is set, and clears the pointer. It has no this pointer. The class and function names are
// invented; the offset and the slot are the binary's.

class UnkType_11068580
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
    virtual ~UnkType_11068580();
};

// Unk_11068580
void Unk_11068580(UnkType_11068580** Object)
{
    if ( *Object != 0 )
    {
        delete *Object;
        *Object = 0;
    }
}

// File offset 0x7685a0, VA 0x110685a0: a constructor: it runs the base constructor at VA
// 0x1105ee30, zeroes the words at 0x24, 0x2c and 0x28, installs the vtable at VA 0x11176730 and
// stores the address of the function at VA 0x11068580 at 0x20. The class names are invented; the
// offsets and the addresses are the binary's.

void Unk_11068580(void* Object);

class UnkType_110685a0_Base
{
public:
    UnkType_110685a0_Base();
    virtual ~UnkType_110685a0_Base();

    unsigned char unk_4[0x20 - 0x4];
};

class UnkType_110685a0 : public UnkType_110685a0_Base
{
public:
    UnkType_110685a0();
    virtual ~UnkType_110685a0();

    void (*unk_20)(void* Object);
    int unk_24;
    int unk_28;
    int unk_2c;
};

// UnkType_110685a0::UnkType_110685a0
UnkType_110685a0::UnkType_110685a0()
{
    unk_24 = 0;
    unk_2c = 0;
    unk_28 = 0;
    unk_20 = Unk_11068580;
}

// File offset 0x7685f0, VA 0x110685f0: Given a pointer to an object pointer, it deletes the object
// through its virtual destructor (vtable slot 16, called with the deleting flag 1) when the pointer
// is set, and clears the pointer. It has no this pointer. The class and function names are
// invented; the offset and the slot are the binary's.

class UnkType_110685f0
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
    virtual ~UnkType_110685f0();
};

// Unk_110685f0
void Unk_110685f0(UnkType_110685f0** Object)
{
    if ( *Object != 0 )
    {
        delete *Object;
        *Object = 0;
    }
}

// File offset 0x768bf0, VA 0x11068bf0: it allocates a 0x30-byte object through the allocator at VA
// 0x1105ee10 and constructs it (the base constructor at VA 0x1105ee30, the vtable at VA 0x111766d8,
// the words at 0x8 and 0x24 to 0x2c cleared and the function at VA 0x110684d0 stored at 0x20). It
// returns -1 when that fails or when the object's sixth virtual method rejects the second argument
// (deleting the object through its virtual destructor); otherwise it stores the fourth argument at
// 0x24 and the word at 0x4 of the third at 0x2c, stores the object through the first argument and
// returns 0. The class and function names are invented; the offsets and the addresses are the
// binary's.

struct UnkType_11068bf0_Record
{
    int unk_0;
    int unk_4;
};

class UnkType_11068bf0_Base
{
public:
    static void* operator new(unsigned int Size);

    UnkType_11068bf0_Base();

    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual int VirtualSlot5(int Value);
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
    virtual ~UnkType_11068bf0_Base();

    int unk_4;
    int unk_8;
    unsigned char unk_c[0x20 - 0xc];
    void (*unk_20)(void* Object);
};

class UnkType_11068bf0 : public UnkType_11068bf0_Base
{
public:
    UnkType_11068bf0()
    {
        unk_24 = 0;
        unk_2c = 0;
        unk_28 = 0;
        unk_8 = 0;
        unk_20 = Unk_110684d0;
    }

    virtual int VirtualSlot5(int Value);
    virtual ~UnkType_11068bf0();

    int unk_24;
    int unk_28;
    int unk_2c;
};

// Unk_11068bf0
int Unk_11068bf0(UnkType_11068bf0** Object, int Value, UnkType_11068bf0_Record* Record, int Extra)
{
    UnkType_11068bf0* Created;

    Created = new UnkType_11068bf0;
    if ( Created == 0 )
    {
        return -1;
    }
    if ( Created->VirtualSlot5(Value) == 0 )
    {
        delete Created;
        return -1;
    }
    Created->unk_24 = Extra;
    Created->unk_2c = Record->unk_4;
    *Object = Created;
    return 0;
}

// File offset 0x768c90, VA 0x11068c90: it allocates a 0x30-byte object through the allocator at VA
// 0x1105ee10 and constructs it (the base constructor at VA 0x1105ee30, the vtable at VA 0x11176730,
// the words from 0x24 to 0x2c cleared and the function at VA 0x11068580 stored at 0x20). It returns
// -1 when that fails or when the object's sixth virtual method rejects the second argument
// (deleting the object through its virtual destructor); otherwise it stores the fourth argument at
// 0x24 and the word at 0x4 of the third at 0x2c, stores the object through the first argument and
// returns 0. The class and function names are invented; the offsets and the addresses are the
// binary's.

struct UnkType_11068c90_Record
{
    int unk_0;
    int unk_4;
};

class UnkType_11068c90_Base
{
public:
    static void* operator new(unsigned int Size);

    UnkType_11068c90_Base();

    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual int VirtualSlot5(int Value);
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
    virtual ~UnkType_11068c90_Base();

    int unk_4;
    int unk_8;
    unsigned char unk_c[0x20 - 0xc];
    void (*unk_20)(void* Object);
};

class UnkType_11068c90 : public UnkType_11068c90_Base
{
public:
    UnkType_11068c90()
    {
        unk_24 = 0;
        unk_2c = 0;
        unk_28 = 0;
        unk_20 = Unk_11068580;
    }

    virtual int VirtualSlot5(int Value);
    virtual ~UnkType_11068c90();

    int unk_24;
    int unk_28;
    int unk_2c;
};

// Unk_11068c90
int Unk_11068c90(UnkType_11068c90** Object, int Value, UnkType_11068c90_Record* Record, int Extra)
{
    UnkType_11068c90* Created;

    Created = new UnkType_11068c90;
    if ( Created == 0 )
    {
        return -1;
    }
    if ( Created->VirtualSlot5(Value) == 0 )
    {
        delete Created;
        return -1;
    }
    Created->unk_24 = Extra;
    Created->unk_2c = Record->unk_4;
    *Object = Created;
    return 0;
}

// File offset 0x768d40, VA 0x11068d40: it allocates a 0x5c-byte object through the allocator at VA
// 0x1105ee10 and constructs it with the constructor at VA 0x11068610; it returns -1 when that fails
// or when the object's sixth virtual method rejects the second argument (deleting the object
// through its virtual destructor). It otherwise stores the fourth argument at 0x24 and the word at
// 0x4 of the third at 0x38, stores the object through the first argument and returns 0. The class
// and function names are invented; the offsets and the addresses are the binary's.

struct UnkType_11068d40_Record
{
    int unk_0;
    int unk_4;
};

class UnkType_11068d40
{
public:
    static void* operator new(unsigned int Size);

    UnkType_11068d40();

    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual int VirtualSlot5(int Value);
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
    virtual ~UnkType_11068d40();

    unsigned char unk_4[0x24 - 0x4];
    int unk_24;
    unsigned char unk_28[0x38 - 0x28];
    int unk_38;
    unsigned char unk_3c[0x5c - 0x3c];
};

// Unk_11068d40
int Unk_11068d40(UnkType_11068d40** Object, int Value, UnkType_11068d40_Record* Record, int Extra)
{
    UnkType_11068d40* Created;

    Created = new UnkType_11068d40;
    if ( Created == 0 )
    {
        return -1;
    }
    if ( Created->VirtualSlot5(Value) == 0 )
    {
        delete Created;
        return -1;
    }
    Created->unk_24 = Extra;
    Created->unk_38 = Record->unk_4;
    *Object = Created;
    return 0;
}

// File offset 0x768dc0, VA 0x11068dc0: it creates an object of the kind given by the record's word
// at 0x0 through the function at VA 0x11068c90 (kind 0), 0x11068bf0 (kind 1) or 0x11068d40 (kind
// 2), passing all four arguments on, and returns 0 when that succeeds, -1 when it fails or the kind
// is unknown. The type and function names are invented; the addresses are the binary's.

class UnkType_11068dc0_Object;

struct UnkType_11068dc0_Record
{
    int unk_0;
    int unk_4;
};

int Unk_11068c90(UnkType_11068dc0_Object** Object, int Value, UnkType_11068dc0_Record* Record,
                 int Extra);

int Unk_11068bf0(UnkType_11068dc0_Object** Object, int Value, UnkType_11068dc0_Record* Record,
                 int Extra);

int Unk_11068d40(UnkType_11068dc0_Object** Object, int Value, UnkType_11068dc0_Record* Record,
                 int Extra);

// Unk_11068dc0
int Unk_11068dc0(UnkType_11068dc0_Object** Object, int Value, UnkType_11068dc0_Record* Record,
                 int Extra)
{
    switch ( Record->unk_0 )
    {
    case 0:
        if ( Unk_11068c90(Object, Value, Record, Extra) != 0 )
        {
            return -1;
        }
        break;
    case 1:
        if ( Unk_11068bf0(Object, Value, Record, Extra) != 0 )
        {
            return -1;
        }
        break;
    case 2:
        if ( Unk_11068d40(Object, Value, Record, Extra) != 0 )
        {
            return -1;
        }
        break;
    default:
        return -1;
    }
    return 0;
}
