// ifv_tank.cpp -- functions at file offsets 0x3599f0 to 0x35a680.

// File offset 0x3599f0, VA 0x10c599f0: it returns by value the three-word structure at offset 0xe8
// of the object the pointer at 0x57c points to. The class, method, structure and member names are
// invented; the offsets and the bytes are the binary's.

struct UnkType_10c599f0_Triple
{
    int unk_0;
    int unk_4;
    int unk_8;
};

struct UnkType_10c599f0_Owner
{
    unsigned char unk_0[0xe8];
    UnkType_10c599f0_Triple unk_e8;
};

class UnkType_10c599f0
{
public:
    UnkType_10c599f0_Triple GetUnk57cE8() const;

    unsigned char unk_0[0x57c];
    UnkType_10c599f0_Owner* unk_57c;
};

// UnkType_10c599f0::GetUnk57cE8
UnkType_10c599f0_Triple UnkType_10c599f0::GetUnk57cE8() const
{
    return unk_57c->unk_e8;
}

// File offset 0x359a60, VA 0x10c59a60: it calls the method at 0x10c566e0 with Arg, clears the word
// at 0x58c and, through the object at 0x57c and its object at 0x288, sets bit 0 of that object's
// word at 0x40 when the byte at 0x45c is 2 and clears it otherwise. The class, method, member and
// parameter names are invented; the offsets and the bytes are the binary's.

class UnkType_10c59a60_Target
{
public:
    unsigned char unk_0[0x40];
    unsigned int unk_40;
};

class UnkType_10c59a60_Owner
{
public:
    unsigned char unk_0[0x288];
    UnkType_10c59a60_Target* unk_288;
};

class UnkType_10c59a60
{
public:
    void Unk_10c566e0(int Arg);
    void Unk_10c59a60(int Arg);

    unsigned char unk_0[0x45c];
    unsigned char unk_45c;
    unsigned char unk_45d[0x11f];
    UnkType_10c59a60_Owner* unk_57c;
    unsigned char unk_580[0xc];
    int unk_58c;
};

// UnkType_10c59a60::Unk_10c59a60
void UnkType_10c59a60::Unk_10c59a60(int Arg)
{
    Unk_10c566e0(Arg);
    unk_58c = 0;
    if ( unk_45c == 2 )
    {
        if ( unk_57c != 0 && unk_57c->unk_288 != 0 )
        {
            unk_57c->unk_288->unk_40 |= 1;
        }
    }
    else
    {
        if ( unk_57c != 0 && unk_57c->unk_288 != 0 )
        {
            unk_57c->unk_288->unk_40 &= ~1;
        }
    }
}

// File offset 0x359b10, VA 0x10c59b10: it wraps an integer into the range 0-0xffff by adding or
// removing whole multiples of 0x10000. It has no this pointer. The function and parameter names are
// invented; the bytes are the binary's.

// Unk_10c59b10
int Unk_10c59b10(int Value)
{
    int Result = Value;

    if ( Value < 0 )
    {
        Result = Value + ( (unsigned int)( -1 - Value ) / 0x10000 + 1 ) * 0x10000;
    }
    if ( Result >= 0x10000 )
    {
        Result -= ( (unsigned int)Result / 0x10000 ) * 0x10000;
    }
    return Result;
}

// File offset 0x359d60, VA 0x10c59d60: it calls the method at 0x10c58e10, passes five zeros to
// virtual slot 37 of the object at 0x48 of the object at 0x38 of the object at 0x7c when that is
// set, and passes each of the objects at 0x578, 0x57c and 0x518 that is set with 0 to virtual slot
// 35 of the object at 0x7c. The class, method, member and local names are invented; the offsets,
// the slots and the bytes are the binary's.

class UnkType_10c59d60_Effect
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
    virtual void VirtualSlot37(int First, int Second, int Third, int Fourth, int Fifth);
};

class UnkType_10c59d60_Mesh
{
public:
    unsigned char unk_0[0x48];
    UnkType_10c59d60_Effect* unk_48;
};

class UnkType_10c59d60_Owner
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
    virtual void VirtualSlot35(void* Object, int Flags);

    unsigned char unk_4[0x34];
    UnkType_10c59d60_Mesh* unk_38;
};

class UnkType_10c59d60
{
public:
    void Unk_10c58e10();
    void Unk_10c59d60();

    unsigned char unk_0[0x7c];
    UnkType_10c59d60_Owner* unk_7c;
    unsigned char unk_80[0x498];
    void* unk_518;
    unsigned char unk_51c[0x5c];
    void* unk_578;
    void* unk_57c;
};

// UnkType_10c59d60::Unk_10c59d60
void UnkType_10c59d60::Unk_10c59d60()
{
    UnkType_10c59d60_Effect* Effect;

    Unk_10c58e10();
    Effect = unk_7c->unk_38->unk_48;
    if ( Effect != 0 )
    {
        Effect->VirtualSlot37(0, 0, 0, 0, 0);
    }
    if ( unk_578 != 0 )
    {
        unk_7c->VirtualSlot35(unk_578, 0);
    }
    if ( unk_57c != 0 )
    {
        unk_7c->VirtualSlot35(unk_57c, 0);
    }
    if ( unk_518 != 0 )
    {
        unk_7c->VirtualSlot35(unk_518, 0);
    }
}

// A member function at VA 0x10c5a000 that returns, by value, the 12-byte result of the member at VA
// 0x1092e5f0 of the member at 0xf4 of the object the pointer at 0x57c refers to. The class, method
// and member names are invented; the offsets and addresses are the binary's.

struct UnkType_1092e5f0_Result
{
    float unk_00;
    float unk_04;
    float unk_08;
};

class UnkType_1092e5f0
{
public:
    UnkType_1092e5f0_Result Unk_1092e5f0();
};

class UnkType_10c5a000_Item
{
public:
    unsigned char unk_00[0xf4];
    UnkType_1092e5f0 unk_f4;
};

class UnkType_10c5a000
{
public:
    UnkType_1092e5f0_Result Unk_10c5a000();

private:
    unsigned char unk_000[0x57c];
    UnkType_10c5a000_Item* unk_57c;
};

// UnkType_10c5a000::Unk_10c5a000
UnkType_1092e5f0_Result UnkType_10c5a000::Unk_10c5a000()
{
    return unk_57c->unk_f4.Unk_1092e5f0();
}

// File offset 0x35a680, VA 0x10c5a680: it takes 0x10000 off a value above 0x7d00, then clamps it
// between the words at 0x59c and 0x598. The class, method, member and parameter names are invented;
// the offsets and the bytes are the binary's.

template<class T> inline T Clamp(const T X, const T Min, const T Max)
{
    return X < Min ? Min : X < Max ? X : Max;
}

class UnkType_10c5a680
{
public:
    void Unk_10c5a680(int& Value) const;

    unsigned char unk_0[0x598];
    int unk_598;
    int unk_59c;
};

// UnkType_10c5a680::Unk_10c5a680
void UnkType_10c5a680::Unk_10c5a680(int& Value) const
{
    if ( Value > 0x7d00 )
    {
        Value -= 0x10000;
    }
    Value = Clamp(Value, unk_59c, unk_598);
}
