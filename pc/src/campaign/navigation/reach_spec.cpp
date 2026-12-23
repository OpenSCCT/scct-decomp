// reach_spec.cpp -- functions at file offsets 0x1034e0 to 0x1eda90.

// Returns 1 when the dword at offset 0x34 of this is not above the first argument, the dword at
// offset 0x38 is not above the second, the dword at offset 0x3c has only the bits of the third
// argument set, and the dword at offset 0x40 is not above the fourth argument, otherwise 0. File
// offset 0x1034e0, VA 0x10a034e0. The class and method names are invented; the offsets are the
// binary's. The meanings of the fields are guesses.

class UnkType_10a034e0
{
public:
    int UnkMethod_10a034e0(int a, int b, int mask, int d);

private:
    unsigned char unk_00[0x34];     // not read by this function
    int unk_34;
    int unk_38;
    unsigned int unk_3c;
    int unk_40;
};

// UnkType_10a034e0::UnkMethod_10a034e0
int UnkType_10a034e0::UnkMethod_10a034e0(int a, int b, int mask, int d)
{
    if (unk_34 >= a && unk_38 >= b && (unk_3c & mask) == unk_3c && unk_40 <= d)
        return 1;
    return 0;
}

// Returns 1 when this is compatible with the argument: the dwords at offsets 0x34 and 0x38 are not
// below the argument's, the bits of the dword at 0x3c are all set in the argument's dword there,
// and the dword at 0x40 is not above the larger of the argument's dword there and 0x4b0; otherwise
// 0. File offset 0x1eda90, VA 0x10aeda90. The class and method names are invented; the offsets are
// the binary's. The meanings of the fields are guesses.

class UnkType_10aeda90
{
public:
    int UnkMethod_10aeda90(UnkType_10aeda90 *other);

private:
    unsigned char unk_00[0x34];     // not read by this function
    int unk_34;
    int unk_38;
    int unk_3c;
    int unk_40;
};

// UnkType_10aeda90::UnkMethod_10aeda90
int UnkType_10aeda90::UnkMethod_10aeda90(UnkType_10aeda90 *other)
{
    if (unk_34 >= other->unk_34 && unk_38 >= other->unk_38 && (unk_3c | other->unk_3c) == other->unk_3c)
    {
        int limit = other->unk_40;
        if (limit <= 0x4b0)
            limit = 0x4b0;
        if (unk_40 <= limit)
            return 1;
    }
    return 0;
}
