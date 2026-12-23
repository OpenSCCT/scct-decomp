// scx_material_children.cpp -- virtual function 25 of USCX_basic_material.

// File offset 0x110440, VA 0x10a10440: it returns the result of virtual slot 25 of the first
// non-null object among the pointers at offsets 0x48, 0x50, 0x58, 0x64, 0x68 and 0x60, or 0 when
// all are null. The class, method and member names are invented; the offset and the bytes are the
// binary's.

class UnkType_10a10440_Child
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

class UnkType_10a10440
{
public:
    unsigned char unk_0[0x48];
    UnkType_10a10440_Child* unk_48;
    unsigned char unk_4c[0x50 - 0x4c];
    UnkType_10a10440_Child* unk_50;
    unsigned char unk_54[0x58 - 0x54];
    UnkType_10a10440_Child* unk_58;
    unsigned char unk_5c[0x60 - 0x5c];
    UnkType_10a10440_Child* unk_60;
    UnkType_10a10440_Child* unk_64;
    UnkType_10a10440_Child* unk_68;

    int Unk_10a10440();
};

// UnkType_10a10440::Unk_10a10440
int UnkType_10a10440::Unk_10a10440()
{
    UnkType_10a10440_Child* Children[6] = { unk_48, unk_50, unk_58, unk_64, unk_68, unk_60 };
    for ( unsigned int i = 0; i < 6; i++ )
    {
        if ( Children[i] )
        {
            return Children[i]->VirtualSlot25();
        }
    }
    return 0;
}

// File offset 0x1104a0, VA 0x10a104a0: it returns the result of virtual slot 26 of the first
// non-null object among the pointers at offsets 0x48, 0x50, 0x58, 0x64, 0x68 and 0x60, or 0 when
// all are null. The class, method and member names are invented; the offset and the bytes are the
// binary's.

class UnkType_10a104a0_Child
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

class UnkType_10a104a0
{
public:
    unsigned char unk_0[0x48];
    UnkType_10a104a0_Child* unk_48;
    unsigned char unk_4c[0x50 - 0x4c];
    UnkType_10a104a0_Child* unk_50;
    unsigned char unk_54[0x58 - 0x54];
    UnkType_10a104a0_Child* unk_58;
    unsigned char unk_5c[0x60 - 0x5c];
    UnkType_10a104a0_Child* unk_60;
    UnkType_10a104a0_Child* unk_64;
    UnkType_10a104a0_Child* unk_68;

    int Unk_10a104a0();
};

// UnkType_10a104a0::Unk_10a104a0
int UnkType_10a104a0::Unk_10a104a0()
{
    UnkType_10a104a0_Child* Children[6] = { unk_48, unk_50, unk_58, unk_64, unk_68, unk_60 };
    for ( unsigned int i = 0; i < 6; i++ )
    {
        if ( Children[i] )
        {
            return Children[i]->VirtualSlot26();
        }
    }
    return 0;
}

// File offset 0x110500, VA 0x10a10500: it calls virtual slot 28 with its argument on every non-null
// object among the pointers at offsets 0x48, 0x50, 0x58, 0x64, 0x68 and 0x60. The class, method and
// member names are invented; the offset and the bytes are the binary's.

class UnkType_10a10500_Arg;

class UnkType_10a10500_Child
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
    virtual void VirtualSlot28(UnkType_10a10500_Arg* Arg);
};

class UnkType_10a10500
{
public:
    unsigned char unk_0[0x48];
    UnkType_10a10500_Child* unk_48;
    unsigned char unk_4c[0x50 - 0x4c];
    UnkType_10a10500_Child* unk_50;
    unsigned char unk_54[0x58 - 0x54];
    UnkType_10a10500_Child* unk_58;
    unsigned char unk_5c[0x60 - 0x5c];
    UnkType_10a10500_Child* unk_60;
    UnkType_10a10500_Child* unk_64;
    UnkType_10a10500_Child* unk_68;

    void Unk_10a10500(UnkType_10a10500_Arg* Arg);
};

// UnkType_10a10500::Unk_10a10500
void UnkType_10a10500::Unk_10a10500(UnkType_10a10500_Arg* Arg)
{
    UnkType_10a10500_Child* Children[6] = { unk_48, unk_50, unk_58, unk_64, unk_68, unk_60 };
    for ( unsigned int i = 0; i < 6; i++ )
    {
        if ( Children[i] )
        {
            Children[i]->VirtualSlot28(Arg);
        }
    }
}

