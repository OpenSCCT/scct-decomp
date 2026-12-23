// hk_default_engine.cpp -- functions at file offsets 0x5a0da0 to 0x5a10a0.

// File offset 0x5a0da0, VA 0x10ea0da0: it copies the ten ints at offset 0x14 of the object, one by
// one, to Out. The class, structure, method and member names are invented; the offset and the bytes
// are the binary's.

struct UnkType_10ea0da0_Value
{
    int unk_0;
    int unk_4;
    int unk_8;
    int unk_c;
    int unk_10;
    int unk_14;
    int unk_18;
    int unk_1c;
    int unk_20;
    int unk_24;
};

class UnkType_10ea0da0
{
public:
    unsigned char unk_0[0x14];
    UnkType_10ea0da0_Value unk_14;

    void GetUnk14(UnkType_10ea0da0_Value& Out) const;
};

// UnkType_10ea0da0::GetUnk14
void UnkType_10ea0da0::GetUnk14(UnkType_10ea0da0_Value& Out) const
{
    Out.unk_0 = unk_14.unk_0;
    Out.unk_4 = unk_14.unk_4;
    Out.unk_8 = unk_14.unk_8;
    Out.unk_c = unk_14.unk_c;
    Out.unk_10 = unk_14.unk_10;
    Out.unk_14 = unk_14.unk_14;
    Out.unk_18 = unk_14.unk_18;
    Out.unk_1c = unk_14.unk_1c;
    Out.unk_20 = unk_14.unk_20;
    Out.unk_24 = unk_14.unk_24;
}

// File offset 0x5a0df0, VA 0x10ea0df0: it copies the ten ints of Value, one by one, into the object
// at offset 0x14. The class, structure, method and member names are invented; the offset and the
// bytes are the binary's.

struct UnkType_10ea0df0_Value
{
    int unk_0;
    int unk_4;
    int unk_8;
    int unk_c;
    int unk_10;
    int unk_14;
    int unk_18;
    int unk_1c;
    int unk_20;
    int unk_24;
};

class UnkType_10ea0df0
{
public:
    unsigned char unk_0[0x14];
    UnkType_10ea0df0_Value unk_14;

    void SetUnk14(const UnkType_10ea0df0_Value& Value);
};

// UnkType_10ea0df0::SetUnk14
void UnkType_10ea0df0::SetUnk14(const UnkType_10ea0df0_Value& Value)
{
    unk_14.unk_0 = Value.unk_0;
    unk_14.unk_4 = Value.unk_4;
    unk_14.unk_8 = Value.unk_8;
    unk_14.unk_c = Value.unk_c;
    unk_14.unk_10 = Value.unk_10;
    unk_14.unk_14 = Value.unk_14;
    unk_14.unk_18 = Value.unk_18;
    unk_14.unk_1c = Value.unk_1c;
    unk_14.unk_20 = Value.unk_20;
    unk_14.unk_24 = Value.unk_24;
}

// Thiscall method at VA 0x10ea10a0 with one unused argument: stores the float result of the method
// at VA 0x10ea0e90 at 0x10 and that of VA 0x10ea0ef0 at 0x0c. The class and method names are
// invented.

class UnkType_10ea10a0
{
public:
    float Unk_10ea0e90();
    float Unk_10ea0ef0();
    void Unk_10ea10a0(int Unused);

private:
    int unk_00;
    int unk_04;
    int unk_08;
    float unk_0c;
    float unk_10;
};

// UnkType_10ea10a0::Unk_10ea10a0
void UnkType_10ea10a0::Unk_10ea10a0(int Unused)
{
    unk_10 = Unk_10ea0e90();
    unk_0c = Unk_10ea0ef0();
}
