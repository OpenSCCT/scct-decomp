// texture_mipmap_link.cpp -- bodies the texture functions call, for the link only
#include "texture_layout.h"

// number of bits needed to hold values below N.
extern const BYTE GLogs[256];
__declspec(noinline) BYTE appCeilLogTwo(DWORD Arg)
{
    if (--Arg == (DWORD)-1)
        return 0;
    BYTE Shift = Arg <= 0x10000 ? (Arg > 0x100 ? 8 : 0) : (Arg > 0x1000000 ? 24 : 16);
    return GLogs[Arg >> Shift] + Shift;
}

// FMipmap::FMipmap
__declspec(noinline) FMipmap::FMipmap()
{
}

// FMipmap::FMipmap
__declspec(noinline) FMipmap::FMipmap(BYTE InUBits, BYTE InVBits)
    : FMipmapBase(InUBits, InVBits), DataArray(USize * VSize)
{
}

// FMipmap::FMipmap
__declspec(noinline) FMipmap::FMipmap(BYTE InUBits, BYTE InVBits, INT InSize)
    : FMipmapBase(InUBits, InVBits), DataArray(InSize)
{
}

// TArray<T>::Empty
template<class T> __declspec(noinline) void TArray<T>::Empty(INT Slack)
{
    for (INT i = 0; i < ArrayNum; i++)
        (&(*this)(i))->~T();
    FArray::Empty(sizeof(T), Slack);
}
template void TArray<FMipmap>::Empty(INT Slack);
