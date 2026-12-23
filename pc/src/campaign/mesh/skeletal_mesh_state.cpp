// skeletal_mesh_state.cpp -- functions at file offsets 0xc82b0 to 0xee4a0.

// File offset 0xc82b0, VA 0x109c82b0: it sets the word at offset 0x174 to zero and the float at
// offset 0x178 to 1.0. The class and method names are invented; the offset and the bytes are the
// binary's.

class UnkType_109c82b0
{
public:
    void UnkResetPair();

private:
    unsigned char unk_00[0x174];    // not read by this function
    int unk_174;
    float unk_178;
};

// UnkType_109c82b0::UnkResetPair
void UnkType_109c82b0::UnkResetPair()
{
    unk_174 = 0;
    unk_178 = 1.0f;
}

// File offset 0xc82d0, VA 0x109c82d0: it sets the float at offset 0x174 to 1.0 and the word at
// offset 0x178 to zero. The class and method names are invented; the offset and the bytes are the
// binary's.

class UnkType_109c82d0
{
public:
    void UnkResetPair();

private:
    unsigned char unk_00[0x174];    // not read by this function
    float unk_174;
    int unk_178;
};

// UnkType_109c82d0::UnkResetPair
void UnkType_109c82d0::UnkResetPair()
{
    unk_174 = 1.0f;
    unk_178 = 0;
}

// File offset 0xc8480, VA 0x109c8480: it returns the byte at offset 0x2d of its pointer argument,
// or 0 for a null pointer. The class and method names are invented; the offset and the bytes are
// the binary's.

struct UnkType_109c8480_Other
{
    unsigned char unk_00[0x2d];     // not read by this function
    unsigned char unk_2d;
};

class UnkType_109c8480
{
public:
    unsigned char UnkGetFlag(const UnkType_109c8480_Other *Other) const;
};

// UnkType_109c8480::UnkGetFlag
unsigned char UnkType_109c8480::UnkGetFlag(const UnkType_109c8480_Other *Other) const
{
    if ( Other != 0 )
    {
        return Other->unk_2d;
    }
    return 0;
}

// Method at VA 0x109c9710: compares Value with the twelve values at 0x2c0-0x2ec of the object
// virtual slot 34 (vtable offset 0x88) returns, and returns 1, 0.5, 0.2 or 0.1 by the group it
// matches, or 0. The class, member, method and parameter names are invented; the offsets, the slot
// and the constants are the binary's.

class UnkType_109c9710_Owner
{
public:
    char unk_0[0x2c0];
    int unk_2c0;
    int unk_2c4;
    int unk_2c8;
    int unk_2cc;
    int unk_2d0;
    int unk_2d4;
    int unk_2d8;
    int unk_2dc;
    int unk_2e0;
    int unk_2e4;
    int unk_2e8;
    int unk_2ec;
};

class UnkType_109c9710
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
    virtual UnkType_109c9710_Owner* VirtualSlot34();

    float Unk_109c9710(int Value);
};

// UnkType_109c9710::Unk_109c9710
float UnkType_109c9710::Unk_109c9710(int Value)
{
    UnkType_109c9710_Owner* Owner = VirtualSlot34();

    if ( Value == Owner->unk_2c0 || Value == Owner->unk_2c4 || Value == Owner->unk_2c8
        || Value == Owner->unk_2cc || Value == Owner->unk_2d8 || Value == Owner->unk_2dc )
    {
        return 1.0f;
    }
    if ( Value == Owner->unk_2d0 || Value == Owner->unk_2d4 )
    {
        return 0.5f;
    }
    if ( Value == Owner->unk_2e0 || Value == Owner->unk_2e4 )
    {
        return 0.2f;
    }
    if ( Value == Owner->unk_2e8 || Value == Owner->unk_2ec )
    {
        return 0.1f;
    }
    return 0.0f;
}

// File offset 0xc9a00, VA 0x109c9a00: it stores its two arguments in the words at offsets 0x344 and
// 0x348. The class and method names are invented; the offset and the bytes are the binary's.

class UnkType_109c9a00
{
public:
    void UnkSetPair(int First, int Second);

private:
    unsigned char unk_00[0x344];    // not read by this function
    int unk_344;
    int unk_348;
};

// UnkType_109c9a00::UnkSetPair
void UnkType_109c9a00::UnkSetPair(int First, int Second)
{
    unk_344 = First;
    unk_348 = Second;
}

// File offset 0xc9c30, VA 0x109c9c30: when the object at offset 0x288 exists it adds the vector its
// argument refers to to both vectors of that object at offsets 0xa8 and 0xd8. The class, method and
// member names are invented; the offset and the bytes are the binary's.

