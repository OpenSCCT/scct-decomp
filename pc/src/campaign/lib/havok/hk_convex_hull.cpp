// hk_convex_hull.cpp -- functions at file offsets 0x591230 to 0x593a30.

#include "memory_global.h"

// Cdecl function at VA 0x10e91230: constructs a 1040-byte local object (constructor at VA
// 0x10e98960), passes it with its two arguments to the cdecl functions at VA 0x10e90ee0 and VA
// 0x10e95ca0, then destroys it, which frees the storage of its array of 8-byte entries at 0x04
// through the allocator (sixth virtual method) unless the top bit of its capacity word is set. All
// names are invented.

struct UnkType_10e91230_Element8
{
    int unk_00;
    int unk_04;
};

struct UnkType_10e91230_Array
{
    UnkType_10e91230_Element8* unk_00;
    int unk_04;
    int unk_08;

    // UnkType_10e91230_Array::~UnkType_10e91230_Array
    // guess: frees the storage unless the top bit of the capacity word marks it as not owned.
    ~UnkType_10e91230_Array()
    {
        if ( ( unk_08 & 0x80000000 ) == 0 )
        {
            GUnk_1131b3d8->VirtualSlot5(
                unk_00, ( unk_08 & 0x7fffffff ) * sizeof(UnkType_10e91230_Element8), 0x12);
        }
    }
};

class UnkType_10e91230_Local
{
public:
    UnkType_10e91230_Local();

private:
    int unk_00;
    UnkType_10e91230_Array unk_04;
    int unk_10[0x400 / 4];
};

void Unk_10e90ee0(int First, UnkType_10e91230_Local* Local, int Second);

void Unk_10e95ca0(UnkType_10e91230_Local* Local, int Second);

// Unk_10e91230
void Unk_10e91230(int First, int Second)
{
    UnkType_10e91230_Local Local;
    Unk_10e90ee0(First, &Local, Second);
    Unk_10e95ca0(&Local, Second);
}

// File offset 0x5929f0, VA 0x10e929f0: when Points holds any entries it sets both corners of Box to
// the first point and then widens them to the per-component minimum and maximum of the x, y and z
// floats of every point. The function, structure, member and parameter names are invented; the
// offset and the bytes are the binary's.

struct UnkType_10e929f0_Point
{
    float X;
    float Y;
    float Z;
    float W;

    UnkType_10e929f0_Point& operator=(const UnkType_10e929f0_Point& Other)
    {
        X = Other.X;
        Y = Other.Y;
        Z = Other.Z;
        W = Other.W;
        return *this;
    }
};

struct UnkType_10e929f0_Array
{
    UnkType_10e929f0_Point* Data;
    int Num;
};

struct UnkType_10e929f0_Box
{
    UnkType_10e929f0_Point Min;
    UnkType_10e929f0_Point Max;
};

template<class T> inline T Min(const T A, const T B)
{
    return ( A < B ) ? A : B;
}

template<class T> inline T Max(const T A, const T B)
{
    return ( A > B ) ? A : B;
}

// Unk_10e929f0
void Unk_10e929f0(const UnkType_10e929f0_Array* Points, UnkType_10e929f0_Box* Box)
{
    int i;

    if ( Points->Num > 0 )
    {
        Box->Min = Points->Data[0];
        Box->Max = Points->Data[0];
        for ( i = 0; i < Points->Num; i++ )
        {
            Box->Min.X = Min(Box->Min.X, Points->Data[i].X);
            Box->Max.X = Max(Box->Max.X, Points->Data[i].X);
            Box->Min.Y = Min(Box->Min.Y, Points->Data[i].Y);
            Box->Max.Y = Max(Box->Max.Y, Points->Data[i].Y);
            Box->Min.Z = Min(Box->Min.Z, Points->Data[i].Z);
            Box->Max.Z = Max(Box->Max.Z, Points->Data[i].Z);
        }
    }
}

// File offset 0x593a30, VA 0x10e93a30: it orders the three pointers at offsets 0x10, 0x14 and 0x18
// by the unsigned shorts they point to, smallest first, with three compare-and-exchange steps. The
// class, method and member names are invented; the offset and the bytes are the binary's.

template<class T> inline void Exchange(T& A, T& B)
{
    const T Temp = A;
    A = B;
    B = Temp;
}

class UnkType_10e93a30
{
public:
    int unk_0;
    int unk_4;
    int unk_8;
    int unk_c;
    unsigned short* unk_10;
    unsigned short* unk_14;
    unsigned short* unk_18;

    void Unk_10e93a30();
};

// UnkType_10e93a30::Unk_10e93a30
void UnkType_10e93a30::Unk_10e93a30()
{
    if ( *unk_10 > *unk_14 )
    {
        Exchange(unk_10, unk_14);
    }
    if ( *unk_14 > *unk_18 )
    {
        Exchange(unk_14, unk_18);
    }
    if ( *unk_10 > *unk_14 )
    {
        Exchange(unk_10, unk_14);
    }
}
