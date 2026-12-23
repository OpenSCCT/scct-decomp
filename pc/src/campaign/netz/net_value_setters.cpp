// net_value_setters.cpp -- functions at file offsets 0x1371c0 to 0x203420.

// Returns true at once when the flag at offset 0x144 of this is set and the dword at offset 0x140
// equals the value the second argument points to. Otherwise it records the flag and the value,
// stores the value in the entry chosen by the first argument modulo 40, and returns true. File
// offset 0x1371c0, VA 0x10a371c0. The class and method names are invented; the offsets are the
// binary's, and the types of the arguments are guesses.

class UnkEntry_10a371c0
{
public:
    unsigned char unk_00;
    int unk_04;
};

class UnkType_10a371c0
{
public:
    bool UnkMethod_10a371c0(unsigned int *Index, int *Value);

private:
    UnkEntry_10a371c0 unk_00[40];
    int unk_140;
    unsigned char unk_144;
};

// UnkType_10a371c0::UnkMethod_10a371c0
bool UnkType_10a371c0::UnkMethod_10a371c0(unsigned int *Index, int *Value)
{
    UnkEntry_10a371c0 *entry;

    if ( unk_144 != 0 && unk_140 == *Value )
    {
        return true;
    }
    unk_144 = 1;
    unk_140 = *Value;
    entry = &unk_00[ *Index % 40 ];
    entry->unk_00 = 1;
    entry->unk_04 = *Value;
    return true;
}

// File offset 0x1a2120, VA 0x10aa2120: Unless the flag byte at offset 0x144 is set and the float at
// offset 0x140 already equals the float its second argument points to, it records that float at
// offset 0x140, sets the flag, and stores it as the set value of the slot of the 40-entry ring at
// offset 0 for the word its first argument points to, modulo 40. It returns true. The class, method
// and member names are invented; the offset and the bytes are the binary's.

struct UnkType_10aa2120_Slot
{
    unsigned char unk_0;
    unsigned char unk_1[3];
    float unk_4;
};

class UnkType_10aa2120
{
public:
    UnkType_10aa2120_Slot unk_0[40];
    float unk_140;
    unsigned char unk_144;

    bool Unk_10aa2120(const unsigned int& Frame, const float& Value);
};

// UnkType_10aa2120::Unk_10aa2120
bool UnkType_10aa2120::Unk_10aa2120(const unsigned int& Frame, const float& Value)
{
    if ( !unk_144 || unk_140 != Value )
    {
        unk_144 = 1;
        unk_140 = Value;
        UnkType_10aa2120_Slot& Slot = unk_0[Frame % 40];
        Slot.unk_0 = 1;
        Slot.unk_4 = Value;
    }
    return true;
}

// File offset 0x1e67b0, VA 0x10ae67b0: Unless the flag byte at offset 0x2a8 is set and the word at
// offset 0x2a4 already equals the word its first argument points to, it records that word at offset
// 0x2a4, sets the flag, and stores it as the set value of the slot of the 40-entry ring at offset
// 0x164 for its second argument modulo 40. The class, method and member names are invented; the
// offset and the bytes are the binary's.

struct UnkType_10ae67b0_Slot
{
    unsigned char unk_0;
    unsigned char unk_1[3];
    int unk_4;
};

class UnkType_10ae67b0
{
public:
    unsigned char unk_0[0x164];
    UnkType_10ae67b0_Slot unk_164[40];
    int unk_2a4;
    unsigned char unk_2a8;

    void Unk_10ae67b0(const int& Value, unsigned int Frame);
};

// UnkType_10ae67b0::Unk_10ae67b0
void UnkType_10ae67b0::Unk_10ae67b0(const int& Value, unsigned int Frame)
{
    if ( !unk_2a8 || unk_2a4 != Value )
    {
        unk_2a8 = 1;
        unk_2a4 = Value;
        UnkType_10ae67b0_Slot& Slot = unk_164[Frame % 40];
        Slot.unk_0 = 1;
        Slot.unk_4 = Value;
    }
}

// File offset 0x1ffe70, VA 0x10affe70: Unless the flag byte at offset 0x154 is set and the float at
// offset 0x150 already equals the float its first argument points to, it records that float at
// offset 0x150, sets the flag, and stores it as the set value of the slot of the 40-entry ring at
// offset 0x10 for its second argument modulo 40. The class, method and member names are invented;
// the offset and the bytes are the binary's.

struct UnkType_10affe70_Slot
{
    unsigned char unk_0;
    unsigned char unk_1[3];
    float unk_4;
};

class UnkType_10affe70
{
public:
    unsigned char unk_0[0x10];
    UnkType_10affe70_Slot unk_10[40];
    float unk_150;
    unsigned char unk_154;

