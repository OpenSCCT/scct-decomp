// config_hash_maps.cpp -- array or map template instance.

#include "allocator_global.h"

// Method at VA 0x10909290: rebuilds the hash of a map keyed by strings whose 0x2c-byte pairs (next
// index, key string, value) are in the array at 0x00 (count at 0x04): allocates a table of as many
// indices as the count at 0x10 through the allocator the global at VA 0x111c88a0 points to, tagged
// "HashMapHash", fills it with -1, chains each pair into the bucket the free function at VA
// 0x109013f0 picks for its key text, frees the old table at 0x0c when there is one and stores the
// new one there. The class, member and method names are invented; the offsets, the sizes, the tag
// and the address are the binary's.

inline void* operator new[](unsigned int Size, const unsigned short* Tag)
{
    return GUnk_111c88a0->Malloc(Size, Tag);
}

inline void operator delete[](void* Pointer)
{
    GUnk_111c88a0->Free(Pointer);
}

class UnkType_009290_String
{
public:
    const unsigned short* operator*() const
    {
        return unk_04 ? unk_00 : L"";
    }

private:
    unsigned short* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_10909290_Pair
{
public:
    int unk_00;
    UnkType_009290_String unk_04;
    unsigned char unk_10[0x1c];
};

unsigned int Unk_109013f0(const unsigned short* Text);

class UnkType_10909290
{
public:
    void Unk_10909290();

private:
    UnkType_10909290_Pair* unk_00;
    int unk_04;
    int unk_08;
    int* unk_0c;
    int unk_10;
};

// UnkType_10909290::Unk_10909290
void UnkType_10909290::Unk_10909290()
{
    int* NewHash = new(L"HashMapHash") int[unk_10];
    int i;
    for ( i = 0; i < unk_10; i++ )
    {
        NewHash[i] = -1;
    }
    for ( i = 0; i < unk_04; i++ )
    {
        UnkType_10909290_Pair& Pair = unk_00[i];
        int Bucket = Unk_109013f0(*Pair.unk_04) & (unk_10 - 1);
        Pair.unk_00 = NewHash[Bucket];
        NewHash[Bucket] = i;
    }
    if ( unk_0c )
    {
        delete[] unk_0c;
    }
    unk_0c = NewHash;
}

// Destructor at VA 0x1091ca70: destroys the member at 0x0c (frees its data through virtual slot 2
// of the allocator the global at VA 0x111c88a0 points to when it is set, and clears its data and
// count), then runs the base destructor at VA 0x1090dab0. The class, member and method names are
// invented; the offsets and the addresses are the binary's.

class UnkType_1091ca70_Base
{
public:
    ~UnkType_1091ca70_Base();

private:
    unsigned char unk_00[0x0c];
};

class UnkType_111c88a0_01ca70
{
public:
    ~UnkType_111c88a0_01ca70()
    {
        if ( unk_00 )
        {
            GUnk_111c88a0->Free(unk_00);
        }
        unk_00 = 0;
        unk_04 = 0;
    }

private:
    void* unk_00;
    int unk_04;
};

class UnkType_1091ca70 : public UnkType_1091ca70_Base
{
public:
    ~UnkType_1091ca70();

private:
    UnkType_111c88a0_01ca70 unk_0c;
};

// UnkType_1091ca70::~UnkType_1091ca70
UnkType_1091ca70::~UnkType_1091ca70()
{
}

// Destructor at VA 0x10921f30: destroys the member at 0x0c (frees its data through virtual slot 2
// of the allocator the global at VA 0x111c88a0 points to when it is set, and clears its data and
// count), then runs the base destructor at VA 0x10921ec0. The class, member and method names are
// invented; the offsets and the addresses are the binary's.

class UnkType_10921f30_Base
{
public:
    ~UnkType_10921f30_Base();

private:
    unsigned char unk_00[0x0c];
};

class UnkType_111c88a0_021f30
{
public:
    ~UnkType_111c88a0_021f30()
    {
        if ( unk_00 )
        {
            GUnk_111c88a0->Free(unk_00);
        }
        unk_00 = 0;
        unk_04 = 0;
    }

private:
    void* unk_00;
    int unk_04;
};

class UnkType_10921f30 : public UnkType_10921f30_Base
{
public:
    ~UnkType_10921f30();

private:
    UnkType_111c88a0_021f30 unk_0c;
};

// UnkType_10921f30::~UnkType_10921f30
UnkType_10921f30::~UnkType_10921f30()
{
}

// Destructor at VA 0x10922170: destroys the member at 0x0c (frees its data through virtual slot 2
// of the allocator the global at VA 0x111c88a0 points to when it is set, and clears its data and
// count), then runs the base destructor at VA 0x109220b0. The class, member and method names are
// invented; the offsets and the addresses are the binary's.

class UnkType_10922170_Base
{
public:
    ~UnkType_10922170_Base();

private:
    unsigned char unk_00[0x0c];
};

class UnkType_111c88a0_022170
{
public:
    ~UnkType_111c88a0_022170()
    {
        if ( unk_00 )
        {
            GUnk_111c88a0->Free(unk_00);
        }
        unk_00 = 0;
        unk_04 = 0;
    }

private:
    void* unk_00;
    int unk_04;
};

class UnkType_10922170 : public UnkType_10922170_Base
{
public:
    ~UnkType_10922170();

private:
    UnkType_111c88a0_022170 unk_0c;
};

// UnkType_10922170::~UnkType_10922170
UnkType_10922170::~UnkType_10922170()
{
}

// Method at VA 0x10922a80: rebuilds the hash of a map keyed by strings whose 0x24-byte pairs (next
// index, key string, value) are in the array at 0x00 (count at 0x04): allocates a table of as many
// indices as the count at 0x10 through the allocator the global at VA 0x111c88a0 points to, tagged
// "HashMapHash", fills it with -1, chains each pair into the bucket the free function at VA
// 0x109013f0 picks for its key text, frees the old table at 0x0c when there is one and stores the
// new one there. The class, member and method names are invented; the offsets, the sizes, the tag
// and the address are the binary's.

class UnkType_022a80_String
{
public:
    const unsigned short* operator*() const
    {
        return unk_04 ? unk_00 : L"";
    }

private:
    unsigned short* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_10922a80_Pair
{
public:
    int unk_00;
    UnkType_022a80_String unk_04;
    unsigned char unk_10[0x14];
};

class UnkType_10922a80
{
public:
    void Unk_10922a80();

private:
    UnkType_10922a80_Pair* unk_00;
    int unk_04;
    int unk_08;
    int* unk_0c;
    int unk_10;
};

// UnkType_10922a80::Unk_10922a80
void UnkType_10922a80::Unk_10922a80()
{
    int* NewHash = new(L"HashMapHash") int[unk_10];
    int i;
    for ( i = 0; i < unk_10; i++ )
    {
        NewHash[i] = -1;
    }
    for ( i = 0; i < unk_04; i++ )
    {
        UnkType_10922a80_Pair& Pair = unk_00[i];
        int Bucket = Unk_109013f0(*Pair.unk_04) & (unk_10 - 1);
        Pair.unk_00 = NewHash[Bucket];
        NewHash[Bucket] = i;
    }
    if ( unk_0c )
    {
        delete[] unk_0c;
    }
    unk_0c = NewHash;
}

// Method at VA 0x10922b80: rebuilds the hash of a map keyed by strings whose 0x1c-byte pairs (next
// index, key string, value) are in the array at 0x00 (count at 0x04): allocates a table of as many
// indices as the count at 0x10 through the allocator the global at VA 0x111c88a0 points to, tagged
// "HashMapHash", fills it with -1, chains each pair into the bucket the free function at VA
// 0x109013f0 picks for its key text, frees the old table at 0x0c when there is one and stores the
// new one there. The class, member and method names are invented; the offsets, the sizes, the tag
// and the address are the binary's.

class UnkType_022b80_String
{
public:
    const unsigned short* operator*() const
    {
        return unk_04 ? unk_00 : L"";
    }

private:
    unsigned short* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_10922b80_Pair
{
public:
    int unk_00;
    UnkType_022b80_String unk_04;
    unsigned char unk_10[0xc];
};

class UnkType_10922b80
{
public:
    void Unk_10922b80();

private:
    UnkType_10922b80_Pair* unk_00;
    int unk_04;
    int unk_08;
    int* unk_0c;
    int unk_10;
};

// UnkType_10922b80::Unk_10922b80
void UnkType_10922b80::Unk_10922b80()
{
    int* NewHash = new(L"HashMapHash") int[unk_10];
    int i;
    for ( i = 0; i < unk_10; i++ )
    {
        NewHash[i] = -1;
    }
    for ( i = 0; i < unk_04; i++ )
    {
        UnkType_10922b80_Pair& Pair = unk_00[i];
        int Bucket = Unk_109013f0(*Pair.unk_04) & (unk_10 - 1);
        Pair.unk_00 = NewHash[Bucket];
        NewHash[Bucket] = i;
    }
    if ( unk_0c )
    {
        delete[] unk_0c;
    }
    unk_0c = NewHash;
}

// Method at VA 0x10923100: finds the value of a key in a map keyed by strings (0x2c-byte pairs in
// the array at 0x00, hash table at 0x0c, bucket count at 0x10): walks the chain of the bucket the
// free function at VA 0x109013f0 picks for the key text, and returns the value at 0x10 of the first
// pair whose key the free function at VA 0x10ccae30 finds equal, or 0. The class, member and method
// names are invented; the offsets, the sizes and the addresses are the binary's.

int Unk_10ccae30(const unsigned short* A, const unsigned short* B);

class UnkType_023100_String
{
public:
    bool operator==(const UnkType_023100_String& Other) const
    {
        return Unk_10ccae30(**this, *Other) == 0;
    }

