// sim_station_settings.cpp -- functions at file offsets 0x4f8a40 to 0x4f9000.

// Method at VA 0x10df8a40: when the member at 0x08 of its first argument matches one of the names
// L"MaxRTT" or L"MinBandwidth" or L"StepFrequency" (method at VA 0x10d7d020), formats the matching
// member (0x04 for MaxRTT, 0xb0 for MinBandwidth, 0x204 for StepFrequency) with L"%d" into its
// second argument (function at VA 0x10d7d200) and returns true; otherwise returns false. The class,
// method and member names are invented; the strings, the offsets and the addresses are the
// binary's.

class UnkType_10df8a40_Name
{
public:
    UnkType_10df8a40_Name(const unsigned short* Text);
    ~UnkType_10df8a40_Name();

    int unk_00;
};

class UnkType_10df8a40_Key
{
public:
    bool Unk_10d7d020(const UnkType_10df8a40_Name& Name);
};

class UnkType_10df8a40_Arg
{
public:
    unsigned char unk_00[0x08];
    UnkType_10df8a40_Key unk_08;
};

int Unk_10d7d200(unsigned short* Out, const unsigned short* Format, ...);

class UnkType_10df8a40
{
public:
    bool Unk_10df8a40(UnkType_10df8a40_Arg* Arg, unsigned short* Out);

    unsigned char unk_00[0x04];
    unsigned short unk_04;
    unsigned char unk_06[0xb0 - 0x06];
    int unk_b0;
    unsigned char unk_b4[0x204 - 0xb4];
    unsigned short unk_204;
};

// UnkType_10df8a40::Unk_10df8a40
bool UnkType_10df8a40::Unk_10df8a40(UnkType_10df8a40_Arg* Arg, unsigned short* Out)
{
    if ( Arg->unk_08.Unk_10d7d020(UnkType_10df8a40_Name(L"MaxRTT")) )
    {
        Unk_10d7d200(Out, L"%d", unk_04);
        return true;
    }
    if ( Arg->unk_08.Unk_10d7d020(UnkType_10df8a40_Name(L"MinBandwidth")) )
    {
        Unk_10d7d200(Out, L"%d", unk_b0);
        return true;
    }
    if ( Arg->unk_08.Unk_10d7d020(UnkType_10df8a40_Name(L"StepFrequency")) )
    {
        Unk_10d7d200(Out, L"%d", unk_204);
        return true;
    }
    return false;
}

// Method at VA 0x10df8b30: writes the sixteen-bit value at 0x04, the word at 0xb0 and the
// sixteen-bit value at 0x204 to the stream that is its first argument (methods at VA 0x10d9e810 and
// 0x10d9e850). The class, method, member and parameter names are invented; the offsets and the
// addresses are the binary's.

class UnkType_10df8b30_Writer
{
public:
    void Unk_10d9e810(unsigned short Value);
    void Unk_10d9e850(int Value);
};

class UnkType_10df8b30
{
public:
    void Unk_10df8b30(UnkType_10df8b30_Writer* Writer, int Arg1, int Arg2, int Arg3);

    unsigned char unk_00[0x04];
    unsigned short unk_04;
    unsigned char unk_06[0xb0 - 0x06];
    int unk_b0;
    unsigned char unk_b4[0x204 - 0xb4];
    unsigned short unk_204;
};

// UnkType_10df8b30::Unk_10df8b30
void UnkType_10df8b30::Unk_10df8b30(UnkType_10df8b30_Writer* Writer, int Arg1, int Arg2, int Arg3)
{
    Writer->Unk_10d9e810(unk_04);
    Writer->Unk_10d9e850(unk_b0);
    Writer->Unk_10d9e810(unk_204);
}

// File offset 0x4f8c00, VA 0x10df8c00: when the halfword Id differs from the last one kept at 0xaa
// (or none is kept, byte at 0xac clear) it keeps Id and marks slot Index modulo 40 of the four-byte
// entries at 0xa with a set byte and Id. The class, method, structure, member and parameter names
// are invented; the offsets and the bytes are the binary's.

