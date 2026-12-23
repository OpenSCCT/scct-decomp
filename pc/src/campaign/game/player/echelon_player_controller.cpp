// echelon_player_controller.cpp -- functions at file offsets 0x2bc280 to 0x2d2f40.

// Method at VA 0x10bbc280: makes a function-local static name L"s_Following" on first use (through
// the name constructor at VA 0x10cd4790 with 2) and returns 1 when the object at 0x7c0 is set and
// its method at VA 0x10cd72b0 accepts that name, otherwise 0. The class, member and method names
// are invented; the offset, the string and the addresses are the binary's.

class UnkType_10bbc280_Name
{
public:
    UnkType_10bbc280_Name(const unsigned short* Text, int FindType);

private:
    int unk_00;
};

class UnkType_10bbc280_7c0
{
public:
    int Unk_10cd72b0(const UnkType_10bbc280_Name& Name);
};

class UnkType_10bbc280
{
public:
    int Unk_10bbc280();

private:
    unsigned char unk_00[0x7c0];
    UnkType_10bbc280_7c0* unk_7c0;
};

// UnkType_10bbc280::Unk_10bbc280
int UnkType_10bbc280::Unk_10bbc280()
{
    static UnkType_10bbc280_Name Following(L"s_Following", 2);
    if ( unk_7c0 && unk_7c0->Unk_10cd72b0(Following) )
    {
        return 1;
    }
    return 0;
}

// File offset 0x2bccd0, VA 0x10bbccd0: when its second argument is nonzero it stores its first
// argument at offset 0x614 if that slot is empty and the argument has bit 0x1 set in the byte at
// offset 0x36; otherwise it empties the slot if it holds the first argument. The class, method and
// member names are invented; the offset and the bytes are the binary's.

class UnkType_10bbccd0_Item
{
public:
    unsigned char unk_0[0x36];
    unsigned char unk_36;
};

class UnkType_10bbccd0
{
public:
    unsigned char unk_0[0x614];
    UnkType_10bbccd0_Item* unk_614;

    void Unk_10bbccd0(UnkType_10bbccd0_Item* Item, int Enable);
};

// UnkType_10bbccd0::Unk_10bbccd0
void UnkType_10bbccd0::Unk_10bbccd0(UnkType_10bbccd0_Item* Item, int Enable)
{
    if ( Enable )
    {
        if ( !unk_614 && ( Item->unk_36 & 1 ) )
        {
            unk_614 = Item;
        }
    }
    else if ( unk_614 == Item )
    {
        unk_614 = 0;
    }
}

// File offset 0x2bd180, VA 0x10bbd180: it resets the counter at offset 0x5b4 to zero when it is
// nonzero and bit 0x40 of the flags at offset 0x398 is clear, then increments the counter and sets
// that bit. The class, method and member names are invented; the offset and the bytes are the
// binary's.

class UnkType_10bbd180
{
public:
    unsigned char unk_0[0x398];
    int unk_398;
    unsigned char unk_39c[0x5b4 - 0x39c];
    int unk_5b4;

    void Unk_10bbd180();
};

// UnkType_10bbd180::Unk_10bbd180
void UnkType_10bbd180::Unk_10bbd180()
{
    if ( unk_5b4 && !( unk_398 & 0x40 ) )
    {
        unk_5b4 = 0;
    }
    unk_5b4++;
    unk_398 |= 0x40;
}

// Method at VA 0x10bc4670 of an array (data pointer, count) of 12-byte strings, taking a string:
// returns the index of the first element the function at VA 0x10ccae30 reports equal to it (each
// string read as its characters, or L"" when its count is zero), or -1. The class, member and
// method names are invented; the offsets and the address are the binary's.

int Unk_10ccae30(const unsigned short* First, const unsigned short* Second);

class UnkType_10bc4670_String
{
public:
    const unsigned short* operator*() const
    {
        return unk_04 ? unk_00 : L"";
    }

    unsigned short* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_10bc4670
{
public:
    int Unk_10bc4670(const UnkType_10bc4670_String& Text);

private:
    UnkType_10bc4670_String* unk_00;
    int unk_04;
};

// UnkType_10bc4670::Unk_10bc4670
int UnkType_10bc4670::Unk_10bc4670(const UnkType_10bc4670_String& Text)
{
    for ( int Index = 0; Index < unk_04; Index++ )
    {
        const UnkType_10bc4670_String& Entry = unk_00[Index];
        if ( !Unk_10ccae30(*Entry, *Text) )
        {
            return Index;
        }
    }
    return -1;
}

// A member function at VA 0x10bd2f40 that takes the object returned by the member at VA 0x10a037c0
// and returns bit 2 of its flags at 0x984, or 0 when there is none. The class, method and member
// names are invented; the offsets and addresses are the binary's.

class UnkType_10a037c0_Result
{
public:
    unsigned char unk_000[0x984];
    unsigned int unk_984;
};

class UnkType_10bd2f40
{
public:
    UnkType_10a037c0_Result* Unk_10a037c0();
    unsigned int Unk_10bd2f40();
};

// UnkType_10bd2f40::Unk_10bd2f40
unsigned int UnkType_10bd2f40::Unk_10bd2f40()
{
    UnkType_10a037c0_Result* Result = Unk_10a037c0();
    if ( Result )
    {
        return ( Result->unk_984 >> 2 ) & 1;
    }
    return 0;
}
