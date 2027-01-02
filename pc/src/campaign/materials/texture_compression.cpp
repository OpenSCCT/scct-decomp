// texture_compression.cpp -- UTexture: to and from the block formats DXT1, DXT3 and DXT5
#include "texel_bytes.h"
#include "static_textures.h"
#include "texture_compression.h"
#include "../core/feedback_context.h"

BYTE appCeilLogTwo(DWORD Value);                                                       // 0x3cb8b0

// Retail calls these here, so that their bodies may not be seen.
template<> void *operator new(unsigned int Size, TArray<FMipmap> &Array);               // 0x67320
template<> INT TArray<BYTE>::Add(INT Count);                                            // 0x67100

// The texture that the compressor is working on, for its callback. The name is invented.
static UTexture *GCompressedTexture;                                                    // 0x111f5fe0

// StoreCompressedMip: takes one finished size from the compressor and adds it to the texture. The name is invented.
INT StoreCompressedMip(void *Data, INT MipIndex, DWORD Size)
{
    if (GCompressedTexture) {
        INT UBits = appCeilLogTwo(GCompressedTexture->USize >> MipIndex);
        INT VBits = appCeilLogTwo(GCompressedTexture->VSize >> MipIndex);
        new(GCompressedTexture->Mips) FMipmap(UBits, VBits, Size);
        appMemcpy(GCompressedTexture->Mips(MipIndex).DataArray.Data, Data, Size);
    }
    return 0;
}

// UTexture::Compress: replaces all sizes by compressed ones. Returns whether that was possible. The name is invented.
UBOOL UTexture::Compress(ETextureFormat NewFormat, UBOOL bNoMips, FTextureCompressionSettings *Settings)
{
    INT Kind;
    switch (NewFormat) {
    case TEXF_DXT1:
        Kind = DXTK_DXT1;
        if (Settings && Settings->bMasked)
            Kind = DXTK_DXT1Masked;
        break;
    case TEXF_DXT3:
        Kind = DXTK_DXT3;
        break;
    case TEXF_DXT5:
        Kind = DXTK_DXT5;
        break;
    default:
        return 0;
    }
    if (Format != TEXF_RGBA8 && Format != TEXF_P8)
        return 0;
    Mips(0).DataArray.Load();
    BYTE *Pixels = new BYTE[USize * VSize * 4];
    if (Format == TEXF_RGBA8)
        appMemcpy(Pixels, Mips(0).DataArray.Data, USize * VSize * 4);
    else {
        FStaticTexture Texture(this);
        Texture.GetTextureData(0, Pixels, USize * 4, TEXF_RGBA8, 0);
    }
    Mips.Empty(0);
    FDXTCompressionOptions Options;
    appMemzero(&Options, sizeof(Options));
    Options.unk_0 = 0;
    Options.MipMode = bNoMips ? 30 : 32;
    Options.MipFilter = 34;
    if (Settings) {
        Options.Flags[0] = Settings->bMasked != 0;
        Options.Flags[1] = Settings->unk_4 != 0;
        Options.Flags[2] = Settings->unk_8 != 0;
        Options.Flags[3] = Settings->unk_c != 0;
        Options.Flags[4] = Settings->unk_10 != 0;
        Options.unk_c = Settings->unk_14;
        Options.unk_10 = Settings->unk_18 != 0;
        Options.unk_14 = Settings->unk_1c;
        Options.unk_18 = Settings->unk_20;
    }
    Options.unk_1c = 0;
    Options.TextureKind = 80;
    Options.Kind = Kind;
    Options.unk_24 = 0;
    GCompressedTexture = this;
    CompressDXT(Pixels, USize, VSize, USize * 4, &Options, 4, StoreCompressedMip);
    Format = NewFormat;
    GCompressedTexture = 0;
    delete Pixels;
    bRealtimeChanged = 1;
    return 1;
}

// UTexture::ShrinkTo: leaves out the largest sizes of a texture until it has been halved Step times. Returns how
// often it was halved now. The name is invented.
INT UTexture::ShrinkTo(INT Step)
{
    INT Count = 0;
    while (Step > runtimeDownsizeStep && Mips.Num() > 1 && USize > 1 && VSize > 1) {
        USize /= 2;
        UClamp /= 2;
        VSize /= 2;
        VClamp /= 2;
        UBits = appCeilLogTwo(USize);
        VBits = appCeilLogTwo(VSize);
        FMipmap Last(Mips(Mips.Num() - 1));
        Mips.Remove(Mips.Num() - 1);
        for (INT i = 0; i < Mips.Num(); i++) {
            if (i == Mips.Num() - 1)
                Mips(i) = Last;
            else
                Mips(i) = Mips(i + 1);
        }
        Last = FMipmap();
        Count++;
        runtimeDownsizeStep++;
    }
    return Count;
}
