// page_stack.cpp -- functions at file offsets 0x1d55e0 to 0x1d5b10.

// Returns the first dword of the last record in the table at offset 0x24 of this, counting from the
// count at offset 0x28, or -1 when the flag at offset 0x31 is clear, the count is zero or the
// record is null. File offset 0x1d55e0, VA 0x10ad55e0. The class and method names are invented; the
// offsets are the binary's. The types and the meanings are guesses.

class UnkType_10ad55e0Record
{
public:
    int unk_00;
};

class UnkType_10ad55e0
{
public:
    int UnkMethod_10ad55e0();

private:
    unsigned char unk_00[0x24];     // not read by this function
    UnkType_10ad55e0Record **unk_24;
    int unk_28;
    unsigned char unk_2c[0x05];     // not read by this function
    unsigned char unk_31;
};

// UnkType_10ad55e0::UnkMethod_10ad55e0
int UnkType_10ad55e0::UnkMethod_10ad55e0()
{
    if (unk_31 == 0 || unk_28 == 0)
        return -1;
    UnkType_10ad55e0Record *record = unk_24[unk_28 - 1];
    if (record == 0)
        return -1;
    return record->unk_00;
}

// File offset 0x1d5b10, VA 0x10ad5b10: it returns 1 when an entry of the pointer array at offset
// 0x48 (count at 0x4c) points to a first word equal to its argument, else 0. The class, method and
// member names are invented; the offset and the bytes are the binary's.

class UnkType_10ad5b10
{
public:
    unsigned char unk_0[0x48];
    int** unk_48;
    int unk_4c;

    int Unk_10ad5b10(int Key);
};

// UnkType_10ad5b10::Unk_10ad5b10
int UnkType_10ad5b10::Unk_10ad5b10(int Key)
{
    bool Found = false;
    for ( int i = 0; i < unk_4c && !Found; i++ )
    {
        if ( *unk_48[i] == Key )
        {
            Found = true;
        }
    }
    return Found == true;
}
