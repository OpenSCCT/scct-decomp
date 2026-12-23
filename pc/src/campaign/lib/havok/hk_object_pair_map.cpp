// hk_object_pair_map.cpp -- functions at file offsets 0x4fe210 to 0x4fe840.

// Method at VA 0x10dfe210: true when the key made of the result of virtual slot 14 for its first
// argument and its second argument is in the array at 0x08 (method at VA 0x10dfe2a0), or its third
// argument is a key of the array of word pairs at 0x14; false otherwise. The class, method and
// member names are invented; the offsets, the slot and the address are the binary's.

class UnkType_10dfe210_Result
{
public:
    UnkType_10dfe210_Result(bool InValue)
        : Value(InValue)
    {
    }

    bool Value;
};

class UnkType_10dfe210_Key
{
public:
    int unk_00;
    int unk_04;
};

class UnkType_10dfe210_Keys
{
public:
    int* Unk_10dfe2a0(const UnkType_10dfe210_Key& Key);

    void* Data;
    int Num;
    int Max;
};

class UnkType_10dfe210_Pair
{
public:
    int Key;
    int Value;
};

class UnkType_10dfe210_Pairs
{
public:
    int* Find(int Key)
    {
        for ( int i = 0; i < Num; i++ )
        {
            if ( Data[i].Key == Key )
            {
                return &Data[i].Value;
            }
        }
        return 0;
    }

    UnkType_10dfe210_Pair* Data;
    int Num;
    int Max;
};

class UnkType_10dfe210
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual int VirtualSlot14(int Arg);

    UnkType_10dfe210_Result Unk_10dfe210(int Arg0, int Arg1, int Arg2);

    int unk_04;
    UnkType_10dfe210_Keys unk_08;
    UnkType_10dfe210_Pairs unk_14;
};

// UnkType_10dfe210::Unk_10dfe210
UnkType_10dfe210_Result UnkType_10dfe210::Unk_10dfe210(int Arg0, int Arg1, int Arg2)
{
    UnkType_10dfe210_Key Key;
    Key.unk_00 = VirtualSlot14(Arg0);
    Key.unk_04 = Arg1;
    if ( unk_08.Unk_10dfe2a0(Key) != 0 || unk_14.Find(Arg2) != 0 )
    {
        return UnkType_10dfe210_Result(true);
    }
    return UnkType_10dfe210_Result(false);
}

// Method at VA 0x10dfe2a0: searches its array of twelve-byte pairs for a key whose second word
// equals the argument's and whose first word compares equal through the function at VA 0x10dffc60,
// and returns the address of that pair's value, or null. The class, method and member names are
// invented; the offsets and the address are the binary's.

class UnkType_10dfe2a0_Key
{
public:
    int unk_00;
    int unk_04;
};

class UnkType_10dfe2a0_Pair
{
public:
    UnkType_10dfe2a0_Key Key;
    int Value;
};

int Unk_10dffc60(int Left, int Right);

class UnkType_10dfe2a0
{
public:
    int* Unk_10dfe2a0(const UnkType_10dfe2a0_Key& Key);

    UnkType_10dfe2a0_Pair* Data;
    int Num;
};

// UnkType_10dfe2a0::Unk_10dfe2a0
int* UnkType_10dfe2a0::Unk_10dfe2a0(const UnkType_10dfe2a0_Key& Key)
{
    for ( int i = 0; i < Num; i++ )
    {
        if ( Data[i].Key.unk_04 == Key.unk_04 && Unk_10dffc60(Data[i].Key.unk_00, Key.unk_00) == 0 )
        {
            return &Data[i].Value;
        }
    }
    return 0;
}

// File offset 0x4fe430, VA 0x10dfe430: it searches the eight-byte entries (data at 0x0, count at
// 0x4) from the last for one whose first word equals Key, removes it by moving the last entry into
// its place and returns 0; it returns 1 when there is none. The class, method, structure and member
// names are invented; the offsets and the bytes are the binary's.

