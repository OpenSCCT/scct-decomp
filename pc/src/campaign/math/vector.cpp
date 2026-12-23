// vector.cpp -- functions at file offsets 0x28df0 to 0x2bc0d0.

// Method at VA 0x10928df0: returns the square root, from the free function at VA 0x10ccabc0, of the
// sum of the squares of the floats at 0x00, 0x04 and 0x08. The class, member and function names are
// invented; the offsets and the address are the binary's.

double Unk_10ccabc0(double Value);

class UnkType_10928df0
{
public:
    float Unk_10928df0();

private:
    float X;
    float Y;
    float Z;
};

// UnkType_10928df0::Unk_10928df0
float UnkType_10928df0::Unk_10928df0()
{
    return Unk_10ccabc0(X * X + Y * Y + Z * Z);
}

// File offset 0x2d020, VA 0x1092d020: it returns 1 when the three floats of this object equal the
// three floats of another, and 0 otherwise. The class, method and parameter names are invented; the
// offset and the bytes are the binary's.

class UnkType_1092d020
{
public:
    int UnkEqualVector(const UnkType_1092d020 *Other) const;

private:
    float unk_00;
    float unk_04;
    float unk_08;
};

// UnkType_1092d020::UnkEqualVector
int UnkType_1092d020::UnkEqualVector(const UnkType_1092d020 *Other) const
{
    if ( unk_00 == Other->unk_00 && unk_04 == Other->unk_04 && unk_08 == Other->unk_08 )
    {
        return 1;
    }
    return 0;
}

// File offset 0x2d060, VA 0x1092d060: it returns 0 when the three floats of this object equal the
// three floats of another, and 1 otherwise. The class, method and parameter names are invented; the
// offset and the bytes are the binary's.

class UnkType_1092d060
{
public:
    int UnkNotEqualVector(const UnkType_1092d060 *Other) const;

private:
    float unk_00;
    float unk_04;
    float unk_08;
};

// UnkType_1092d060::UnkNotEqualVector
int UnkType_1092d060::UnkNotEqualVector(const UnkType_1092d060 *Other) const
{
    if ( unk_00 == Other->unk_00 && unk_04 == Other->unk_04 && unk_08 == Other->unk_08 )
    {
        return 0;
    }
    return 1;
}

// Method at VA 0x1092d200: returns the square root, from the free function at VA 0x10ccabc0, of the
// sum of the squares of the floats at 0x00 and 0x04. The class, member and function names are
// invented; the offsets and the address are the binary's.

class UnkType_1092d200
{
public:
    float Unk_1092d200();

private:
    float X;
    float Y;
};

// UnkType_1092d200::Unk_1092d200
float UnkType_1092d200::Unk_1092d200()
{
    return Unk_10ccabc0(X * X + Y * Y);
}

// Method at VA 0x1092d230: when the squared length of the three floats at 0x00-0x08 is at least
// 1e-8, scales them by the reciprocal of the square root the free function at VA 0x10ccabc0 returns
// and returns 1; otherwise returns 0. The class, member and function names are invented; the
// offsets, the constants and the address are the binary's.

class UnkType_1092d230
{
public:
    int Unk_1092d230();

private:
    float X;
    float Y;
    float Z;
};

// UnkType_1092d230::Unk_1092d230
int UnkType_1092d230::Unk_1092d230()
{
    float SquareSum = X * X + Y * Y + Z * Z;
    if ( SquareSum >= 1e-8 )
    {
        float Scale = 1.0 / Unk_10ccabc0(SquareSum);
        X *= Scale;
        Y *= Scale;
        Z *= Scale;
        return 1;
    }
    return 0;
}

// File offset 0x432f0, VA 0x109432f0: it copies the three floats that its fourth argument points to
// into this object, stores in the word at offset 0xc the sum of the first argument times the first
// float of that vector, and the second and third arguments times the second and third floats, and
// returns this object. The class, struct, method and parameter names are invented; the offset and
// the bytes are the binary's.

struct UnkType_109432f0_Vec3
{
    float unk_00;
    float unk_04;
    float unk_08;
};

class UnkType_109432f0
{
public:
    UnkType_109432f0 *UnkSetPlane(float First, float Second, float Third,
                                  const UnkType_109432f0_Vec3 *Vec);

private:
    UnkType_109432f0_Vec3 unk_00;   // copied from the argument
    float unk_0c;                   // dot product of the arguments with the copied vector
};

