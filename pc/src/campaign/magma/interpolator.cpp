// interpolator.cpp -- functions at file offsets 0x437fa0 to 0x4380b0.

// Method at VA 0x10d37fa0: multiplies the float at 0x188 by 0.01, by the kind at 0x130 of the entry
// on top of the byte stack depth at 0x12c saves the value at 0x180 in the entry's value at 0x18c
// (kind 0) and also loads 0x180 from 0x184 (kind 2), then pushes a copy of the top entry's kind and
// a cleared value at 0x158, and sets the byte at 0x1b4. The class, member and method names are
// invented; the offsets and the constant are the binary's.

class UnkType_10d37fa0
{
public:
    void Unk_10d37fa0();

private:
    char unk_0[0x12c];
    unsigned char unk_12c;
    char unk_12d[0x130 - 0x12d];
    int unk_130[0xa];
    int unk_158[0xa];
    int unk_180;
    int unk_184;
    float unk_188;
    int unk_18c[0xa];
    unsigned char unk_1b4;
};

// UnkType_10d37fa0::Unk_10d37fa0
void UnkType_10d37fa0::Unk_10d37fa0()
{
    unk_188 *= 0.01f;
    switch ( unk_130[unk_12c] )
    {
    case 0:
        unk_18c[unk_12c] = unk_180;
        break;
    case 2:
        unk_18c[unk_12c] = unk_180;
        unk_180 = unk_184;
        break;
    }
    unk_130[unk_12c + 1] = unk_130[unk_12c];
    unk_158[unk_12c + 1] = unk_158[unk_12c];
    unk_12c++;
    unk_158[unk_12c] = 0;
    unk_1b4 = 1;
}

// Method at VA 0x10d38040: multiplies the float at 0x188 by 100, pops the byte stack depth at 0x12c
// and, by the kind at 0x130 of the entry now on top, copies the value at 0x180 to 0x184 (kind 0) or
// also loads 0x180 from the entry's value at 0x18c (kind 2); then sets the byte at 0x1b4. The
// class, member and method names are invented; the offsets and the constants are the binary's.

class UnkType_10d38040
{
public:
    void Unk_10d38040();

private:
    char unk_0[0x12c];
    unsigned char unk_12c;
    char unk_12d[0x130 - 0x12d];
    int unk_130[0x14];
    int unk_180;
    int unk_184;
    float unk_188;
    int unk_18c[0xa];
    unsigned char unk_1b4;
};

// UnkType_10d38040::Unk_10d38040
void UnkType_10d38040::Unk_10d38040()
{
    unk_188 *= 100.0f;
    unk_12c--;
    switch ( unk_130[unk_12c] )
    {
    case 0:
        unk_184 = unk_180;
        break;
    case 2:
        unk_184 = unk_180;
        unk_180 = unk_18c[unk_12c];
        break;
    }
    unk_1b4 = 1;
}

// File offset 0x4380b0, VA 0x10d380b0: it changes the state in the slot selected by the byte at
// 0x12c (states at 0x130), keeping the old state at 0x158. Setting the current state, or 2 over 0,
// does nothing. State 1 also moves the float at 0x180 to 0x184 and subtracts the float at 0x188
// from it. Any change sets the byte at 0x1b4. The class, method, member and parameter names are
// invented; the offsets and the bytes are the binary's.

class UnkType_10d380b0
{
public:
    void Unk_10d380b0(int State);

    unsigned char unk_0[0x12c];
    unsigned char unk_12c;
    unsigned char unk_12d[3];
    int unk_130[10];
    int unk_158[10];
    float unk_180;
    float unk_184;
    float unk_188;
    unsigned char unk_18c[0x28];
    unsigned char unk_1b4;
};

// UnkType_10d380b0::Unk_10d380b0
void UnkType_10d380b0::Unk_10d380b0(int State)
{
    int Old = unk_130[unk_12c];

    if ( State == Old )
    {
        return;
    }
    if ( State == 2 && Old == 0 )
    {
        return;
    }
    unk_158[unk_12c] = Old;
    unk_130[unk_12c] = State;
    if ( State == 1 )
    {
        unk_184 = unk_180;
        unk_180 = unk_180 - unk_188;
    }
    unk_1b4 = 1;
}
