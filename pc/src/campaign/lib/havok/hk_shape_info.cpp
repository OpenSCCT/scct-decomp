// hk_shape_info.cpp -- functions at file offsets 0x50dc40 to 0x701410.

// Method at VA 0x10e0dc40: passes its argument to the method at VA 0x10e0f570, then sizes the
// argument's two word arrays at 0x04 and 0x10 to the count at 0x10 (growing them through the
// function at VA 0x10dfc3c0) and fills them with the first and second words of this object's pairs
// at 0x0c. The class, method and member names are invented; the offsets and the addresses are the
// binary's.

class UnkType_10e0dc40_Words;

void Unk_10dfc3c0(UnkType_10e0dc40_Words* Array, int NewMax, int ElementSize);

class UnkType_10e0dc40_Words
{
public:
    void Reserve(int Count)
    {
        int Capacity = Max & 0x7fffffff;
        if ( Capacity < Count )
        {
            Capacity *= 2;
            Unk_10dfc3c0(this, Count < Capacity ? Capacity : Count, sizeof(int));
        }
    }

    int* Data;
    int Num;
    int Max;
};

class UnkType_10e0dc40_Out
{
public:
    int unk_00;
    UnkType_10e0dc40_Words unk_04;
    UnkType_10e0dc40_Words unk_10;
};

class UnkType_10e0dc40_Pair
{
public:
    int First;
    int Second;
};

class UnkType_10e0dc40
{
public:
    void Unk_10e0dc40(UnkType_10e0dc40_Out* Out);
    void Unk_10e0f570(UnkType_10e0dc40_Out* Out);

    unsigned char unk_00[0x0c];
    UnkType_10e0dc40_Pair* unk_0c;
    int unk_10;
};

// UnkType_10e0dc40::Unk_10e0dc40
void UnkType_10e0dc40::Unk_10e0dc40(UnkType_10e0dc40_Out* Out)
{
    Unk_10e0f570(Out);
    Out->unk_04.Num = 0;
    int Count = unk_10;
    UnkType_10e0dc40_Words& Firsts = Out->unk_04;
    Firsts.Reserve(Count);
    Firsts.Num = Count;
    UnkType_10e0dc40_Words& Seconds = Out->unk_10;
    Seconds.Reserve(Count);
    Seconds.Num = Count;
    for ( int i = 0; i < Count; i++ )
    {
        Firsts.Data[i] = unk_0c[i].First;
        Seconds.Data[i] = unk_0c[i].Second;
    }
}

// File offset 0x700850, VA 0x11000850: it calls the method at VA 0x10e0f570 with its argument and
// then stores the word at 0xc at 0x4 of the argument. The class, method and member names are
// invented; the offset and the callee's address are the binary's.

struct UnkType_11000850_Record
{
    int unk_0;
    int unk_4;
};

class UnkType_11000850
{
public:
    void Unk_11000850(UnkType_11000850_Record* Record);
    void Unk_10e0f570(UnkType_11000850_Record* Record);

    unsigned char unk_0[0xc];
    int unk_c;
};

// UnkType_11000850::Unk_11000850
void UnkType_11000850::Unk_11000850(UnkType_11000850_Record* Record)
{
    Unk_10e0f570(Record);
    Record->unk_4 = unk_c;
}

// File offset 0x7008f0, VA 0x110008f0: it fills the record it is given: the base class's method at
// VA 0x10e0f570 writes its first word, and it then copies the words at 0xc and 0x10 into the
// record's words at 0x4 and 0x8. The class, method and member names are invented; the offsets and
// the callee's address are the binary's.

struct UnkType_110008f0_Record
{
    int unk_0;
    int unk_4;
    int unk_8;
};

class UnkType_110008f0_Base
{
public:
    void Unk_10e0f570(UnkType_110008f0_Record* Record);

    int unk_0;
    int unk_4;
    int unk_8;
};

class UnkType_110008f0 : public UnkType_110008f0_Base
{
public:
    void Unk_110008f0(UnkType_110008f0_Record* Record);

    int unk_c;
    int unk_10;
};

// UnkType_110008f0::Unk_110008f0
void UnkType_110008f0::Unk_110008f0(UnkType_110008f0_Record* Record)
{
    Unk_10e0f570(Record);
    Record->unk_4 = unk_c;
    Record->unk_8 = unk_10;
}

// File offset 0x701410, VA 0x11001410: a constructor taking one value: it runs the base constructor
// at VA 0x10fff1e0 with that value and installs the vtable at VA 0x11170738. The class names are
// invented; the offset and the addresses are the binary's.

class UnkType_10fff1e0
{
public:
    UnkType_10fff1e0(int Value);
    virtual ~UnkType_10fff1e0();
};

class UnkType_11001410 : public UnkType_10fff1e0
{
public:
    UnkType_11001410(int Value);
    virtual ~UnkType_11001410();
};

// UnkType_11001410::UnkType_11001410
UnkType_11001410::UnkType_11001410(int Value)
    : UnkType_10fff1e0(Value)
{
}