struct UnkType_10dfe430_Entry
{
    int unk_0;
    int unk_4;
};

class UnkType_10dfe430
{
public:
    int Unk_10dfe430(const int& Key);

    UnkType_10dfe430_Entry* unk_0;
    int unk_4;
};

// UnkType_10dfe430::Unk_10dfe430
int UnkType_10dfe430::Unk_10dfe430(const int& Key)
{
    int Index;

    for ( Index = unk_4 - 1; Index >= 0; Index-- )
    {
        if ( unk_0[Index].unk_0 == Key )
        {
            unk_4--;
            unk_0[Index] = unk_0[unk_4];
            return 0;
        }
    }
    return 1;
}

// Method at VA 0x10dfe480: returns the address of the value paired with the key its argument points
// to in this array of key/value pairs, appending a new pair for the key (growing through the
// function at VA 0x10dfc3c0) when none matches. The class, method and member names are invented;
// the address is the binary's.

class UnkType_10dfe480_ArrayBase;

void Unk_10dfc3c0(UnkType_10dfe480_ArrayBase* Array, int NewMax, int ElementSize);

class UnkType_10dfe480_ArrayBase
{
public:
    void* Data;
    int Num;
    int Max;
};

template<class T> class UnkType_10dfe480_Array : public UnkType_10dfe480_ArrayBase
{
public:
    void Reserve(int Count)
    {
        int Capacity = Max & 0x7fffffff;
        if ( Capacity < Count )
        {
            Capacity *= 2;
            Unk_10dfc3c0(this, Count < Capacity ? Capacity : Count, sizeof(T));
        }
    }

    T& operator()(int Index)
    {
        return ( (T*)Data )[Index];
    }
};

class UnkType_10dfe480_Pair
{
public:
    int Key;
    int Value;
};

class UnkType_10dfe480 : public UnkType_10dfe480_Array<UnkType_10dfe480_Pair>
{
public:
    int* Unk_10dfe480(const int& Key);
};

// UnkType_10dfe480::Unk_10dfe480
int* UnkType_10dfe480::Unk_10dfe480(const int& Key)
{
    int Count = Num;
    for ( int i = 0; i < Num; i++ )
    {
        if ( ( *this )(i).Key == Key )
        {
            return &( *this )(i).Value;
        }
    }
    Reserve(Count + 1);
    Num = Count + 1;
    UnkType_10dfe480_Pair& Pair = ( *this )(Count);
    Pair.Key = Key;
    return &Pair.Value;
}

// Method at VA 0x10dfe540: builds a key from virtual slot 14 of its first argument and its second
// argument; when the map at 0x08 lacks the key (method at VA 0x10dfe2a0) it sets the count the
// method at VA 0x10dfe5a0 returns to 1, else increments it. The class, method and member names are
// invented; the offsets, slot and addresses are the binary's.

class UnkType_10dfe540_Key
{
public:
    int unk_00;
    int unk_04;
};

class UnkType_10dfe540_Map
{
public:
    int* Unk_10dfe2a0(const UnkType_10dfe540_Key& Key);
    int* Unk_10dfe5a0(const UnkType_10dfe540_Key& Key);
    void Unk_10dfe760(const UnkType_10dfe540_Key& Key);
};

class UnkType_10dfe540
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual int VirtualSlot14(int Arg);

    void Unk_10dfe540(int Arg0, int Arg1);

    int unk_04;
    UnkType_10dfe540_Map unk_08;
};

// UnkType_10dfe540::Unk_10dfe540
void UnkType_10dfe540::Unk_10dfe540(int Arg0, int Arg1)
{
    UnkType_10dfe540_Key Key;
    Key.unk_00 = VirtualSlot14(Arg0);
    Key.unk_04 = Arg1;
    if ( !unk_08.Unk_10dfe2a0(Key) )
    {
        *unk_08.Unk_10dfe5a0(Key) = 1;
    }
    else
    {
        ( *unk_08.Unk_10dfe5a0(Key) )++;
    }
}

