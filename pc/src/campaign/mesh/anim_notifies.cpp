// anim_notifies.cpp -- virtual function 25 of UAnimNotify.

// File offset 0xccc70, VA 0x109ccc70: it copies the word at offset 0x28 and the two lowest bit
// fields of the word at offset 0x2c from its argument into its object. The class, method and member
// names are invented; the offset and the bytes are the binary's.

class UnkType_109ccc70
{
public:
    unsigned char unk_0[0x28];
    int unk_28;
    unsigned int unk_2c_0 : 1;
    unsigned int unk_2c_1 : 1;

    void Unk_109ccc70(const UnkType_109ccc70& Other);
};

// UnkType_109ccc70::Unk_109ccc70
void UnkType_109ccc70::Unk_109ccc70(const UnkType_109ccc70& Other)
{
    unk_28 = Other.unk_28;
    unk_2c_0 = Other.unk_2c_0;
    unk_2c_1 = Other.unk_2c_1;
}

// File offset 0xccca0, VA 0x109ccca0: it copies the word at offset 0x28 and the two lowest bit
// fields of the word at offset 0x2c from its object into its argument. The class, method and member
// names are invented; the offset and the bytes are the binary's.

class UnkType_109ccca0
{
public:
    unsigned char unk_0[0x28];
    int unk_28;
    unsigned int unk_2c_0 : 1;
    unsigned int unk_2c_1 : 1;

    void Unk_109ccca0(UnkType_109ccca0& Other) const;
};

// UnkType_109ccca0::Unk_109ccca0
void UnkType_109ccca0::Unk_109ccca0(UnkType_109ccca0& Other) const
{
    Other.unk_28 = unk_28;
    Other.unk_2c_0 = unk_2c_0;
    Other.unk_2c_1 = unk_2c_1;
}

// File offset 0xccd50, VA 0x109ccd50: it copies from its argument into its object the word at
// offset 0x28, the two lowest bit fields of the word at offset 0x2c, the word at offset 0x30 and
// the lowest bit field of the word at offset 0x34. The class, method and member names are invented;
// the offset and the bytes are the binary's.

class UnkType_109ccd50
{
public:
    unsigned char unk_0[0x28];
    int unk_28;
    unsigned int unk_2c_0 : 1;
    unsigned int unk_2c_1 : 1;
    int unk_30;
    unsigned int unk_34_0 : 1;

    void Unk_109ccd50(const UnkType_109ccd50& Other);
};

// UnkType_109ccd50::Unk_109ccd50
void UnkType_109ccd50::Unk_109ccd50(const UnkType_109ccd50& Other)
{
    unk_28 = Other.unk_28;
    unk_2c_0 = Other.unk_2c_0;
    unk_2c_1 = Other.unk_2c_1;
    unk_30 = Other.unk_30;
    unk_34_0 = Other.unk_34_0;
}

// File offset 0xccda0, VA 0x109ccda0: it copies from its object into its argument the word at
// offset 0x28, the two lowest bit fields of the word at offset 0x2c, the word at offset 0x30 and
// the lowest bit field of the word at offset 0x34. The class, method and member names are invented;
// the offset and the bytes are the binary's.

class UnkType_109ccda0
{
public:
    unsigned char unk_0[0x28];
    int unk_28;
    unsigned int unk_2c_0 : 1;
    unsigned int unk_2c_1 : 1;
    int unk_30;
    unsigned int unk_34_0 : 1;

    void Unk_109ccda0(UnkType_109ccda0& Other) const;
};

// UnkType_109ccda0::Unk_109ccda0
void UnkType_109ccda0::Unk_109ccda0(UnkType_109ccda0& Other) const
{
    Other.unk_28 = unk_28;
    Other.unk_2c_0 = unk_2c_0;
    Other.unk_2c_1 = unk_2c_1;
    Other.unk_30 = unk_30;
    Other.unk_34_0 = unk_34_0;
}

// File offset 0xcce50, VA 0x109cce50: it copies from its argument into its object the word at
// offset 0x28, the two lowest bit fields of the word at offset 0x2c, the word at 0x30, the byte at
// 0x34, the word at 0x38, the byte at 0x3c and the lowest bit field of the word at offset 0x40. The
// class, method and member names are invented; the offset and the bytes are the binary's.

class UnkType_109cce50
{
public:
    unsigned char unk_0[0x28];
    int unk_28;
    unsigned int unk_2c_0 : 1;
    unsigned int unk_2c_1 : 1;
    int unk_30;
    unsigned char unk_34;
    unsigned char unk_35[3];
    int unk_38;
    unsigned char unk_3c;
    unsigned char unk_3d[3];
    unsigned int unk_40_0 : 1;

    void Unk_109cce50(const UnkType_109cce50& Other);
};

// UnkType_109cce50::Unk_109cce50
void UnkType_109cce50::Unk_109cce50(const UnkType_109cce50& Other)
{
    unk_28 = Other.unk_28;
    unk_2c_0 = Other.unk_2c_0;
    unk_2c_1 = Other.unk_2c_1;
    unk_30 = Other.unk_30;
    unk_34 = Other.unk_34;
    unk_38 = Other.unk_38;
    unk_3c = Other.unk_3c;
    unk_40_0 = Other.unk_40_0;
}

// File offset 0xcceb0, VA 0x109cceb0: it copies from its object into its argument the word at
// offset 0x28, the two lowest bit fields of the word at offset 0x2c, the word at 0x30, the byte at
// 0x34, the word at 0x38, the byte at 0x3c and the lowest bit field of the word at offset 0x40. The
// class, method and member names are invented; the offset and the bytes are the binary's.

class UnkType_109cceb0
{
public:
    unsigned char unk_0[0x28];
    int unk_28;
    unsigned int unk_2c_0 : 1;
    unsigned int unk_2c_1 : 1;
    int unk_30;
    unsigned char unk_34;
    unsigned char unk_35[3];
    int unk_38;
    unsigned char unk_3c;
    unsigned char unk_3d[3];
    unsigned int unk_40_0 : 1;

    void Unk_109cceb0(UnkType_109cceb0& Other) const;
};

// UnkType_109cceb0::Unk_109cceb0
void UnkType_109cceb0::Unk_109cceb0(UnkType_109cceb0& Other) const
{
    Other.unk_28 = unk_28;
    Other.unk_2c_0 = unk_2c_0;
    Other.unk_2c_1 = unk_2c_1;
    Other.unk_30 = unk_30;
    Other.unk_34 = unk_34;
    Other.unk_38 = unk_38;
    Other.unk_3c = unk_3c;
    Other.unk_40_0 = unk_40_0;
}
