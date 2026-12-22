// versus_static_texture_fetch.cpp -- copies one mipmap of a texture to a locked surface
#include "versus_texture_layout.h"
#include "versus_static_textures.h"

void appMemcpy(void *Dest, const void *Src, INT Count);
INT TextureRowBytes(ETextureFormat Format, INT Width);

template<class T> inline T Max(const T A, const T B) { return (A >= B) ? A : B; }
template<class T> inline T Abs(const T A) { return (A >= (T)0) ? A : -A; }

typedef unsigned __int64 QWORD;

// The false colour of a mip level: blue for the largest one, towards red for the smaller ones.
#define MIP_COLOR(MipIndex, NumMips) \
    FColor((BYTE)((MipIndex) * 255.0f / (NumMips)), \
           (BYTE)(Abs((MipIndex) - (NumMips) / 2 / (NumMips)) * 255.0f), \
           (BYTE)(255.0f - (MipIndex) * 255.0f / (NumMips)), 128)

// Packs a colour into 15 bits, five for each channel.
static inline _WORD PackColor(FColor Color)
{
    return (((_WORD)Color.R >> 3) << 10) + (((_WORD)Color.G >> 3) << 5) + ((_WORD)Color.B >> 3);
}

// FStaticTexture::GetTextureData writes one mipmap to Dest in DestFormat. ColoredMips replaces the
// picture by one flat colour for each level. Otherwise blocks and equal formats are copied row by
// row, and P8, P4 and G16 pictures are expanded to RGBA8. Any other pair of formats writes nothing.
void FStaticTexture::GetTextureData(INT MipIndex, void *Dest, INT DestStride,
                                    ETextureFormat DestFormat, UBOOL ColoredMips)
{
    FMipmap *Mip = &Owner->Mips(MipIndex);
    ETextureFormat SrcFormat = (ETextureFormat)Owner->Format;
    if (!Owner->bParametric)
        Mip->DataArray.Load();
    if (!Mip->DataArray.Data)
        return;
    if (ColoredMips) {
        INT NumMips = Owner->Mips.Num();
        if (DestFormat == TEXF_DXT1) {
            FColor Color = MIP_COLOR(MipIndex, NumMips);
            QWORD Block = (QWORD)PackColor(Color) << 32;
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
            FColor Color = MIP_COLOR(MipIndex, NumMips);
            QWORD Block = (QWORD)PackColor(Color) << 32;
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
            FColor Color = MIP_COLOR(MipIndex, NumMips);
            FColor *DestPixel = (FColor *)Dest;
            INT Count = DestStride * Mip->VSize / 4;
            for (INT i = 0; i < Count; i++)
                *DestPixel++ = Color;
        }
    } else if (DestFormat == TEXF_DXT1 || DestFormat == TEXF_DXT3 || DestFormat == TEXF_DXT5) {
        BYTE *DestRow = (BYTE *)Dest;
        BYTE *SrcRow = (BYTE *)Mip->DataArray.Data;
        INT Width = Max(Mip->USize, 4);
        INT Rows = Max(Mip->VSize, 4) / 4;
        INT RowBytes = TextureRowBytes(SrcFormat, Width) * 4;
        if (RowBytes == DestStride) {
            appMemcpy(Dest, SrcRow, RowBytes * Rows);
        } else {
            for (INT Y = 0; Y < Rows; Y++) {
                appMemcpy(DestRow, SrcRow, RowBytes);
                SrcRow += RowBytes;
                DestRow += DestStride;
            }
        }
    } else if (SrcFormat == DestFormat) {
        BYTE *DestRow = (BYTE *)Dest;
        BYTE *SrcRow = (BYTE *)Mip->DataArray.Data;
        INT RowBytes = TextureRowBytes(SrcFormat, Mip->USize);
        if (RowBytes == DestStride) {
            appMemcpy(DestRow, SrcRow, RowBytes * Mip->VSize);
        } else {
            for (INT Y = 0; Y < Mip->VSize; Y++) {
                appMemcpy(DestRow, SrcRow, RowBytes);
                SrcRow += RowBytes;
                DestRow += DestStride;
            }
        }
    } else if (SrcFormat == TEXF_P8) {
        if (DestFormat == TEXF_RGBA8) {
            BYTE *SrcRow = (BYTE *)Mip->DataArray.Data;
            static DWORD Palette[256];
            appMemcpy(Palette, Owner->Palette->Colors.Data,
                      Owner->Palette->Colors.Num() * sizeof(FColor));
            if (Owner->bMasked)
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
            BYTE *SrcPixel = (BYTE *)Mip->DataArray.Data;
            static DWORD Palette[16];
            appMemcpy(Palette, Owner->Palette->Colors.Data,
                      Owner->Palette->Colors.Num() * sizeof(FColor));
            if (Owner->bMasked)
                Palette[0] = 0;
            DWORD *DestPixel = (DWORD *)Dest;
            INT Count = Mip->USize * Mip->VSize / 2;
            for (INT i = 0; i < Count; i++) {
                BYTE Low = SrcPixel[i] & 15;
                BYTE High = SrcPixel[i] >> 4;
                DestPixel[i * 2] = Palette[Low];
                DestPixel[i * 2 + 1] = Palette[High];
            }
        }
    } else if (SrcFormat == TEXF_G16) {
        if (DestFormat == TEXF_RGBA8) {
            BYTE *SrcPixel = (BYTE *)Mip->DataArray.Data;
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
    }
    if (!Owner->bParametric)
        Mip->DataArray.TLazyArray<BYTE>::Unload();
}