    const unsigned short* operator*() const
    {
        return unk_04 ? unk_00 : L"";
    }

private:
    unsigned short* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_10923100_Value
{
private:
    unsigned char unk_00[0x1c];
};

class UnkType_10923100_Pair
{
public:
    int unk_00;
    UnkType_023100_String unk_04;
    UnkType_10923100_Value unk_10;
};

class UnkType_10923100
{
public:
    UnkType_10923100_Value* Unk_10923100(const UnkType_023100_String& Key);

private:
    UnkType_10923100_Pair* unk_00;
    int unk_04;
    int unk_08;
    int* unk_0c;
    int unk_10;
};

// UnkType_10923100::Unk_10923100
UnkType_10923100_Value* UnkType_10923100::Unk_10923100(const UnkType_023100_String& Key)
{
    for ( int i = unk_0c[Unk_109013f0(*Key) & (unk_10 - 1)]; i != -1; i = unk_00[i].unk_00 )
    {
        if ( unk_00[i].unk_04 == Key )
        {
            return &unk_00[i].unk_10;
        }
    }
    return 0;
}

// Method at VA 0x10923450: finds the value of a key in a map keyed by strings (0x24-byte pairs in
// the array at 0x00, hash table at 0x0c, bucket count at 0x10): walks the chain of the bucket the
// free function at VA 0x109013f0 picks for the key text, and returns the value at 0x10 of the first
// pair whose key the free function at VA 0x10ccae30 finds equal, or 0. The class, member and method
// names are invented; the offsets, the sizes and the addresses are the binary's.

class UnkType_023450_String
{
public:
    bool operator==(const UnkType_023450_String& Other) const
    {
        return Unk_10ccae30(**this, *Other) == 0;
    }

