// ai_pawn.cpp -- functions at file offsets 0x27bb80 to 0x31df70.

// File offset 0x27bb80, VA 0x10b7bb80: it sets bit field 17 of the word at offset 0x2b0, stores its
// argument at offset 0x984, clears the words at offsets 0x988 and 0x98c and clears bit field 30 of
// the word at offset 0x748. The class, method and member names are invented; the offset and the
// bytes are the binary's.

class UnkType_10b7bb80
{
public:
    unsigned char unk_0[0x2b0];
    unsigned int unk_2b0_0 : 17;
    unsigned int unk_2b0_17 : 1;
    unsigned char unk_2b4[0x748 - 0x2b4];
    unsigned int unk_748_0 : 30;
    unsigned int unk_748_30 : 1;
    unsigned char unk_74c[0x984 - 0x74c];
    int unk_984;
    int unk_988;
    int unk_98c;

    void Unk_10b7bb80(int Value);
};

// UnkType_10b7bb80::Unk_10b7bb80
void UnkType_10b7bb80::Unk_10b7bb80(int Value)
{
    unk_2b0_17 = 1;
    unk_984 = Value;
    unk_988 = 0;
    unk_748_30 = 0;
    unk_98c = 0;
}

// Method at VA 0x10c189e0: with Phase advanced by 0.1 and wrapped below 1, and Margin 0.35 of
// Distance over 50 when Distance is below 50 (else 0), returns whether Phase is below 0.1 or above
// 0.95 less Margin when Wide is set, and otherwise whether it lies above 0.45 less Margin and below
// 0.6. The object is not read. The class, method, parameter and local names are invented; the
// constants are the binary's.

class UnkType_10c189e0
{
public:
    int Unk_10c189e0(float Phase, int Wide, float Distance);
};

// UnkType_10c189e0::Unk_10c189e0
int UnkType_10c189e0::Unk_10c189e0(float Phase, int Wide, float Distance)
{
    float Margin;

    Phase += 0.1f;
    if ( Phase >= 1.0f )
    {
        Phase -= 1.0f;
    }
    Margin = 0.0f;
    if ( Distance < 50.0f )
    {
        Margin = Distance * 0.02f * 0.35;
    }
    if ( Wide )
    {
        if ( Phase < 0.1f || Phase > 0.95f - Margin )
        {
            return 1;
        }
    }
    else if ( Phase < 0.6f && Phase > 0.45f - Margin )
    {
        return 1;
    }
    return 0;
}

// File offset 0x318ec0, VA 0x10c18ec0: it exchanges two entries, chosen by its two index arguments,
// of the pointer-sized array whose data pointer is at offset 0x9ac. The class, method and member
// names are invented; the offset and the bytes are the binary's.

class UnkType_10c18ec0
{
public:
    unsigned char unk_0[0x9ac];
    int* unk_9ac;

    void SwapUnk9ac(int First, int Second);
};

// UnkType_10c18ec0::SwapUnk9ac
void UnkType_10c18ec0::SwapUnk9ac(int First, int Second)
{
    int Temp = unk_9ac[First];
    unk_9ac[First] = unk_9ac[Second];
    unk_9ac[Second] = Temp;
}

// File offset 0x318ef0, VA 0x10c18ef0: for each of the three 0x24-byte entries at offset 0x448
// whose first two words equal its two arguments, it clears the second word. The class, method and
// member names are invented; the offset and the bytes are the binary's.

struct UnkType_10c18ef0_Entry
{
    int unk_0;
    int unk_4;
    unsigned char unk_8[0x24 - 0x8];
};

class UnkType_10c18ef0
{
public:
    unsigned char unk_0[0x448];
    UnkType_10c18ef0_Entry unk_448[3];

    void Unk_10c18ef0(int First, int Second);
};

// UnkType_10c18ef0::Unk_10c18ef0
void UnkType_10c18ef0::Unk_10c18ef0(int First, int Second)
{
    if ( unk_448[0].unk_0 == First && unk_448[0].unk_4 == Second )
    {
        unk_448[0].unk_4 = 0;
    }
    if ( unk_448[1].unk_0 == First && unk_448[1].unk_4 == Second )
    {
        unk_448[1].unk_4 = 0;
    }
    if ( unk_448[2].unk_0 == First && unk_448[2].unk_4 == Second )
    {
        unk_448[2].unk_4 = 0;
    }
}

// A member function at VA 0x10c1df50 that passes a reference to its argument to the member at VA
// 0x10c1def0 of the object at 0x9ac. The class, method and member names are invented; the offsets
// and addresses are the binary's.

class UnkType_10c1def0
{
public:
    void Unk_10c1def0(const int& Value);
};

class UnkType_10c1df50
{
public:
    void Unk_10c1df50(int Value);

private:
    unsigned char unk_000[0x9ac];
    UnkType_10c1def0 unk_9ac;
};

// UnkType_10c1df50::Unk_10c1df50
void UnkType_10c1df50::Unk_10c1df50(int Value)
{
    unk_9ac.Unk_10c1def0(Value);
}

// A member function at VA 0x10c1df70 that returns, by value, a copy (constructor at VA 0x10c1db40)
// of the member at 0x9ac. The class, method and member names are invented; the offsets and
// addresses are the binary's.

class UnkType_10c1db40
{
public:
    UnkType_10c1db40(const UnkType_10c1db40& Other);
};

class UnkType_10c1df70
{
public:
    UnkType_10c1db40 Unk_10c1df70();

private:
    unsigned char unk_000[0x9ac];
    UnkType_10c1db40 unk_9ac;
};

// UnkType_10c1df70::Unk_10c1df70
UnkType_10c1db40 UnkType_10c1df70::Unk_10c1df70()
{
    return unk_9ac;
}
