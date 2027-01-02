// static_texture_fetch.cpp -- copies one size of a texture to the memory of a render device
#include "static_textures.h"
#include "texture_bytes.h"
#include "../engine/editor_globals.h"
#include "../math/packed_color.h"

void CopyBytes(void *Dest, const void *Src, INT Count);                                 // 0x1390

// The false colour of a size: blue for the largest one, towards red for the smaller ones. The name is invented.
#define MIP_COLOR(MipIndex, NumMips, Alpha) \
    FPackedColor((BYTE)((MipIndex) * 255.0f / (NumMips)), \
                 (BYTE)(Abs((MipIndex) - (NumMips) / 2 / (NumMips)) * 255.0f), \
                 (BYTE)(255.0f - (MipIndex) * 255.0f / (NumMips)), Alpha)

// FStaticTexture::GetTextureData: writes one size of the texture to Dest in DestFormat. ColorMips replaces the picture
// by one flat colour for each size. Otherwise blocks and equal formats are copied row by row, and pictures with a
// palette, two-byte greys and separate planes become four bytes for each texel. Any other pair writes nothing. The name
// is from Versus.
void FStaticTexture::GetTextureData(INT MipIndex, void *Dest, INT DestStride, ETextureFormat DestFormat,
                                    UBOOL ColorMips)
{
    FMipmap *Mip = &Texture->Mips(MipIndex);
    ETextureFormat SrcFormat = (ETextureFormat)Texture->Format;
    BYTE *Src;
    if (!Texture->GetBaseData()) {
        if (!Texture->bParametric)
            Mip->DataArray.Load();
        Src = (BYTE *)Mip->DataArray.Data;
    } else {
        Src = (BYTE *)Texture->GetBaseData();
        for (INT i = 0; i < MipIndex; i++)
            Src += GetMipBytes(SrcFormat, Texture->Mips(i).USize, Texture->Mips(i).VSize);
    }
    if (ColorMips) {
        INT NumMips = Texture->Mips.Num();
        if (DestFormat == TEXF_DXT1) {
            FPackedColor Color = MIP_COLOR(MipIndex, NumMips, 255);
            QWORD Block = (QWORD)Color.Pack() << 32;
            INT Width = Max(Mip->USize, 4);
            INT Height = Max(Mip->VSize, 4);
            INT Rows = Height / 4;
            INT Columns = Width / 4;
            BYTE *DestRow = (BYTE *)Dest;
            for (INT Y = 0; Y < Rows; Y++) {
                QWORD *DestBlock = (QWORD *)DestRow;
                for (INT X = 0; X < Columns; X++)
                    *DestBlock++ = Block;
                DestRow += DestStride;
            }
        } else if (DestFormat == TEXF_DXT3 || DestFormat == TEXF_DXT5) {
            FPackedColor Color = MIP_COLOR(MipIndex, NumMips, 255);
            QWORD Block = (QWORD)Color.Pack() << 32;
            QWORD Alpha;
            if (DestFormat == TEXF_DXT3)
                Alpha = 0x7777777777777777;
            else
                Alpha = 0x8081ffffffffffff;
            INT Width = Max(Mip->USize, 4);
            INT Height = Max(Mip->VSize, 4);
            INT Rows = Height / 4;
            INT Columns = Width / 4;
            BYTE *DestRow = (BYTE *)Dest;
            for (INT Y = 0; Y < Rows; Y++) {
                QWORD *DestBlock = (QWORD *)DestRow;
                for (INT X = 0; X < Columns; X++) {
                    *DestBlock++ = Alpha;
                    *DestBlock++ = Block;
                }
                DestRow += DestStride;
            }
        } else if (DestFormat == TEXF_RGBA8) {
            FPackedColor Color = MIP_COLOR(MipIndex, NumMips, 128);
            FColor *DestPixel = (FColor *)Dest;
            INT Count = DestStride * Mip->VSize / 4;
            for (INT i = 0; i < Count; i++)
                *DestPixel++ = Color;
        }
    } else if (DestFormat == TEXF_DXT1 || DestFormat == TEXF_DXT3 || DestFormat == TEXF_DXT5) {
        BYTE *SrcRow = Src;
        BYTE *DestRow = (BYTE *)Dest;
        INT Width = Max(Mip->USize, 4);
        INT Rows = Max(Mip->VSize, 4) / 4;
        INT RowBytes = GetTextureBytes(SrcFormat, Width) * 4;
        for (INT Y = 0; Y < Rows; Y++) {
            appMemcpy(DestRow, SrcRow, RowBytes);
            SrcRow += RowBytes;
            DestRow += DestStride;
        }
    } else if (SrcFormat == DestFormat) {
        BYTE *SrcRow = Src;
        BYTE *DestRow = (BYTE *)Dest;
        INT RowBytes = GetTextureBytes(SrcFormat, Mip->USize);
        if (RowBytes == DestStride) {
            CopyBytes(DestRow, SrcRow, RowBytes * Mip->VSize);
        } else {
            for (INT Y = 0; Y < Mip->VSize; Y++) {
                appMemcpy(DestRow, SrcRow, RowBytes);
                SrcRow += RowBytes;
                DestRow += DestStride;
            }
        }
    } else if (SrcFormat == TEXF_P8) {
        if (DestFormat == TEXF_RGBA8) {
            BYTE *SrcRow = Src;
            static DWORD Palette[256];
            appMemcpy(Palette, Texture->Palette->Colors.Data, Texture->Palette->Colors.Num() * sizeof(FColor));
            if (Texture->bMasked)
                Palette[0] = 0;
            DWORD *DestRow = (DWORD *)Dest;
            INT Width = Mip->USize;
            INT Height = Mip->VSize;
            DWORD Pitch = DestStride / sizeof(FColor);
            for (INT Y = 0; Y < Height; Y++) {
                for (INT X = 0; X < Width; X++)
                    DestRow[X] = Palette[SrcRow[X]];
                DestRow += Pitch;
                SrcRow += Width;
            }
        }
    } else if (SrcFormat == TEXF_P4) {
        if (DestFormat == TEXF_RGBA8) {
            BYTE *SrcRow = Src;
            static DWORD Palette[16];
            appMemcpy(Palette, Texture->Palette->Colors.Data, Texture->Palette->Colors.Num() * sizeof(FColor));
            if (Texture->bMasked)
                Palette[0] = 0;
            DWORD *DestRow = (DWORD *)Dest;
            INT Width = Mip->USize;
            INT Height = Mip->VSize;
            DWORD Pitch = DestStride / sizeof(FColor);
            for (INT Y = 0; Y < Height; Y++) {
                for (INT X = 0; X < Width / 2; X++) {
                    DestRow[X * 2 + 1] = Palette[SrcRow[X] >> 4];
                    DestRow[X * 2] = Palette[SrcRow[X] & 15];
                }
                DestRow += Pitch;
                SrcRow += Width / 2;
            }
        }
    } else if (SrcFormat == TEXF_G16) {
        if (DestFormat == TEXF_RGBA8) {
            BYTE *SrcPixel = Src;
            FColor *DestPixel = (FColor *)Dest;
            for (INT Y = 0; Y < Mip->VSize; Y++) {
                for (INT X = 0; X < Mip->USize; X++) {
                    BYTE Grey = SrcPixel[1];
                    *DestPixel = FColor(Grey, Grey, Grey, 255);
                    SrcPixel += 2;
                    DestPixel++;
                }
                DestPixel += (DestStride - Mip->USize * sizeof(FColor)) / sizeof(FColor);
            }
        }
    } else if (SrcFormat == TEXF_RRRGGGBBB) {
        if (DestFormat == TEXF_RGBA8) {
            FColor *DestPixel = (FColor *)Dest;
            BYTE *Red = Src;
            BYTE *Green = Red + Mip->USize;
            BYTE *Blue = Green + Mip->USize;
            for (INT Y = 0; Y < Mip->VSize; Y++) {
                for (INT X = 0; X < Mip->USize; X++) {
                    *DestPixel++ = FColor(*Blue, *Green, *Red, 255);
                    Red++;
                    Green++;
                    Blue++;
                }
                Red += Mip->USize * 2;
                Green += Mip->USize * 2;
                Blue += Mip->USize * 2;
                DestPixel += (DestStride - Mip->USize * sizeof(FColor)) / sizeof(FColor);
            }
        }
    }
    if (!GIsEditor && !Texture->bParametric)
        Mip->DataArray.Unload();
}