// UnkType_109432f0::UnkSetPlane
UnkType_109432f0 *UnkType_109432f0::UnkSetPlane(float First, float Second, float Third,
                                                const UnkType_109432f0_Vec3 *Vec)
{
    unk_00 = *Vec;
    unk_0c = ( Second * Vec->unk_04 + Third * Vec->unk_08 ) + First * Vec->unk_00;
    return this;
}

// Method at VA 0x1095a990: when the squared length of the three floats at 0x00-0x08 is at least
// 1e-8, scales them by its argument divided by the square root the free function at VA 0x10ccabc0
// returns; returns this object. The class, member and function names are invented; the offsets, the
// constant and the address are the binary's.

class UnkType_1095a990
{
public:
    UnkType_1095a990& Unk_1095a990(float Length);

private:
    float X;
    float Y;
    float Z;
};

// UnkType_1095a990::Unk_1095a990
UnkType_1095a990& UnkType_1095a990::Unk_1095a990(float Length)
{
    float SquareSum = X * X + Y * Y + Z * Z;
    if ( SquareSum >= 1e-8 )
    {
        float Scale = Length / Unk_10ccabc0(SquareSum);
        X *= Scale;
        Y *= Scale;
        Z *= Scale;
    }
    return *this;
}

// File offset 0x8aa50, VA 0x1098aa50: it stores in its third argument the three products of its
// second argument with the three floats of its first argument. It has no this pointer. The class,
// method and parameter names are invented; the offset and the bytes are the binary's.

class UnkType_1098aa50
{
public:
    static void UnkScale(const float *Vec, float Scale, float *Out);
};

// UnkType_1098aa50::UnkScale
void UnkType_1098aa50::UnkScale(const float *Vec, float Scale, float *Out)
{
    Out[0] = Scale * Vec[0];
    Out[1] = Scale * Vec[1];
    Out[2] = Scale * Vec[2];
}

// File offset 0xaf860, VA 0x109af860: it returns by value the member-wise sum of the three integers
// of its object and those of its argument. The class, method and member names are invented; the
// offset and the bytes are the binary's.

class UnkType_109af860_IntTriple
{
public:
    int unk_0;
    int unk_4;
    int unk_8;

    UnkType_109af860_IntTriple(int First, int Second, int Third)
        : unk_0(First), unk_4(Second), unk_8(Third)
    {
    }

    UnkType_109af860_IntTriple Unk_109af860(const UnkType_109af860_IntTriple& Other) const;
};

// UnkType_109af860_IntTriple::Unk_109af860
UnkType_109af860_IntTriple UnkType_109af860_IntTriple::Unk_109af860(
    const UnkType_109af860_IntTriple& Other) const
{
    return UnkType_109af860_IntTriple(unk_0 + Other.unk_0, unk_4 + Other.unk_4,
        unk_8 + Other.unk_8);
}

// Method at VA 0x109b5e90 returning a 12-byte vector: divides 1.0 by the result of the function at
// VA 0x10ccabc0 called with the sum of the squares of the three floats at 0x00, and returns the
// three floats scaled by that. guess: a vector normalisation. The class, structure and method names
// are invented; the offsets and the address are the binary's.

class UnkType_109b5e90
{
public:
    UnkType_109b5e90(float InX, float InY, float InZ) : unk_00(InX), unk_04(InY), unk_08(InZ)
    {
    }

    UnkType_109b5e90 Unk_109b5e90() const;

private:
    float unk_00;
    float unk_04;
    float unk_08;
};

// UnkType_109b5e90::Unk_109b5e90
UnkType_109b5e90 UnkType_109b5e90::Unk_109b5e90() const
{
    float Scale = 1.0 / Unk_10ccabc0(unk_00 * unk_00 + unk_04 * unk_04 + unk_08 * unk_08);
    return UnkType_109b5e90(unk_00 * Scale, unk_04 * Scale, unk_08 * Scale);
}

// File offset 0xc8790, VA 0x109c8790: it returns 1 when the three words of this object equal the
// three words of its argument, and 0 otherwise. The class and method names are invented; the offset
// and the bytes are the binary's.