    const unsigned short* operator*() const
    {
        return unk_04 ? unk_00 : L"";
    }

private:
    unsigned short* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_10923450_Value
{
private:
    unsigned char unk_00[0x14];
};

class UnkType_10923450_Pair
{
public:
    int unk_00;
    UnkType_023450_String unk_04;
    UnkType_10923450_Value unk_10;
};

class UnkType_10923450
{
public:
    UnkType_10923450_Value* Unk_10923450(const UnkType_023450_String& Key);

private:
    UnkType_10923450_Pair* unk_00;
    int unk_04;
    int unk_08;
    int* unk_0c;
    int unk_10;
};

// UnkType_10923450::Unk_10923450
UnkType_10923450_Value* UnkType_10923450::Unk_10923450(const UnkType_023450_String& Key)
{
    for ( int i = unk_0c[Unk_109013f0(*Key) & (unk_10 - 1)]; i != -1; i = unk_00[i].unk_00 )
    {
        if ( unk_00[i].unk_04 == Key )
        {
            return &unk_00[i].unk_10;
        }
    }
    return 0;
}

// Method at VA 0x109234f0: adds a pair to a map keyed by strings (pairs of 0x1c bytes in the array
// at 0x00, hash table at 0x0c, bucket count at 0x10): appends a pair through the method at VA
// 0x10923570 and constructs it from its two arguments with the constructor at VA 0x109235c0, chains
// it into the bucket the free function at VA 0x109013f0 picks for its key text, doubles the bucket
// count and rebuilds the hash with the method at VA 0x10922b80 when the pairs outnumber twice the
// buckets plus 8, and returns the pair's value at 0x10. The class, member and method names are
// invented; the offsets, the sizes and the addresses are the binary's.

class UnkType_0234f0_String
{
public:
    const unsigned short* operator*() const
    {
        return unk_04 ? unk_00 : L"";
    }

private:
    unsigned short* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_109234f0_Value
{
private:
    unsigned char unk_00[0xc];
};

class UnkType_109235c0_0234f0
{
public:
    UnkType_109235c0_0234f0(const UnkType_0234f0_String& Key, const UnkType_109234f0_Value& Value);

