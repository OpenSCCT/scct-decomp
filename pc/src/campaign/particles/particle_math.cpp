// particle_math.cpp -- functions at file offsets 0x11c170 to 0x11d4e0.

// Multiplies the six floats of this by the float argument, copies this to the object at the first
// argument and returns that object. File offset 0x11c170, VA 0x10a1c170. The class and method names
// are invented; the offsets are the binary's.

class UnkType_10a1c170
{
public:
    UnkType_10a1c170 *UnkMethod_10a1c170(UnkType_10a1c170 *Out, float Scale);

private:
    float unk_00;
    float unk_04;
    float unk_08;
    float unk_0c;
    float unk_10;
    float unk_14;
};

UnkType_10a1c170 *UnkType_10a1c170::UnkMethod_10a1c170(UnkType_10a1c170 *Out, float Scale)
{
    unk_00 = unk_00 * Scale;
    unk_04 = unk_04 * Scale;
    unk_08 = unk_08 * Scale;
    unk_0c = unk_0c * Scale;
    unk_10 = unk_10 * Scale;
    unk_14 = unk_14 * Scale;
    *Out = *this;
    return Out;
}

// Method at VA 0x10a1c1e0: converts an angle in radians to 65536ths of a turn and returns the entry
// of the 16384-float table at 0x8c for it (a table sine). The class, member, method and parameter
// names are invented; the offset and the constants are the binary's.

#define UNK_PI_10a1c1e0 3.1415926535897932

class UnkType_10a1c1e0
{
public:
    float Unk_10a1c1e0(float Angle);

private:
    char unk_0[0x8c];
    float unk_8c[0x4000];
};

// UnkType_10a1c1e0::Unk_10a1c1e0
float UnkType_10a1c1e0::Unk_10a1c1e0(float Angle)
{
    return unk_8c[( (int)( Angle * 65536.0f / ( 2.0 * UNK_PI_10a1c1e0 ) ) >> 2 ) & 0x3fff];
}

// File offset 0x11c250, VA 0x10a1c250: it returns by value its vector reflected about its
// argument's normal: V - N * (2 * (V . N)). The class, method and member names are invented; the
// offset and the bytes are the binary's.

class UnkType_10a1c250_Vector
{
public:
    float X;
    float Y;
    float Z;

    UnkType_10a1c250_Vector(float InX, float InY, float InZ)
        : X(InX), Y(InY), Z(InZ)
    {
    }

    UnkType_10a1c250_Vector operator-(const UnkType_10a1c250_Vector& Other) const
    {
        return UnkType_10a1c250_Vector(X - Other.X, Y - Other.Y, Z - Other.Z);
    }

    UnkType_10a1c250_Vector operator*(float Scale) const
    {
        return UnkType_10a1c250_Vector(X * Scale, Y * Scale, Z * Scale);
    }

    float operator|(const UnkType_10a1c250_Vector& Other) const
    {
        return X * Other.X + Y * Other.Y + Z * Other.Z;
    }

    UnkType_10a1c250_Vector Unk_10a1c250(const UnkType_10a1c250_Vector& Normal) const;
};

// UnkType_10a1c250_Vector::Unk_10a1c250
UnkType_10a1c250_Vector UnkType_10a1c250_Vector::Unk_10a1c250(
    const UnkType_10a1c250_Vector& Normal) const
{
    return *this - Normal * ( 2.0f * ( *this | Normal ) );
}

// Returns the squared distance between the two vectors given as its arguments. File offset
// 0x11d4e0, VA 0x10a1d4e0. The class and method names are invented; the vector type is a guess.

class UnkVec_11d4e0
{
public:
    float unk_00;
    float unk_04;
    float unk_08;
};

class UnkType_11d4e0
{
public:
    static float UnkStatic_11d4e0(UnkVec_11d4e0 *A, UnkVec_11d4e0 *B);
};

// UnkType_11d4e0::UnkStatic_11d4e0
float UnkType_11d4e0::UnkStatic_11d4e0(UnkVec_11d4e0 *A, UnkVec_11d4e0 *B)
{
    float dx;
    float dy;
    float dz;

    dx = B->unk_00 - A->unk_00;
    dy = B->unk_04 - A->unk_04;
    dz = B->unk_08 - A->unk_08;
    return dz * dz + dy * dy + dx * dx;
}
