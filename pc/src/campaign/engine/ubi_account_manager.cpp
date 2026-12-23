// ubi_account_manager.cpp -- functions at file offsets 0x12b350 to 0x12b560.

// Returns the dword at offset 0x2c of this when it is not -1 and bit 0x01 of the byte at offset
// 0x28 is set, otherwise -1. File offset 0x12b350, VA 0x10a2b350. The class and method names are
// invented; the offsets are the binary's.

class UnkType_10a2b350
{
public:
    int GetUnk2CIfFlag28();

private:
    unsigned char unk_00[0x28];     // not read by this function
    unsigned char unk_28;           // bit 0x01 is tested
    unsigned char unk_29[3];        // not read by this function
    int unk_2c;
};

// UnkType_10a2b350::GetUnk2CIfFlag28
int UnkType_10a2b350::GetUnk2CIfFlag28()
{
    if ( unk_2c != -1 && ( unk_28 & 1 ) )
    {
        return unk_2c;
    }
    return -1;
}

// Returns bit 0 of the dword at offset 0x18 of entry Index, where the entries are 0x1c bytes each
// and the array is at offset 0x34 of this. File offset 0x12b560, VA 0x10a2b560. The class and
// method names are invented; the offsets are the binary's, and the element type is a guess.

class UnkEntry_10a2b560;

class UnkType_10a2b560
{
public:
    int GetUnk34Entry18Bit0(int Index);

private:
    unsigned char unk_00[0x34];     // not read by this function
    UnkEntry_10a2b560 *unk_34;      // guess: array of entries
};

class UnkEntry_10a2b560
{
public:
    unsigned char unk_00[0x18];     // not read by this function
    int unk_18;
};

// UnkType_10a2b560::GetUnk34Entry18Bit0
int UnkType_10a2b560::GetUnk34Entry18Bit0(int Index)
{
    return unk_34[Index].unk_18 & 1;
}
