// versus_d3dx_zcalloc.cpp -- D3DX zlib's C-runtime allocation callback
#include "versus_d3dx_zlib.h"

extern "C" void *__cdecl calloc(unsigned int Count, unsigned int Size);

// zcalloc
D3DX::voidpf __cdecl zcalloc(D3DX::voidpf, D3DX::uInt Items, D3DX::uInt Size)
{
    return calloc(Items, Size);
}