    void Unk_10affe70(const float& Value, unsigned int Frame);
};

// UnkType_10affe70::Unk_10affe70
void UnkType_10affe70::Unk_10affe70(const float& Value, unsigned int Frame)
{
    if ( !unk_154 || unk_150 != Value )
    {
        unk_154 = 1;
        unk_150 = Value;
        UnkType_10affe70_Slot& Slot = unk_10[Frame % 40];
        Slot.unk_0 = 1;
        Slot.unk_4 = Value;
    }
}

// File offset 0x1fff60, VA 0x10afff60: Unless the flag byte at offset 0x2a8 is set and the float at
// offset 0x2a4 already equals the float its first argument points to, it records that float at
// offset 0x2a4, sets the flag, and stores it as the set value of the slot of the 40-entry ring at
// offset 0x164 for its second argument modulo 40. The class, method and member names are invented;
// the offset and the bytes are the binary's.

struct UnkType_10afff60_Slot
{
    unsigned char unk_0;
    unsigned char unk_1[3];
    float unk_4;
};

class UnkType_10afff60
{
public:
    unsigned char unk_0[0x164];
    UnkType_10afff60_Slot unk_164[40];
    float unk_2a4;
    unsigned char unk_2a8;

    void Unk_10afff60(const float& Value, unsigned int Frame);
};

// UnkType_10afff60::Unk_10afff60
void UnkType_10afff60::Unk_10afff60(const float& Value, unsigned int Frame)
{
    if ( !unk_2a8 || unk_2a4 != Value )
    {
        unk_2a8 = 1;
        unk_2a4 = Value;
        UnkType_10afff60_Slot& Slot = unk_164[Frame % 40];
        Slot.unk_0 = 1;
        Slot.unk_4 = Value;
    }
}

// File offset 0x202eb0, VA 0x10b02eb0: Unless the flag byte at offset 0x154 is set and the float at
// offset 0x150 already equals the float its first argument points to, it records that float at
// offset 0x150, sets the flag, and stores it as the set value of the slot of the 40-entry ring at
// offset 0x10 for its second argument modulo 40. The class, method and member names are invented;
// the offset and the bytes are the binary's.

struct UnkType_10b02eb0_Slot
{
    unsigned char unk_0;
    unsigned char unk_1[3];
    float unk_4;
};

class UnkType_10b02eb0
{
public:
    unsigned char unk_0[0x10];
    UnkType_10b02eb0_Slot unk_10[40];
    float unk_150;
    unsigned char unk_154;

    void Unk_10b02eb0(const float& Value, unsigned int Frame);
};

// UnkType_10b02eb0::Unk_10b02eb0
void UnkType_10b02eb0::Unk_10b02eb0(const float& Value, unsigned int Frame)
{
    if ( !unk_154 || unk_150 != Value )
    {
        unk_154 = 1;
        unk_150 = Value;
        UnkType_10b02eb0_Slot& Slot = unk_10[Frame % 40];
        Slot.unk_0 = 1;
        Slot.unk_4 = Value;
    }
}

// File offset 0x202fa0, VA 0x10b02fa0: Unless the flag byte at offset 0x2a8 is set and the float at
// offset 0x2a4 already equals the float its first argument points to, it records that float at
// offset 0x2a4, sets the flag, and stores it as the set value of the slot of the 40-entry ring at
// offset 0x164 for its second argument modulo 40. The class, method and member names are invented;
// the offset and the bytes are the binary's.

struct UnkType_10b02fa0_Slot
{
    unsigned char unk_0;
    unsigned char unk_1[3];
    float unk_4;
};

class UnkType_10b02fa0
{
public:
    unsigned char unk_0[0x164];
    UnkType_10b02fa0_Slot unk_164[40];
    float unk_2a4;
    unsigned char unk_2a8;

    void Unk_10b02fa0(const float& Value, unsigned int Frame);
};

// UnkType_10b02fa0::Unk_10b02fa0
void UnkType_10b02fa0::Unk_10b02fa0(const float& Value, unsigned int Frame)
{
    if ( !unk_2a8 || unk_2a4 != Value )
    {
        unk_2a8 = 1;
        unk_2a4 = Value;
        UnkType_10b02fa0_Slot& Slot = unk_164[Frame % 40];
        Slot.unk_0 = 1;
        Slot.unk_4 = Value;
    }
}

// File offset 0x2030c0, VA 0x10b030c0: Unless the flag byte at offset 0x3fc is set and the float at
// offset 0x3f8 already equals the float its first argument points to, it records that float at
// offset 0x3f8, sets the flag, and stores it as the set value of the slot of the 40-entry ring at
// offset 0x2b8 for its second argument modulo 40. The class, method and member names are invented;
// the offset and the bytes are the binary's.