// Returns the value at offset 0x48 of this, or the value at offset 0x4c or 0x50 when the argument's
// kind at offset 0x18 selects it and that value is set, otherwise 0. File offset 0x115c30, VA
// 0x10a15c30. The class and method names are invented; the offsets are the binary's, and the
// argument type is a guess.

class UnkArg_10a15c30;

class UnkType_10a15c30
{
public:
    int UnkMethod_10a15c30(UnkArg_10a15c30 *Arg);

private:
    unsigned char unk_00[0x48];     // not read by this function
    int unk_48;
    int unk_4c;
    int unk_50;
};

class UnkArg_10a15c30
{
public:
    unsigned char unk_00[0x18];     // not read by this function
    int unk_18;                     // selects the value
};

// UnkType_10a15c30::UnkMethod_10a15c30
int UnkType_10a15c30::UnkMethod_10a15c30(UnkArg_10a15c30 *Arg)
{
    int value;

    switch ( Arg->unk_18 )
    {
    case 0:
        return unk_48;

    case 1:
        value = unk_4c;
        break;

    case 2:
        value = unk_50;
        break;

    default:
        return 0;
    }

    if ( value != 0 )
    {
        return value;
    }
    return unk_48;
}

// File offset 0x11bab0, VA 0x10a1bab0: it passes its own pointer to its argument's method at VA
// 0x1096f1e0, then calls virtual slot 29 with the argument on each non-null object of the pointers
// at offsets 0x48, 0x50, 0x58, 0x64, 0x68 and 0x60. The class, method and member names are
// invented; the offset and the bytes are the binary's.

class UnkType_10a1bab0;

class UnkType_10a1bab0_Visitor
{
public:
    void Unk_1096f1e0(UnkType_10a1bab0*& Value);
};

class UnkType_10a1bab0_Child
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
    virtual void VirtualSlot29(UnkType_10a1bab0_Visitor& Arg);
};

class UnkType_10a1bab0
{
public:
    unsigned char unk_0[0x48];
    UnkType_10a1bab0_Child* unk_48;
    unsigned char unk_4c[0x50 - 0x4c];
    UnkType_10a1bab0_Child* unk_50;
    unsigned char unk_54[0x58 - 0x54];
    UnkType_10a1bab0_Child* unk_58;
    unsigned char unk_5c[0x60 - 0x5c];
    UnkType_10a1bab0_Child* unk_60;
    UnkType_10a1bab0_Child* unk_64;
    UnkType_10a1bab0_Child* unk_68;

    void Unk_10a1bab0(UnkType_10a1bab0_Visitor& Arg);
};

// UnkType_10a1bab0::Unk_10a1bab0
void UnkType_10a1bab0::Unk_10a1bab0(UnkType_10a1bab0_Visitor& Arg)
{
    UnkType_10a1bab0* Self = this;
    Arg.Unk_1096f1e0(Self);
    UnkType_10a1bab0_Child* Children[6] = { unk_48, unk_50, unk_58, unk_64, unk_68, unk_60 };
    for ( unsigned int i = 0; i < 6; i++ )
    {
        if ( Children[i] )
        {
            Children[i]->VirtualSlot29(Arg);
        }
    }
}

// File offset 0x11bb50, VA 0x10a1bb50: it passes its own pointer to its argument's method at VA
// 0x1096f1e0, then calls virtual slot 29 with the argument on each non-null object of the pointers
// at offsets 0x48, 0x4c, 0x50, 0x54 and 0x58. The class, method and member names are invented; the
// offset and the bytes are the binary's.

class UnkType_10a1bb50;

class UnkType_10a1bb50_Visitor
{
public:
    void Unk_1096f1e0(UnkType_10a1bb50*& Value);
};

class UnkType_10a1bb50_Child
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
    virtual void VirtualSlot29(UnkType_10a1bb50_Visitor& Arg);
};

class UnkType_10a1bb50
{
public:
    unsigned char unk_0[0x48];
    UnkType_10a1bb50_Child* unk_48;
    UnkType_10a1bb50_Child* unk_4c;
    UnkType_10a1bb50_Child* unk_50;
    UnkType_10a1bb50_Child* unk_54;
    UnkType_10a1bb50_Child* unk_58;

    void Unk_10a1bb50(UnkType_10a1bb50_Visitor& Arg);
};

// UnkType_10a1bb50::Unk_10a1bb50
void UnkType_10a1bb50::Unk_10a1bb50(UnkType_10a1bb50_Visitor& Arg)
{
    UnkType_10a1bb50* Self = this;
    Arg.Unk_1096f1e0(Self);
    UnkType_10a1bb50_Child* Children[5] = { unk_48, unk_4c, unk_50, unk_54, unk_58 };
    for ( unsigned int i = 0; i < 5; i++ )
    {
        if ( Children[i] )
        {
            Children[i]->VirtualSlot29(Arg);
        }
    }
}

