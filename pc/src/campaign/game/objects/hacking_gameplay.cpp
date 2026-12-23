// hacking_gameplay.cpp -- functions at file offsets 0x2f3650 to 0x2f3cf0.

// Method at VA 0x10bf3650: with Total the float at 0x4b4 times the float at 0x4b0, returns whether
// Total, less the float at 0x4cc times the float at 0x4b0, less the float at 0x4d0, over Total,
// exceeds 1 less the float at 0x4bc. The class, member and method names are invented; the offsets
// are the binary's.

class UnkType_10bf3650
{
public:
    int Unk_10bf3650();

private:
    char unk_0[0x4b0];
    float unk_4b0;
    float unk_4b4;
    char unk_4b8[0x4bc - 0x4b8];
    float unk_4bc;
    char unk_4c0[0x4cc - 0x4c0];
    float unk_4cc;
    float unk_4d0;
};

// UnkType_10bf3650::Unk_10bf3650
int UnkType_10bf3650::Unk_10bf3650()
{
    float Total = unk_4b4 * unk_4b0;

    return ( Total - unk_4cc * unk_4b0 - unk_4d0 ) / Total > 1.0f - unk_4bc;
}

// File offset 0x2f3cf0, VA 0x10bf3cf0: when the object reached through offsets 0x7c and 0x38 has a
// nonzero word at offset 0xa8 and a zero word at offset 0xa4, it stores the vector (115, -50, 20)
// through its first argument. Its second argument is never read. The class, method and member names
// are invented; the offset and the bytes are the binary's.

struct UnkType_10bf3cf0_Vector
{
    float X;
    float Y;
    float Z;

    UnkType_10bf3cf0_Vector(float InX, float InY, float InZ)
        : X(InX), Y(InY), Z(InZ)
    {
    }
};

class UnkType_10bf3cf0_Inner
{
public:
    unsigned char unk_0[0xa4];
    int unk_a4;
    int unk_a8;
};

class UnkType_10bf3cf0_Outer
{
public:
    unsigned char unk_0[0x38];
    UnkType_10bf3cf0_Inner* unk_38;
};

class UnkType_10bf3cf0
{
public:
    unsigned char unk_0[0x7c];
    UnkType_10bf3cf0_Outer* unk_7c;

    void Unk_10bf3cf0(UnkType_10bf3cf0_Vector& Out, int Unused);
};

// UnkType_10bf3cf0::Unk_10bf3cf0
void UnkType_10bf3cf0::Unk_10bf3cf0(UnkType_10bf3cf0_Vector& Out, int Unused)
{
    UnkType_10bf3cf0_Inner* Inner = unk_7c->unk_38;
    if ( Inner->unk_a8 && !Inner->unk_a4 )
    {
        Out = UnkType_10bf3cf0_Vector(115.0f, -50.0f, 20.0f);
    }
}