    int unk_00;
    UnkType_0234f0_String unk_04;
    UnkType_109234f0_Value unk_10;
};

class UnkType_10923570_0234f0
{
public:
    int Unk_10923570(int Count, int ElementSize);

    UnkType_109235c0_0234f0* unk_00;
    int unk_04;
    int unk_08;
};

inline void* operator new(unsigned int Size, UnkType_10923570_0234f0& Array)
{
    int Index = Array.Unk_10923570(1, Size);
    return reinterpret_cast<unsigned char*>(Array.unk_00) + Index * Size;
}

class UnkType_109234f0
{
public:
    UnkType_109234f0_Value* Unk_109234f0(const UnkType_0234f0_String& Key,
                                     const UnkType_109234f0_Value& Value);
    void Unk_10922b80();

private:
    UnkType_10923570_0234f0 unk_00;
    int* unk_0c;
    int unk_10;
};

// UnkType_109234f0::Unk_109234f0
UnkType_109234f0_Value* UnkType_109234f0::Unk_109234f0(const UnkType_0234f0_String& Key,
                                                 const UnkType_109234f0_Value& Value)
{
    UnkType_109235c0_0234f0& Pair = *new(unk_00) UnkType_109235c0_0234f0(Key, Value);
    int Bucket = Unk_109013f0(*Pair.unk_04) & (unk_10 - 1);
    Pair.unk_00 = unk_0c[Bucket];
    unk_0c[Bucket] = unk_00.unk_04 - 1;
    if ( unk_10 * 2 + 8 < unk_00.unk_04 )
    {
        unk_10 *= 2;
        Unk_10922b80();
    }
    return &Pair.unk_10;
}

// Method at VA 0x10923670: sets the value of a key in a map keyed by strings (0x24-byte pairs in
// the array at 0x00, hash table at 0x0c, bucket count at 0x10): walks the chain of the bucket the
// free function at VA 0x109013f0 picks for the key text; when the free function at VA 0x10ccae30
// finds a pair's key equal, copies the second argument into its value at 0x10 (a map: its pairs
// through the method at VA 0x10923730, its bucket count, then its hash rebuilt by the method at VA
// 0x10922b80) and returns that value, otherwise returns what the method at VA 0x10923850 returns
// for both arguments. The class, member and method names are invented; the offsets, the sizes and
// the addresses are the binary's.

class UnkType_023670_String
{
public:
    bool operator==(const UnkType_023670_String& Other) const
    {
        return Unk_10ccae30(**this, *Other) == 0;
    }

