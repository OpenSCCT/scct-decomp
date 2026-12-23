// hk_raycast_vehicle.cpp -- functions at file offsets 0x59ad80 to 0x59d1d0.

// File offset 0x59ad80, VA 0x10e9ad80: it fills Out from four of the object's fields (one read
// through the pointer at offset 0x38) and copies the object's 32-byte array at offset 0xc byte by
// byte. The class, structure, method and member names are invented; the offset and the bytes are
// the binary's.

struct UnkType_10e9ad80_Inner
{
    int unk_0;
    int unk_4;
    int unk_8;
    int unk_c;
};

struct UnkType_10e9ad80_Out
{
    int unk_0;
    int unk_4;
    int unk_8;
    int unk_c;
    char unk_10[32];
};

class UnkType_10e9ad80
{
public:
    int unk_0;
    int unk_4;
    int unk_8;
    char unk_c[32];
    int unk_2c;
    int unk_30;
    int unk_34;
    UnkType_10e9ad80_Inner* unk_38;
    int unk_3c;
    int unk_40;
    int unk_44;
    int unk_48;

    void Unk_10e9ad80(UnkType_10e9ad80_Out* Out);
};

// UnkType_10e9ad80::Unk_10e9ad80
void UnkType_10e9ad80::Unk_10e9ad80(UnkType_10e9ad80_Out* Out)
{
    int i;

    Out->unk_8 = unk_44;
    Out->unk_c = unk_48;
    Out->unk_4 = unk_38->unk_c;
    Out->unk_0 = unk_8;
    for ( i = 0; i < 32; i++ )
    {
        Out->unk_10[i] = unk_c[i];
    }
}

// Thiscall method at VA 0x10e9c630: copies the base part through the method at VA 0x10ea3540, then
// copies its members at 0x150 and 0x18c-0x1af into the record it is given. All names are invented.

struct UnkType_10e9c630_Record
{
    int unk_00[0x28 / 4];
    int unk_28;
    int unk_2c;
    int unk_30;
    int unk_34;
    int unk_38;
    int unk_3c;
    int unk_40;
    int unk_44;
    int unk_48;
    int unk_4c;
};

class UnkType_10e9c630_Base
{
public:
    void Unk_10ea3540(UnkType_10e9c630_Record* Record);
};

class UnkType_10e9c630 : public UnkType_10e9c630_Base
{
public:
    void Unk_10e9c630(UnkType_10e9c630_Record* Record);

private:
    int unk_00[0x150 / 4];
    int unk_150;
    int unk_154[0x38 / 4];
    int unk_18c;
    int unk_190;
    int unk_194;
    int unk_198;
    int unk_19c;
    int unk_1a0;
    int unk_1a4;
    int unk_1a8;
    int unk_1ac;
};

// UnkType_10e9c630::Unk_10e9c630
void UnkType_10e9c630::Unk_10e9c630(UnkType_10e9c630_Record* Record)
{
    Unk_10ea3540(Record);
    Record->unk_28 = unk_1ac;
    Record->unk_2c = unk_18c;
    Record->unk_30 = unk_190;
    Record->unk_34 = unk_194;
    Record->unk_38 = unk_198;
    Record->unk_3c = unk_19c;
    Record->unk_44 = unk_1a0;
    Record->unk_48 = unk_1a4;
    Record->unk_4c = unk_1a8;
    Record->unk_40 = unk_150;
}

// File offset 0x59c6f0, VA 0x10e9c6f0: the copy constructor copies the members of Other one by one:
// three ints, a byte and 28 ints. The class and member names are invented; the offset and the bytes
// are the binary's.

class UnkType_10e9c6f0
{
public:
    int unk_0;
    int unk_4;
    int unk_8;
    unsigned char unk_c;
    unsigned char unk_d[0x3];
    int unk_10;
    int unk_14;
    int unk_18;
    int unk_1c;
    int unk_20;
    int unk_24;
    int unk_28;
    int unk_2c;
    int unk_30;
    int unk_34;
    int unk_38;
    int unk_3c;
    int unk_40;
    int unk_44;
    int unk_48;
    int unk_4c;
    int unk_50;
    int unk_54;
    int unk_58;
    int unk_5c;
    int unk_60;
    int unk_64;
    int unk_68;
    int unk_6c;
    int unk_70;
    int unk_74;
    int unk_78;
    int unk_7c;

    UnkType_10e9c6f0(const UnkType_10e9c6f0& Other);
};

// UnkType_10e9c6f0::UnkType_10e9c6f0
UnkType_10e9c6f0::UnkType_10e9c6f0(const UnkType_10e9c6f0& Other)
    : unk_0(Other.unk_0),
      unk_4(Other.unk_4),
      unk_8(Other.unk_8),
      unk_c(Other.unk_c),
      unk_10(Other.unk_10),
      unk_14(Other.unk_14),
      unk_18(Other.unk_18),
      unk_1c(Other.unk_1c),
      unk_20(Other.unk_20),
      unk_24(Other.unk_24),
      unk_28(Other.unk_28),
      unk_2c(Other.unk_2c),
      unk_30(Other.unk_30),
      unk_34(Other.unk_34),
      unk_38(Other.unk_38),
      unk_3c(Other.unk_3c),
      unk_40(Other.unk_40),
      unk_44(Other.unk_44),
      unk_48(Other.unk_48),
      unk_4c(Other.unk_4c),
      unk_50(Other.unk_50),
      unk_54(Other.unk_54),
      unk_58(Other.unk_58),
      unk_5c(Other.unk_5c),
      unk_60(Other.unk_60),
      unk_64(Other.unk_64),
      unk_68(Other.unk_68),
      unk_6c(Other.unk_6c),
      unk_70(Other.unk_70),
      unk_74(Other.unk_74),
      unk_78(Other.unk_78),
      unk_7c(Other.unk_7c)
{
}

// Thiscall method at VA 0x10e9d1d0: passes its argument to the method at VA 0x10ea35f0, then to the
// method at VA 0x10e9cc40, both on the same object. The class and method names are invented.

class UnkType_10e9d1d0
{
public:
    void Unk_10ea35f0(int Value);
    void Unk_10e9cc40(int Value);
    void Unk_10e9d1d0(int Value);
};

// UnkType_10e9d1d0::Unk_10e9d1d0
void UnkType_10e9d1d0::Unk_10e9d1d0(int Value)
{
    Unk_10ea35f0(Value);
    Unk_10e9cc40(Value);
}
