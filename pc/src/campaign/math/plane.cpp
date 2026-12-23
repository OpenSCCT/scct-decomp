// plane.cpp -- functions at file offsets 0x6f3e0 to 0xc8620.

// File offset 0x6f3e0, VA 0x1096f3e0: it returns the dot product of its argument with the three
// floats of this object, less the float at offset 0xc. The class and method names are invented; the
// offset and the bytes are the binary's.

class UnkType_1096f3e0
{
public:
    float UnkDistance(const float *Point) const;

private:
    float unk_00;
    float unk_04;
    float unk_08;
    float unk_0c;
};

// UnkType_1096f3e0::UnkDistance
float UnkType_1096f3e0::UnkDistance(const float *Point) const
{
    return ( Point[2] * unk_08 + Point[1] * unk_04 ) + Point[0] * unk_00 - unk_0c;
}

// File offset 0x6f490, VA 0x1096f490: it returns the dot product of the difference of its first two
// vector arguments with its third. It has no this pointer. The class, method and member names are
// invented; the offset and the bytes are the binary's.

struct UnkType_1096f490_Vector
{
    float X;
    float Y;
    float Z;

    UnkType_1096f490_Vector(float InX, float InY, float InZ)
        : X(InX), Y(InY), Z(InZ)
    {
    }

    UnkType_1096f490_Vector operator-(const UnkType_1096f490_Vector& Other) const
    {
        return UnkType_1096f490_Vector(X - Other.X, Y - Other.Y, Z - Other.Z);
    }

    float operator|(const UnkType_1096f490_Vector& Other) const
    {
        return X * Other.X + Y * Other.Y + Z * Other.Z;
    }
};

class UnkType_1096f490
{
public:
    static float Unk_1096f490(const UnkType_1096f490_Vector& First,
        const UnkType_1096f490_Vector& Second, const UnkType_1096f490_Vector& Third);
};

// UnkType_1096f490::Unk_1096f490
float UnkType_1096f490::Unk_1096f490(const UnkType_1096f490_Vector& First,
    const UnkType_1096f490_Vector& Second, const UnkType_1096f490_Vector& Third)
{
    return ( First - Second ) | Third;
}

// File offset 0x74ca0, VA 0x10974ca0: it adds the four floats of its argument to those of its
// object and returns a copy of the result by value. The class, method and member names are
// invented; the offset and the bytes are the binary's.

struct UnkType_10974ca0_Vector
{
    float X;
    float Y;
    float Z;
};

struct UnkType_10974ca0_Plane : public UnkType_10974ca0_Vector
{
    float W;

    UnkType_10974ca0_Plane(const UnkType_10974ca0_Plane& Other)
        : UnkType_10974ca0_Vector(Other), W(Other.W)
    {
    }

    UnkType_10974ca0_Plane Unk_10974ca0(const UnkType_10974ca0_Plane& Other);
};

// UnkType_10974ca0_Plane::Unk_10974ca0
UnkType_10974ca0_Plane UnkType_10974ca0_Plane::Unk_10974ca0(const UnkType_10974ca0_Plane& Other)
{
    X += Other.X;
    Y += Other.Y;
    Z += Other.Z;
    W += Other.W;
    return *this;
}

// File offset 0xb5f50, VA 0x109b5f50: it returns by value the four floats of its object scaled by
// its argument. The class, method and member names are invented; the offset and the bytes are the
// binary's.

class UnkType_109b5f50_Plane
{
public:
    float X;
    float Y;
    float Z;
    float W;

    UnkType_109b5f50_Plane(float InX, float InY, float InZ, float InW)
        : X(InX), Y(InY), Z(InZ), W(InW)
    {
    }

    UnkType_109b5f50_Plane Unk_109b5f50(float Scale) const;
};

// UnkType_109b5f50_Plane::Unk_109b5f50
UnkType_109b5f50_Plane UnkType_109b5f50_Plane::Unk_109b5f50(float Scale) const
{
    return UnkType_109b5f50_Plane(X * Scale, Y * Scale, Z * Scale, W * Scale);
}

// File offset 0xc8620, VA 0x109c8620: it copies the three-word block that its argument points to
// into this object, sets the word at offset 0xc to zero, and returns this object. The class and
// method names are invented; the offset and the bytes are the binary's.

struct UnkType_109c8620_Triple
{
    int unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_109c8620
{
public:
    UnkType_109c8620 *UnkSetVec(const UnkType_109c8620_Triple *In);

private:
    UnkType_109c8620_Triple unk_00;
    int unk_0c;
};

// UnkType_109c8620::UnkSetVec
UnkType_109c8620 *UnkType_109c8620::UnkSetVec(const UnkType_109c8620_Triple *In)
{
    unk_00 = *In;
    unk_0c = 0;
    return this;
}
