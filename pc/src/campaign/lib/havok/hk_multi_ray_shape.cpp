// hk_multi_ray_shape.cpp -- functions at file offsets 0x6fded0 to 0x6ff590.

// Constructor at VA 0x10ffded0: constructs the 4-byte member at 0x00 with the constructor at VA
// 0x10e10d90, clears the members at 0x04 and 0x08 and sets the one at 0x0c to 0x80000000. The class
// names are invented; the offsets and addresses are the binary's.

class UnkType_10e10d90
{
public:
    UnkType_10e10d90();

private:
    int unk_00;
};

class UnkType_10ffded0
{
public:
    UnkType_10ffded0();

private:
    UnkType_10e10d90 unk_00;
    int unk_04;
    int unk_08;
    unsigned int unk_0c;
};

// UnkType_10ffded0::UnkType_10ffded0
UnkType_10ffded0::UnkType_10ffded0()
{
    unk_04 = 0;
    unk_08 = 0;
    unk_0c = 0x80000000;
}

// Cdecl function at VA 0x10ffdef0 taking a pointer: when it is not null, constructs an object there
// in place: the base constructor at VA 0x10e10d90 runs, then 0x04 is set to 0, 0x08 is set to 0,
// 0x0c is set to 0x80000000. It reads like a template's construct-in-place helper. The type and
// function names are invented; the offsets and addresses are the binary's.

inline void* __cdecl operator new(unsigned int Size, void* Where) throw()
{
    return Where;
}

class UnkType_10ffdef0_Base
{
public:
    UnkType_10ffdef0_Base();

private:
    int unk_00;
};

class UnkType_10ffdef0 : public UnkType_10ffdef0_Base
{
public:
    UnkType_10ffdef0()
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

// Unk_10ffdef0
void __cdecl Unk_10ffdef0(void* Memory)
{
    new(Memory) UnkType_10ffdef0;
}

// Thiscall method at VA 0x10fff590 taking a target: calls the method at VA 0x10e0f570 with it, then
// appends each of the 16-byte values from 0x10 (as many as the count at 0x0c) to the array at 0x04
// of the target, growing it through the cdecl function at VA 0x10dfc430 when full. The length of
// the value array is not known. The type, method and member names are invented; the offsets and
// addresses are the binary's.

struct UnkType_10fff590_Value
{
    int unk_0;
    int unk_4;
    int unk_8;
    int unk_c;

    UnkType_10fff590_Value& operator=(const UnkType_10fff590_Value& Other)
    {
        unk_0 = Other.unk_0;
        unk_4 = Other.unk_4;
        unk_8 = Other.unk_8;
        unk_c = Other.unk_c;
        return *this;
    }
};

struct UnkType_10fff590_Array;

void __cdecl Unk_10dfc430(UnkType_10fff590_Array* Array, int ElementSize);

struct UnkType_10fff590_Array
{
    UnkType_10fff590_Value* unk_0;
    int unk_4;
    int unk_8;

    // UnkType_10fff590_Array::Add
    // guess: appends one value, growing the storage through VA 0x10dfc430 when it is full.
    void Add(const UnkType_10fff590_Value& Value)
    {
        if ( unk_4 == ( unk_8 & 0x7fffffff ) )
        {
            Unk_10dfc430(this, sizeof(UnkType_10fff590_Value));
        }
        UnkType_10fff590_Value* Element = &unk_0[unk_4++];

        *Element = Value;
    }
};

struct UnkType_10fff590_Target
{
    int unk_0;
    UnkType_10fff590_Array unk_4;
};

class UnkType_10fff590
{
public:
    void Unk_10fff590(UnkType_10fff590_Target* Target);
    void Unk_10e0f570(UnkType_10fff590_Target* Target);

private:
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0c;
    UnkType_10fff590_Value unk_10[1];
};

// UnkType_10fff590::Unk_10fff590
void UnkType_10fff590::Unk_10fff590(UnkType_10fff590_Target* Target)
{
    int i;

    Unk_10e0f570(Target);
    for ( i = 0; i < unk_0c; i++ )
    {
        Target->unk_4.Add(unk_10[i]);
    }
}
