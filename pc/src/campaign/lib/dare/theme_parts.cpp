// theme_parts.cpp -- functions at file offsets 0x755170 to 0x755be0.

// File offset 0x755170, VA 0x11055170: it passes the first word of each 0x14-byte entry of the
// array at 0x40 of the record, whose count is the word at 0x44, and its second argument to the
// function at VA 0x11049920. The type and function names are invented; the offsets and the callee's
// address are the binary's.

struct UnkType_11055170_Entry
{
    void* unk_0;
    unsigned char unk_4[0x14 - 0x4];
};

struct UnkType_11055170
{
    unsigned char unk_0[0x40];
    UnkType_11055170_Entry* unk_40;
    int unk_44;
};

void Unk_11049920(void* Object, int* Flags);

// Unk_11055170
void Unk_11055170(UnkType_11055170* Record, int* Flags)
{
    UnkType_11055170_Entry* Entry;
    int Index;

    Entry = Record->unk_40;
    for ( Index = 0; Index < Record->unk_44; Index++, Entry++ )
    {
        Unk_11049920(Entry->unk_0, Flags);
    }
}

// File offset 0x755660, VA 0x11055660: it passes the first word of each 0x10-byte entry of the
// array at 0x30 of the record, whose count is the word at 0x34, to the function at VA 0x11049880: a
// result of 2 returns 2 at once, a result other than 1 is remembered. It returns 0 when such a
// result was seen and 1 otherwise. The type and function names are invented; the offsets and the
// callee's address are the binary's.

struct UnkType_11055660_Entry
{
    void* unk_0;
    unsigned char unk_4[0x10 - 0x4];
};

struct UnkType_11055660
{
    unsigned char unk_0[0x30];
    UnkType_11055660_Entry* unk_30;
    int unk_34;
};

int Unk_11049880(void* Object);

// Unk_11055660
int Unk_11055660(UnkType_11055660* Record)
{
    UnkType_11055660_Entry* Entry;
    int Index;
    int Pending;

    Pending = 0;
    Entry = Record->unk_30;
    for ( Index = 0; Index < Record->unk_34; Index++, Entry++ )
    {
        switch ( Unk_11049880(Entry->unk_0) )
        {
        case 1:
            break;
        case 2:
            return 2;
        default:
            Pending = 1;
            break;
        }
    }
    if ( Pending != 0 )
    {
        return 0;
    }
    return 1;
}

// File offset 0x7556c0, VA 0x110556c0: it passes the first word of each 0x10-byte entry of the
// array at 0x30 of the record, whose count is the word at 0x34, and its second argument to the
// function at VA 0x11049920. The type and function names are invented; the offsets and the callee's
// address are the binary's.

struct UnkType_110556c0_Entry
{
    void* unk_0;
    unsigned char unk_4[0x10 - 0x4];
};

struct UnkType_110556c0
{
    unsigned char unk_0[0x30];
    UnkType_110556c0_Entry* unk_30;
    int unk_34;
};

// Unk_110556c0
void Unk_110556c0(UnkType_110556c0* Record, int* Flags)
{
    UnkType_110556c0_Entry* Entry;
    int Index;

    Entry = Record->unk_30;
    for ( Index = 0; Index < Record->unk_34; Index++, Entry++ )
    {
        Unk_11049920(Entry->unk_0, Flags);
    }
}

// File offset 0x755be0, VA 0x11055be0: it passes the first word of each 8-byte entry of the array
// at 0x10 of the record, whose count is the word at 0x14, to the function at VA 0x11049880: a
// result of 2 returns 2 at once, a result other than 1 is remembered. It returns 0 when such a
// result was seen and 1 otherwise. The type and function names are invented; the offsets and the
// callee's address are the binary's.

struct UnkType_11055be0_Entry
{
    void* unk_0;
    int unk_4;
};

struct UnkType_11055be0
{
    unsigned char unk_0[0x10];
    UnkType_11055be0_Entry* unk_10;
    int unk_14;
};

// Unk_11055be0
int Unk_11055be0(UnkType_11055be0* Record)
{
    UnkType_11055be0_Entry* Entry;
    int Index;
    int Pending;

    Pending = 0;
    Entry = Record->unk_10;
    for ( Index = 0; Index < Record->unk_14; Index++, Entry++ )
    {
        switch ( Unk_11049880(Entry->unk_0) )
        {
        case 1:
            break;
        case 2:
            return 2;
        default:
            Pending = 1;
            break;
        }
    }
    if ( Pending != 0 )
    {
        return 0;
    }
    return 1;
}
