// controller.cpp -- virtual function 168 of AController.

// Returns the pointer at offset 0x2b4 of this if it is set, otherwise this. File offset 0x1032b0,
// VA 0x10a032b0. The class and method names are invented; the offsets are the binary's, and the
// pointer's type is a guess.

class UnkType_10a032b0
{
public:
    UnkType_10a032b0 *UnkMethod_10a032b0();

private:
    unsigned char unk_00[0x2b4];    // not read by this function
    UnkType_10a032b0 *unk_2b4;      // guess: pointer to the same class
};

// UnkType_10a032b0::UnkMethod_10a032b0
UnkType_10a032b0 *UnkType_10a032b0::UnkMethod_10a032b0()
{
    return unk_2b4 ? unk_2b4 : this;
}

// File offset 0x1037c0, VA 0x10a037c0: it returns the first entry other than this object in the
// pointer array at offset 0x2e0 (count at 0x2e4) of the object reached through offsets 0x78 and
// 0x5d0, or null. The class, method and member names are invented; the offset and the bytes are the
// binary's.

class UnkType_10a037c0;

class UnkType_10a037c0_List
{
public:
    unsigned char unk_0[0x2e0];
    UnkType_10a037c0** unk_2e0;
    int unk_2e4;
};

class UnkType_10a037c0_Owner
{
public:
    unsigned char unk_0[0x5d0];
    UnkType_10a037c0_List* unk_5d0;
};

class UnkType_10a037c0
{
public:
    unsigned char unk_0[0x78];
    UnkType_10a037c0_Owner* unk_78;

    UnkType_10a037c0* Unk_10a037c0();
};

// UnkType_10a037c0::Unk_10a037c0
UnkType_10a037c0* UnkType_10a037c0::Unk_10a037c0()
{
    for ( int i = 0; i < unk_78->unk_5d0->unk_2e4; i++ )
    {
        if ( unk_78->unk_5d0->unk_2e0[i] != this )
        {
            return unk_78->unk_5d0->unk_2e0[i];
        }
    }
    return 0;
}

// File offset 0x179860, VA 0x10a79860: guess: when its object at offset 0x2b4 has a controller
// (member at 0x184), it notifies the controller (virtual slot 33) and returns false only when the
// object's check at VA 0x1098dbc0 accepts the argument and the object's member at 0x64 rejects it
// (virtual slot 63). Otherwise it returns true. The class, member, parameter and callee names are
// invented; the offset and the bytes are the binary's.

class UnkType_10a79860_Pawn;

class UnkType_10a79860_Controller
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
    virtual void VirtualSlot33(UnkType_10a79860_Pawn* Pawn);
};

class UnkType_10a79860_Level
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
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual int VirtualSlot63(void* Arg);
};

class UnkType_10a79860_Pawn
{
public:
    unsigned char unk_0[0x64];
    UnkType_10a79860_Level* unk_64;
    unsigned char unk_68[0x184 - 0x68];
    UnkType_10a79860_Controller* unk_184;

    int Unk_1098dbc0(void* Arg);
};

class UnkType_10a79860
{
public:
    unsigned char unk_0[0x2b4];
    UnkType_10a79860_Pawn* unk_2b4;

    int Unk_10a79860(void* Arg);
};

// UnkType_10a79860::Unk_10a79860
int UnkType_10a79860::Unk_10a79860(void* Arg)
{
    if ( !unk_2b4 || !unk_2b4->unk_184 )
    {
        return 1;
    }
    unk_2b4->unk_184->VirtualSlot33(unk_2b4);
    if ( unk_2b4->Unk_1098dbc0(Arg) && !unk_2b4->unk_64->VirtualSlot63(Arg) )
    {
        return 0;
    }
    return 1;
}

// Stores 0x182 in the dword at offset 0x28 of the object that the pointer at offset 0x0c of this
// points to. File offset 0x179de0, VA 0x10a79de0. The class and method names are invented; the
// offsets are the binary's, and the pointee type is a guess.

class UnkTarget_10a79de0;

class UnkType_10a79de0
{
public:
    void SetUnk0CUnk28();

private:
    unsigned char unk_00[0x0c];     // not read by this function
    UnkTarget_10a79de0 *unk_0c;     // guess: pointer to another object
};

class UnkTarget_10a79de0
{
public:
    unsigned char unk_00[0x28];     // not read by this function
    int unk_28;
};

// UnkType_10a79de0::SetUnk0CUnk28
void UnkType_10a79de0::SetUnk0CUnk28()
{
    unk_0c->unk_28 = 0x182;
}

// Thiscall method at VA 0x10ac5130. When the object at 0x2e4 is set, lacks bit 8 of its flags at
// 0x300 and has bit 1 of its flags at 0x28, it passes the offset from this object's position at
// 0xe8 to that object's, the object and 0 to the method at VA 0x109b1920 and returns 1 when that
// does; otherwise 0. The class, method and member names are invented.

class UnkType_10ac5130_Vector
{
public:
    // UnkType_10ac5130_Vector::UnkType_10ac5130_Vector
    UnkType_10ac5130_Vector(float InX, float InY, float InZ)
        : X(InX), Y(InY), Z(InZ)
    {
    }

    // UnkType_10ac5130_Vector::operator-
    UnkType_10ac5130_Vector operator-(const UnkType_10ac5130_Vector& Other) const
    {
        return UnkType_10ac5130_Vector(X - Other.X, Y - Other.Y, Z - Other.Z);
    }

    float X;
    float Y;
    float Z;
};

class UnkType_10ac5130
{
public:
    int Unk_10ac5130();
    int Unk_109b1920(UnkType_10ac5130_Vector Offset, UnkType_10ac5130* Other, int Value);

private:
    char unk_000[0x28];
    int unk_028;
    char unk_02c[0xe8 - 0x2c];
    UnkType_10ac5130_Vector unk_0e8;
    char unk_0f4[0x2e4 - 0xf4];
    UnkType_10ac5130* unk_2e4;
    char unk_2e8[0x300 - 0x2e8];
    int unk_300;
};

// UnkType_10ac5130::Unk_10ac5130
int UnkType_10ac5130::Unk_10ac5130()
{
    UnkType_10ac5130* Other = unk_2e4;
    if ( Other && !(Other->unk_300 & 8) && (Other->unk_028 & 1) )
    {
        if ( Unk_109b1920(Other->unk_0e8 - unk_0e8, Other, 0) )
        {
            return 1;
        }
    }
    return 0;
}