struct UnkType_10df8c00_Slot
{
    unsigned char unk_0;
    unsigned char unk_1;
    unsigned short unk_2;
};

class UnkType_10df8c00
{
public:
    void Unk_10df8c00(const unsigned short& Id, unsigned int Index);

    unsigned char unk_0[0xa];
    UnkType_10df8c00_Slot unk_a[40];
    unsigned short unk_aa;
    unsigned char unk_ac;
};

// UnkType_10df8c00::Unk_10df8c00
void UnkType_10df8c00::Unk_10df8c00(const unsigned short& Id, unsigned int Index)
{
    if ( unk_ac == 0 || unk_aa != Id )
    {
        UnkType_10df8c00_Slot* Slot;

        unk_ac = 1;
        unk_aa = Id;
        Slot = &unk_a[Index % 40];
        Slot->unk_0 = 1;
        Slot->unk_2 = Id;
    }
}

// File offset 0x4f8cf0, VA 0x10df8cf0: when the word Id differs from the last one kept at 0x1fc (or
// none is kept, byte at 0x200 clear) it keeps Id and marks slot Index modulo 40 of the eight-byte
// entries at 0xbc with a set byte and Id. The class, method, structure, member and parameter names
// are invented; the offsets and the bytes are the binary's.

struct UnkType_10df8cf0_Slot
{
    unsigned char unk_0;
    unsigned char unk_1[3];
    int unk_4;
};

class UnkType_10df8cf0
{
public:
    void Unk_10df8cf0(const int& Id, unsigned int Index);

    unsigned char unk_0[0xbc];
    UnkType_10df8cf0_Slot unk_bc[40];
    int unk_1fc;
    unsigned char unk_200;
};

// UnkType_10df8cf0::Unk_10df8cf0
void UnkType_10df8cf0::Unk_10df8cf0(const int& Id, unsigned int Index)
{
    if ( unk_200 == 0 || unk_1fc != Id )
    {
        UnkType_10df8cf0_Slot* Slot;

        unk_200 = 1;
        unk_1fc = Id;
        Slot = &unk_bc[Index % 40];
        Slot->unk_0 = 1;
        Slot->unk_4 = Id;
    }
}

// File offset 0x4f8d80, VA 0x10df8d80: if slot Index modulo 40 of the eight-byte entries at 0xbc is
// marked it copies the slot's word to 0xb0 and returns true; either way it clears the mark of the
// slot twenty behind once Index has reached 20. The class, method, structure, member and parameter
// names are invented; the offsets and the bytes are the binary's.

struct UnkType_10df8d80_Slot
{
    unsigned char unk_0;
    unsigned char unk_1[3];
    int unk_4;
};

class UnkType_10df8d80
{
public:
    bool Unk_10df8d80(unsigned int Index);

    unsigned char unk_0[0xb0];
    int unk_b0;
    unsigned char unk_b4[0x8];
    UnkType_10df8d80_Slot unk_bc[40];
};

// UnkType_10df8d80::Unk_10df8d80
bool UnkType_10df8d80::Unk_10df8d80(unsigned int Index)
{
    UnkType_10df8d80_Slot* Slot = &unk_bc[Index % 40];
    bool Found;

    if ( Slot->unk_0 != 0 )
    {
        Slot->unk_0 = 1;
        unk_b0 = Slot->unk_4;
        Found = true;
    }
    else
    {
        Found = false;
    }
    if ( Index >= 20 )
    {
        unk_bc[( Index - 20 ) % 40].unk_0 = 0;
    }
    return Found;
}

// File offset 0x4f8e00, VA 0x10df8e00: when the halfword Id differs from the last one kept at 0x2aa
// (or none is kept, byte at 0x2ac clear) it keeps Id and marks slot Index modulo 40 of the
// four-byte entries at 0x20a with a set byte and Id. The class, method, structure, member and
// parameter names are invented; the offsets and the bytes are the binary's.

