// texture_decompression.cpp -- UTexture: every format turned into four bytes for each texel
#include "static_textures.h"
#include "dxt_image_views.h"
#include "../core/feedback_context.h"

// Retail calls these here, so that their bodies may not be seen.
template<> void *operator new(unsigned int Size, TArray<FMipmap> &Array);               // 0x67320
template<> INT TArray<BYTE>::Add(INT Count);                                            // 0x67100

// UTexture::Decompress: gives the texture the format TEXF_RGBA8 and makes its smaller sizes again if it had some.
// Returns whether it has that format now. The name is from the texts that it prints.
UBOOL UTexture::Decompress(ETextureFormat NewFormat)
{
    if (Format != TEXF_DXT1 && Format != TEXF_DXT3 && Format != TEXF_DXT5) {
        if (Format != TEXF_P8 && Format != TEXF_P4 && Format != TEXF_G16 && Format != TEXF_RRRGGGBBB) {
            if (Format != TEXF_RGB8 && Format != TEXF_RGBA8) {
                GWarn->Logf(L"Unable to decompress texture \"%s\", format not supported.", GetFullName());
                return 0;
            }
            GWarn->Logf(L"Texture \"%s\" is not compressed.", GetFullName());
            return 1;
        }
        UBOOL bHasMips = 0;
        BYTE *Pixels = new BYTE[USize * VSize * 4];
        if (Mips.Num() > 1)
            bHasMips = 1;
        FStaticTexture Texture(this);
        Texture.GetTextureData(0, Pixels, USize * 4, TEXF_RGBA8, 0);
        Format = TEXF_RGBA8;
        Mips.Reset();
        new(Mips) FMipmap(UBits, VBits);
        Mips(0).USize = USize;
        Mips(0).VSize = VSize;
        Mips(0).DataArray.Empty();
        Mips(0).DataArray.Add(USize * VSize * 4);
        appMemcpy(Mips(0).DataArray.Data, Pixels, USize * VSize * 4);
        CreateMips(bHasMips, 1);
        delete Pixels;
        return 1;
    } else {
        FDXTImage Image;
        UBOOL bHasMips = 0;
        if (Mips.Num() > 1)
            bHasMips = 1;
        Image.Width = Mips(0).USize;
        Image.Height = Mips(0).VSize;
        Image.Format = Format;
        Image.Blocks = (BYTE *)Mips(0).DataArray.Data;
        if (!Image.Blocks)
            return 0;
        Image.AllocatePixels();
        GWarn->Logf(L"Decompressing texture \"%s\"... [%d, %d]", GetFullName(), Image.Width, Image.Height);
        Image.Decompress();
        Format = TEXF_RGBA8;
        INT Size = Image.Height * Image.Width * 4;
        Mips.Reset();
        new(Mips) FMipmap(UBits, VBits);
        Mips(0).USize = Image.Width;
        Mips(0).VSize = Image.Height;
        Mips(0).DataArray.Empty();
        Mips(0).DataArray.Add(Size);
        for (INT i = 0; i < Size; i++) {
            if ((i & 3) == 0)
                Mips(0).DataArray(i) = Image.Pixels[i + 2];
            else if ((i & 3) == 2)
                Mips(0).DataArray(i) = Image.Pixels[i - 2];
            else
                Mips(0).DataArray(i) = Image.Pixels[i];
        }
        CreateMips(bHasMips, 1);
        return 1;
    }
}
