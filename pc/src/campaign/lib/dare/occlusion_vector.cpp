// occlusion_vector.cpp -- functions at file offsets 0x46bfc0 to 0x47c3f0.

// File offset 0x46bfc0, VA 0x10d6bfc0: it returns 1 when the floats at 0x0, 0x4 and 0x8 equal its
// three arguments. The class, method, member and parameter names are invented; the offsets and the
// bytes are the binary's.

class UnkType_10d6bfc0
{
public:
    int Unk_10d6bfc0(float First, float Second, float Third) const;

    float unk_0;
    float unk_4;
    float unk_8;
};

// UnkType_10d6bfc0::Unk_10d6bfc0
int UnkType_10d6bfc0::Unk_10d6bfc0(float First, float Second, float Third) const
{
    return unk_0 == First && unk_4 == Second && unk_8 == Third;
}

// File offset 0x46c040, VA 0x10d6c040: it returns 1 when each of the floats at 0x0, 0x4 and 0x8 is
// below Limit. The class, method, member and parameter names are invented; the offsets and the
// bytes are the binary's.

class UnkType_10d6c040
{
public:
    int Unk_10d6c040(const float& Limit) const;

    float unk_0;
    float unk_4;
    float unk_8;
};

// UnkType_10d6c040::Unk_10d6c040
int UnkType_10d6c040::Unk_10d6c040(const float& Limit) const
{
    return unk_0 < Limit && unk_4 < Limit && unk_8 < Limit;
}

// Thiscall at VA 0x10d6c1a0: calls the method at VA 0x10d78e10 of its argument with the dwords at
// offsets 0 and 4, and returns the argument. All names are invented.

class UnkType_10d78e10
{
public:
    void Unk_10d78e10(int First, int Second);
};

class UnkType_10d6c1a0
{
public:
    UnkType_10d78e10* Unk_10d6c1a0(UnkType_10d78e10* Object);

private:
    int unk_00;
    int unk_04;
};

// UnkType_10d6c1a0::Unk_10d6c1a0
UnkType_10d78e10* UnkType_10d6c1a0::Unk_10d6c1a0(UnkType_10d78e10* Object)
{
    Object->Unk_10d78e10(unk_00, unk_04);
    return Object;
}

// File offset 0x46c220, VA 0x10d6c220: it returns 1 when the floats at 0x4 and 0x8 equal those of
// Other and the words at 0xc are equal or either is 0. The class, method and member names are
// invented; the offsets and the bytes are the binary's.

class UnkType_10d6c220
{
public:
    int Unk_10d6c220(const UnkType_10d6c220& Other) const;

    int unk_0;
    float unk_4;
    float unk_8;
    int unk_c;
};

// UnkType_10d6c220::Unk_10d6c220
int UnkType_10d6c220::Unk_10d6c220(const UnkType_10d6c220& Other) const
{
    return unk_4 == Other.unk_4 && unk_8 == Other.unk_8
        && ( unk_c == Other.unk_c || unk_c == 0 || Other.unk_c == 0 );
}

// File offset 0x478e70, VA 0x10d78e70: it returns 1 when the floats at 0x0 and 0x4 equal its two
// arguments. The class, method, member and parameter names are invented; the offsets and the bytes
// are the binary's.

class UnkType_10d78e70
{
public:
    int Unk_10d78e70(float First, float Second) const;

    float unk_0;
    float unk_4;
};

// UnkType_10d78e70::Unk_10d78e70
int UnkType_10d78e70::Unk_10d78e70(float First, float Second) const
{
    return unk_0 == First && unk_4 == Second;
}

// File offset 0x4798b0, VA 0x10d798b0: it returns the cross product of the three floats at 0x0 with
// Other's. The class, method and member names are invented; the offsets and the bytes are the
// binary's.

struct UnkType_10d798b0_Vector
{
    UnkType_10d798b0_Vector(float X, float Y, float Z)
    {
        unk_0 = X;
        unk_4 = Y;
        unk_8 = Z;
    }

    float unk_0;
    float unk_4;
    float unk_8;
};

class UnkType_10d798b0
{
public:
    UnkType_10d798b0_Vector Unk_10d798b0(const UnkType_10d798b0& Other) const;

    float unk_0;
    float unk_4;
    float unk_8;
};

// UnkType_10d798b0::Unk_10d798b0
UnkType_10d798b0_Vector UnkType_10d798b0::Unk_10d798b0(const UnkType_10d798b0& Other) const
{
    UnkType_10d798b0_Vector Result(unk_4 * Other.unk_8 - Other.unk_4 * unk_8,
                     Other.unk_0 * unk_8 - unk_0 * Other.unk_8,
                     Other.unk_4 * unk_0 - unk_4 * Other.unk_0);

    return Result;
}

// File offset 0x47c3f0, VA 0x10d7c3f0: it returns 1 when the floats at 0x4 and 0x8 equal the
// argument's. The class, method and member names are invented; the offsets and the bytes are the
// binary's.

class UnkType_10d7c3f0
{
public:
    int Unk_10d7c3f0(const UnkType_10d7c3f0& Other) const;

    int unk_0;
    float unk_4;
    float unk_8;
};

// UnkType_10d7c3f0::Unk_10d7c3f0
int UnkType_10d7c3f0::Unk_10d7c3f0(const UnkType_10d7c3f0& Other) const
{
    return unk_4 == Other.unk_4 && unk_8 == Other.unk_8;
}
