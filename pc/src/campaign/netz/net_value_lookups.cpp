// net_value_lookups.cpp -- functions at file offsets 0x1e6840 to 0x2034c0.

// File offset 0x1e6840, VA 0x10ae6840: it looks up the 8-byte slot (flag byte, value) of the
// 40-entry ring at offset 0x164 for its argument modulo 40; when the slot is set it copies the
// value to offset 0x158 and returns true. When the argument is at least 20 it clears the flag of
// the slot 20 entries behind. The class, method and member names are invented; the offset and the
// bytes are the binary's.

struct UnkType_10ae6840_Slot
{
    unsigned char unk_0;
    unsigned char unk_1[3];
    int unk_4;
};

class UnkType_10ae6840
{
public:
    unsigned char unk_0[0x158];
    int unk_158;
    unsigned char unk_15c[0x164 - 0x15c];
    UnkType_10ae6840_Slot unk_164[40];

    bool Unk_10ae6840(unsigned int Frame);
};

// UnkType_10ae6840::Unk_10ae6840
bool UnkType_10ae6840::Unk_10ae6840(unsigned int Frame)
{
    bool Result;
    UnkType_10ae6840_Slot& Slot = unk_164[Frame % 40];
    if ( Slot.unk_0 )
    {
        Slot.unk_0 = 1;
        unk_158 = Slot.unk_4;
        Result = true;
    }
    else
    {
        Result = false;
    }
    if ( Frame >= 20 )
    {
        unk_164[( Frame - 20 ) % 40].unk_0 = 0;
    }
    return Result;
}

// File offset 0x1e68c0, VA 0x10ae68c0: it reduces its unsigned argument modulo 40 and returns a
// two-bit mask: bit 0 when the first byte of that 8-byte entry of the array at offset 0x10 is
// nonzero, bit 1 when the first byte of that entry of the array at offset 0x164 is. The class,
// method and member names are invented; the offset and the bytes are the binary's.

struct UnkType_10ae68c0_Entry
{
    unsigned char unk_0;
    unsigned char unk_1[7];
};

class UnkType_10ae68c0
{
public:
    unsigned char unk_0[0x10];
    UnkType_10ae68c0_Entry unk_10[40];
    unsigned char unk_150[0x164 - 0x150];
    UnkType_10ae68c0_Entry unk_164[40];

    int Unk_10ae68c0(unsigned int Index);
};

// UnkType_10ae68c0::Unk_10ae68c0
int UnkType_10ae68c0::Unk_10ae68c0(unsigned int Index)
{
    Index %= 40;
    return ( unk_10[Index].unk_0 != 0 ) | ( unk_164[Index].unk_0 ? 2 : 0 );
}

// Returns whether the flag byte of the entry at index (the argument modulo 40) is nonzero. The
// entries are 8 bytes each, starting at offset 0x10 of this. File offset 0x1ffb90, VA 0x10affb90.
// The class and method names are invented; the offsets are the binary's. The entry layout and the
// meaning of the flag are guesses.

class UnkType_10affb90Entry
{
public:
    unsigned char unk_00;
    unsigned char unk_01[0x07];
};

class UnkType_10affb90
{
public:
    int UnkMethod_10affb90(unsigned int index);

private:
    unsigned char unk_00[0x10];     // not read by this function
    UnkType_10affb90Entry unk_10[40];
};

// UnkType_10affb90::UnkMethod_10affb90
int UnkType_10affb90::UnkMethod_10affb90(unsigned int index)
{
    return unk_10[index % 40].unk_00 != 0;
}

// One leaf function at file offset 0x200000 (VA 0x10b00000). It takes an index into a 40-slot table
// of 8-byte slots at this+0x164. When the slot's flag is set, it sets the flag again, copies the
// slot's dword at +4 into this+0x158 and returns 1; otherwise it returns 0. Either way it then
// clears the flag of the slot 20 indices further on (when the index is 20 or more). The class,
// member and field names are invented; the offsets and the table size are the binary's.

struct UnkSlot_10b00000
{
    unsigned char unk_00;           // the flag
    unsigned char unk_01[3];        // not read by this function
    unsigned int unk_04;
};

class UnkType_10b00000
{
public:
    unsigned char UnkFn_10b00000(unsigned int Index);

private:
    unsigned char unk_00[0x158];    // not read by this function
    unsigned int unk_158;
    unsigned char unk_15c[8];       // not read by this function
    UnkSlot_10b00000 unk_164[40];
};

// UnkType_10b00000::UnkFn_10b00000
unsigned char UnkType_10b00000::UnkFn_10b00000(unsigned int Index)
{
    unsigned char bResult;
    UnkSlot_10b00000 *pSlot = &unk_164[Index % 40];

    if (pSlot->unk_00 != 0) {
        pSlot->unk_00 = 1;
        unk_158 = pSlot->unk_04;
        bResult = 1;
    } else {
        bResult = 0;
    }
    if (Index >= 20) {
        unk_164[(Index - 20) % 40].unk_00 = 0;
    }
    return bResult;
}