struct UnkType_10b030c0_Slot
{
    unsigned char unk_0;
    unsigned char unk_1[3];
    float unk_4;
};

class UnkType_10b030c0
{
public:
    unsigned char unk_0[0x2b8];
    UnkType_10b030c0_Slot unk_2b8[40];
    float unk_3f8;
    unsigned char unk_3fc;

    void Unk_10b030c0(const float& Value, unsigned int Frame);
};

// UnkType_10b030c0::Unk_10b030c0
void UnkType_10b030c0::Unk_10b030c0(const float& Value, unsigned int Frame)
{
    if ( !unk_3fc || unk_3f8 != Value )
    {
        unk_3fc = 1;
        unk_3f8 = Value;
        UnkType_10b030c0_Slot& Slot = unk_2b8[Frame % 40];
        Slot.unk_0 = 1;
        Slot.unk_4 = Value;
    }
}

// File offset 0x2031e0, VA 0x10b031e0: Unless the flag byte at offset 0x550 is set and the float at
// offset 0x54c already equals the float its first argument points to, it records that float at
// offset 0x54c, sets the flag, and stores it as the set value of the slot of the 40-entry ring at
// offset 0x40c for its second argument modulo 40. The class, method and member names are invented;
// the offset and the bytes are the binary's.

struct UnkType_10b031e0_Slot
{
    unsigned char unk_0;
    unsigned char unk_1[3];
    float unk_4;
};

class UnkType_10b031e0
{
public:
    unsigned char unk_0[0x40c];
    UnkType_10b031e0_Slot unk_40c[40];
    float unk_54c;
    unsigned char unk_550;

    void Unk_10b031e0(const float& Value, unsigned int Frame);
};

// UnkType_10b031e0::Unk_10b031e0
void UnkType_10b031e0::Unk_10b031e0(const float& Value, unsigned int Frame)
{
    if ( !unk_550 || unk_54c != Value )
    {
        unk_550 = 1;
        unk_54c = Value;
        UnkType_10b031e0_Slot& Slot = unk_40c[Frame % 40];
        Slot.unk_0 = 1;
        Slot.unk_4 = Value;
    }
}

// File offset 0x203300, VA 0x10b03300: Unless the flag byte at offset 0x6a4 is set and the float at
// offset 0x6a0 already equals the float its first argument points to, it records that float at
// offset 0x6a0, sets the flag, and stores it as the set value of the slot of the 40-entry ring at
// offset 0x560 for its second argument modulo 40. The class, method and member names are invented;
// the offset and the bytes are the binary's.

struct UnkType_10b03300_Slot
{
    unsigned char unk_0;
    unsigned char unk_1[3];
    float unk_4;
};

class UnkType_10b03300
{
public:
    unsigned char unk_0[0x560];
    UnkType_10b03300_Slot unk_560[40];
    float unk_6a0;
    unsigned char unk_6a4;

    void Unk_10b03300(const float& Value, unsigned int Frame);
};

// UnkType_10b03300::Unk_10b03300
void UnkType_10b03300::Unk_10b03300(const float& Value, unsigned int Frame)
{
    if ( !unk_6a4 || unk_6a0 != Value )
    {
        unk_6a4 = 1;
        unk_6a0 = Value;
        UnkType_10b03300_Slot& Slot = unk_560[Frame % 40];
        Slot.unk_0 = 1;
        Slot.unk_4 = Value;
    }
}

// File offset 0x203420, VA 0x10b03420: Unless the flag byte at offset 0x7f8 is set and the float at
// offset 0x7f4 already equals the float its first argument points to, it records that float at
// offset 0x7f4, sets the flag, and stores it as the set value of the slot of the 40-entry ring at
// offset 0x6b4 for its second argument modulo 40. The class, method and member names are invented;
// the offset and the bytes are the binary's.

struct UnkType_10b03420_Slot
{
    unsigned char unk_0;
    unsigned char unk_1[3];
    float unk_4;
};

class UnkType_10b03420
{
public:
    unsigned char unk_0[0x6b4];
    UnkType_10b03420_Slot unk_6b4[40];
    float unk_7f4;
    unsigned char unk_7f8;

    void Unk_10b03420(const float& Value, unsigned int Frame);
};

// UnkType_10b03420::Unk_10b03420
void UnkType_10b03420::Unk_10b03420(const float& Value, unsigned int Frame)
{
    if ( !unk_7f8 || unk_7f4 != Value )
    {
        unk_7f8 = 1;
        unk_7f4 = Value;
        UnkType_10b03420_Slot& Slot = unk_6b4[Frame % 40];
        Slot.unk_0 = 1;
        Slot.unk_4 = Value;
    }
}
