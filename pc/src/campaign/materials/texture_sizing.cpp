// texture_sizing.cpp -- UTexture: a new size for it, and the brightest colour in it
#include "texture_object.h"

BYTE appCeilLogTwo(DWORD Value);        // 0x3cb8b0

// UTexture::SetMaxColor: takes the largest value of each part of all colours that the texels use. The name is
// invented.
void UTexture::SetMaxColor()
{
    if (Palette) {
        MaxColor = FColor(0, 0, 0, 0);
        FColor *Colors = (FColor *)Palette->Colors.Data;
        for (INT i = 0; i < Mips.ArrayNum; i++) {
            FMipmap &Mip = Mips(i);
            for (INT j = 0; j < Mips(i).DataArray.ArrayNum; j++) {
                FColor Color = Colors[Mip.DataArray(j)];
                if (Format == TEXT_RGBA32_4 || Format == TEXF_P4) {
                    Color = Colors[Mip.DataArray(j) & 15];
                    MaxColor.R = Max(MaxColor.R, Color.R);
                    MaxColor.G = Max(MaxColor.G, Color.G);
                    MaxColor.B = Max(MaxColor.B, Color.B);
                    MaxColor.A = Max(MaxColor.A, Color.A);
                    Color = Colors[Mip.DataArray(j) >> 4];
                }
                MaxColor.R = Max(MaxColor.R, Color.R);
                MaxColor.G = Max(MaxColor.G, Color.G);
                MaxColor.B = Max(MaxColor.B, Color.B);
                MaxColor.A = Max(MaxColor.A, Color.A);
            }
        }
    } else {
        MaxColor = FColor(255, 255, 255, 255);
    }
}

// UTexture::Init: gives the texture one size with empty texels
void UTexture::Init(INT InUSize, INT InVSize)
{
    USize = UClamp = InUSize;
    VSize = VClamp = InVSize;
    UBits = appCeilLogTwo(USize);
    VBits = appCeilLogTwo(VSize);
    Mips.Empty();
    if (Format == TEXF_RGBA8)
        new(Mips) FMipmap(UBits, VBits, USize * VSize * 4);
    else if (Format == TEXF_G16)
        new(Mips) FMipmap(UBits, VBits, USize * VSize * 2);
    else if (Format == TEXF_P4)
        new(Mips) FMipmap(UBits, VBits, USize * VSize / 2);
    else if (Format == TEXT_RGBA32_4) {
        INT Size = (USize * VSize / 2 + 15) & ~15;
        new(Mips) FMipmap(UBits, VBits, Size);
    } else if (Format == TEXT_RGBA32_8) {
        INT Size = (USize * VSize + 15) & ~15;
        new(Mips) FMipmap(UBits, VBits, Size);
    } else if (Format == TEXF_RRRGGGBBB)
        new(Mips) FMipmap(UBits, VBits, USize * VSize * 3);
    else
        new(Mips) FMipmap(UBits, VBits);
    Mips(0).Clear();
}
