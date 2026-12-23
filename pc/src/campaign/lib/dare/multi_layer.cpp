// multi_layer.cpp -- functions at file offsets 0x754670 to 0x7546d0.

// File offset 0x754670, VA 0x11054670: it passes the first word of each 0x1c-byte entry of the
// array at 0x10 of the record, whose count is the word at 0x14, to the function at VA 0x11049880: a
// result of 2 returns 2 at once, a result other than 1 is remembered. It returns 0 when such a
// result was seen and 1 otherwise. The type and function names are invented; the offsets and the
// callee's address are the binary's.

struct UnkType_11054670_Entry
{
    void* unk_0;
    unsigned char unk_4[0x1c - 0x4];
};

struct UnkType_11054670
{
    unsigned char unk_0[0x10];
    UnkType_11054670_Entry* unk_10;
    int unk_14;
};

int Unk_11049880(void* Object);

// Unk_11054670
int Unk_11054670(UnkType_11054670* Record)
{
    UnkType_11054670_Entry* Entry;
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

// File offset 0x7546d0, VA 0x110546d0: it passes the first word of each 0x1c-byte entry of the
// array at 0x10 of the record, whose count is the word at 0x14, and its second argument to the
// function at VA 0x11049920. The type and function names are invented; the offsets and the callee's
// address are the binary's.

struct UnkType_110546d0_Entry
{
    void* unk_0;
    unsigned char unk_4[0x1c - 0x4];
};

struct UnkType_110546d0
{
    unsigned char unk_0[0x10];
    UnkType_110546d0_Entry* unk_10;
    int unk_14;
};

void Unk_11049920(void* Object, int* Flags);

// Unk_110546d0
void Unk_110546d0(UnkType_110546d0* Record, int* Flags)
{
    UnkType_110546d0_Entry* Entry;
    int Index;

    Entry = Record->unk_10;
    for ( Index = 0; Index < Record->unk_14; Index++, Entry++ )
    {
        Unk_11049920(Entry->unk_0, Flags);
    }
}
