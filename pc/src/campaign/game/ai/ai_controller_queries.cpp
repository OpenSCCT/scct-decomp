// ai_controller_queries.cpp -- functions at file offsets 0x29d220 to 0x2b34b0.

// Method at VA 0x10b9d220: makes two function-local static names on first use (L"s_Jump" and
// L"s_Groggy", through the name constructor at VA 0x10cd4790 with 2) and returns 1 when the method
// at VA 0x10c300f0 of the object at 0xa88 returns nonzero, this object's method at VA 0x10cd72b0
// accepts either name, or bit 1 of the word at 0x514 is set; otherwise 0. The class, member and
// method names are invented; the offsets, the strings and the addresses are the binary's.

class UnkType_10b9d220_Name
{
public:
    UnkType_10b9d220_Name(const unsigned short* Text, int FindType);

private:
    int unk_00;
};

class UnkType_10b9d220_a88
{
public:
    int Unk_10c300f0();
};

class UnkType_10b9d220
{
public:
    int Unk_10b9d220();
    int Unk_10cd72b0(const UnkType_10b9d220_Name& Name);

private:
    unsigned char unk_00[0x514];
    int unk_514;
    unsigned char unk_518[0xa88 - 0x518];
    UnkType_10b9d220_a88* unk_a88;
};

// UnkType_10b9d220::Unk_10b9d220
int UnkType_10b9d220::Unk_10b9d220()
{
    static UnkType_10b9d220_Name Jump(L"s_Jump", 2);
    static UnkType_10b9d220_Name Groggy(L"s_Groggy", 2);
    if ( unk_a88->Unk_10c300f0() || Unk_10cd72b0(Jump) || Unk_10cd72b0(Groggy)
        || ( unk_514 & 2 ) )
    {
        return 1;
    }
    return 0;
}

// File offset 0x29e410, VA 0x10b9e410: it returns 1 when the object at offset 0x518 exists, its
// first argument indexes its array at offset 0x68 (count at 0x6c), and the word at offset 0x2c of
// that 0x3c-byte entry has every bit of the second argument set; otherwise 0. The class, method and
// member names are invented; the offset and the bytes are the binary's.

struct UnkType_10b9e410_Entry
{
    unsigned char unk_0[0x2c];
    int unk_2c;
    unsigned char unk_30[0x3c - 0x30];
};

class UnkType_10b9e410_Owner
{
public:
    unsigned char unk_0[0x68];
    UnkType_10b9e410_Entry* unk_68;
    int unk_6c;
};

class UnkType_10b9e410
{
public:
    unsigned char unk_0[0x518];
    UnkType_10b9e410_Owner* unk_518;

    int Unk_10b9e410(int Index, int Mask);
};

// UnkType_10b9e410::Unk_10b9e410
int UnkType_10b9e410::Unk_10b9e410(int Index, int Mask)
{
    if ( unk_518 && unk_518->unk_6c > Index )
    {
        return ( unk_518->unk_68[Index].unk_2c & Mask ) == Mask;
    }
    return 0;
}

// File offset 0x29e450, VA 0x10b9e450: when its argument is non-null and has bit 0x10 set in the
// flags at offset 0x2c, it returns the index of the first 0x64-byte entry of the array at offset
// 0x4f0 (count at 0x4f4) whose first word is the argument; otherwise -1. The class, method and
// member names are invented; the offset and the bytes are the binary's.

class UnkType_10b9e450;

struct UnkType_10b9e450_Entry
{
    UnkType_10b9e450* unk_0;
    unsigned char unk_4[0x64 - 0x4];
};

class UnkType_10b9e450
{
public:
    unsigned char unk_0[0x2c];
    int unk_2c;
    unsigned char unk_30[0x4f0 - 0x30];
    UnkType_10b9e450_Entry* unk_4f0;
    int unk_4f4;

    int Unk_10b9e450(UnkType_10b9e450* Other);
};

// UnkType_10b9e450::Unk_10b9e450
int UnkType_10b9e450::Unk_10b9e450(UnkType_10b9e450* Other)
{
    int Result = -1;
    if ( Other && ( Other->unk_2c & 0x10 ) )
    {
        for ( int i = 0; i < unk_4f4; i++ )
        {
            if ( unk_4f0[i].unk_0 == Other )
            {
                Result = i;
                break;
            }
        }
    }
    return Result;
}

// Method at VA 0x10b9f7a0 taking three words by address: stores in them the three at 0xaac when bit
// 0 of the word at 0xaa8 is set, otherwise what the method at VA 0x10b9f670 returns for bit 0 of
// the word at 0x790; then sets bit 0 of the word at 0xa3c. The class, member and method names are
// invented; the offsets and the address are the binary's.

class UnkType_10b9f7a0_Vector
{
public:
    float unk_00;
    float unk_04;
    float unk_08;
};

