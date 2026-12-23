// attack_slots.cpp -- functions at file offsets 0x2d87e0 to 0x2d89c0.

// File offset 0x2d87e0, VA 0x10bd87e0: it searches the two 0x58-byte entries at offset 0x320 for
// one whose first word equals its argument and returns the word at offset 0x14 of that entry, or 0.
// The class, method and member names are invented; the offset and the bytes are the binary's.

struct UnkType_10bd87e0_Entry
{
    int unk_0;
    unsigned char unk_4[0x14 - 0x4];
    int unk_14;
    unsigned char unk_18[0x58 - 0x18];
};

class UnkType_10bd87e0
{
public:
    unsigned char unk_0[0x320];
    UnkType_10bd87e0_Entry unk_320[2];

    int Unk_10bd87e0(int Key);
};

// UnkType_10bd87e0::Unk_10bd87e0
int UnkType_10bd87e0::Unk_10bd87e0(int Key)
{
    for ( int i = 0; i < 2; i++ )
    {
        if ( unk_320[i].unk_0 == Key )
        {
            return unk_320[i].unk_14;
        }
    }
    return 0;
}

// File offset 0x2d8920, VA 0x10bd8920: when its argument has bit 0x20 set in the flags at offset
// 0x2c it returns the word at offset 0x3c of whichever of the two 0x58-byte entries at offset 0x320
// holds the argument in its first word, or 0; when it has bit 0x40 set instead it returns the
// argument's word at offset 0x428; otherwise 0. The class, method and member names are invented;
// the offset and the bytes are the binary's.

class UnkType_10bd8920_Item
{
public:
    unsigned char unk_0[0x2c];
    int unk_2c;
    unsigned char unk_30[0x428 - 0x30];
    int unk_428;
};

struct UnkType_10bd8920_Entry
{
    UnkType_10bd8920_Item* unk_0;
    unsigned char unk_4[0x3c - 0x4];
    int unk_3c;
    unsigned char unk_40[0x58 - 0x40];
};

class UnkType_10bd8920
{
public:
    unsigned char unk_0[0x320];
    UnkType_10bd8920_Entry unk_320[2];

    int Unk_10bd8920(UnkType_10bd8920_Item* Item);
};

// UnkType_10bd8920::Unk_10bd8920
int UnkType_10bd8920::Unk_10bd8920(UnkType_10bd8920_Item* Item)
{
    if ( Item->unk_2c & 0x20 )
    {
        for ( int i = 0; i < 2; i++ )
        {
            if ( unk_320[i].unk_0 == Item )
            {
                return unk_320[i].unk_3c;
            }
        }
    }
    else if ( Item->unk_2c & 0x40 )
    {
        return Item->unk_428;
    }
    return 0;
}

// File offset 0x2d89c0, VA 0x10bd89c0: it finds which of the two 0x58-byte entries at offset 0x320
// holds its first argument in its first word and stores there its 12-byte by-value second argument
// at entry offset 0x4 and its last two arguments at entry offsets 0x10 and 0x3c. The class, method
// and member names are invented; the offset and the bytes are the binary's.

struct UnkType_10bd89c0_Triple
{
    int unk_0;
    int unk_4;
    int unk_8;
};

struct UnkType_10bd89c0_Entry
{
    void* unk_0;
    UnkType_10bd89c0_Triple unk_4;
    int unk_10;
    unsigned char unk_14[0x3c - 0x14];
    int unk_3c;
    unsigned char unk_40[0x58 - 0x40];
};

class UnkType_10bd89c0
{
public:
    unsigned char unk_0[0x320];
    UnkType_10bd89c0_Entry unk_320[2];

    void Unk_10bd89c0(void* Key, UnkType_10bd89c0_Triple Value, int Third, int Fourth);
};

// UnkType_10bd89c0::Unk_10bd89c0
void UnkType_10bd89c0::Unk_10bd89c0(void* Key, UnkType_10bd89c0_Triple Value, int Third, int Fourth)
{
    for ( int i = 0; i < 2; i++ )
    {
        if ( unk_320[i].unk_0 == Key )
        {
            unk_320[i].unk_4 = Value;
            unk_320[i].unk_10 = Third;
            unk_320[i].unk_3c = Fourth;
            return;
        }
    }
}