struct UnkType_109c9c30_Vector
{
    float X;
    float Y;
    float Z;

    UnkType_109c9c30_Vector& operator+=(const UnkType_109c9c30_Vector& Other)
    {
        X += Other.X;
        Y += Other.Y;
        Z += Other.Z;
        return *this;
    }
};

class UnkType_109c9c30_Owner
{
public:
    unsigned char unk_0[0xa8];
    UnkType_109c9c30_Vector unk_a8;
    unsigned char unk_b4[0xd8 - 0xb4];
    UnkType_109c9c30_Vector unk_d8;
};

class UnkType_109c9c30
{
public:
    unsigned char unk_0[0x288];
    UnkType_109c9c30_Owner* unk_288;

    void Unk_109c9c30(const UnkType_109c9c30_Vector& Delta);
};

// UnkType_109c9c30::Unk_109c9c30
void UnkType_109c9c30::Unk_109c9c30(const UnkType_109c9c30_Vector& Delta)
{
    if ( unk_288 )
    {
        unk_288->unk_a8 += Delta;
        unk_288->unk_d8 += Delta;
    }
}

// File offset 0xca3e0, VA 0x109ca3e0: it copies the twelve words at offset 0x1a0 of this object to
// the block at offset 0x128. The class and method names are invented; the offset and the bytes are
// the binary's.

struct UnkType_109ca3e0_Block
{
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0c;
    int unk_10;
    int unk_14;
    int unk_18;
    int unk_1c;
    int unk_20;
    int unk_24;
    int unk_28;
    int unk_2c;
};

class UnkType_109ca3e0
{
public:
    void UnkCopyInner();

private:
    unsigned char unk_00[0x128];    // not read by this function
    UnkType_109ca3e0_Block unk_128;
    unsigned char unk_158[0x48];    // not read by this function
    UnkType_109ca3e0_Block unk_1a0;
};

// UnkType_109ca3e0::UnkCopyInner
void UnkType_109ca3e0::UnkCopyInner()
{
    unk_128 = unk_1a0;
}

// File offset 0xca640, VA 0x109ca640: it copies the three-word blocks that its second, third and
// fourth arguments point to into the blocks at offsets 0x18, 0x24 and 0x30 of this object. Its
// first argument is not used. The class and method names are invented; the offset and the bytes are
// the binary's.