// Method at VA 0x10dfe5a0: returns the address of the value paired with its key in this array of
// twelve-byte pairs (a key matches when its second word is equal and its first word compares equal
// through the function at VA 0x10dffc60), appending a new pair for the key (growing through the
// function at VA 0x10dfc3c0) when none matches. The class, method and member names are invented;
// the address is the binary's.

class UnkType_10dfe5a0;

void Unk_10dfc3c0(UnkType_10dfe5a0* Array, int NewMax, int ElementSize);

class UnkType_10dfe5a0_Key
{
public:
    int unk_00;
    int unk_04;
};

class UnkType_10dfe5a0_Pair
{
public:
    UnkType_10dfe5a0_Key Key;
    int Value;
};

class UnkType_10dfe5a0
{
public:
    void Reserve(int Count)
    {
        int Capacity = Max & 0x7fffffff;
        if ( Capacity < Count )
        {
            Capacity *= 2;
            Unk_10dfc3c0(this, Count < Capacity ? Capacity : Count, sizeof(UnkType_10dfe5a0_Pair));
        }
    }

    int* Unk_10dfe5a0(const UnkType_10dfe5a0_Key& Key);

    UnkType_10dfe5a0_Pair* Data;
    int Num;
    int Max;
};

// UnkType_10dfe5a0::Unk_10dfe5a0
int* UnkType_10dfe5a0::Unk_10dfe5a0(const UnkType_10dfe5a0_Key& Key)
{
    for ( int i = 0; i < Num; i++ )
    {
        if ( Data[i].Key.unk_04 == Key.unk_04 && Unk_10dffc60(Data[i].Key.unk_00, Key.unk_00) == 0 )
        {
            return &Data[i].Value;
        }
    }
    int Count = Num;
    Reserve(Count + 1);
    Num = Count + 1;
    UnkType_10dfe5a0_Pair& Pair = Data[Count];
    Pair.Key = Key;
    return &Pair.Value;
}

// Method at VA 0x10dfe640: builds a key from virtual slot 14 of its first argument and its second
// argument; when the map at 0x08 lacks the key (method at VA 0x10dfe2a0) it sets the count the
// method at VA 0x10dfe5a0 returns to 1, else increments it. The class, method and member names are
// invented; the offsets, slot and addresses are the binary's.

class UnkType_10dfe640_Key
{
public:
    int unk_00;
    int unk_04;
};

class UnkType_10dfe640_Map
{
public:
    int* Unk_10dfe2a0(const UnkType_10dfe640_Key& Key);
    int* Unk_10dfe5a0(const UnkType_10dfe640_Key& Key);
    void Unk_10dfe760(const UnkType_10dfe640_Key& Key);
};

class UnkType_10dfe640
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual int VirtualSlot14(int Arg);

    void Unk_10dfe640(int Arg0, int Arg1);

    int unk_04;
    UnkType_10dfe640_Map unk_08;
};

// UnkType_10dfe640::Unk_10dfe640
void UnkType_10dfe640::Unk_10dfe640(int Arg0, int Arg1)
{
    UnkType_10dfe640_Key Key;
    Key.unk_00 = VirtualSlot14(Arg0);
    Key.unk_04 = Arg1;
    if ( !unk_08.Unk_10dfe2a0(Key) )
    {
        *unk_08.Unk_10dfe5a0(Key) = 1;
    }
    else
    {
        ( *unk_08.Unk_10dfe5a0(Key) )++;
    }
}

// Method at VA 0x10dfe760: searches its array of twelve-byte pairs from the end for a key whose
// second word equals the argument's and whose first word compares equal through the function at VA
// 0x10dffc60; moves the last pair into its place, shortens the array and returns 0, or returns 1
// when none matches. The class, method and member names are invented; the offsets and the address
// are the binary's.

class UnkType_10dfe760_Key
{
public:
    int unk_00;
    int unk_04;
};

