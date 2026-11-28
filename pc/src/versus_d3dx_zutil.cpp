// D3DX zlib's C-runtime free callback.
#include "versus_d3dx_zlib.h"

extern "C" void __cdecl free(void *Block);

// zcfree
void __cdecl zcfree(D3DX::voidpf, D3DX::voidpf Address)
{
    free(Address);
}