struct UnkType_109ca640_Triple
{
    int unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_109ca640
{
public:
    void UnkSetThree(int Unused, const UnkType_109ca640_Triple *First,
                     const UnkType_109ca640_Triple *Second, const UnkType_109ca640_Triple *Third);

private:
    unsigned char unk_00[0x18];     // not read by this function
    UnkType_109ca640_Triple unk_18;
    UnkType_109ca640_Triple unk_24;
    UnkType_109ca640_Triple unk_30;
};

// UnkType_109ca640::UnkSetThree
void UnkType_109ca640::UnkSetThree(int Unused, const UnkType_109ca640_Triple *First,
                                    const UnkType_109ca640_Triple *Second,
                                    const UnkType_109ca640_Triple *Third)
{
    unk_18 = *First;
    unk_24 = *Second;
    unk_30 = *Third;
}

// Method at VA 0x109ca6e0: when the float at 0x68 is zero or Force is set, copies the float at 0x5c
// to 0x60, stores First at 0x64 and Second at 0x68, and clears the float at 0x6c. The class,
// member, method and parameter names are invented; the offsets are the binary's.

class UnkType_109ca6e0
{
public:
    void Unk_109ca6e0(float First, float Second, bool Force);

private:
    char unk_0[0x5c];
    float unk_5c;
    float unk_60;
    float unk_64;
    float unk_68;
    float unk_6c;
};

// UnkType_109ca6e0::Unk_109ca6e0
void UnkType_109ca6e0::Unk_109ca6e0(float First, float Second, bool Force)
{
    if ( unk_68 == 0.0f || Force )
    {
        unk_60 = unk_5c;
        unk_64 = First;
        unk_68 = Second;
        unk_6c = 0.0f;
    }
}

// File offset 0xccf40, VA 0x109ccf40: it returns 1 when the word at offset 0xa8 is nonzero and the
// word at offset 0xa4 is zero, and 0 otherwise. The class and method names are invented; the offset
// and the bytes are the binary's.

class UnkType_109ccf40
{
public:
    int UnkFlagPair() const;

private:
    unsigned char unk_00[0xa4];     // not read by this function
    int unk_a4;
    int unk_a8;
};

// UnkType_109ccf40::UnkFlagPair
int UnkType_109ccf40::UnkFlagPair() const
{
    if ( unk_a8 != 0 && unk_a4 == 0 )
    {
        return 1;
    }
    return 0;
}

// Method at VA 0x109ee440 taking a byte and a 12-byte vector: unless the object at 0x58 has the
// byte 11 at 0x4c and the object reached through its 0x78 and 0x5d0 pointers has bit 4 of the flags
// at 0x2dc set, builds a 16-byte record of the byte and the vector and passes it to the method at
// VA 0x109e9e20 of the member at 0x244. The class, member and method names are invented; the
// offsets and the addresses are the binary's.

struct UnkType_109ee440_Vector
{
    float unk_00;
    float unk_04;
    float unk_08;
};

struct UnkType_109ee440_Record
{
    unsigned char unk_00;
    UnkType_109ee440_Vector unk_04;
};

class UnkType_109ee440_Queue
{
public:
    void Unk_109e9e20(const UnkType_109ee440_Record& Record);
};

class UnkType_109ee440_Controller
{
public:
    unsigned char unk_00[0x2dc];
    unsigned int unk_2dc;
};

class UnkType_109ee440_Pawn
{
public:
    unsigned char unk_00[0x5d0];
    UnkType_109ee440_Controller* unk_5d0;
};

class UnkType_109ee440_Owner
{
public:
    unsigned char unk_00[0x4c];
    unsigned char unk_4c;
    unsigned char unk_4d[0x78 - 0x4d];
    UnkType_109ee440_Pawn* unk_78;
};

class UnkType_109ee440
{
public:
    void Unk_109ee440(unsigned char Kind, const UnkType_109ee440_Vector& Value);

private:
    unsigned char unk_00[0x58];
    UnkType_109ee440_Owner* unk_58;
    unsigned char unk_5c[0x244 - 0x5c];
    UnkType_109ee440_Queue unk_244;
};

// UnkType_109ee440::Unk_109ee440
void UnkType_109ee440::Unk_109ee440(unsigned char Kind, const UnkType_109ee440_Vector& Value)
{
    if ( unk_58 && unk_58->unk_4c == 11 && unk_58->unk_78 && unk_58->unk_78->unk_5d0
         && (unk_58->unk_78->unk_5d0->unk_2dc & 4) )
    {
        return;
    }
    UnkType_109ee440_Record Record;
    Record.unk_00 = Kind;
    Record.unk_04 = Value;
    unk_244.Unk_109e9e20(Record);
}

// Method at VA 0x109ee4a0 taking a byte and a 12-byte vector: unless the object at 0x58 has the
// byte 11 at 0x4c and the object reached through its 0x78 and 0x5d0 pointers has bit 4 of the flags
// at 0x2dc set, builds a 16-byte record of the byte and the vector and passes it to the method at
// VA 0x109e9c20 of the member at 0x238. The class, member and method names are invented; the
// offsets and the addresses are the binary's.

struct UnkType_109ee4a0_Vector
{
    float unk_00;
    float unk_04;
    float unk_08;
};

struct UnkType_109ee4a0_Record
{
    unsigned char unk_00;
    UnkType_109ee4a0_Vector unk_04;
};

class UnkType_109ee4a0_Queue
{
public:
    void Unk_109e9c20(const UnkType_109ee4a0_Record& Record);
};

class UnkType_109ee4a0_Controller
{
public:
    unsigned char unk_00[0x2dc];
    unsigned int unk_2dc;
};

class UnkType_109ee4a0_Pawn
{
public:
    unsigned char unk_00[0x5d0];
    UnkType_109ee4a0_Controller* unk_5d0;
};

class UnkType_109ee4a0_Owner
{
public:
    unsigned char unk_00[0x4c];
    unsigned char unk_4c;
    unsigned char unk_4d[0x78 - 0x4d];
    UnkType_109ee4a0_Pawn* unk_78;
};

class UnkType_109ee4a0
{
public:
    void Unk_109ee4a0(unsigned char Kind, const UnkType_109ee4a0_Vector& Value);

private:
    unsigned char unk_00[0x58];
    UnkType_109ee4a0_Owner* unk_58;
    unsigned char unk_5c[0x238 - 0x5c];
    UnkType_109ee4a0_Queue unk_238;
};

// UnkType_109ee4a0::Unk_109ee4a0
void UnkType_109ee4a0::Unk_109ee4a0(unsigned char Kind, const UnkType_109ee4a0_Vector& Value)
{
    if ( unk_58 && unk_58->unk_4c == 11 && unk_58->unk_78 && unk_58->unk_78->unk_5d0
         && (unk_58->unk_78->unk_5d0->unk_2dc & 4) )
    {
        return;
    }
    UnkType_109ee4a0_Record Record;
    Record.unk_00 = Kind;
    Record.unk_04 = Value;
    unk_238.Unk_109e9c20(Record);
}
