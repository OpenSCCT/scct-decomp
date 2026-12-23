// hk_matrix.cpp -- functions at file offsets 0x56edb0 to 0x579360.

// File offset 0x56edb0, VA 0x10e6edb0: it subtracts the fourth row of the 4x4 matrix M from V and
// sets the object's three floats to the dot products of the difference with the first three rows
// (the inverse of a rigid transform). The class, structure, method and member names are invented;
// the offset and the bytes are the binary's.

struct UnkType_10e6edb0_Matrix
{
    float M[4][4];
};

struct UnkType_10e6edb0_Vector
{
    float X;
    float Y;
    float Z;
};

class UnkType_10e6edb0
{
public:
    float X;
    float Y;
    float Z;

    void Unk_10e6edb0(const UnkType_10e6edb0_Matrix& M, const UnkType_10e6edb0_Vector& V);
};

// UnkType_10e6edb0::Unk_10e6edb0
void UnkType_10e6edb0::Unk_10e6edb0(const UnkType_10e6edb0_Matrix& M,
                                    const UnkType_10e6edb0_Vector& V)
{
    float DX = V.X - M.M[3][0];
    float DY = V.Y - M.M[3][1];
    float DZ = V.Z - M.M[3][2];

    X = DX * M.M[0][0] + DY * M.M[0][1] + DZ * M.M[0][2];
    Y = DX * M.M[1][0] + DY * M.M[1][1] + DZ * M.M[1][2];
    Z = DX * M.M[2][0] + DY * M.M[2][1] + DZ * M.M[2][2];
}

// File offset 0x56efa0, VA 0x10e6efa0: it sets the object's three rows of four floats to the
// transpose of the 3x3 part of Other and zeroes the fourth column. The class, method and member
// names are invented; the offset and the bytes are the binary's.

class UnkType_10e6efa0
{
public:
    float M[3][4];

    void Unk_10e6efa0(const UnkType_10e6efa0& Other);
};

// UnkType_10e6efa0::Unk_10e6efa0
void UnkType_10e6efa0::Unk_10e6efa0(const UnkType_10e6efa0& Other)
{
    M[0][0] = Other.M[0][0];
    M[1][1] = Other.M[1][1];
    M[2][2] = Other.M[2][2];
    M[0][3] = 0.0f;
    M[1][3] = 0.0f;
    M[2][3] = 0.0f;
    M[0][1] = Other.M[1][0];
    M[1][0] = Other.M[0][1];
    M[0][2] = Other.M[2][0];
    M[2][0] = Other.M[0][2];
    M[1][2] = Other.M[2][1];
    M[2][1] = Other.M[1][2];
}

// File offset 0x56f350, VA 0x10e6f350: it subtracts Other's four three-float vectors from the
// object's, component by component. The class, structure, method and member names are invented; the
// offset and the bytes are the binary's.

struct UnkType_10e6f350_Vector
{
    float X;
    float Y;
    float Z;

    void operator-=(const UnkType_10e6f350_Vector& V)
    {
        X -= V.X;
        Y -= V.Y;
        Z -= V.Z;
    }
};

class UnkType_10e6f350
{
public:
    UnkType_10e6f350_Vector unk_0;
    UnkType_10e6f350_Vector unk_c;
    UnkType_10e6f350_Vector unk_18;
    UnkType_10e6f350_Vector unk_24;

    void Unk_10e6f350(const UnkType_10e6f350& Other);
};

// UnkType_10e6f350::Unk_10e6f350
void UnkType_10e6f350::Unk_10e6f350(const UnkType_10e6f350& Other)
{
    unk_0 -= Other.unk_0;
    unk_c -= Other.unk_c;
    unk_18 -= Other.unk_18;
    unk_24 -= Other.unk_24;
}

// File offset 0x56f3c0, VA 0x10e6f3c0: it multiplies the object's four three-float vectors by
// Scale. The class, structure, method and member names are invented; the offset and the bytes are
// the binary's.

struct UnkType_10e6f3c0_Vector
{
    float X;
    float Y;
    float Z;

    void operator*=(float Scale)
    {
        X *= Scale;
        Y *= Scale;
        Z *= Scale;
    }
};

class UnkType_10e6f3c0
{
public:
    UnkType_10e6f3c0_Vector unk_0;
    UnkType_10e6f3c0_Vector unk_c;
    UnkType_10e6f3c0_Vector unk_18;
    UnkType_10e6f3c0_Vector unk_24;

    void Unk_10e6f3c0(float Scale);
};

// UnkType_10e6f3c0::Unk_10e6f3c0
void UnkType_10e6f3c0::Unk_10e6f3c0(float Scale)
{
    unk_0 *= Scale;
    unk_c *= Scale;
    unk_18 *= Scale;
    unk_24 *= Scale;
}

// File offset 0x579360, VA 0x10e79360: the constructor zeroes three rows of four floats, sets their
// diagonal elements to 1 and then zeroes a fourth row of the derived class. The class, structure
// and member names are invented; the offset and the bytes are the binary's.

struct UnkType_10e79360_Row
{
    float X;
    float Y;
    float Z;
    float W;

    UnkType_10e79360_Row()
    {
        X = Y = Z = W = 0.0f;
    }

    float& Component(int Index)
    {
        return ( &X )[Index];
    }
};

class UnkType_10e79360_Base
{
public:
    UnkType_10e79360_Row unk_0;
    UnkType_10e79360_Row unk_10;
    UnkType_10e79360_Row unk_20;

    UnkType_10e79360_Base()
    {
        unk_0.Component(0) = 1.0f;
        unk_10.Component(1) = 1.0f;
        unk_20.Component(2) = 1.0f;
    }
};

class UnkType_10e79360 : public UnkType_10e79360_Base
{
public:
    UnkType_10e79360_Row unk_30;

    UnkType_10e79360();
};

// UnkType_10e79360::UnkType_10e79360
UnkType_10e79360::UnkType_10e79360()
{
}
