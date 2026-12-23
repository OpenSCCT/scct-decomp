// box.cpp -- functions at file offsets 0x43610 to 0xb6370.

// File offset 0x43610, VA 0x10943610: it returns true when the box formed by the six floats of this
// object overlaps the box formed by the six floats of another object, taking the minimum words at
// offsets 0, 4 and 8 and the maximum words at 0xc, 0x10 and 0x14, and false otherwise. The class
// and method names are invented; the offset and the bytes are the binary's.

class UnkType_10943610
{
public:
    bool UnkOverlaps(const UnkType_10943610 *Other) const;

private:
    float unk_00;
    float unk_04;
    float unk_08;
    float unk_0c;
    float unk_10;
    float unk_14;
};

// UnkType_10943610::UnkOverlaps
bool UnkType_10943610::UnkOverlaps(const UnkType_10943610 *Other) const
{
    if ( unk_00 > Other->unk_0c || Other->unk_00 > unk_0c
      || unk_04 > Other->unk_10 || Other->unk_04 > unk_10
      || unk_08 > Other->unk_14 || Other->unk_08 > unk_14 )
    {
        return false;
    }
    return true;
}

// File offset 0x724b0, VA 0x109724b0: it copies the three words that its first argument points to
// into the words at offset 0, copies the three words that its second argument points to into the
// words at offset 0xc, sets the byte at offset 0x18 to 1, and returns this object. The class,
// struct, method and parameter names are invented; the offset and the bytes are the binary's.

struct UnkType_109724b0_Triple
{
    int unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_109724b0
{
public:
    UnkType_109724b0 *UnkSetPair(const UnkType_109724b0_Triple *First,
                                 const UnkType_109724b0_Triple *Second);

private:
    UnkType_109724b0_Triple unk_00;
    UnkType_109724b0_Triple unk_0c;
    unsigned char unk_18;           // set to 1
};

// UnkType_109724b0::UnkSetPair
UnkType_109724b0 *UnkType_109724b0::UnkSetPair(const UnkType_109724b0_Triple *First,
                                               const UnkType_109724b0_Triple *Second)
{
    unk_00 = *First;
    unk_0c = *Second;
    unk_18 = 1;
    return this;
}

// File offset 0xb6370, VA 0x109b6370: it returns 1 when the point its first argument points to lies
// inside the box (minimum then maximum corner) its second argument points to, bounds included;
// otherwise 0. It has no this pointer. The class, method and member names are invented; the offset
// and the bytes are the binary's.

struct UnkType_109b6370_Vector
{
    float X;
    float Y;
    float Z;
};

struct UnkType_109b6370_Box
{
    UnkType_109b6370_Vector Min;
    UnkType_109b6370_Vector Max;
};

class UnkType_109b6370
{
public:
    static int Unk_109b6370(const UnkType_109b6370_Vector& Point, const UnkType_109b6370_Box& Box);
};

// UnkType_109b6370::Unk_109b6370
int UnkType_109b6370::Unk_109b6370(const UnkType_109b6370_Vector& Point,
    const UnkType_109b6370_Box& Box)
{
    if ( Point.X >= Box.Min.X && Point.X <= Box.Max.X && Point.Y >= Box.Min.Y
        && Point.Y <= Box.Max.Y && Point.Z >= Box.Min.Z && Point.Z <= Box.Max.Z )
    {
        return 1;
    }
    return 0;
}
