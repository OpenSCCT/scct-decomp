// cubemap_render_interface.cpp -- functions at file offsets 0xa8270 to 0xa82b0.

// File offset 0xa8270, VA 0x109a8270: it copies the sixteen words that its pointer argument points
// to into the block at offset 0x58 of this object. The class and method names are invented; the
// offset and the bytes are the binary's.

struct UnkType_109a8270_Block
{
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0c;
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
};

class UnkType_109a8270
{
public:
    void UnkCopyBlock(const UnkType_109a8270_Block *Src);

private:
    unsigned char unk_00[0x58];    // not read by this function
    UnkType_109a8270_Block unk_58;
};

// UnkType_109a8270::UnkCopyBlock
void UnkType_109a8270::UnkCopyBlock(const UnkType_109a8270_Block *Src)
{
    unk_58 = *Src;
}

// File offset 0xa8290, VA 0x109a8290: it copies the sixteen words that its pointer argument points
// to into the block at offset 0xd8 of this object. The class and method names are invented; the
// offset and the bytes are the binary's.

struct UnkType_109a8290_Block
{
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0c;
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
};

class UnkType_109a8290
{
public:
    void UnkCopyBlock(const UnkType_109a8290_Block *Src);

private:
    unsigned char unk_00[0xd8];    // not read by this function
    UnkType_109a8290_Block unk_d8;
};

// UnkType_109a8290::UnkCopyBlock
void UnkType_109a8290::UnkCopyBlock(const UnkType_109a8290_Block *Src)
{
    unk_d8 = *Src;
}

// File offset 0xa82b0, VA 0x109a82b0: it copies the sixteen words that its pointer argument points
// to into the block at offset 0x98 of this object. The class and method names are invented; the
// offset and the bytes are the binary's.

struct UnkType_109a82b0_Block
{
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0c;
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
};

class UnkType_109a82b0
{
public:
    void UnkCopyBlock(const UnkType_109a82b0_Block *Src);

private:
    unsigned char unk_00[0x98];    // not read by this function
    UnkType_109a82b0_Block unk_98;
};

// UnkType_109a82b0::UnkCopyBlock
void UnkType_109a82b0::UnkCopyBlock(const UnkType_109a82b0_Block *Src)
{
    unk_98 = *Src;
}
