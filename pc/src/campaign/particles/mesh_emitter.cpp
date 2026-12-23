// mesh_emitter.cpp -- virtual function 37 of UMeshEmitter.

// Copies the 20-byte block at offset 0x14c of the argument to offset 0x160 of the argument, when
// the argument is not null, the byte at offset 0x114 or 0xfc of this has bit 0 set, and the byte at
// offset 0x364 of this has bit 3 set. File offset 0x123bd0, VA 0x10a23bd0. The class and method
// names are invented; the offsets are the binary's. The meanings of the fields are guesses.

class UnkType_10a23bd0Block
{
public:
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0c;
    int unk_10;
};

class UnkType_10a23bd0
{
public:
    void UnkMethod_10a23bd0(UnkType_10a23bd0 *other);

private:
    unsigned char unk_00[0xfc];     // not read by this function
    unsigned char unk_fc;
    unsigned char unk_fd[0x17];     // not read by this function
    unsigned char unk_114;
    unsigned char unk_115[0x37];    // not read by this function
    UnkType_10a23bd0Block unk_14c;
    UnkType_10a23bd0Block unk_160;
    unsigned char unk_174[0x1f0];   // not read by this function
    unsigned char unk_364;
};

// UnkType_10a23bd0::UnkMethod_10a23bd0
void UnkType_10a23bd0::UnkMethod_10a23bd0(UnkType_10a23bd0 *other)
{
    if (other == 0)
        return;
    if ((unk_114 & 1) == 0 && (unk_fc & 1) == 0)
        return;
    if ((unk_364 & 8) == 0)
        return;
    other->unk_160 = other->unk_14c;
}

// Returns 1 when the pointer at offset 0x360 of this is set and the byte at offset 0x1e0 of the
// object it points to is nonzero, otherwise 0. File offset 0x123c30, VA 0x10a23c30. The class and
// method names are invented; the offsets are the binary's, and the pointee type is a guess.

class UnkTarget_10a23c30;

class UnkType_10a23c30
{
public:
    int TestUnk360Unk1E0();

private:
    unsigned char unk_00[0x360];    // not read by this function
    UnkTarget_10a23c30 *unk_360;    // guess: pointer to another object
};

class UnkTarget_10a23c30
{
public:
    unsigned char unk_00[0x1e0];    // not read by this function
    unsigned char unk_1e0;
};

// UnkType_10a23c30::TestUnk360Unk1E0
int UnkType_10a23c30::TestUnk360Unk1E0()
{
    if ( unk_360 && unk_360->unk_1e0 )
    {
        return 1;
    }
    return 0;
}

// Returns 1 when the pointer at offset 0x360 of this is set and the byte at offset 0x1e1 of the
// object it points to is nonzero, otherwise 0. File offset 0x123c50, VA 0x10a23c50. The class and
// method names are invented; the offsets are the binary's, and the pointee type is a guess.

class UnkTarget_10a23c50;

class UnkType_10a23c50
{
public:
    int TestUnk360Unk1E1();

private:
    unsigned char unk_00[0x360];    // not read by this function
    UnkTarget_10a23c50 *unk_360;    // guess: pointer to another object
};

class UnkTarget_10a23c50
{
public:
    unsigned char unk_00[0x1e1];    // not read by this function
    unsigned char unk_1e1;
};

// UnkType_10a23c50::TestUnk360Unk1E1
int UnkType_10a23c50::TestUnk360Unk1E1()
{
    if ( unk_360 && unk_360->unk_1e1 )
    {
        return 1;
    }
    return 0;
}

// Returns 1 when the pointer at offset 0x360 of this is set and the byte at offset 0x1e2 of the
// object it points to is nonzero, otherwise 0. File offset 0x123c70, VA 0x10a23c70. The class and
// method names are invented; the offsets are the binary's, and the pointee type is a guess.

class UnkTarget_10a23c70;

class UnkType_10a23c70
{
public:
    int TestUnk360Unk1E2();

private:
    unsigned char unk_00[0x360];    // not read by this function
    UnkTarget_10a23c70 *unk_360;    // guess: pointer to another object
};

class UnkTarget_10a23c70
{
public:
    unsigned char unk_00[0x1e2];    // not read by this function
    unsigned char unk_1e2;
};

// UnkType_10a23c70::TestUnk360Unk1E2
int UnkType_10a23c70::TestUnk360Unk1E2()
{
    if ( unk_360 && unk_360->unk_1e2 )
    {
        return 1;
    }
    return 0;
}
