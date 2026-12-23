// job_connect_station.cpp -- functions at file offsets 0x4b9f80 to 0x4ba0c0.

// File offset 0x4b9f80, VA 0x10db9f80: it passes its 12-byte argument by reference to the method at
// 0x10dab130 of the member at offset 0x9c and then calls the method at 0x10dc14d0 with 2. The
// class, structure, method and member names are invented; the offset and the bytes are the
// binary's.

struct UnkType_10db9f80_Value
{
    int unk_0;
    int unk_4;
    int unk_8;
};

class UnkType_10db9f80_Member
{
public:
    void Unk_10dab130(const UnkType_10db9f80_Value& Value);
};

class UnkType_10db9f80
{
public:
    unsigned char unk_0[0x9c];
    UnkType_10db9f80_Member unk_9c;

    void Unk_10dc14d0(int Value);
    void Unk_10db9f80(UnkType_10db9f80_Value Value);
};

// UnkType_10db9f80::Unk_10db9f80
void UnkType_10db9f80::Unk_10db9f80(UnkType_10db9f80_Value Value)
{
    unk_9c.Unk_10dab130(Value);
    Unk_10dc14d0(2);
}

// File offset 0x4ba0c0, VA 0x10dba0c0: a constructor: it stores its two words at 0x0 and 0x4 and
// copies its three-word structure to 0x8. The class, structure, member and parameter names are
// invented; the offsets and the bytes are the binary's.

struct UnkType_10dba0c0_Triple
{
    int unk_0;
    int unk_4;
    int unk_8;
};

class UnkType_10dba0c0
{
public:
    UnkType_10dba0c0(int First, int Second, const UnkType_10dba0c0_Triple& Third);

    int unk_0;
    int unk_4;
    UnkType_10dba0c0_Triple unk_8;
};

// UnkType_10dba0c0::UnkType_10dba0c0
UnkType_10dba0c0::UnkType_10dba0c0(int First, int Second, const UnkType_10dba0c0_Triple& Third)
{
    unk_0 = First;
    unk_4 = Second;
    unk_8 = Third;
}