struct UnkType_10df8e00_Slot
{
    unsigned char unk_0;
    unsigned char unk_1;
    unsigned short unk_2;
};

class UnkType_10df8e00
{
public:
    void Unk_10df8e00(const unsigned short& Id, unsigned int Index);

    unsigned char unk_0[0x20a];
    UnkType_10df8e00_Slot unk_20a[40];
    unsigned short unk_2aa;
    unsigned char unk_2ac;
};

// UnkType_10df8e00::Unk_10df8e00
void UnkType_10df8e00::Unk_10df8e00(const unsigned short& Id, unsigned int Index)
{
    if ( unk_2ac == 0 || unk_2aa != Id )
    {
        UnkType_10df8e00_Slot* Slot;

        unk_2ac = 1;
        unk_2aa = Id;
        Slot = &unk_20a[Index % 40];
        Slot->unk_0 = 1;
        Slot->unk_2 = Id;
    }
}

// File offset 0x4f8ea0, VA 0x10df8ea0: if slot Index modulo 40 of the four-byte entries at 0x20a is
// marked it copies the slot's halfword to 0x204 and returns true; either way it clears the mark of
// the slot twenty behind once Index has reached 20. The class, method, structure, member and
// parameter names are invented; the offsets and the bytes are the binary's.

struct UnkType_10df8ea0_Slot
{
    unsigned char unk_0;
    unsigned char unk_1;
    unsigned short unk_2;
};

class UnkType_10df8ea0
{
public:
    bool Unk_10df8ea0(unsigned int Index);

    unsigned char unk_0[0x204];
    unsigned short unk_204;
    unsigned char unk_206[0x4];
    UnkType_10df8ea0_Slot unk_20a[40];
};

// UnkType_10df8ea0::Unk_10df8ea0
bool UnkType_10df8ea0::Unk_10df8ea0(unsigned int Index)
{
    UnkType_10df8ea0_Slot* Slot = &unk_20a[Index % 40];
    bool Found;

    if ( Slot->unk_0 != 0 )
    {
        Slot->unk_0 = 1;
        unk_204 = Slot->unk_2;
        Found = true;
    }
    else
    {
        Found = false;
    }
    if ( Index >= 20 )
    {
        unk_20a[( Index - 20 ) % 40].unk_0 = 0;
    }
    return Found;
}

// Method at VA 0x10df9000: for each of the flags 1, 2 and 4 that is set, reads a value from its
// first argument (methods at VA 0x10d9dd50 and 0x10d9df90) and passes it with its last argument to
// the methods at VA 0x10df8e00, 0x10df8c00 and 0x10df8cf0. The class, method and parameter names
// are invented; the flags and the addresses are the binary's.

class UnkType_10df9000_Reader
{
public:
    void Unk_10d9dd50(int* Value);
    void Unk_10d9df90(int* Value);
};

class UnkType_10df9000
{
public:
    void Unk_10df9000(UnkType_10df9000_Reader* Reader, unsigned char Flags, int Arg);
    void Unk_10df8e00(int* Value, int Arg);
    void Unk_10df8c00(int* Value, int Arg);
    void Unk_10df8cf0(int* Value, int Arg);
};

// UnkType_10df9000::Unk_10df9000
void UnkType_10df9000::Unk_10df9000(UnkType_10df9000_Reader* Reader, unsigned char Flags, int Arg)
{
    if ( Flags & 1 )
    {
        int Value;
        Reader->Unk_10d9dd50(&Value);
        Unk_10df8e00(&Value, Arg);
    }
    if ( Flags & 2 )
    {
        int Value;
        Reader->Unk_10d9dd50(&Value);
        Unk_10df8c00(&Value, Arg);
    }
    if ( Flags & 4 )
    {
        int Value;
        Reader->Unk_10d9df90(&Value);
        Unk_10df8cf0(&Value, Arg);
    }
}
