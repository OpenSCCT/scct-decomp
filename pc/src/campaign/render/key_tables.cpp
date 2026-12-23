// key_tables.cpp -- functions at file offsets 0x1a5380 to 0x1c49c0.

// Clears the dword at offset 0x200 of this and returns this. File offset 0x1a5380, VA 0x10aa5380.
// The class and method names are invented; the offsets are the binary's.

class UnkType_10aa5380
{
public:
    UnkType_10aa5380 *UnkMethod_10aa5380();

private:
    unsigned char unk_00[0x200];    // not read by this function
    int unk_200;
};

// UnkType_10aa5380::UnkMethod_10aa5380
UnkType_10aa5380 *UnkType_10aa5380::UnkMethod_10aa5380()
{
    unk_200 = 0;
    return this;
}

// Method at VA 0x10abdbf0: in the table of up to 16 key and float pairs at 0x0, with its count at
// 0x80, lowers the float of Key to Value when Key is present and otherwise appends the pair while
// there is room. The class, member, method and parameter names are invented; the offsets and the
// constant are the binary's.

class UnkType_10abdbf0_Entry
{
public:
    int unk_0;
    float unk_4;
};

class UnkType_10abdbf0
{
public:
    void Unk_10abdbf0(int Key, float Value);

private:
    UnkType_10abdbf0_Entry unk_0[16];
    int unk_80;
};

// UnkType_10abdbf0::Unk_10abdbf0
void UnkType_10abdbf0::Unk_10abdbf0(int Key, float Value)
{
    int i;

    for ( i = 0; i < unk_80; i++ )
    {
        if ( unk_0[i].unk_0 == Key )
        {
            float Old = unk_0[i].unk_4;

            unk_0[i].unk_4 = Old <= Value ? Old : Value;
            return;
        }
    }
    if ( unk_80 != 16 )
    {
        unk_0[unk_80].unk_0 = Key;
        unk_0[unk_80].unk_4 = Value;
        unk_80++;
    }
}

// Method at VA 0x10ac49c0: inserts Value with Key into the table of up to 32 values at 0x0 kept in
// ascending order of their keys at 0x80 (count at 0x100), starting the search from a half or
// quarter of the count, and shifts the later entries up. The class, member, method, parameter and
// local names are invented; the offsets and the constants are the binary's.

class UnkType_10ac49c0
{
public:
    void Unk_10ac49c0(int Value, int Key);

private:
    int unk_0[32];
    int unk_80[32];
    int unk_100;
};

// UnkType_10ac49c0::Unk_10ac49c0
void UnkType_10ac49c0::Unk_10ac49c0(int Value, int Key)
{
    int i = 0;

    if ( unk_100 > 8 )
    {
        if ( Key > unk_80[unk_100 / 2] )
        {
            i = unk_100 / 2;
            if ( unk_100 > 16 && Key > unk_80[i + unk_100 / 4] )
            {
                i += unk_100 / 4;
            }
        }
        else if ( unk_100 > 16 && Key > unk_80[unk_100 / 4] )
        {
            i = unk_100 / 4;
        }
    }
    while ( i < unk_100 && Key > unk_80[i] )
    {
        i++;
    }
    if ( i < 32 )
    {
        int MovedValue = unk_0[i];
        float MovedKey = unk_80[i];

        unk_0[i] = Value;
        unk_80[i] = Key;
        if ( unk_100 < 32 )
        {
            unk_100++;
        }
        for ( i++; i < unk_100; i++ )
        {
            int NextValue = unk_0[i];
            float NextKey = unk_80[i];

            unk_0[i] = MovedValue;
            unk_80[i] = (int)MovedKey;
            MovedValue = NextValue;
            MovedKey = NextKey;
        }
    }
}
