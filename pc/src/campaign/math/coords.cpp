// coords.cpp -- functions at file offsets 0x2d740 to 0x211930.

// File offset 0x2d740, VA 0x1092d740: it copies four three-word blocks, given by four pointers,
// into the four slots of this object, and returns this object. The class, struct, method and
// parameter names are invented; the offset and the bytes are the binary's.

struct UnkType_1092d740_Triple
{
    int unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_1092d740
{
public:
    UnkType_1092d740 *UnkSetVectors(const UnkType_1092d740_Triple *First,
                                    const UnkType_1092d740_Triple *Second,
                                    const UnkType_1092d740_Triple *Third,
                                    const UnkType_1092d740_Triple *Fourth);

private:
    UnkType_1092d740_Triple unk_00[4];  // four 12-byte slots, at offsets 0x00, 0x0c, 0x18 and 0x24
};

// UnkType_1092d740::UnkSetVectors
UnkType_1092d740 *UnkType_1092d740::UnkSetVectors(const UnkType_1092d740_Triple *First,
                                                  const UnkType_1092d740_Triple *Second,
                                                  const UnkType_1092d740_Triple *Third,
                                                  const UnkType_1092d740_Triple *Fourth)
{
    unk_00[0] = *First;
    unk_00[1] = *Second;
    unk_00[2] = *Third;
    unk_00[3] = *Fourth;
    return this;
}

// Method at VA 0x1092df70: passes its argument, this object and a local 12-byte value to the free
// function at VA 0x1092dca0, which fills the value, and returns it. The class and function names
// are invented; the size and the address are the binary's.

class UnkType_1092df70_Vector
{
public:
    float X;
    float Y;
    float Z;
};

class UnkType_1092df70;

void Unk_1092dca0(int Value, const UnkType_1092df70* Object, UnkType_1092df70_Vector* Result);

class UnkType_1092df70
{
public:
    UnkType_1092df70_Vector Unk_1092df70(int Value) const;
};

// UnkType_1092df70::Unk_1092df70
UnkType_1092df70_Vector UnkType_1092df70::Unk_1092df70(int Value) const
{
    UnkType_1092df70_Vector Result;
    Unk_1092dca0(Value, this, &Result);
    return Result;
}

// Method at VA 0x1092dfb0: passes its argument, this object and a local 12-byte value to the free
// function at VA 0x1092df00, which fills the value, and returns it. The class and function names
// are invented; the size and the address are the binary's.

class UnkType_1092dfb0_Vector
{
public:
    float X;
    float Y;
    float Z;
};

class UnkType_1092dfb0;

void Unk_1092df00(int Value, const UnkType_1092dfb0* Object, UnkType_1092dfb0_Vector* Result);

class UnkType_1092dfb0
{
public:
    UnkType_1092dfb0_Vector Unk_1092dfb0(int Value) const;
};

// UnkType_1092dfb0::Unk_1092dfb0
UnkType_1092dfb0_Vector UnkType_1092dfb0::Unk_1092dfb0(int Value) const
{
    UnkType_1092dfb0_Vector Result;
    Unk_1092df00(Value, this, &Result);
    return Result;
}

// File offset 0x9fbd0, VA 0x1099fbd0: a constructor: it copies its 12-byte argument to offset 0 and
// sets the three float triples that follow to (1, 0, 0), (0, 1, 0) and (0, 0, 1). The class, method
// and member names are invented; the offset and the bytes are the binary's.

struct UnkType_1099fbd0_Vector
{
    float X;
    float Y;
    float Z;

    UnkType_1099fbd0_Vector(float InX, float InY, float InZ)
        : X(InX), Y(InY), Z(InZ)
    {
    }
};

class UnkType_1099fbd0
{
public:
    UnkType_1099fbd0_Vector unk_0;
    UnkType_1099fbd0_Vector unk_c;
    UnkType_1099fbd0_Vector unk_18;
    UnkType_1099fbd0_Vector unk_24;

    UnkType_1099fbd0(const UnkType_1099fbd0_Vector& First);
};

// UnkType_1099fbd0::UnkType_1099fbd0
UnkType_1099fbd0::UnkType_1099fbd0(const UnkType_1099fbd0_Vector& First)
    : unk_0(First), unk_c(1, 0, 0), unk_18(0, 1, 0), unk_24(0, 0, 1)
{
}

// File offset 0xcab60, VA 0x109cab60: a copy constructor: it copies the four float triples of its
// argument into the new object. The class and member names are invented; the offset and the bytes
// are the binary's.

struct UnkType_109cab60_Vector
{
    float X;
    float Y;
    float Z;

    UnkType_109cab60_Vector(const UnkType_109cab60_Vector& Other)
        : X(Other.X), Y(Other.Y), Z(Other.Z)
    {
    }
};

class UnkType_109cab60
{
public:
    UnkType_109cab60_Vector unk_0;
    UnkType_109cab60_Vector unk_c;
    UnkType_109cab60_Vector unk_18;
    UnkType_109cab60_Vector unk_24;

    UnkType_109cab60(const UnkType_109cab60& Other);
};

// UnkType_109cab60::UnkType_109cab60
UnkType_109cab60::UnkType_109cab60(const UnkType_109cab60& Other)
    : unk_0(Other.unk_0), unk_c(Other.unk_c), unk_18(Other.unk_18), unk_24(Other.unk_24)
{
}

// File offset 0x211930, VA 0x10b11930: it fills its first argument, a 4x4 float matrix, from its
// second, an origin followed by three axes: the axes become the matrix's first three columns, the
// origin its last row, with 0 in the last column and 1 in its corner. Its this pointer is never
// read. The class, method and member names are invented; the offset and the bytes are the binary's.

struct UnkType_10b11930_Vector
{
    float X;
    float Y;
    float Z;
};

struct UnkType_10b11930_Coords
{
    UnkType_10b11930_Vector Origin;
    UnkType_10b11930_Vector XAxis;
    UnkType_10b11930_Vector YAxis;
    UnkType_10b11930_Vector ZAxis;
};

struct UnkType_10b11930_Matrix
{
    float M[4][4];
};

class UnkType_10b11930
{
public:
    void Unk_10b11930(UnkType_10b11930_Matrix& Out, const UnkType_10b11930_Coords& Coords);
};

// UnkType_10b11930::Unk_10b11930
void UnkType_10b11930::Unk_10b11930(UnkType_10b11930_Matrix& Out,
    const UnkType_10b11930_Coords& Coords)
{
    Out.M[0][0] = Coords.XAxis.X;
    Out.M[1][0] = Coords.XAxis.Y;
    Out.M[2][0] = Coords.XAxis.Z;
    Out.M[0][1] = Coords.YAxis.X;
    Out.M[1][1] = Coords.YAxis.Y;
    Out.M[2][1] = Coords.YAxis.Z;
    Out.M[0][2] = Coords.ZAxis.X;
    Out.M[1][2] = Coords.ZAxis.Y;
    Out.M[2][2] = Coords.ZAxis.Z;
    Out.M[3][0] = Coords.Origin.X;
    Out.M[3][1] = Coords.Origin.Y;
    Out.M[3][2] = Coords.Origin.Z;
    Out.M[0][3] = 0.0f;
    Out.M[1][3] = 0.0f;
    Out.M[2][3] = 0.0f;
    Out.M[3][3] = 1.0f;
}