class UnkType_10b9f7a0
{
public:
    void Unk_10b9f7a0(UnkType_10b9f7a0_Vector& Out);
    UnkType_10b9f7a0_Vector Unk_10b9f670(int Flag);

private:
    unsigned char unk_00[0x790];
    int unk_790;
    unsigned char unk_794[0xa3c - 0x794];
    int unk_a3c;
    unsigned char unk_a40[0xaa8 - 0xa40];
    int unk_aa8;
    UnkType_10b9f7a0_Vector unk_aac;
};

// UnkType_10b9f7a0::Unk_10b9f7a0
void UnkType_10b9f7a0::Unk_10b9f7a0(UnkType_10b9f7a0_Vector& Out)
{
    if ( unk_aa8 & 1 )
    {
        Out = unk_aac;
    }
    else
    {
        Out = Unk_10b9f670(unk_790 & 1);
    }
    unk_a3c |= 1;
}

// File offset 0x2a4120, VA 0x10ba4120: it scans the index array at offset 0x590 (count at 0x594)
// from its second entry for the first index whose 0x3c-byte entry, in the array at offset 0x68 of
// the object at offset 0x518, lacks bit 0x1000 in its word at offset 0x2c; it stores that index and
// its position through its two arguments and returns 1, else returns 0. The class, method and
// member names are invented; the offset and the bytes are the binary's.

struct UnkType_10ba4120_Entry
{
    unsigned char unk_0[0x2c];
    int unk_2c;
    unsigned char unk_30[0x3c - 0x30];
};

class UnkType_10ba4120_Table
{
public:
    unsigned char unk_0[0x68];
    UnkType_10ba4120_Entry* unk_68;
};

class UnkType_10ba4120
{
public:
    unsigned char unk_0[0x518];
    UnkType_10ba4120_Table* unk_518;
    unsigned char unk_51c[0x590 - 0x51c];
    int* unk_590;
    int unk_594;

    int Unk_10ba4120(int* OutIndex, int* OutPosition);
};

// UnkType_10ba4120::Unk_10ba4120
int UnkType_10ba4120::Unk_10ba4120(int* OutIndex, int* OutPosition)
{
    for ( int i = 1; i < unk_594; i++ )
    {
        if ( !( unk_518->unk_68[unk_590[i]].unk_2c & 0x1000 ) )
        {
            *OutIndex = unk_590[i];
            *OutPosition = i;
            return 1;
        }
    }
    return 0;
}

// Method at VA 0x10bb1e10 taking two arguments: looks the first up with the method at VA 0x10ba2e50
// under flag 1 and then flag 0, and returns 1 as soon as the method at VA 0x10bad050 accepts the
// result found with the second argument; otherwise returns 0. The class and method names are
// invented; the addresses are the binary's.

class UnkType_10bb1e10
{
public:
    int Unk_10bb1e10(int First, int Second);
    void* Unk_10ba2e50(int Flag, int First);
    int Unk_10bad050(void* Found, int Flag, int Second);
};

// UnkType_10bb1e10::Unk_10bb1e10
int UnkType_10bb1e10::Unk_10bb1e10(int First, int Second)
{
    void* Found = Unk_10ba2e50(1, First);
    if ( Found && Unk_10bad050(Found, 1, Second) )
    {
        return 1;
    }
    Found = Unk_10ba2e50(0, First);
    if ( Found && Unk_10bad050(Found, 0, Second) )
    {
        return 1;
    }
    return 0;
}

// A member function at VA 0x10bb34b0 that clears a local 100-byte record with the free function at
// VA 0x10ccad40, appends it to the array at 0x4f0 with the array's member at VA 0x10bb1eb0, and
// then stores its argument at 0x00 and -1 at 0x30 of the array's last element. The class, method
// and member names are invented; the offsets, sizes and addresses are the binary's.

void Unk_10ccad40(void* Dest, int Value, int Count);

struct UnkType_10bb34b0_Item
{
    int unk_00;
    unsigned char unk_04[0x30 - 0x04];
    int unk_30;
    unsigned char unk_34[0x64 - 0x34];
};

class UnkType_10bb34b0_Array
{
public:
    void Unk_10bb1eb0(const UnkType_10bb34b0_Item& Item);

    // guess: the array's last element (an inline accessor; the name is invented)
    UnkType_10bb34b0_Item& Last()
    {
        return unk_00[unk_04 - 1];
    }

    UnkType_10bb34b0_Item* unk_00;
    int unk_04;
};

class UnkType_10bb34b0
{
public:
    void Unk_10bb34b0(int Value);

private:
    unsigned char unk_000[0x4f0];
    UnkType_10bb34b0_Array unk_4f0;
};

// UnkType_10bb34b0::Unk_10bb34b0
void UnkType_10bb34b0::Unk_10bb34b0(int Value)
{
    UnkType_10bb34b0_Item Item;
    Unk_10ccad40(&Item, 0, sizeof(Item));
    unk_4f0.Unk_10bb1eb0(Item);
    unk_4f0.Last().unk_00 = Value;
    unk_4f0.Last().unk_30 = -1;
}