class UnkType_10dfe760_Pair
{
public:
    UnkType_10dfe760_Key Key;
    int Value;
};

class UnkType_10dfe760
{
public:
    int Unk_10dfe760(const UnkType_10dfe760_Key& Key);

    UnkType_10dfe760_Pair* Data;
    int Num;
};

// UnkType_10dfe760::Unk_10dfe760
int UnkType_10dfe760::Unk_10dfe760(const UnkType_10dfe760_Key& Key)
{
    for ( int i = Num - 1; i >= 0; i-- )
    {
        if ( Data[i].Key.unk_04 == Key.unk_04 && Unk_10dffc60(Data[i].Key.unk_00, Key.unk_00) == 0 )
        {
            Num--;
            Data[i] = Data[Num];
            return 0;
        }
    }
    return 1;
}

// Method at VA 0x10dfe7e0: builds a key from virtual slot 14 of its first argument and its second
// argument; when the map at 0x08 holds the key (method at VA 0x10dfe2a0) it decrements the count
// the method at VA 0x10dfe5a0 returns and, when the count was zero, removes the key (method at VA
// 0x10dfe760). The class, method and member names are invented; the offsets, slot and addresses are
// the binary's.

class UnkType_10dfe7e0_Key
{
public:
    int unk_00;
    int unk_04;
};

class UnkType_10dfe7e0_Map
{
public:
    int* Unk_10dfe2a0(const UnkType_10dfe7e0_Key& Key);
    int* Unk_10dfe5a0(const UnkType_10dfe7e0_Key& Key);
    void Unk_10dfe760(const UnkType_10dfe7e0_Key& Key);
};

class UnkType_10dfe7e0
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual int VirtualSlot14(int Arg);

    void Unk_10dfe7e0(int Arg0, int Arg1);

    int unk_04;
    UnkType_10dfe7e0_Map unk_08;
};

// UnkType_10dfe7e0::Unk_10dfe7e0
void UnkType_10dfe7e0::Unk_10dfe7e0(int Arg0, int Arg1)
{
    UnkType_10dfe7e0_Key Key;
    Key.unk_00 = VirtualSlot14(Arg0);
    Key.unk_04 = Arg1;
    if ( unk_08.Unk_10dfe2a0(Key) )
    {
        int* Count = unk_08.Unk_10dfe5a0(Key);
        if ( ( *Count )-- == 0 )
        {
            unk_08.Unk_10dfe760(Key);
        }
    }
}

// Method at VA 0x10dfe840: builds a key from virtual slot 14 of its first argument and its second
// argument; when the map at 0x08 holds the key (method at VA 0x10dfe2a0) it decrements the count
// the method at VA 0x10dfe5a0 returns and, when the count was zero, removes the key (method at VA
// 0x10dfe760). The class, method and member names are invented; the offsets, slot and addresses are
// the binary's.

class UnkType_10dfe840_Key
{
public:
    int unk_00;
    int unk_04;
};

class UnkType_10dfe840_Map
{
public:
    int* Unk_10dfe2a0(const UnkType_10dfe840_Key& Key);
    int* Unk_10dfe5a0(const UnkType_10dfe840_Key& Key);
    void Unk_10dfe760(const UnkType_10dfe840_Key& Key);
};

class UnkType_10dfe840
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual int VirtualSlot14(int Arg);

    void Unk_10dfe840(int Arg0, int Arg1);

    int unk_04;
    UnkType_10dfe840_Map unk_08;
};

// UnkType_10dfe840::Unk_10dfe840
void UnkType_10dfe840::Unk_10dfe840(int Arg0, int Arg1)
{
    UnkType_10dfe840_Key Key;
    Key.unk_00 = VirtualSlot14(Arg0);
    Key.unk_04 = Arg1;
    if ( unk_08.Unk_10dfe2a0(Key) )
    {
        int* Count = unk_08.Unk_10dfe5a0(Key);
        if ( ( *Count )-- == 0 )
        {
            unk_08.Unk_10dfe760(Key);
        }
    }
}
