// nav_mesh.cpp -- functions at file offsets 0x157fd0 to 0x1594d0.

// Returns the index of the first entry in the array at offset 0x120 of this, whose first dword
// equals the argument, or -1. An argument of zero gives -1 at once. File offset 0x157fd0, VA
// 0x10a57fd0. The class and method names are invented; the offsets are the binary's, and the entry
// type is a guess.

class UnkEntry_10a57fd0;

class UnkType_10a57fd0
{
public:
    int UnkMethod_10a57fd0(int Key);

private:
    unsigned char unk_00[0x120];    // not read by this function
    UnkEntry_10a57fd0 *unk_120;     // guess: array of entries
    int unk_124;                    // count of entries
};

class UnkEntry_10a57fd0
{
public:
    int unk_00;
    unsigned char unk_04[0x10];     // not read by this function
};

// UnkType_10a57fd0::UnkMethod_10a57fd0
int UnkType_10a57fd0::UnkMethod_10a57fd0(int Key)
{
    int i;
    int result;

    result = -1;
    if ( Key != 0 )
    {
        for ( i = 0; i < unk_124; i++ )
        {
            if ( unk_120[i].unk_00 == Key )
            {
                result = i;
                break;
            }
        }
    }
    return result;
}

// Copies the vector at the argument index of the array at offset 0x50 of this to the second
// argument. File offset 0x158a50, VA 0x10a58a50. The class and method names are invented; the
// offsets are the binary's, and the vector type is a guess.

class UnkVec_10a58a50
{
public:
    int unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_10a58a50
{
public:
    void UnkMethod_10a58a50(int Index, UnkVec_10a58a50 *Out);

private:
    unsigned char unk_00[0x50];     // not read by this function
    UnkVec_10a58a50 *unk_50;        // guess: array of vectors
};

// UnkType_10a58a50::UnkMethod_10a58a50
void UnkType_10a58a50::UnkMethod_10a58a50(int Index, UnkVec_10a58a50 *Out)
{
    *Out = unk_50[Index];
}

// Returns 0 when an entry of the array at offset 0x1bc of this has no sub-object, or its
// sub-object's byte at offset 0x28 has bit 0x04, and 1 otherwise. File offset 0x158a80, VA
// 0x10a58a80. The class and method names are invented; the offsets are the binary's, and the entry
// and sub-object types are guesses.

class UnkItem_10a58a80;
class UnkSub_10a58a80;

class UnkType_10a58a80
{
public:
    int UnkMethod_10a58a80();

private:
    unsigned char unk_00[0x1bc];    // not read by this function
    UnkItem_10a58a80 *unk_1bc;      // guess: array of items
    int unk_1c0;                    // count of items
};

class UnkItem_10a58a80
{
public:
    UnkSub_10a58a80 *unk_00;        // guess: pointer to a sub-object
    unsigned char unk_04[0xc];      // not read by this function
};

class UnkSub_10a58a80
{
public:
    unsigned char unk_00[0x28];     // not read by this function
    unsigned char unk_28;
};

// UnkType_10a58a80::UnkMethod_10a58a80
int UnkType_10a58a80::UnkMethod_10a58a80()
{
    int i;
    UnkSub_10a58a80 *sub;

    for ( i = 0; i < unk_1c0; i++ )
    {
        sub = unk_1bc[i].unk_00;
        if ( sub == 0 || ( sub->unk_28 & 4 ) )
        {
            return 0;
        }
    }
    return 1;
}

// Stores the second argument at offset 0x24 of the entry at the first argument's index in each of
// the two arrays at offsets 0x68 and 0x74 of this, where it differs. File offset 0x158b90, VA
// 0x10a58b90. The class and method names are invented; the offsets are the binary's, and the entry
// type is a guess.

class UnkEntry_10a58b90;

class UnkType_10a58b90
{
public:
    void UnkMethod_10a58b90(int Index, int Value);

private:
    unsigned char unk_00[0x68];     // not read by this function
    UnkEntry_10a58b90 *unk_68;      // guess: array of entries
    unsigned char unk_6c[8];        // not read by this function
    UnkEntry_10a58b90 *unk_74;      // guess: array of entries
};

class UnkEntry_10a58b90
{
public:
    unsigned char unk_00[0x24];     // not read by this function
    int unk_24;
    unsigned char unk_28[0x14];     // not read by this function
};

// UnkType_10a58b90::UnkMethod_10a58b90
void UnkType_10a58b90::UnkMethod_10a58b90(int Index, int Value)
{
    if ( unk_68[Index].unk_24 != Value )
    {
        unk_68[Index].unk_24 = Value;
    }
    if ( unk_74[Index].unk_24 != Value )
    {
        unk_74[Index].unk_24 = Value;
    }
}

// File offset 0x1594d0, VA 0x10a594d0: it returns the distance, through the square-root function at
// VA 0x10ccabc0, between the vectors at offset 0x18 of the two 0x3c-byte entries its arguments
// select in the array at offset 0x68. The class, method and member names are invented; the offset
// and the bytes are the binary's.

double Unk_10ccabc0(double Value);

struct UnkType_10a594d0_Vector
{
    float X;
    float Y;
    float Z;

    UnkType_10a594d0_Vector(float InX, float InY, float InZ)
        : X(InX), Y(InY), Z(InZ)
    {
    }

    UnkType_10a594d0_Vector operator-(const UnkType_10a594d0_Vector& Other) const
    {
        return UnkType_10a594d0_Vector(X - Other.X, Y - Other.Y, Z - Other.Z);
    }

    float SizeSquared() const
    {
        return X * X + Y * Y + Z * Z;
    }
};

struct UnkType_10a594d0_Entry
{
    unsigned char unk_0[0x18];
    UnkType_10a594d0_Vector unk_18;
    unsigned char unk_24[0x3c - 0x24];
};

class UnkType_10a594d0
{
public:
    unsigned char unk_0[0x68];
    UnkType_10a594d0_Entry* unk_68;

    float Unk_10a594d0(int First, int Second);
};

// UnkType_10a594d0::Unk_10a594d0
float UnkType_10a594d0::Unk_10a594d0(int First, int Second)
{
    return Unk_10ccabc0(( unk_68[Second].unk_18 - unk_68[First].unk_18 ).SizeSquared());
}
