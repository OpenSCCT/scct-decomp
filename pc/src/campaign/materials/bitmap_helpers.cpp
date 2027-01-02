// bitmap_helpers.cpp -- the readers of BMP, PCX, TGA and DDS files for the texture factory
#include "bitmap_helpers.h"

// The smallest multiple of Alignment that is not below Value. The name is invented.
inline DWORD AlignUp(DWORD Value, DWORD Alignment) { return (Value + Alignment - 1) & ~(Alignment - 1); }

// A macro: the binary reads its argument twice.
#define IS_POWER_OF_TWO(Value) (((Value) & ((Value) - 1)) == 0)

// FBitmapHelper::FBitmapHelper: takes the format from the number of bits of a texel. The name is the one of the
// allocation tag UTextureFactory::BitmapHelper.
FBitmapHelper::FBitmapHelper(const BYTE *InBuffer, INT InLength, UBOOL bInKeepsFormat)
    : FTextureFile(InBuffer, InLength, bInKeepsFormat)
{
    Info = (FBitmapInfo *)(InBuffer + sizeof(FBitmapFile));
    if (Info->BitCount == 4)
        SetFormat(TEXF_P4);
    else if (Info->BitCount == 8)
        SetFormat(TEXF_P8);
    else if (Info->BitCount == 16)
        SetFormat(TEXF_G16);
    else if (Info->BitCount == 24)
        SetFormat(TEXF_RGBA8);
    SetSize(Info->Width, Info->Height);
}

// FBitmapHelper::HasPalette: a BMP file of 4 or 8 bits has one. The name is invented.
bool FBitmapHelper::HasPalette()
{
    return Info->BitCount == 4 || Info->BitCount == 8;
}

// FBitmapHelper::IsValid: whether the engine can read this BMP file. The name is invented, the texts are the binary's.
bool FBitmapHelper::IsValid(FOutputDevice &Ar)
{
    if (Length >= sizeof(FBitmapFile) + sizeof(FBitmapInfo) && Buffer[0] == 'B' && Buffer[1] == 'M') {
        if (IS_POWER_OF_TWO(Info->Width) && IS_POWER_OF_TWO(Info->Height)) {
            if (Info->Compression) {
                Ar.Logf(L"RLE compression of BMP images not supported");
                return false;
            }
            if (Info->Planes == 1 && (Info->BitCount == 4 || Info->BitCount == 8 || Info->BitCount == 16
                                      || Info->BitCount == 24))
                return true;
            Ar.Logf(L"BMP uses an unsupported format (%i/%i)", Info->Planes, Info->BitCount);
            return false;
        } else {
            Ar.Logf(L"Texture dimensions are not powers of two");
        }
    }
    return false;
}

// FTGAHelper::FTGAHelper: takes the format from the number of bits of a texel. The name is the one of the allocation
// tag UTextureFactory::TGAHelper.
FTGAHelper::FTGAHelper(const BYTE *InBuffer, INT InLength, UBOOL bInKeepsFormat)
    : FTextureFile(InBuffer, InLength, bInKeepsFormat)
{
    FTGAFile *File = (FTGAFile *)InBuffer;
    if (File->BitsPerPixel == 32)
        SetFormat(TEXF_RGBA8);
    else if (File->BitsPerPixel == 16)
        SetFormat(TEXF_G16);
    SetSize(File->Width, File->Height);
}

// FTGAHelper::IsValid: whether the engine can read this TGA file. The name is invented, the text is the binary's.
bool FTGAHelper::IsValid(FOutputDevice &Ar)
{
    FTGAFile *File = (FTGAFile *)Buffer;
    if (Length >= sizeof(FTGAFile) && File->ImageType == 2) {
        if (File->BitsPerPixel == 32 || File->BitsPerPixel == 16)
            return true;
        Ar.Logf(L"TGA uses an unsupported bit-depth: %u", File->BitsPerPixel);
    }
    return false;
}

// FPCXHelper::FPCXHelper: takes size and format from the head of the file. The name is the one of the allocation tag
// UTextureFactory::PCXHelper.
FPCXHelper::FPCXHelper(const BYTE *InBuffer, INT InLength, UBOOL bInKeepsFormat)
    : FTextureFile(InBuffer, InLength, bInKeepsFormat)
{
    File = (FPCXFile *)InBuffer;
    Width = File->XMax - File->XMin + 1;
    Height = File->YMax - File->YMin + 1;
    if (File->NumPlanes == 1 && File->BitsPerPixel == 8)
        SetFormat(TEXF_P8);
    else if (File->NumPlanes == 3 && File->BitsPerPixel == 8)
        SetFormat(TEXF_RGBA8);
    SetSize(Width, Height);
}

