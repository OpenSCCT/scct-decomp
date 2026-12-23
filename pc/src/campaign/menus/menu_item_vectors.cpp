// menu_item_vectors.cpp -- functions at file offsets 0x1d4be0 to 0x1d6a50.

// Returns the number of 60-byte records between the two record pointers of this, or zero when the
// begin pointer is null. File offset 0x1d4be0, VA 0x10ad4be0. The class and method names are
// invented; the offsets are the binary's. The record size comes from the division by 60 in the
// binary; the record type is a guess.

class UnkType_10ad4be0Record
{
public:
    unsigned char unk_00[0x3c];
};

class UnkType_10ad4be0
{
public:
    int UnkMethod_10ad4be0();

private:
    unsigned char unk_00[0x04];     // not read by this function
    UnkType_10ad4be0Record *unk_04;
    UnkType_10ad4be0Record *unk_08;
};

// UnkType_10ad4be0::UnkMethod_10ad4be0
int UnkType_10ad4be0::UnkMethod_10ad4be0()
{
    if (unk_04 == 0)
        return 0;
    return unk_08 - unk_04;
}

// Returns the number of dwords in the range that the pointer at offset 0x08 of this refers to, or
// zero when the pointer or its begin pointer is null. File offset 0x1d52f0, VA 0x10ad52f0. The
// class and method names are invented; the offsets are the binary's.

class UnkType_10ad52f0Range
{
public:
    unsigned char unk_00[0x04];     // not read by this function
    int *unk_04;
    int *unk_08;
};

class UnkType_10ad52f0
{
public:
    int UnkMethod_10ad52f0();

private:
    unsigned char unk_00[0x08];     // not read by this function
    UnkType_10ad52f0Range *unk_08;
};

// UnkType_10ad52f0::UnkMethod_10ad52f0
int UnkType_10ad52f0::UnkMethod_10ad52f0()
{
    UnkType_10ad52f0Range *range = unk_08;
    if (range == 0 || range->unk_04 == 0)
        return 0;
    return range->unk_08 - range->unk_04;
}

// Returns the number of 60-byte records between the two record pointers at offsets 0x6c and 0x70 of
// this, or zero when the begin pointer is null. File offset 0x1d5310, VA 0x10ad5310. The class and
// method names are invented; the offsets are the binary's. The record size comes from the division
// by 60 in the binary; the record type is a guess.

class UnkType_10ad5310Record
{
public:
    unsigned char unk_00[0x3c];
};

class UnkType_10ad5310
{
public:
    int UnkMethod_10ad5310();

private:
    unsigned char unk_00[0x6c];     // not read by this function
    UnkType_10ad5310Record *unk_6c;
    UnkType_10ad5310Record *unk_70;
};

// UnkType_10ad5310::UnkMethod_10ad5310
int UnkType_10ad5310::UnkMethod_10ad5310()
{
    if (unk_6c == 0)
        return 0;
    return unk_70 - unk_6c;
}

// Returns the address of the inline buffer of the 60-byte item at the index argument of the array
// at offset 0x6c of this when its unsigned count at offset 0x18 is below 8, otherwise the pointer
// stored in the first dword of that buffer. File offset 0x1d6a50, VA 0x10ad6a50. The class and
// method names are invented; the offsets are the binary's. The item layout, the count and the union
// are guesses from the code.

class UnkType_10ad6a50Item
{
public:
    unsigned char unk_00[0x04];     // not read by this function
    union
    {
        unsigned char inline_buf[0x14];
        void *heap;
    } unk_04;
    unsigned int unk_18;
    unsigned char unk_1c[0x3c - 0x1c];  // not read by this function
};

class UnkType_10ad6a50
{
public:
    void *UnkMethod_10ad6a50(short index);

private:
    unsigned char unk_00[0x6c];     // not read by this function
    UnkType_10ad6a50Item *unk_6c;
};

// UnkType_10ad6a50::UnkMethod_10ad6a50
void *UnkType_10ad6a50::UnkMethod_10ad6a50(short index)
{
    UnkType_10ad6a50Item *item = &unk_6c[index];
    if (item->unk_18 >= 8)
        return item->unk_04.heap;
    return item->unk_04.inline_buf;
}