// Method at VA 0x10a1bbe0: passes this object, by reference, to the method at VA 0x1096f1e0 of the
// object its argument points to (that method searches an array of pointers for the referenced
// value) and returns its result. The class and method names are invented; the addresses are the
// binary's.

class UnkType_10a1bbe0;

class UnkType_10a1bbe0_1096f1e0
{
public:
    int Unk_1096f1e0(UnkType_10a1bbe0* const& Item);
};

class UnkType_10a1bbe0
{
public:
    int Unk_10a1bbe0(UnkType_10a1bbe0_1096f1e0* Array);
};

// UnkType_10a1bbe0::Unk_10a1bbe0
int UnkType_10a1bbe0::Unk_10a1bbe0(UnkType_10a1bbe0_1096f1e0* Array)
{
    return Array->Unk_1096f1e0(this);
}

// Method at VA 0x10a1bc00: passes this object, by reference, to the method at VA 0x1096f1e0 of the
// object its argument points to (that method searches an array of pointers for the referenced
// value) and returns its result. The class and method names are invented; the addresses are the
// binary's.

class UnkType_10a1bc00;

class UnkType_10a1bc00_1096f1e0
{
public:
    int Unk_1096f1e0(UnkType_10a1bc00* const& Item);
};

class UnkType_10a1bc00
{
public:
    int Unk_10a1bc00(UnkType_10a1bc00_1096f1e0* Array);
};

// UnkType_10a1bc00::Unk_10a1bc00
int UnkType_10a1bc00::Unk_10a1bc00(UnkType_10a1bc00_1096f1e0* Array)
{
    return Array->Unk_1096f1e0(this);
}

// File offset 0x11bc20, VA 0x10a1bc20: it passes its own pointer to its argument's method at VA
// 0x1096f1e0, then calls virtual slot 29 with the argument on each non-null object of the pointers
// at offsets 0x48, 0x50, 0x5c and 0x58. The class, method and member names are invented; the offset
// and the bytes are the binary's.

class UnkType_10a1bc20;

class UnkType_10a1bc20_Visitor
{
public:
    void Unk_1096f1e0(UnkType_10a1bc20*& Value);
};

class UnkType_10a1bc20_Child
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
    virtual void VirtualSlot29(UnkType_10a1bc20_Visitor& Arg);
};

class UnkType_10a1bc20
{
public:
    unsigned char unk_0[0x48];
    UnkType_10a1bc20_Child* unk_48;
    unsigned char unk_4c[0x50 - 0x4c];
    UnkType_10a1bc20_Child* unk_50;
    unsigned char unk_54[0x58 - 0x54];
    UnkType_10a1bc20_Child* unk_58;
    UnkType_10a1bc20_Child* unk_5c;

    void Unk_10a1bc20(UnkType_10a1bc20_Visitor& Arg);
};

// UnkType_10a1bc20::Unk_10a1bc20
void UnkType_10a1bc20::Unk_10a1bc20(UnkType_10a1bc20_Visitor& Arg)
{
    UnkType_10a1bc20* Self = this;
    Arg.Unk_1096f1e0(Self);
    UnkType_10a1bc20_Child* Children[4] = { unk_48, unk_50, unk_5c, unk_58 };
    for ( unsigned int i = 0; i < 4; i++ )
    {
        if ( Children[i] )
        {
            Children[i]->VirtualSlot29(Arg);
        }
    }
}

// Method at VA 0x10a1bd30: passes this object, by reference, to the method at VA 0x1096f1e0 of the
// object its argument points to (that method searches an array of pointers for the referenced
// value) and returns its result. The class and method names are invented; the addresses are the
// binary's.

class UnkType_10a1bd30;

class UnkType_10a1bd30_1096f1e0
{
public:
    int Unk_1096f1e0(UnkType_10a1bd30* const& Item);
};

class UnkType_10a1bd30
{
public:
    int Unk_10a1bd30(UnkType_10a1bd30_1096f1e0* Array);
};

// UnkType_10a1bd30::Unk_10a1bd30
int UnkType_10a1bd30::Unk_10a1bd30(UnkType_10a1bd30_1096f1e0* Array)
{
    return Array->Unk_1096f1e0(this);
}

// File offset 0x11bd80, VA 0x10a1bd80: it passes its own pointer to its argument's method at VA
// 0x1096f1e0, then calls virtual slot 29 with the argument on each non-null object of the three
// pointers at offsets 0x48, 0x4c and 0x50. The class, method and member names are invented; the
// offset and the bytes are the binary's.

