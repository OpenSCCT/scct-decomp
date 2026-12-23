// hk_entity.cpp -- functions at file offsets 0x550e10 to 0x552910.

// File offset 0x550e10, VA 0x10e50e10: it copies the four ints of Value, one by one, into the
// object at offset 0xe0. The class, method, structure and member names are invented; the offset and
// the bytes are the binary's.

struct UnkType_10e50e10_Value
{
    int unk_0;
    int unk_4;
    int unk_8;
    int unk_c;
};

class UnkType_10e50e10
{
public:
    unsigned char unk_0[0xe0];
    UnkType_10e50e10_Value unk_e0;

    void SetUnkE0(const UnkType_10e50e10_Value& Value);
};

// UnkType_10e50e10::SetUnkE0
void UnkType_10e50e10::SetUnkE0(const UnkType_10e50e10_Value& Value)
{
    unk_e0.unk_0 = Value.unk_0;
    unk_e0.unk_4 = Value.unk_4;
    unk_e0.unk_8 = Value.unk_8;
    unk_e0.unk_c = Value.unk_c;
}

// File offset 0x550ea0, VA 0x10e50ea0: it fills Out from about forty of the object's fields, some
// read through the object at offset 0xcc and the one that object points to at its offset 0xc, and
// one computed as the quotient of the floats at offsets 0x248 and 0x244. The class, structure,
// method and member names are invented; the offset and the bytes are the binary's.

struct UnkType_10e50ea0_Inner
{
    unsigned char unk_0;
    unsigned char unk_1[3];
    int unk_4;
    int unk_8;
    int unk_c;
    int unk_10;
    unsigned char unk_14;
    unsigned char unk_15[3];
    int unk_18;
    int unk_1c;
};

struct UnkType_10e50ea0_Link
{
    int unk_0;
    int unk_4;
    int unk_8;
    UnkType_10e50ea0_Inner* unk_c;
};

struct UnkType_10e50ea0_Out
{
    int unk_0;
    int unk_4;
    int unk_8;
    int unk_c;
    unsigned char unk_10;
    unsigned char unk_11[0x3];
    int unk_14;
    unsigned char unk_18[0x8];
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
    unsigned char unk_50;
    unsigned char unk_51;
    unsigned char unk_52[0x2];
    float unk_54;
    float unk_58;
    int unk_5c;
    int unk_60;
    unsigned char unk_64;
    unsigned char unk_65[0x3];
    int unk_68;
    int unk_6c;
    int unk_70;
    unsigned char unk_74[0x4];
    unsigned char unk_78;
    unsigned char unk_79[0x3];
    int unk_7c;
    int unk_80;
    unsigned char unk_84;
    unsigned char unk_85[0x3];
    int unk_88;
    int unk_8c;
};

class UnkType_10e50ea0
{
public:
    unsigned char unk_0[0x30];
    int unk_30;
    int unk_34;
    unsigned char unk_38[0x94];
    UnkType_10e50ea0_Link* unk_cc;
    unsigned char unk_d0[0x10];
    int unk_e0;
    int unk_e4;
    int unk_e8;
    int unk_ec;
    unsigned char unk_f0[0x74];
    int unk_164;
    int unk_168;
    unsigned char unk_16c[0x10];
    int unk_17c;
    unsigned char unk_180[0x90];
    int unk_210;
    int unk_214;
    int unk_218;
    int unk_21c;
    int unk_220;
    int unk_224;
    int unk_228;
    int unk_22c;
    int unk_230;
    int unk_234;
    unsigned char unk_238[0x4];
    unsigned char unk_23c;
    unsigned char unk_23d;
    unsigned char unk_23e;
    unsigned char unk_23f;
    unsigned char unk_240[0x4];
    float unk_244;
    float unk_248;
    int unk_24c;

    void Unk_10e50ea0(UnkType_10e50ea0_Out& Out);
};

// UnkType_10e50ea0::Unk_10e50ea0
void UnkType_10e50ea0::Unk_10e50ea0(UnkType_10e50ea0_Out& Out)
{
    Out.unk_0 = unk_e0;
    Out.unk_4 = unk_e4;
    Out.unk_8 = unk_e8;
    Out.unk_c = unk_ec;
    Out.unk_10 = unk_23c;
    Out.unk_20 = unk_210;
    Out.unk_24 = unk_214;
    Out.unk_28 = unk_218;
    Out.unk_2c = unk_21c;
    Out.unk_30 = unk_220;
    Out.unk_34 = unk_224;
    Out.unk_38 = unk_228;
    Out.unk_3c = unk_22c;
    Out.unk_14 = unk_234;
    Out.unk_40 = unk_230;
    Out.unk_44 = unk_164;
    Out.unk_48 = unk_168;
    Out.unk_4c = unk_17c;
    Out.unk_60 = unk_cc->unk_8;
    Out.unk_68 = unk_cc->unk_c->unk_4;
    Out.unk_6c = unk_cc->unk_c->unk_8;
    Out.unk_70 = unk_cc->unk_c->unk_c;
    Out.unk_64 = unk_cc->unk_c->unk_0;
    Out.unk_78 = unk_cc->unk_c->unk_14;
    Out.unk_7c = unk_cc->unk_c->unk_18;
    Out.unk_80 = unk_cc->unk_c->unk_1c;
    Out.unk_50 = unk_23e;
    Out.unk_51 = unk_23f;
    Out.unk_54 = unk_244;
    Out.unk_58 = unk_248 / unk_244;
    Out.unk_5c = unk_24c;
    Out.unk_84 = unk_23d;
    Out.unk_88 = unk_30;
    Out.unk_8c = unk_34;
}

// File offset 0x5528c0, VA 0x10e528c0: it finds Value in the int array at offset 0xb4 (count at
// offset 0xb8) and stores 0 in that slot; when Value is absent the index is -1 and the store goes
// to the slot before the array. The class, method and member names are invented; the offset and the
// bytes are the binary's.

class UnkType_10e528c0
{
public:
    unsigned char unk_0[0xb4];
    int* unk_b4;
    int unk_b8;

    int FindIndex(int Value) const
    {
        int i;

        for ( i = 0; i < unk_b8; i++ )
        {
            if ( unk_b4[i] == Value )
            {
                return i;
            }
        }
        return -1;
    }

    void Unk_10e528c0(int Value);
};

// UnkType_10e528c0::Unk_10e528c0
void UnkType_10e528c0::Unk_10e528c0(int Value)
{
    unk_b4[FindIndex(Value)] = 0;
}

// File offset 0x552910, VA 0x10e52910: it finds Value in the int array at offset 0x6c (count at
// offset 0x70) and stores 0 in that slot; when Value is absent the index is -1 and the store goes
// to the slot before the array. The class, method and member names are invented; the offset and the
// bytes are the binary's.

class UnkType_10e52910
{
public:
    unsigned char unk_0[0x6c];
    int* unk_6c;
    int unk_70;

    int FindIndex(int Value) const
    {
        int i;

        for ( i = 0; i < unk_70; i++ )
        {
            if ( unk_6c[i] == Value )
            {
                return i;
            }
        }
        return -1;
    }

    void Unk_10e52910(int Value);
};

// UnkType_10e52910::Unk_10e52910
void UnkType_10e52910::Unk_10e52910(int Value)
{
    unk_6c[FindIndex(Value)] = 0;
}