// One leaf function at file offset 0x200080 (VA 0x10b00080). It takes an index and returns an int
// whose bit 0 is set when the flag of slot index % 40 of the table at this+0x10 is set, and whose
// bit 1 is set when the flag of the same slot of the table at this+0x164 is set. Both tables hold
// 8-byte slots. The class, member and field names are invented; the offsets and the table size are
// the binary's.

struct UnkSlot_10b00080
{
    unsigned char unk_00;           // the flag
    unsigned char unk_01[3];        // not read by this function
    unsigned int unk_04;            // not read by this function
};

class UnkType_10b00080
{
public:
    int UnkFn_10b00080(unsigned int Index);

private:
    unsigned char unk_00[0x10];     // not read by this function
    UnkSlot_10b00080 unk_10[40];
    unsigned char unk_150[0x14];    // not read by this function
    UnkSlot_10b00080 unk_164[40];
};

// UnkType_10b00080::UnkFn_10b00080
int UnkType_10b00080::UnkFn_10b00080(unsigned int Index)
{
    unsigned int i = Index % 40;
    unsigned char bFirst = unk_10[i].unk_00;
    unsigned char bSecond = unk_164[i].unk_00;
    int result = bFirst != 0;

    result |= (bSecond != 0) ? 2 : 0;
    return result;
}

// Thiscall method at VA 0x10b01d70. Given a pointer to a key, it finds the slot (key modulo 40) in
// the table of 40 slots at 0x4a8, each a flag byte and a 0x18-byte object; when the slot's flag is
// set it sets the flag, destroys the object (destructor at VA 0x10afeef0), clears the flag of the
// slot the key now selects and returns true; otherwise it returns false. The class, method and
// member names are invented.

class UnkType_10afeef0
{
public:
    ~UnkType_10afeef0();

private:
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0c;
    int unk_10;
    int unk_14;
};

struct UnkType_10afeef0_Slot
{
    bool bUsed;
    UnkType_10afeef0 Value;
};

class UnkType_10b01d70
{
public:
    bool Unk_10b01d70(const unsigned int* Key);

private:
    char unk_000[0x4a8];
    UnkType_10afeef0_Slot unk_4a8[40];
};

// UnkType_10b01d70::Unk_10b01d70
bool UnkType_10b01d70::Unk_10b01d70(const unsigned int* Key)
{
    UnkType_10afeef0_Slot& Slot = unk_4a8[*Key % 40];
    if ( Slot.bUsed )
    {
        Slot.bUsed = true;
        Slot.Value.~UnkType_10afeef0();
        unk_4a8[*Key % 40].bUsed = false;
        return true;
    }
    return false;
}

// File offset 0x203040, VA 0x10b03040: it looks up the 8-byte slot (flag byte, value) of the
// 40-entry ring at offset 0x164 for its argument modulo 40; when the slot is set it copies the
// value to offset 0x158 and returns true. When the argument is at least 20 it clears the flag of
// the slot 20 entries behind. The class, method and member names are invented; the offset and the
// bytes are the binary's.

struct UnkType_10b03040_Slot
{
    unsigned char unk_0;
    unsigned char unk_1[3];
    int unk_4;
};

class UnkType_10b03040
{
public:
    unsigned char unk_0[0x158];
    int unk_158;
    unsigned char unk_15c[0x164 - 0x15c];
    UnkType_10b03040_Slot unk_164[40];

    bool Unk_10b03040(unsigned int Frame);
};

// UnkType_10b03040::Unk_10b03040
bool UnkType_10b03040::Unk_10b03040(unsigned int Frame)
{
    bool Result;
    UnkType_10b03040_Slot& Slot = unk_164[Frame % 40];
    if ( Slot.unk_0 )
    {
        Slot.unk_0 = 1;
        unk_158 = Slot.unk_4;
        Result = true;
    }
    else
    {
        Result = false;
    }
    if ( Frame >= 20 )
    {
        unk_164[( Frame - 20 ) % 40].unk_0 = 0;
    }
    return Result;
}

// File offset 0x203160, VA 0x10b03160: it looks up the 8-byte slot (flag byte, value) of the
// 40-entry ring at offset 0x2b8 for its argument modulo 40; when the slot is set it copies the
// value to offset 0x2ac and returns true. When the argument is at least 20 it clears the flag of
// the slot 20 entries behind. The class, method and member names are invented; the offset and the
// bytes are the binary's.

struct UnkType_10b03160_Slot
{
    unsigned char unk_0;
    unsigned char unk_1[3];
    int unk_4;
};

class UnkType_10b03160
{
public:
    unsigned char unk_0[0x2ac];
    int unk_2ac;
    unsigned char unk_2b0[0x2b8 - 0x2b0];
    UnkType_10b03160_Slot unk_2b8[40];

