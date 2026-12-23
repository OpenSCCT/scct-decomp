// ai_pawn_events.cpp -- functions at file offsets 0x31e790 to 0x31e870.

// File offset 0x31e790, VA 0x10c1e790: it returns the first 0x254-byte entry of the array at offset
// 0x880 (count at 0x884) of the object at offset 0x64 whose first byte equals its argument, or
// null. The class, method and member names are invented; the offset and the bytes are the binary's.

struct UnkType_10c1e790_Entry
{
    unsigned char unk_0;
    unsigned char unk_1[0x254 - 0x1];
};

class UnkType_10c1e790_List
{
public:
    unsigned char unk_0[0x880];
    UnkType_10c1e790_Entry* unk_880;
    int unk_884;
};

class UnkType_10c1e790
{
public:
    unsigned char unk_0[0x64];
    UnkType_10c1e790_List* unk_64;

    UnkType_10c1e790_Entry* Unk_10c1e790(int Value);
};

// UnkType_10c1e790::Unk_10c1e790
UnkType_10c1e790_Entry* UnkType_10c1e790::Unk_10c1e790(int Value)
{
    UnkType_10c1e790_List* List = unk_64;
    for ( int i = 0; i < List->unk_884; i++ )
    {
        if ( List->unk_880[i].unk_0 == Value )
        {
            return &List->unk_880[i];
        }
    }
    return 0;
}

// File offset 0x31e820, VA 0x10c1e820: it returns 1 when its argument is non-null and is the first
// word, or the non-null second word, of a 0x4c-byte entry of the array at offset 0x34 (count at
// 0x38); otherwise 0. The class, method and member names are invented; the offset and the bytes are
// the binary's.

struct UnkType_10c1e820_Entry
{
    void* unk_0;
    void* unk_4;
    unsigned char unk_8[0x4c - 0x8];
};

class UnkType_10c1e820
{
public:
    unsigned char unk_0[0x34];
    UnkType_10c1e820_Entry* unk_34;
    int unk_38;

    int Unk_10c1e820(void* Key);
};

// UnkType_10c1e820::Unk_10c1e820
int UnkType_10c1e820::Unk_10c1e820(void* Key)
{
    if ( !Key )
    {
        return 0;
    }
    for ( int i = 0; i < unk_38; i++ )
    {
        if ( Key == unk_34[i].unk_0 || ( unk_34[i].unk_4 && Key == unk_34[i].unk_4 ) )
        {
            return 1;
        }
    }
    return 0;
}

// File offset 0x31e870, VA 0x10c1e870: it returns 1 when a 0x4c-byte entry of either the array at
// offset 0x34 (count at 0x38) or the one at offset 0x40 (count at 0x44) has its first argument as
// first word and its second argument as the byte at offset 0x8; otherwise 0. The class, method and
// member names are invented; the offset and the bytes are the binary's.

struct UnkType_10c1e870_Entry
{
    void* unk_0;
    int unk_4;
    unsigned char unk_8;
    unsigned char unk_9[0x4c - 0x9];
};

class UnkType_10c1e870
{
public:
    unsigned char unk_0[0x34];
    UnkType_10c1e870_Entry* unk_34;
    int unk_38;
    unsigned char unk_3c[0x40 - 0x3c];
    UnkType_10c1e870_Entry* unk_40;
    int unk_44;

    int Unk_10c1e870(void* Key, int Value);
};

// UnkType_10c1e870::Unk_10c1e870
int UnkType_10c1e870::Unk_10c1e870(void* Key, int Value)
{
    int i;
    for ( i = 0; i < unk_38; i++ )
    {
        if ( unk_34[i].unk_0 == Key && Value == unk_34[i].unk_8 )
        {
            return 1;
        }
    }
    for ( i = 0; i < unk_44; i++ )
    {
        if ( unk_40[i].unk_0 == Key && Value == unk_40[i].unk_8 )
        {
            return 1;
        }
    }
    return 0;
}