// FPCXHelper::HasPalette: a PCX file of one plane with 8 bits has one. The name is invented.
bool FPCXHelper::HasPalette()
{
    return File->NumPlanes == 1 && File->BitsPerPixel == 8;
}

// FPCXHelper::IsValid: whether the engine can read this PCX file. The name is invented, the texts are the binary's.
bool FPCXHelper::IsValid(FOutputDevice &Ar)
{
    if (Length >= sizeof(FPCXFile) && File->Manufacturer == 10) {
        if (IS_POWER_OF_TWO(Width) && IS_POWER_OF_TWO(Height)) {
            if (!((File->NumPlanes == 3 || File->NumPlanes == 1) && File->BitsPerPixel == 8)) {
                if (&Ar)
                    Ar.Logf(L"PCX uses an unsupported format (%i/%i)", File->NumPlanes, File->BitsPerPixel);
                return false;
            }
            return true;
        } else {
            Ar.Logf(L"Texture dimensions are not powers of two");
            return false;
        }
    }
    return false;
}

// FDDSHelper::FDDSHelper: takes the format from the description of a texel. The name is the one of the allocation tag
// UTextureFactory::DDSHelper.
FDDSHelper::FDDSHelper(const BYTE *InBuffer, INT InLength, UBOOL bInKeepsFormat)
    : FTextureFile(InBuffer, InLength, bInKeepsFormat)
{
    INT NewFormat = TEXF_NODATA;
    File = (FDDSFile *)InBuffer;
    DWORD FourCC = File->FourCC;
    if ((FourCC & 0xff) == 'D' && (FourCC & 0xff00) == 'X' << 8 && (FourCC & 0xff0000) == 'T' << 16) {
        switch (FourCC >> 24) {
            case '1': NewFormat = TEXF_DXT1; break;
            case '3': NewFormat = TEXF_DXT3; break;
            case '5': NewFormat = TEXF_DXT5; break;
        }
    } else if (File->Flags & 0x800000) {
        NewFormat = TEXF_RGBA8;
    } else if (File->FormatFlags & 0x40) {
        if (File->RGBBitCount == 16 && File->RBitMask == 0xf800 && File->GBitMask == 0x7e0 && File->BBitMask == 0x1f)
            NewFormat = TEXF_RGB16;
    } else if (File->FormatFlags & 2) {
        if (File->RGBBitCount == 8)
            NewFormat = TEXF_G8;
    } else if (File->FormatFlags & 0x80000) {
        if (File->RGBBitCount == 16 && File->RBitMask == 0xff && File->GBitMask == 0xff00)
            NewFormat = TEXF_DUDV16;
    }
    SetFormat(NewFormat);
    SetSize(File->Width, File->Height);
}

// FDDSHelper::IsVolume: whether the DDS file has layers. The name is invented.
INT FDDSHelper::IsVolume()
{
    return File->Flags & 0x800000;
}

// FDDSHelper::IsValid: whether the engine can read this DDS file. The name is invented, the text is the binary's.
bool FDDSHelper::IsValid(FOutputDevice &Ar)
{
    if (Length >= sizeof(FDDSFile) && File->Magic == 0x20534444) {
        DWORD FourCC = File->FourCC;
        if ((FourCC & 0xff) == 'D' && (FourCC & 0xff00) == 'X' << 8 && (FourCC & 0xff0000) == 'T' << 16) {
            DWORD Kind = FourCC >> 24;
            if (Kind != '1' && Kind != '3' && Kind != '5') {
                Ar.Logf(L"DXT%c is not currently supported.", Kind);
                return false;
            }
        }
        return true;
    }
    return false;
}

// MakeBitmapHelper: tries the readers one after the other. The name is the one of an allocation tag.
FTextureFile *MakeBitmapHelper(const BYTE *Buffer, INT Length, FOutputDevice &Ar)
{
    if (FBitmapHelper(Buffer, Length, 0).IsValid(Ar))
        return new(L"UTextureFactory::BitmapHelper") FBitmapHelper(Buffer, Length, 0);
    if (FPCXHelper(Buffer, Length, 0).IsValid(Ar))
        return new(L"UTextureFactory::PCXHelper") FPCXHelper(Buffer, Length, 0);
    if (FTGAHelper(Buffer, Length, 0).IsValid(Ar))
        return new(L"UTextureFactory::TGAHelper") FTGAHelper(Buffer, Length, 0);
    if (FDDSHelper(Buffer, Length, 0).IsValid(Ar))
        return new(L"UTextureFactory::DDSHelper") FDDSHelper(Buffer, Length, 0);
    return 0;
}

