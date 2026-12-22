// versus_texture_mipmap_link.cpp -- bodies the texture functions call, for the link only
#include "versus_texture_layout.h"

// 0x12050: number of bits needed to hold values below N.
extern const BYTE GLogs[256];
__declspec(noinline) BYTE appCeilLogTwo(DWORD Arg)
{
    if (--Arg == (DWORD)-1)
        return 0;
    BYTE Shift = Arg <= 0x10000 ? (Arg > 0x100 ? 8 : 0) : (Arg > 0x1000000 ? 24 : 16);
    return GLogs[Arg >> Shift] + Shift;
}

// 0xf4d10
__declspec(noinline) FMipmap::FMipmap()
{
}

// 0xf4c20
__declspec(noinline) FMipmap::FMipmap(BYTE InUBits, BYTE InVBits)
    : FMipmapBase(InUBits, InVBits), DataArray(USize * VSize)
{
}

// 0xf4ca0
__declspec(noinline) FMipmap::FMipmap(BYTE InUBits, BYTE InVBits, INT InSize)
    : FMipmapBase(InUBits, InVBits), DataArray(InSize)
{
}

// 0xf48a0
template<class T> __declspec(noinline) void TArray<T>::Empty(INT Slack)
{
    for (INT i = 0; i < ArrayNum; i++)
        (&(*this)(i))->~T();
    FArray::Empty(sizeof(T), Slack);
}
template void TArray<FMipmap>::Empty(INT Slack);
