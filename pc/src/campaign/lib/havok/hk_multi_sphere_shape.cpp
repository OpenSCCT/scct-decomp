// hk_multi_sphere_shape.cpp -- functions at file offsets 0x6fdd80 to 0x6fff90.

// Constructor at VA 0x10ffdd80: constructs the 4-byte member at 0x00 with the constructor at VA
// 0x10e119f0, clears the members at 0x04 and 0x08 and sets the one at 0x0c to 0x80000000. The class
// names are invented; the offsets and addresses are the binary's.

class UnkType_10e119f0
{
public:
    UnkType_10e119f0();

private:
    int unk_00;
};

class UnkType_10ffdd80
{
public:
    UnkType_10ffdd80();

private:
    UnkType_10e119f0 unk_00;
    int unk_04;
    int unk_08;
    unsigned int unk_0c;
};

// UnkType_10ffdd80::UnkType_10ffdd80
UnkType_10ffdd80::UnkType_10ffdd80()
{
    unk_04 = 0;
    unk_08 = 0;
    unk_0c = 0x80000000;
}

// Cdecl function at VA 0x10ffdda0 taking a pointer: when it is not null, constructs an object there
// in place: the base constructor at VA 0x10e119f0 runs, then 0x04 is set to 0, 0x08 is set to 0,
// 0x0c is set to 0x80000000. It reads like a template's construct-in-place helper. The type and
// function names are invented; the offsets and addresses are the binary's.

inline void* __cdecl operator new(unsigned int Size, void* Where) throw()
{
    return Where;
}

class UnkType_10ffdda0_Base
{
public:
    UnkType_10ffdda0_Base();

private:
    int unk_00;
};

class UnkType_10ffdda0 : public UnkType_10ffdda0_Base
{
public:
    UnkType_10ffdda0()
        : unk_04(0)
        , unk_08(0)
        , unk_0c(0x80000000)
    {
    }

private:
    int unk_04;
    int unk_08;
    unsigned int unk_0c;
};

// Unk_10ffdda0
void __cdecl Unk_10ffdda0(void* Memory)
{
    new(Memory) UnkType_10ffdda0;
}

// Thiscall method at VA 0x10ffff90 taking a target: calls the method at VA 0x10e0f570 with it, then
// for each of the 32-byte pairs the pointer at 0x10 addresses (count at 0x14) appends both 16-byte
// halves to the array at 0x04 of the target, growing it through the cdecl function at VA 0x10dfc430
// when full. The type, method and member names are invented; the offsets and addresses are the
// binary's.

struct UnkType_10ffff90_Value
{
    int unk_0;
    int unk_4;
    int unk_8;
    int unk_c;

    UnkType_10ffff90_Value& operator=(const UnkType_10ffff90_Value& Other)
    {
        unk_0 = Other.unk_0;
        unk_4 = Other.unk_4;
        unk_8 = Other.unk_8;
        unk_c = Other.unk_c;
        return *this;
    }
};

struct UnkType_10ffff90_Array;

void __cdecl Unk_10dfc430(UnkType_10ffff90_Array* Array, int ElementSize);

struct UnkType_10ffff90_Array
{
    UnkType_10ffff90_Value* unk_0;
    int unk_4;
    int unk_8;

    // UnkType_10ffff90_Array::Add
    // guess: appends one value, growing the storage through VA 0x10dfc430 when it is full.
    void Add(const UnkType_10ffff90_Value& Value)
    {
        if ( unk_4 == ( unk_8 & 0x7fffffff ) )
        {
            Unk_10dfc430(this, sizeof(UnkType_10ffff90_Value));
        }
        UnkType_10ffff90_Value* Element = &unk_0[unk_4++];

        *Element = Value;
    }
};

struct UnkType_10ffff90_Target
{
    int unk_0;
    UnkType_10ffff90_Array unk_4;
};

struct UnkType_10ffff90_Pair
{
    UnkType_10ffff90_Value unk_00;
    UnkType_10ffff90_Value unk_10;
};

class UnkType_10ffff90
{
public:
    void Unk_10ffff90(UnkType_10ffff90_Target* Target);
    void Unk_10e0f570(UnkType_10ffff90_Target* Target);

private:
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0c;
    UnkType_10ffff90_Pair* unk_10;
    int unk_14;
};

// UnkType_10ffff90::Unk_10ffff90
void UnkType_10ffff90::Unk_10ffff90(UnkType_10ffff90_Target* Target)
{
    int Count;
    int i;

    Unk_10e0f570(Target);
    Count = unk_14;
    for ( i = 0; i < Count; i++ )
    {
        Target->unk_4.Add(unk_10[i].unk_00);
        Target->unk_4.Add(unk_10[i].unk_10);
    }
}