class UnkType_10a1bd80;

class UnkType_10a1bd80_Visitor
{
public:
    void Unk_1096f1e0(UnkType_10a1bd80*& Value);
};

class UnkType_10a1bd80_Child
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
    virtual void VirtualSlot29(UnkType_10a1bd80_Visitor& Arg);
};

class UnkType_10a1bd80
{
public:
    unsigned char unk_0[0x48];
    UnkType_10a1bd80_Child* unk_48;
    UnkType_10a1bd80_Child* unk_4c;
    UnkType_10a1bd80_Child* unk_50;

    void Unk_10a1bd80(UnkType_10a1bd80_Visitor& Arg);
};

// UnkType_10a1bd80::Unk_10a1bd80
void UnkType_10a1bd80::Unk_10a1bd80(UnkType_10a1bd80_Visitor& Arg)
{
    UnkType_10a1bd80* Self = this;
    Arg.Unk_1096f1e0(Self);
    UnkType_10a1bd80_Child* Children[3] = { unk_48, unk_4c, unk_50 };
    for ( unsigned int i = 0; i < 3; i++ )
    {
        if ( Children[i] )
        {
            Children[i]->VirtualSlot29(Arg);
        }
    }
}

// File offset 0x11bdd0, VA 0x10a1bdd0: it passes its own pointer to its argument's method at VA
// 0x1096f1e0, then calls virtual slot 29 with the argument on each non-null object of the three
// pointers at offsets 0x48, 0x4c and 0x50. The class, method and member names are invented; the
// offset and the bytes are the binary's.

class UnkType_10a1bdd0;

class UnkType_10a1bdd0_Visitor
{
public:
    void Unk_1096f1e0(UnkType_10a1bdd0*& Value);
};

class UnkType_10a1bdd0_Child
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
    virtual void VirtualSlot29(UnkType_10a1bdd0_Visitor& Arg);
};

class UnkType_10a1bdd0
{
public:
    unsigned char unk_0[0x48];
    UnkType_10a1bdd0_Child* unk_48;
    UnkType_10a1bdd0_Child* unk_4c;
    UnkType_10a1bdd0_Child* unk_50;

    void Unk_10a1bdd0(UnkType_10a1bdd0_Visitor& Arg);
};

// UnkType_10a1bdd0::Unk_10a1bdd0
void UnkType_10a1bdd0::Unk_10a1bdd0(UnkType_10a1bdd0_Visitor& Arg)
{
    UnkType_10a1bdd0* Self = this;
    Arg.Unk_1096f1e0(Self);
    UnkType_10a1bdd0_Child* Children[3] = { unk_48, unk_4c, unk_50 };
    for ( unsigned int i = 0; i < 3; i++ )
    {
        if ( Children[i] )
        {
            Children[i]->VirtualSlot29(Arg);
        }
    }
}

// Method at VA 0x10a1be20: passes this object, by reference, to the method at VA 0x1096f1e0 of the
// object its argument points to (that method searches an array of pointers for the referenced
// value) and returns its result. The class and method names are invented; the addresses are the
// binary's.

class UnkType_10a1be20;

class UnkType_10a1be20_1096f1e0
{
public:
    int Unk_1096f1e0(UnkType_10a1be20* const& Item);
};

class UnkType_10a1be20
{
public:
    int Unk_10a1be20(UnkType_10a1be20_1096f1e0* Array);
};

// UnkType_10a1be20::Unk_10a1be20
int UnkType_10a1be20::Unk_10a1be20(UnkType_10a1be20_1096f1e0* Array)
{
    return Array->Unk_1096f1e0(this);
}

// Method at VA 0x10a1be70: passes this object, by reference, to the method at VA 0x1096f1e0 of the
// object its argument points to (that method searches an array of pointers for the referenced
// value) and returns its result. The class and method names are invented; the addresses are the
// binary's.

class UnkType_10a1be70;

class UnkType_10a1be70_1096f1e0
{
public:
    int Unk_1096f1e0(UnkType_10a1be70* const& Item);
};

class UnkType_10a1be70
{
public:
    int Unk_10a1be70(UnkType_10a1be70_1096f1e0* Array);
};

// UnkType_10a1be70::Unk_10a1be70
int UnkType_10a1be70::Unk_10a1be70(UnkType_10a1be70_1096f1e0* Array)
{
    return Array->Unk_1096f1e0(this);
}

