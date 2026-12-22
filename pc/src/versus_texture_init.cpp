// versus_texture_init.cpp -- sizes a texture and gives it one empty mipmap
#include "versus_texture_layout.h"
#include "versus_app_memzero.h"

BYTE appCeilLogTwo(DWORD N);    // 0x12050

// UTexture::Init: texture sizes are powers of two; the mipmap holds zeroes.
void UTexture::Init(INT InUSize, INT InVSize)
{
    USize = UClamp = InUSize;
    VSize = VClamp = InVSize;
    UBits = appCeilLogTwo(USize);
    VBits = appCeilLogTwo(VSize);
    Mips.Empty(0);
    if (Format == TEXF_RGBA8)
        new(Mips) FMipmap(UBits, VBits, USize * VSize * 4);
    else if (Format == TEXF_G16)
        new(Mips) FMipmap(UBits, VBits, USize * VSize * 2);
    else
        new(Mips) FMipmap(UBits, VBits);
    appMemzero(Mips(0).DataArray.Data, Mips(0).DataArray.Num());
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_f2d00(UTexture *A, UTexture *B)
{
    Escape(&GMalloc);
    A->UTexture::Init(256, 128);
    B->UTexture::Init(64, 32);
}