// FBitmapHelper::FillTexture: copies the picture into the first mip, from the bottom line up. The name is invented.
void FBitmapHelper::FillTexture(UTexture *Texture, INT Option2)
{
    FBitmapFile *File = (FBitmapFile *)Buffer;
    if (!bKeepsFormat) {
        Texture->Format = Format;
        Texture->Init(Info->Width, Info->Height);
        Texture->PostLoad();
    }
    if (Info->BitCount == 4) {
        for (INT Y = 0; Y < (INT)Info->Height; Y++) {
            appMemcpy(&Texture->Mips(0).DataArray((Info->Height - 1 - Y) * Info->Width / 2),
                      Buffer + File->OffBits + Y * AlignUp(Info->Width / 2, 4), Info->Width / 2);
            for (DWORD X = 0; X < Info->Width / 2; X++) {
                BYTE Texels = Texture->Mips(0).DataArray((Info->Height - 1 - Y) * Info->Width / 2 + X);
                Texture->Mips(0).DataArray((Info->Height - 1 - Y) * Info->Width / 2 + X) = (Texels >> 4) | (Texels << 4);
            }
        }
    } else if (Info->BitCount == 8) {
        for (INT Y = 0; Y < (INT)Info->Height; Y++)
            appMemcpy(&Texture->Mips(0).DataArray((Info->Height - 1 - Y) * Info->Width),
                      Buffer + File->OffBits + Y * AlignUp(Info->Width, 4), Info->Width);
    } else if (Info->BitCount == 16) {
        _WORD *Source = (_WORD *)(Buffer + File->OffBits);
        for (INT Y = 0; Y < (INT)Info->Height; Y++)
            appMemcpy((_WORD *)&Texture->Mips(0).DataArray(0) + ((INT)Info->Height - 1 - Y) * (INT)Info->Width,
                      Source + Y * (INT)Info->Width, Info->Width * 2);
    } else if (Info->BitCount == 24) {
        const BYTE *Source = Buffer + File->OffBits;
        for (INT Y = 0; Y < (INT)Info->Height; Y++) {
            BYTE *Dest = &Texture->Mips(0).DataArray((Info->Height - 1 - Y) * Info->Width * 4);
            const BYTE *Line = Source + Y * Info->Width * 3;
            for (INT X = 0; X < (INT)Info->Width; X++) {
                *Dest++ = *Line++;
                *Dest++ = *Line++;
                *Dest++ = *Line++;
                *Dest++ = 255;
            }
        }
    }
}

// FTGAHelper::FillTexture: copies the picture into the first mip, from the bottom line up. The name is invented.
void FTGAHelper::FillTexture(UTexture *Texture, INT Option2)
{
    FTGAFile *File = (FTGAFile *)Buffer;
    if (!bKeepsFormat) {
        Texture->Format = Format;
        Texture->Init(File->Width, File->Height);
        Texture->PostLoad();
    }
    if (File->BitsPerPixel == 32) {
        DWORD *Source = (DWORD *)(Buffer + sizeof(FTGAFile) + File->IdFieldLength
                                  + (File->ColorMapEntrySize + 4) / 8 * File->ColorMapLength);
        DWORD *Dest = (DWORD *)&Texture->Mips(0).DataArray(0);
        for (INT Y = 0; Y < File->Height; Y++)
            appMemcpy(&Dest[Y * File->Width], &Source[(File->Height - Y - 1) * File->Width], File->Width * 4);
    } else if (File->BitsPerPixel == 16) {
        _WORD *Source = (_WORD *)(Buffer + sizeof(FTGAFile) + File->IdFieldLength
                                  + (File->ColorMapEntrySize + 4) / 8 * File->ColorMapLength);
        _WORD *Dest = (_WORD *)&Texture->Mips(0).DataArray(0);
        for (INT Y = 0; Y < File->Height; Y++)
            appMemcpy(&Dest[Y * File->Width], &Source[(File->Height - Y - 1) * File->Width], File->Width * 2);
    }
}
