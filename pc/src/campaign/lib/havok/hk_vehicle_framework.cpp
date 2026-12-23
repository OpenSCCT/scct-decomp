// hk_vehicle_framework.cpp -- functions at file offsets 0x5a3540 to 0x5a4620.

// File offset 0x5a3540, VA 0x10ea3540: it copies ten ints of the object, from offsets 0x10, 0xc and
// 0x14-0x30, into Out, with the first two and the pair at 0x28 and 0x2c exchanged. The class,
// structure, method and member names are invented; the offset and the bytes are the binary's.

struct UnkType_10ea3540_Out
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

class UnkType_10ea3540
{
public:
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
    int unk_28;
    int unk_2c;
    int unk_30;

    void Unk_10ea3540(UnkType_10ea3540_Out& Out) const;
};

// UnkType_10ea3540::Unk_10ea3540
void UnkType_10ea3540::Unk_10ea3540(UnkType_10ea3540_Out& Out) const
{
    Out.unk_0 = unk_10;
    Out.unk_4 = unk_c;
    Out.unk_8 = unk_14;
    Out.unk_c = unk_18;
    Out.unk_10 = unk_1c;
    Out.unk_14 = unk_20;
    Out.unk_18 = unk_24;
    Out.unk_20 = unk_28;
    Out.unk_1c = unk_2c;
    Out.unk_24 = unk_30;
}

// File offset 0x5a35f0, VA 0x10ea35f0: it copies ten ints of Value into the object at offsets 0x10,
// 0xc and 0x14-0x30 (the inverse of the copy at 0x5a3540), then points the int at offset 8 of each
// of the seven objects at offsets 0x14-0x2c back at this object. The class, structure, method and
// member names are invented; the offset and the bytes are the binary's.

class UnkType_10ea35f0;

struct UnkType_10ea35f0_Node
{
    int unk_0;
    int unk_4;
    UnkType_10ea35f0* unk_8;
};

struct UnkType_10ea35f0_Value
{
    int unk_0;
    int unk_4;
    UnkType_10ea35f0_Node* unk_8;
    UnkType_10ea35f0_Node* unk_c;
    UnkType_10ea35f0_Node* unk_10;
    UnkType_10ea35f0_Node* unk_14;
    UnkType_10ea35f0_Node* unk_18;
    UnkType_10ea35f0_Node* unk_1c;
    UnkType_10ea35f0_Node* unk_20;
    int unk_24;
};

class UnkType_10ea35f0
{
public:
    int unk_0;
    int unk_4;
    int unk_8;
    int unk_c;
    int unk_10;
    UnkType_10ea35f0_Node* unk_14;
    UnkType_10ea35f0_Node* unk_18;
    UnkType_10ea35f0_Node* unk_1c;
    UnkType_10ea35f0_Node* unk_20;
    UnkType_10ea35f0_Node* unk_24;
    UnkType_10ea35f0_Node* unk_28;
    UnkType_10ea35f0_Node* unk_2c;
    int unk_30;

    void Unk_10ea35f0(const UnkType_10ea35f0_Value& Value);
};

// UnkType_10ea35f0::Unk_10ea35f0
void UnkType_10ea35f0::Unk_10ea35f0(const UnkType_10ea35f0_Value& Value)
{
    unk_10 = Value.unk_0;
    unk_c = Value.unk_4;
    unk_14 = Value.unk_8;
    unk_18 = Value.unk_c;
    unk_1c = Value.unk_10;
    unk_20 = Value.unk_14;
    unk_24 = Value.unk_18;
    unk_28 = Value.unk_20;
    unk_2c = Value.unk_1c;
    unk_30 = Value.unk_24;
    unk_14->unk_8 = this;
    unk_18->unk_8 = this;
    unk_1c->unk_8 = this;
    unk_20->unk_8 = this;
    unk_24->unk_8 = this;
    unk_28->unk_8 = this;
    unk_2c->unk_8 = this;
}

// File offset 0x5a4620, VA 0x10ea4620: the copy constructor copies the members of Other one by one:
// 32 ints, a byte, nine ints, a byte and three ints. The class and member names are invented; the
// offset and the bytes are the binary's.

class UnkType_10ea4620
{
public:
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
    unsigned char unk_80;
    unsigned char unk_81[0x3];
    int unk_84;
    int unk_88;
    int unk_8c;
    int unk_90;
    int unk_94;
    int unk_98;
    int unk_9c;
    int unk_a0;
    int unk_a4;
    unsigned char unk_a8;
    unsigned char unk_a9[0x3];
    int unk_ac;
    int unk_b0;
    int unk_b4;

    UnkType_10ea4620(const UnkType_10ea4620& Other);
};

// UnkType_10ea4620::UnkType_10ea4620
UnkType_10ea4620::UnkType_10ea4620(const UnkType_10ea4620& Other)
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
      unk_7c(Other.unk_7c),
      unk_80(Other.unk_80),
      unk_84(Other.unk_84),
      unk_88(Other.unk_88),
      unk_8c(Other.unk_8c),
      unk_90(Other.unk_90),
      unk_94(Other.unk_94),
      unk_98(Other.unk_98),
      unk_9c(Other.unk_9c),
      unk_a0(Other.unk_a0),
      unk_a4(Other.unk_a4),
      unk_a8(Other.unk_a8),
      unk_ac(Other.unk_ac),
      unk_b0(Other.unk_b0),
      unk_b4(Other.unk_b4)
{
}