struct UnkType_109c8790_Triple
{
    int unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_109c8790
{
public:
    int UnkEqual(const UnkType_109c8790_Triple *Other) const;

private:
    UnkType_109c8790_Triple unk_00;
};

// UnkType_109c8790::UnkEqual
int UnkType_109c8790::UnkEqual(const UnkType_109c8790_Triple *Other) const
{
    if ( unk_00.unk_00 == Other->unk_00 && unk_00.unk_04 == Other->unk_04
         && unk_00.unk_08 == Other->unk_08 )
    {
        return 1;
    }
    return 0;
}

// Returns 1 when any of the three dwords of this differs from the corresponding dword of the
// argument, otherwise 0. File offset 0x14b8b0, VA 0x10a4b8b0. The class and method names are
// invented; the offsets are the binary's, and the argument type is a guess.

class UnkVec_10a4b8b0
{
public:
    int unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_10a4b8b0
{
public:
    int UnkMethod_10a4b8b0(UnkVec_10a4b8b0 *Other);

private:
    int unk_00;
    int unk_04;
    int unk_08;
};

// UnkType_10a4b8b0::UnkMethod_10a4b8b0
int UnkType_10a4b8b0::UnkMethod_10a4b8b0(UnkVec_10a4b8b0 *Other)
{
    if ( unk_00 != Other->unk_00 || unk_04 != Other->unk_04 || unk_08 != Other->unk_08 )
    {
        return 1;
    }
    return 0;
}

// File offset 0x1bd0f0, VA 0x10abd0f0: it scales the four floats of its object by its argument and
// returns a copy of the result by value. The class, method and member names are invented; the
// offset and the bytes are the binary's.

struct UnkType_10abd0f0_Vector
{
    float X;
    float Y;
    float Z;
};

struct UnkType_10abd0f0_Plane : public UnkType_10abd0f0_Vector
{
    float W;

    UnkType_10abd0f0_Plane(const UnkType_10abd0f0_Plane& Other)
        : UnkType_10abd0f0_Vector(Other), W(Other.W)
    {
    }

    UnkType_10abd0f0_Plane Unk_10abd0f0(float Scale);
};

// UnkType_10abd0f0_Plane::Unk_10abd0f0
UnkType_10abd0f0_Plane UnkType_10abd0f0_Plane::Unk_10abd0f0(float Scale)
{
    X *= Scale;
    Y *= Scale;
    Z *= Scale;
    W *= Scale;
    return *this;
}

// File offset 0x1c43c0, VA 0x10ac43c0: it returns by value the linear interpolation A + (B - A) *
// Alpha of its two vector arguments by its float argument. It has no this pointer. The class,
// method and member names are invented; the offset and the bytes are the binary's.

class UnkType_10ac43c0_Vector
{
public:
    float X;
    float Y;
    float Z;

    UnkType_10ac43c0_Vector(float InX, float InY, float InZ)
        : X(InX), Y(InY), Z(InZ)
    {
    }

    UnkType_10ac43c0_Vector operator+(const UnkType_10ac43c0_Vector& Other) const
    {
        return UnkType_10ac43c0_Vector(X + Other.X, Y + Other.Y, Z + Other.Z);
    }

    UnkType_10ac43c0_Vector operator-(const UnkType_10ac43c0_Vector& Other) const
    {
        return UnkType_10ac43c0_Vector(X - Other.X, Y - Other.Y, Z - Other.Z);
    }

    UnkType_10ac43c0_Vector operator*(float Scale) const
    {
        return UnkType_10ac43c0_Vector(X * Scale, Y * Scale, Z * Scale);
    }

    static UnkType_10ac43c0_Vector Unk_10ac43c0(const UnkType_10ac43c0_Vector& A,
        const UnkType_10ac43c0_Vector& B, float Alpha);
};

// UnkType_10ac43c0_Vector::Unk_10ac43c0
UnkType_10ac43c0_Vector UnkType_10ac43c0_Vector::Unk_10ac43c0(const UnkType_10ac43c0_Vector& A,
    const UnkType_10ac43c0_Vector& B, float Alpha)
{
    return A + ( B - A ) * Alpha;
}

// Method at VA 0x10bbc0d0: returns the square root, from the free function at VA 0x10ccabc0, of the
// sum of the squares of the floats at 0x3b0 and 0x3b4. The class, member and function names are
// invented; the offsets and the address are the binary's.

class UnkType_10bbc0d0
{
public:
    float Unk_10bbc0d0();

private:
    char unk_0[0x3b0];
    float unk_3b0;
    float unk_3b4;
};

// UnkType_10bbc0d0::Unk_10bbc0d0
float UnkType_10bbc0d0::Unk_10bbc0d0()
{
    return Unk_10ccabc0(unk_3b0 * unk_3b0 + unk_3b4 * unk_3b4);
}