    const unsigned short* operator*() const
    {
        return unk_04 ? unk_00 : L"";
    }

private:
    unsigned short* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_10923730_023670
{
public:
    UnkType_10923730_023670& Unk_10923730(const UnkType_10923730_023670& Other);

private:
    void* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_023670_Value
{
public:
    UnkType_023670_Value& operator=(const UnkType_023670_Value& Other)
    {
        unk_00.Unk_10923730(Other.unk_00);
        unk_10 = Other.unk_10;
        Unk_10922b80();
        return *this;
    }

    void Unk_10922b80();

private:
    UnkType_10923730_023670 unk_00;
    int* unk_0c;
    int unk_10;
};

class UnkType_10923670_Pair
{
public:
    int unk_00;
    UnkType_023670_String unk_04;
    UnkType_023670_Value unk_10;
};

class UnkType_10923670
{
public:
    UnkType_023670_Value* Unk_10923670(const UnkType_023670_String& Key,
                                  const UnkType_023670_Value& Value);
    UnkType_023670_Value* Unk_10923850(const UnkType_023670_String& Key,
                                   const UnkType_023670_Value& Value);

private:
    UnkType_10923670_Pair* unk_00;
    int unk_04;
    int unk_08;
    int* unk_0c;
    int unk_10;
};

// UnkType_10923670::Unk_10923670
UnkType_023670_Value* UnkType_10923670::Unk_10923670(const UnkType_023670_String& Key,
                                                const UnkType_023670_Value& Value)
{
    for ( int i = unk_0c[Unk_109013f0(*Key) & (unk_10 - 1)]; i != -1; i = unk_00[i].unk_00 )
    {
        if ( unk_00[i].unk_04 == Key )
        {
            unk_00[i].unk_10 = Value;
            return &unk_00[i].unk_10;
        }
    }
    return Unk_10923850(Key, Value);
}

// Method at VA 0x10923850: adds a pair to a map keyed by strings (pairs of 0x24 bytes in the array
// at 0x00, hash table at 0x0c, bucket count at 0x10): appends a pair through the method at VA
// 0x109238e0 and constructs it from its two arguments with the constructor at VA 0x10923930, chains
// it into the bucket the free function at VA 0x109013f0 picks for its key text, doubles the bucket
// count and rebuilds the hash with the method at VA 0x10922a80 when the pairs outnumber twice the
// buckets plus 8, and returns the pair's value at 0x10. The class, member and method names are
// invented; the offsets, the sizes and the addresses are the binary's.

class UnkType_023850_String
{
public:
    const unsigned short* operator*() const
    {
        return unk_04 ? unk_00 : L"";
    }

private:
    unsigned short* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_10923850_Value
{
private:
    unsigned char unk_00[0x14];
};

class UnkType_10923930_023850
{
public:
    UnkType_10923930_023850(const UnkType_023850_String& Key, const UnkType_10923850_Value& Value);

    int unk_00;
    UnkType_023850_String unk_04;
    UnkType_10923850_Value unk_10;
};

class UnkType_109238e0_023850
{
public:
    int Unk_109238e0(int Count, int ElementSize);

    UnkType_10923930_023850* unk_00;
    int unk_04;
    int unk_08;
};

inline void* operator new(unsigned int Size, UnkType_109238e0_023850& Array)
{
    int Index = Array.Unk_109238e0(1, Size);
    return reinterpret_cast<unsigned char*>(Array.unk_00) + Index * Size;
}

class UnkType_10923850
{
public:
    UnkType_10923850_Value* Unk_10923850(const UnkType_023850_String& Key,
                                     const UnkType_10923850_Value& Value);
    void Unk_10922a80();

private:
    UnkType_109238e0_023850 unk_00;
    int* unk_0c;
    int unk_10;
};

// UnkType_10923850::Unk_10923850
UnkType_10923850_Value* UnkType_10923850::Unk_10923850(const UnkType_023850_String& Key,
                                                 const UnkType_10923850_Value& Value)
{
    UnkType_10923930_023850& Pair = *new(unk_00) UnkType_10923930_023850(Key, Value);
    int Bucket = Unk_109013f0(*Pair.unk_04) & (unk_10 - 1);
    Pair.unk_00 = unk_0c[Bucket];
    unk_0c[Bucket] = unk_00.unk_04 - 1;
    if ( unk_10 * 2 + 8 < unk_00.unk_04 )
    {
        unk_10 *= 2;
        Unk_10922a80();
    }
    return &Pair.unk_10;
}

// Method at VA 0x10923b40: sets the value of a key in a map keyed by strings (0x2c-byte pairs in
// the array at 0x00, hash table at 0x0c, bucket count at 0x10): walks the chain of the bucket the
// free function at VA 0x109013f0 picks for the key text; when the free function at VA 0x10ccae30
// finds a pair's key equal, assigns the second argument to its value at 0x10 with the operator at
// VA 0x10923bf0 and returns that value, otherwise returns what the method at VA 0x10923d10 returns
// for both arguments. The class, member and method names are invented; the offsets, the sizes and
// the addresses are the binary's.

class UnkType_023b40_String
{
public:
    bool operator==(const UnkType_023b40_String& Other) const
    {
        return Unk_10ccae30(**this, *Other) == 0;
    }

    const unsigned short* operator*() const
    {
        return unk_04 ? unk_00 : L"";
    }

private:
    unsigned short* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_023b40_Value
{
public:
    UnkType_023b40_Value& operator=(const UnkType_023b40_Value& Other);

private:
    unsigned char unk_00[0x1c];
};

class UnkType_10923b40_Pair
{
public:
    int unk_00;
    UnkType_023b40_String unk_04;
    UnkType_023b40_Value unk_10;
};

class UnkType_10923b40
{
public:
    UnkType_023b40_Value* Unk_10923b40(const UnkType_023b40_String& Key,
                                  const UnkType_023b40_Value& Value);
    UnkType_023b40_Value* Unk_10923d10(const UnkType_023b40_String& Key,
                                   const UnkType_023b40_Value& Value);

private:
    UnkType_10923b40_Pair* unk_00;
    int unk_04;
    int unk_08;
    int* unk_0c;
    int unk_10;
};

// UnkType_10923b40::Unk_10923b40
UnkType_023b40_Value* UnkType_10923b40::Unk_10923b40(const UnkType_023b40_String& Key,
                                                const UnkType_023b40_Value& Value)
{
    for ( int i = unk_0c[Unk_109013f0(*Key) & (unk_10 - 1)]; i != -1; i = unk_00[i].unk_00 )
    {
        if ( unk_00[i].unk_04 == Key )
        {
            unk_00[i].unk_10 = Value;
            return &unk_00[i].unk_10;
        }
    }
    return Unk_10923d10(Key, Value);
}

// Method at VA 0x10923bf0: copies the object its argument refers to into this one: passes it to the
// method at VA 0x10923c20, copies the value at 0x10, calls the method at VA 0x10922a80, then copies
// the values at 0x14 and 0x18; returns this object. The class, member and method names are
// invented; the offsets and the addresses are the binary's.

class UnkType_10923bf0
{
public:
    UnkType_10923bf0& Unk_10923bf0(const UnkType_10923bf0& Other);
    void Unk_10923c20(const UnkType_10923bf0& Other);
    void Unk_10922a80();

private:
    unsigned char unk_00[0x10];
    int unk_10;
    int unk_14;
    int unk_18;
};

// UnkType_10923bf0::Unk_10923bf0
UnkType_10923bf0& UnkType_10923bf0::Unk_10923bf0(const UnkType_10923bf0& Other)
{
    Unk_10923c20(Other);
    unk_10 = Other.unk_10;
    Unk_10922a80();
    unk_14 = Other.unk_14;
    unk_18 = Other.unk_18;
    return *this;
}

// Method at VA 0x10923d10: adds a pair to a map keyed by strings (pairs of 0x2c bytes in the array
// at 0x00, hash table at 0x0c, bucket count at 0x10): appends a pair through the method at VA
// 0x10923d90 and constructs it from its two arguments with the constructor at VA 0x10923de0, chains
// it into the bucket the free function at VA 0x109013f0 picks for its key text, doubles the bucket
// count and rebuilds the hash with the method at VA 0x10909290 when the pairs outnumber twice the
// buckets plus 8, and returns the pair's value at 0x10. The class, member and method names are
// invented; the offsets, the sizes and the addresses are the binary's.

class UnkType_023d10_String
{
public:
    const unsigned short* operator*() const
    {
        return unk_04 ? unk_00 : L"";
    }

private:
    unsigned short* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_10923d10_Value
{
private:
    unsigned char unk_00[0x1c];
};

class UnkType_10923de0_023d10
{
public:
    UnkType_10923de0_023d10(const UnkType_023d10_String& Key, const UnkType_10923d10_Value& Value);

    int unk_00;
    UnkType_023d10_String unk_04;
    UnkType_10923d10_Value unk_10;
};

class UnkType_10923d90_023d10
{
public:
    int Unk_10923d90(int Count, int ElementSize);

    UnkType_10923de0_023d10* unk_00;
    int unk_04;
    int unk_08;
};

inline void* operator new(unsigned int Size, UnkType_10923d90_023d10& Array)
{
    int Index = Array.Unk_10923d90(1, Size);
    return reinterpret_cast<unsigned char*>(Array.unk_00) + Index * Size;
}

class UnkType_10923d10
{
public:
    UnkType_10923d10_Value* Unk_10923d10(const UnkType_023d10_String& Key,
                                     const UnkType_10923d10_Value& Value);
    void Unk_10909290();

private:
    UnkType_10923d90_023d10 unk_00;
    int* unk_0c;
    int unk_10;
};

// UnkType_10923d10::Unk_10923d10
UnkType_10923d10_Value* UnkType_10923d10::Unk_10923d10(const UnkType_023d10_String& Key,
                                                 const UnkType_10923d10_Value& Value)
{
    UnkType_10923de0_023d10& Pair = *new(unk_00) UnkType_10923de0_023d10(Key, Value);
    int Bucket = Unk_109013f0(*Pair.unk_04) & (unk_10 - 1);
    Pair.unk_00 = unk_0c[Bucket];
    unk_0c[Bucket] = unk_00.unk_04 - 1;
    if ( unk_10 * 2 + 8 < unk_00.unk_04 )
    {
        unk_10 *= 2;
        Unk_10909290();
    }
    return &Pair.unk_10;
}

// Method at VA 0x10924030: finds the value of a key in a map keyed by strings (0x1c-byte pairs in
// the array at 0x00, hash table at 0x0c, bucket count at 0x10): walks the chain of the bucket the
// free function at VA 0x109013f0 picks for the key text, and returns the value at 0x10 of the first
// pair whose key the free function at VA 0x10ccae30 finds equal, or 0. The class, member and method
// names are invented; the offsets, the sizes and the addresses are the binary's.

class UnkType_024030_String
{
public:
    bool operator==(const UnkType_024030_String& Other) const
    {
        return Unk_10ccae30(**this, *Other) == 0;
    }

    const unsigned short* operator*() const
    {
        return unk_04 ? unk_00 : L"";
    }

private:
    unsigned short* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_10924030_Value
{
private:
    unsigned char unk_00[0xc];
};

class UnkType_10924030_Pair
{
public:
    int unk_00;
    UnkType_024030_String unk_04;
    UnkType_10924030_Value unk_10;
};

class UnkType_10924030
{
public:
    UnkType_10924030_Value* Unk_10924030(const UnkType_024030_String& Key);

private:
    UnkType_10924030_Pair* unk_00;
    int unk_04;
    int unk_08;
    int* unk_0c;
    int unk_10;
};

// UnkType_10924030::Unk_10924030
UnkType_10924030_Value* UnkType_10924030::Unk_10924030(const UnkType_024030_String& Key)
{
    for ( int i = unk_0c[Unk_109013f0(*Key) & (unk_10 - 1)]; i != -1; i = unk_00[i].unk_00 )
    {
        if ( unk_00[i].unk_04 == Key )
        {
            return &unk_00[i].unk_10;
        }
    }
    return 0;
}
