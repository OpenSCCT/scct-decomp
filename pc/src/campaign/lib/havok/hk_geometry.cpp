// hk_geometry.cpp -- functions at file offsets 0x508150 to 0x508700.

// Method at VA 0x10e08150: grows the array of sixteen-byte items at 0x10 to hold its first argument
// and the array of twelve-byte items at 0x1c to hold its second, through the function at VA
// 0x10dfc3c0, doubling the capacity when that is enough. The class, method and member names are
// invented; the offsets and the address are the binary's.

class UnkType_10e08150_ArrayBase;

void Unk_10dfc3c0(UnkType_10e08150_ArrayBase* Array, int NewMax, int ElementSize);

class UnkType_10e08150_ArrayBase
{
public:
    void* Data;
    int Num;
    int Max;
};

template<class T> class UnkType_10e08150_Array : public UnkType_10e08150_ArrayBase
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

class UnkType_10e08150_Item16
{
public:
    int unk_00[4];
};

class UnkType_10e08150_Item12
{
public:
    int unk_00[3];
};

class UnkType_10e08150
{
public:
    void Unk_10e08150(int Count16, int Count12);

    unsigned char unk_00[0x10];
    UnkType_10e08150_Array<UnkType_10e08150_Item16> unk_10;
    UnkType_10e08150_Array<UnkType_10e08150_Item12> unk_1c;
};

// UnkType_10e08150::Unk_10e08150
void UnkType_10e08150::Unk_10e08150(int Count16, int Count12)
{
    if ( Count16 > ( unk_10.Max & 0x7fffffff ) )
    {
        unk_10.Reserve(Count16);
    }
    if ( Count12 > ( unk_1c.Max & 0x7fffffff ) )
    {
        unk_1c.Reserve(Count12);
    }
}

// Method at VA 0x10e08700: appends a copy of its sixteen-byte argument to the array at 0x10 (data,
// count, capacity in the low 31 bits), growing it through the function at VA 0x10dfc430 when full,
// and returns the new entry's index. The class, method and member names are invented; the offsets
// and the address are the binary's.

class UnkType_10e08700_Item
{
public:
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0c;
};

class UnkType_10e08700_Array;

void Unk_10dfc430(UnkType_10e08700_Array* Array, int ElementSize);

class UnkType_10e08700_Array
{
public:
    void Add(const UnkType_10e08700_Item& Item)
    {
        if ( Num == ( Max & 0x7fffffff ) )
        {
            Unk_10dfc430(this, sizeof(UnkType_10e08700_Item));
        }
        UnkType_10e08700_Item* Slot = &Data[Num];
        Num++;
        *Slot = Item;
    }

    UnkType_10e08700_Item* Data;
    int Num;
    int Max;
};

class UnkType_10e08700
{
public:
    int Unk_10e08700(const UnkType_10e08700_Item& Item);

    unsigned char unk_00[0x10];
    UnkType_10e08700_Array unk_10;
};

// UnkType_10e08700::Unk_10e08700
int UnkType_10e08700::Unk_10e08700(const UnkType_10e08700_Item& Item)
{
    int Index = unk_10.Num;
    unk_10.Add(Item);
    return Index;
}
