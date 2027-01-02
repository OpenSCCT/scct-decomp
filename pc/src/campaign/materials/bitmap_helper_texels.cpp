// bitmap_helper_texels.cpp -- palettes of the image files and mips of the DDS files that the texture factory reads
#include "bitmap_helpers.h"

// FBitmapHelper::FillPalette: reads the colours of a BMP file. Says whether one of them has alpha. The name is
// invented.
bool FBitmapHelper::FillPalette(UPalette *Palette)
{
    const BYTE *Source = Buffer + sizeof(FBitmapFile) + sizeof(FBitmapInfo);
    Palette->Colors.Empty();
    INT NumColors = 256;
    if (Info->BitCount == 4)
        NumColors = 16;
    bool bAlpha = false;
    INT i;
    for (i = 0; i < Min<INT>(NumColors, Info->ClrUsed ? Info->ClrUsed : NumColors); i++) {
        if (Source[i * 4 + 3]) {
            bAlpha = true;
            break;
        }
    }
    for (i = 0; i < Min<INT>(NumColors, Info->ClrUsed ? Info->ClrUsed : NumColors); i++)
        new(Palette->Colors) FColor(Source[i * 4 + 2], Source[i * 4 + 1], Source[i * 4],
                                    bAlpha ? Source[i * 4 + 3] : 255);
    while (Palette->Colors.Num() < NumColors)
        new(Palette->Colors) FColor(0, 0, 0, 255);
    return bAlpha;
}

// FPCXHelper::FillPalette: reads the 256 colours at the end of a PCX file. The name is invented.
bool FPCXHelper::FillPalette(UPalette *Palette)
{
    const BYTE *Source = Buffer + Length - 256 * 3;
    Palette->Colors.Empty();
    for (INT i = 0; i < 256; i++)
        new(Palette->Colors) FColor(Source[i * 3], Source[i * 3 + 1], Source[i * 3 + 2], 255);
    return false;
}

// FDDSHelper::FillTexture: copies the mips or the layers of a DDS file. The name is invented. The mip of a volume
// texture is made with sizes where the other one gets numbers of bits.
void FDDSHelper::FillTexture(UTexture *Texture, INT Option2)
{
    if (!bKeepsFormat) {
        Texture->Format = Format;
        if (!(File->Flags & 0x800000)) {
            Texture->Init(File->Width, File->Height);
            Texture->PostLoad();
        }
        Texture->Mips.Empty();
    }
    const BYTE *Source = Buffer + sizeof(FDDSFile);
    if (File->Flags & 0x800000) {
        Texture->USize = File->Width;
        Texture->VSize = File->Height;
        ((UVolumeTexture *)Texture)->WSize = File->Depth;
        INT Size;
        if (Texture->Format == TEXF_DXT1)
            Size = DWORD(File->Depth * File->Width * File->Height) / 2;
        else if (Texture->Format == TEXF_RGBA8)
            Size = File->Depth * File->Width * File->Height * 4;
        else
            Size = File->Depth * File->Width * File->Height;
        FMipmap *Mip = new(Texture->Mips) FMipmap(File->Width, File->Height, Size);
        appMemcpy(&Mip->DataArray(0), Source, Size);
    } else if (Texture->Format != TEXF_NODATA) {
        INT Width = File->Width;
        INT Height = File->Height;
        INT NumMips = File->MipMapCount > 0 ? File->MipMapCount : 1;
        for (INT i = 0; i < NumMips; i++) {
            if (Width < 4 || Height < 4)
                break;
            INT Size = GetTextureBytes(Texture->Format, Width * Height);
            FMipmap *Mip = new(Texture->Mips) FMipmap(Max(Texture->UBits - i, 0), Max(Texture->VBits - i, 0), Size);
            appMemcpy(&Mip->DataArray(0), Source, Size);
            Source += Size;
            Width = (Width + 1) / 2;
            Height = (Height + 1) / 2;
        }
    }
}
