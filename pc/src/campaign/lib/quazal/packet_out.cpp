// packet_out.cpp -- functions at file offsets 0x4e0630 to 0x4e06a0.

// Thiscall at VA 0x10de0630: passes its eight-byte by-value argument by reference to the method at
// VA 0x10d95f50 of the member at offset 0xa4. All names are invented.

struct UnkType_10de0630_Param
{
    int unk_00;
    int unk_04;
};

class UnkType_10d95f50
{
public:
    void Unk_10d95f50(const UnkType_10de0630_Param& Value);
};

class UnkType_10de0630
{
public:
    void Unk_10de0630(UnkType_10de0630_Param Value);

private:
    unsigned char unk_00[0xa4];
    UnkType_10d95f50 unk_a4;
};

// UnkType_10de0630::Unk_10de0630
void UnkType_10de0630::Unk_10de0630(UnkType_10de0630_Param Value)
{
    unk_a4.Unk_10d95f50(Value);
}

// File offset 0x4e06a0, VA 0x10de06a0: it returns 0x10 plus the result of the method at 0x10dcddb0
// of the object at offset 0x1c, or 0x10 alone when there is no such object. The class, method and
// member names are invented; the offset and the bytes are the binary's.

class UnkType_10de06a0_Callee
{
public:
    int Unk_10dcddb0();
};

class UnkType_10de06a0
{
public:
    unsigned char unk_0[0x1c];
    UnkType_10de06a0_Callee* unk_1c;

    unsigned short Unk_10de06a0();
};

// UnkType_10de06a0::Unk_10de06a0
unsigned short UnkType_10de06a0::Unk_10de06a0()
{
    if ( unk_1c != 0 )
    {
        return (unsigned short)(unk_1c->Unk_10dcddb0() + 0x10);
    }
    return 0x10;
}
