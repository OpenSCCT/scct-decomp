// hk_arrays.cpp -- functions at file offsets 0x504840 to 0x6ffe70.

// Method at VA 0x10e04840: stores a word at an index of this array of words, first growing the
// array to cover the index (through the function at VA 0x10dfc3c0) and zeroing the new entries. The
// class, method and member names are invented; the address is the binary's.

class UnkType_10e04840_ArrayBase;

void Unk_10dfc3c0(UnkType_10e04840_ArrayBase* Array, int NewMax, int ElementSize);

class UnkType_10e04840_ArrayBase
{
public:
    void* Data;
    int Num;
    int Max;
};

template<class T> class UnkType_10e04840_Array : public UnkType_10e04840_ArrayBase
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

class UnkType_10e04840 : public UnkType_10e04840_Array<int>
{
public:
    void Unk_10e04840(int Index, int Value);
};

// UnkType_10e04840::Unk_10e04840
void UnkType_10e04840::Unk_10e04840(int Index, int Value)
{
    int Count = Num;
    if ( Count <= Index )
    {
        int NewNum = Index + 1;
        if ( NewNum > Count )
        {
            Reserve(NewNum);
            for ( int i = Count; i < NewNum; i++ )
            {
                ( *this )(i) = 0;
            }
        }
        Num = NewNum;
    }
    ( *this )(Index) = Value;
}

// Thiscall method at VA 0x10ff4430 of an array of 16-byte elements (data at 0x00, count at 0x04,
// capacity in the low 31 bits of 0x08): when the array is full, calls the cdecl function at VA
// 0x10dfc430 with the array and the element size, then returns the address of the next element and
// increments the count. The type, method and member names are invented; the offsets and addresses
// are the binary's.

struct UnkType_10ff4430_Element
{
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0c;
};

class UnkType_10ff4430;

void __cdecl Unk_10dfc430(UnkType_10ff4430* Array, int ElementSize);

class UnkType_10ff4430
{
public:
    UnkType_10ff4430_Element* Unk_10ff4430();

private:
    UnkType_10ff4430_Element* unk_0;
    int unk_4;
    int unk_8;
};

// UnkType_10ff4430::Unk_10ff4430
UnkType_10ff4430_Element* UnkType_10ff4430::Unk_10ff4430()
{
    if ( unk_4 == ( unk_8 & 0x7fffffff ) )
    {
        Unk_10dfc430(this, sizeof(UnkType_10ff4430_Element));
    }
    return &unk_0[unk_4++];
}

// Thiscall method at VA 0x10ff44b0 of an array of 8-byte elements (data at 0x00, count at 0x04,
// capacity in the low 31 bits of 0x08): when the array is full, calls the cdecl function at VA
// 0x10dfc430 with the array and the element size, then returns the address of the next element and
// increments the count. The type, method and member names are invented; the offsets and addresses
// are the binary's.

struct UnkType_10ff44b0_Element
{
    int unk_00;
    int unk_04;
};

class UnkType_10ff44b0;

void __cdecl Unk_10dfc430(UnkType_10ff44b0* Array, int ElementSize);

class UnkType_10ff44b0
{
public:
    UnkType_10ff44b0_Element* Unk_10ff44b0();

private:
    UnkType_10ff44b0_Element* unk_0;
    int unk_4;
    int unk_8;
};

// UnkType_10ff44b0::Unk_10ff44b0
UnkType_10ff44b0_Element* UnkType_10ff44b0::Unk_10ff44b0()
{
    if ( unk_4 == ( unk_8 & 0x7fffffff ) )
    {
        Unk_10dfc430(this, sizeof(UnkType_10ff44b0_Element));
    }
    return &unk_0[unk_4++];
}

// Thiscall method at VA 0x10ffe8f0 of an array of 48-byte elements (data at 0x00, count at 0x04,
// capacity in the low 31 bits of 0x08): when the array is full, calls the cdecl function at VA
// 0x10dfc430 with the array and the element size, then returns the address of the next element and
// increments the count. The type, method and member names are invented; the offsets and addresses
// are the binary's.

struct UnkType_10ffe8f0_Element
{
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0c;
    int unk_10;
    int unk_14;
    int unk_18;
    int unk_1c;
    int unk_20;
    int unk_24;
    int unk_28;
    int unk_2c;
};

class UnkType_10ffe8f0;

void __cdecl Unk_10dfc430(UnkType_10ffe8f0* Array, int ElementSize);

class UnkType_10ffe8f0
{
public:
    UnkType_10ffe8f0_Element* Unk_10ffe8f0();

private:
    UnkType_10ffe8f0_Element* unk_0;
    int unk_4;
    int unk_8;
};

// UnkType_10ffe8f0::Unk_10ffe8f0
UnkType_10ffe8f0_Element* UnkType_10ffe8f0::Unk_10ffe8f0()
{
    if ( unk_4 == ( unk_8 & 0x7fffffff ) )
    {
        Unk_10dfc430(this, sizeof(UnkType_10ffe8f0_Element));
    }
    return &unk_0[unk_4++];
}

// Thiscall method at VA 0x10fffe70 of an array of 32-byte elements (data at 0x00, count at 0x04,
// capacity in the low 31 bits of 0x08): when the array is full, calls the cdecl function at VA
// 0x10dfc430 with the array and the element size, then copies its argument into the next element
// and increments the count. The type, method and member names are invented; the offsets and
// addresses are the binary's.

struct UnkType_10fffe70_Element
{
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0c;
    int unk_10;
    int unk_14;
    int unk_18;
    int unk_1c;

    UnkType_10fffe70_Element& operator=(const UnkType_10fffe70_Element& Other)
    {
        unk_00 = Other.unk_00;
        unk_04 = Other.unk_04;
        unk_08 = Other.unk_08;
        unk_0c = Other.unk_0c;
        unk_10 = Other.unk_10;
        unk_14 = Other.unk_14;
        unk_18 = Other.unk_18;
        unk_1c = Other.unk_1c;
        return *this;
    }
};

class UnkType_10fffe70;

void __cdecl Unk_10dfc430(UnkType_10fffe70* Array, int ElementSize);

class UnkType_10fffe70
{
public:
    void Unk_10fffe70(const UnkType_10fffe70_Element& Element);

private:
    UnkType_10fffe70_Element* unk_0;
    int unk_4;
    int unk_8;
};

// UnkType_10fffe70::Unk_10fffe70
void UnkType_10fffe70::Unk_10fffe70(const UnkType_10fffe70_Element& Element)
{
    UnkType_10fffe70_Element* Slot;

    if ( unk_4 == ( unk_8 & 0x7fffffff ) )
    {
        Unk_10dfc430(this, sizeof(UnkType_10fffe70_Element));
    }
    Slot = &unk_0[unk_4++];
    *Slot = Element;
}
