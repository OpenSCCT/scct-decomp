// scx_material_parameters.cpp -- virtual function 54 of USCX_rain_material.

// Clears bit 0x800 of the dword at offset 0x98 of the object that the pointer at offset 0x48 of
// this points to, when that pointer is set. File offset 0x113bb0, VA 0x10a13bb0. The class and
// method names are invented; the offsets are the binary's, and the pointee type is a guess.

class UnkTarget_10a13bb0;

class UnkType_10a13bb0
{
public:
    void ClearUnk48Unk98Bit800();

private:
    unsigned char unk_00[0x48];     // not read by this function
    UnkTarget_10a13bb0 *unk_48;     // guess: pointer to another object
};

class UnkTarget_10a13bb0
{
public:
    unsigned char unk_00[0x98];     // not read by this function
    unsigned int unk_98;            // guess: a flag word
};

// UnkType_10a13bb0::ClearUnk48Unk98Bit800
void UnkType_10a13bb0::ClearUnk48Unk98Bit800()
{
    if ( unk_48 )
    {
        unk_48->unk_98 &= 0xfffff7ff;
    }
}

// Stores its two arguments at offsets 0x54 and 0x58 of this. File offset 0x113e60, VA 0x10a13e60.
// The class and method names are invented; the offsets are the binary's, and the argument types are
// guesses.

class UnkType_10a13e60
{
public:
    void SetUnk54And58(int Value0, int Value1);

private:
    unsigned char unk_00[0x54];     // not read by this function
    int unk_54;
    int unk_58;
};

// UnkType_10a13e60::SetUnk54And58
void UnkType_10a13e60::SetUnk54And58(int Value0, int Value1)
{
    unk_54 = Value0;
    unk_58 = Value1;
}

// Stores its two arguments at offsets 0x88 and 0x8c of this. File offset 0x113ff0, VA 0x10a13ff0.
// The class and method names are invented; the offsets are the binary's, and the argument types are
// guesses.

class UnkType_10a13ff0
{
public:
    void SetUnk88And8C(int Value0, int Value1);

private:
    unsigned char unk_00[0x88];     // not read by this function
    int unk_88;
    int unk_8c;
};

// UnkType_10a13ff0::SetUnk88And8C
void UnkType_10a13ff0::SetUnk88And8C(int Value0, int Value1)
{
    unk_88 = Value0;
    unk_8c = Value1;
}

// File offset 0x117290, VA 0x10a17290: guess: for each of its three children at offsets 0x48, 0x4c
// and 0x50 whose flag at bit 11 of offset 0x98 is set, clears the flag and calls the child's method
// at VA 0x10a16d70. The class, member and callee names are invented; the offset and the bytes are
// the binary's.

class UnkType_10a17290_Child
{
public:
    unsigned char unk_0[0x98];
    unsigned int unk_98_0 : 11;
    unsigned int unk_98_11 : 1;

    void Unk_10a16d70();
};

class UnkType_10a17290
{
public:
    unsigned char unk_0[0x48];
    UnkType_10a17290_Child* unk_48;
    UnkType_10a17290_Child* unk_4c;
    UnkType_10a17290_Child* unk_50;

    void Unk_10a17290();
};

// UnkType_10a17290::Unk_10a17290
void UnkType_10a17290::Unk_10a17290()
{
    UnkType_10a17290_Child* Child;

    Child = unk_48;
    if ( Child && Child->unk_98_11 )
    {
        Child->unk_98_11 = 0;
        Child->Unk_10a16d70();
    }
    Child = unk_4c;
    if ( Child && Child->unk_98_11 )
    {
        Child->unk_98_11 = 0;
        Child->Unk_10a16d70();
    }
    Child = unk_50;
    if ( Child && Child->unk_98_11 )
    {
        Child->unk_98_11 = 0;
        Child->Unk_10a16d70();
    }
}