// File offset 0x11bf10, VA 0x10a1bf10: it passes its own pointer to its argument's method at VA
// 0x1096f1e0, then calls virtual slot 29 with the argument on each non-null object of the three
// pointers at offsets 0x48, 0x4c and 0x50. The class, method and member names are invented; the
// offset and the bytes are the binary's.

class UnkType_10a1bf10;

class UnkType_10a1bf10_Visitor
{
public:
    void Unk_1096f1e0(UnkType_10a1bf10*& Value);
};

class UnkType_10a1bf10_Child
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
    virtual void VirtualSlot29(UnkType_10a1bf10_Visitor& Arg);
};

class UnkType_10a1bf10
{
public:
    unsigned char unk_0[0x48];
    UnkType_10a1bf10_Child* unk_48;
    UnkType_10a1bf10_Child* unk_4c;
    UnkType_10a1bf10_Child* unk_50;

    void Unk_10a1bf10(UnkType_10a1bf10_Visitor& Arg);
};

// UnkType_10a1bf10::Unk_10a1bf10
void UnkType_10a1bf10::Unk_10a1bf10(UnkType_10a1bf10_Visitor& Arg)
{
    UnkType_10a1bf10* Self = this;
    Arg.Unk_1096f1e0(Self);
    UnkType_10a1bf10_Child* Children[3] = { unk_48, unk_4c, unk_50 };
    for ( unsigned int i = 0; i < 3; i++ )
    {
        if ( Children[i] )
        {
            Children[i]->VirtualSlot29(Arg);
        }
    }
}

// File offset 0x11bf60, VA 0x10a1bf60: it passes its own pointer to its argument's method at VA
// 0x1096f1e0, then calls virtual slot 29 with the argument on each non-null object of the three
// pointers at offsets 0x48, 0x4c and 0x50. The class, method and member names are invented; the
// offset and the bytes are the binary's.

class UnkType_10a1bf60;

class UnkType_10a1bf60_Visitor
{
public:
    void Unk_1096f1e0(UnkType_10a1bf60*& Value);
};

class UnkType_10a1bf60_Child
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
    virtual void VirtualSlot29(UnkType_10a1bf60_Visitor& Arg);
};

class UnkType_10a1bf60
{
public:
    unsigned char unk_0[0x48];
    UnkType_10a1bf60_Child* unk_48;
    UnkType_10a1bf60_Child* unk_4c;
    UnkType_10a1bf60_Child* unk_50;

    void Unk_10a1bf60(UnkType_10a1bf60_Visitor& Arg);
};

// UnkType_10a1bf60::Unk_10a1bf60
void UnkType_10a1bf60::Unk_10a1bf60(UnkType_10a1bf60_Visitor& Arg)
{
    UnkType_10a1bf60* Self = this;
    Arg.Unk_1096f1e0(Self);
    UnkType_10a1bf60_Child* Children[3] = { unk_48, unk_4c, unk_50 };
    for ( unsigned int i = 0; i < 3; i++ )
    {
        if ( Children[i] )
        {
            Children[i]->VirtualSlot29(Arg);
        }
    }
}

// File offset 0x11bfb0, VA 0x10a1bfb0: it passes its own pointer to its argument's method at VA
// 0x1096f1e0, then calls virtual slot 29 with the argument on each non-null object of the three
// pointers at offsets 0x48, 0x4c and 0x50. The class, method and member names are invented; the
// offset and the bytes are the binary's.

class UnkType_10a1bfb0;

class UnkType_10a1bfb0_Visitor
{
public:
    void Unk_1096f1e0(UnkType_10a1bfb0*& Value);
};

class UnkType_10a1bfb0_Child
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
    virtual void VirtualSlot29(UnkType_10a1bfb0_Visitor& Arg);
};

class UnkType_10a1bfb0
{
public:
    unsigned char unk_0[0x48];
    UnkType_10a1bfb0_Child* unk_48;
    UnkType_10a1bfb0_Child* unk_4c;
    UnkType_10a1bfb0_Child* unk_50;

    void Unk_10a1bfb0(UnkType_10a1bfb0_Visitor& Arg);
};

// UnkType_10a1bfb0::Unk_10a1bfb0
void UnkType_10a1bfb0::Unk_10a1bfb0(UnkType_10a1bfb0_Visitor& Arg)
{
    UnkType_10a1bfb0* Self = this;
    Arg.Unk_1096f1e0(Self);
    UnkType_10a1bfb0_Child* Children[3] = { unk_48, unk_4c, unk_50 };
    for ( unsigned int i = 0; i < 3; i++ )
    {
        if ( Children[i] )
        {
            Children[i]->VirtualSlot29(Arg);
        }
    }
}
