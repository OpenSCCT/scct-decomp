// render_mode_checks.cpp -- functions at file offsets 0x12c850 to 0x1458a0.

// Returns 1 when the kind at offset 0x428 of the object that the pointer at offset 0x30 of this
// points to is one of 0x05, 0x0c, 0x07, 0x1e or 0x26, or is 0x10 with the dword at offset 0x410
// set. Otherwise 0. File offset 0x12c850, VA 0x10a2c850. The class and method names are invented;
// the offsets are the binary's, and the pointee type is a guess.

class UnkTarget_12c850;

class UnkType_12c850
{
public:
    int UnkMethod_12c850();

private:
    unsigned char unk_00[0x30];
    UnkTarget_12c850 *unk_30;
};

class UnkTarget_12c850
{
public:
    unsigned char unk_00[0x410];
    int unk_410;
    unsigned char unk_414[0x14];
    int unk_428;
};

int UnkType_12c850::UnkMethod_12c850()
{
    int kind;

    if ( unk_30 != 0 )
    {
        kind = unk_30->unk_428;
        if ( kind == 5 || kind == 0xc || kind == 7 || kind == 0x1e || kind == 0x26
             || ( kind == 0x10 && unk_30->unk_410 != 0 ) )
        {
            return 1;
        }
    }
    return 0;
}

// Returns 1 when the pointer at offset 0x30 of this is set and the dword at offset 0x428 of the
// object it points to is 0x27, otherwise 0. File offset 0x1452e0, VA 0x10a452e0. The class and
// method names are invented; the offsets are the binary's, and the pointee type is a guess.

class UnkTarget_10a452e0;

class UnkType_10a452e0
{
public:
    int TestUnk30Unk428Is27();

private:
    unsigned char unk_00[0x30];     // not read by this function
    UnkTarget_10a452e0 *unk_30;     // guess: pointer to another object
};

class UnkTarget_10a452e0
{
public:
    unsigned char unk_00[0x428];    // not read by this function
    int unk_428;
};

// UnkType_10a452e0::TestUnk30Unk428Is27
int UnkType_10a452e0::TestUnk30Unk428Is27()
{
    if ( unk_30 && unk_30->unk_428 == 0x27 )
    {
        return 1;
    }
    return 0;
}

// Returns 1 or 0 from the kind at offset 0x428 of the object that the pointer at offset 0x30 of
// this points to, and from a dword reached through the pointers at offsets 0x7c and 0x80 of that
// object. File offset 0x1458a0, VA 0x10a458a0. The class and method names are invented; the offsets
// are the binary's, and the object types are guesses.

class UnkA_1458a0;
class UnkB_1458a0;
class UnkC_1458a0;

class UnkType_1458a0
{
public:
    int UnkMethod_1458a0();

private:
    unsigned char unk_00[0x30];
    UnkA_1458a0 *unk_30;
};

class UnkA_1458a0
{
public:
    unsigned char unk_00[0x7c];
    UnkB_1458a0 *unk_7c;
    unsigned char unk_80[0x3a8];
    int unk_428;
};

class UnkB_1458a0
{
public:
    unsigned char unk_00[0x80];
    UnkC_1458a0 *unk_80;
};

class UnkC_1458a0
{
public:
    unsigned char unk_00[0x5c];
    int unk_5c;
};

int UnkType_1458a0::UnkMethod_1458a0()
{
    UnkA_1458a0 *a;

    a = unk_30;
    if ( a == 0 )
    {
        return 0;
    }
    if ( a->unk_7c->unk_80->unk_5c == 0 || a->unk_428 == 0xd || a->unk_428 == 0xe
         || a->unk_428 == 0xf || a->unk_428 == 1 )
    {
        if ( a->unk_428 == 0x12 || a->unk_428 == 0x14 || a->unk_428 == 0x13 || a->unk_428 == 0x1a
             || a->unk_428 == 0x20 || a->unk_428 == 0x15 || a->unk_428 == 0x10 )
        {
            return 0;
        }
        return 1;
    }
    return 0;
}