    bool Unk_10b03160(unsigned int Frame);
};

// UnkType_10b03160::Unk_10b03160
bool UnkType_10b03160::Unk_10b03160(unsigned int Frame)
{
    bool Result;
    UnkType_10b03160_Slot& Slot = unk_2b8[Frame % 40];
    if ( Slot.unk_0 )
    {
        Slot.unk_0 = 1;
        unk_2ac = Slot.unk_4;
        Result = true;
    }
    else
    {
        Result = false;
    }
    if ( Frame >= 20 )
    {
        unk_2b8[( Frame - 20 ) % 40].unk_0 = 0;
    }
    return Result;
}

// File offset 0x203280, VA 0x10b03280: it looks up the 8-byte slot (flag byte, value) of the
// 40-entry ring at offset 0x40c for its argument modulo 40; when the slot is set it copies the
// value to offset 0x400 and returns true. When the argument is at least 20 it clears the flag of
// the slot 20 entries behind. The class, method and member names are invented; the offset and the
// bytes are the binary's.

struct UnkType_10b03280_Slot
{
    unsigned char unk_0;
    unsigned char unk_1[3];
    int unk_4;
};

class UnkType_10b03280
{
public:
    unsigned char unk_0[0x400];
    int unk_400;
    unsigned char unk_404[0x40c - 0x404];
    UnkType_10b03280_Slot unk_40c[40];

    bool Unk_10b03280(unsigned int Frame);
};

// UnkType_10b03280::Unk_10b03280
bool UnkType_10b03280::Unk_10b03280(unsigned int Frame)
{
    bool Result;
    UnkType_10b03280_Slot& Slot = unk_40c[Frame % 40];
    if ( Slot.unk_0 )
    {
        Slot.unk_0 = 1;
        unk_400 = Slot.unk_4;
        Result = true;
    }
    else
    {
        Result = false;
    }
    if ( Frame >= 20 )
    {
        unk_40c[( Frame - 20 ) % 40].unk_0 = 0;
    }
    return Result;
}

// File offset 0x2033a0, VA 0x10b033a0: it looks up the 8-byte slot (flag byte, value) of the
// 40-entry ring at offset 0x560 for its argument modulo 40; when the slot is set it copies the
// value to offset 0x554 and returns true. When the argument is at least 20 it clears the flag of
// the slot 20 entries behind. The class, method and member names are invented; the offset and the
// bytes are the binary's.

struct UnkType_10b033a0_Slot
{
    unsigned char unk_0;
    unsigned char unk_1[3];
    int unk_4;
};

class UnkType_10b033a0
{
public:
    unsigned char unk_0[0x554];
    int unk_554;
    unsigned char unk_558[0x560 - 0x558];
    UnkType_10b033a0_Slot unk_560[40];

    bool Unk_10b033a0(unsigned int Frame);
};

// UnkType_10b033a0::Unk_10b033a0
bool UnkType_10b033a0::Unk_10b033a0(unsigned int Frame)
{
    bool Result;
    UnkType_10b033a0_Slot& Slot = unk_560[Frame % 40];
    if ( Slot.unk_0 )
    {
        Slot.unk_0 = 1;
        unk_554 = Slot.unk_4;
        Result = true;
    }
    else
    {
        Result = false;
    }
    if ( Frame >= 20 )
    {
        unk_560[( Frame - 20 ) % 40].unk_0 = 0;
    }
    return Result;
}

// File offset 0x2034c0, VA 0x10b034c0: it looks up the 8-byte slot (flag byte, value) of the
// 40-entry ring at offset 0x6b4 for its argument modulo 40; when the slot is set it copies the
// value to offset 0x6a8 and returns true. When the argument is at least 20 it clears the flag of
// the slot 20 entries behind. The class, method and member names are invented; the offset and the
// bytes are the binary's.

struct UnkType_10b034c0_Slot
{
    unsigned char unk_0;
    unsigned char unk_1[3];
    int unk_4;
};

class UnkType_10b034c0
{
public:
    unsigned char unk_0[0x6a8];
    int unk_6a8;
    unsigned char unk_6ac[0x6b4 - 0x6ac];
    UnkType_10b034c0_Slot unk_6b4[40];

    bool Unk_10b034c0(unsigned int Frame);
};

// UnkType_10b034c0::Unk_10b034c0
bool UnkType_10b034c0::Unk_10b034c0(unsigned int Frame)
{
    bool Result;
    UnkType_10b034c0_Slot& Slot = unk_6b4[Frame % 40];
    if ( Slot.unk_0 )
    {
        Slot.unk_0 = 1;
        unk_6a8 = Slot.unk_4;
        Result = true;
    }
    else
    {
        Result = false;
    }
    if ( Frame >= 20 )
    {
        unk_6b4[( Frame - 20 ) % 40].unk_0 = 0;
    }
    return Result;
}
