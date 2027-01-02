// texture_compression.h -- what UTexture::Compress gets from its caller and gives to the compressor
#ifndef CAMPAIGN_MATERIALS_TEXTURE_COMPRESSION_H
#define CAMPAIGN_MATERIALS_TEXTURE_COMPRESSION_H

#include "../../unreal_types.h"

// What the caller of UTexture::Compress can choose: nine numbers. The name is invented, and only the meaning of the
// first is proved.
struct FTextureCompressionSettings {
    UBOOL bMasked;
    UBOOL unk_4;
    UBOOL unk_8;
    UBOOL unk_c;
    UBOOL unk_10;
    INT   unk_14;
    UBOOL unk_18;
    INT   unk_1c;
    INT   unk_20;
};

// The kinds of compressed texels as the compressor numbers them. The names are invented.
enum EDXTKind {
    DXTK_DXT1 = 10,
    DXTK_DXT1Masked,
    DXTK_DXT3,
    DXTK_DXT5,
};

// The options of the compressor: 0x28 bytes. The names are invented.
struct FDXTCompressionOptions {
    bool  unk_0;
    short MipMode;              // 0x2: 30 makes one size, 32 all sizes
    short MipFilter;            // 0x4
    bool  Flags[5];             // 0x6: the first marks a picture with holes
    INT   unk_c;
    bool  unk_10;
    INT   unk_14;
    INT   unk_18;
    bool  unk_1c;
    short unk_1e;
    short TextureKind;          // 0x20: 80 is a flat picture
    short Kind;                 // 0x22: EDXTKind
    bool  unk_24;
};

typedef INT (*DXTCallback)(void *Data, INT MipIndex, DWORD Size);

// Compresses a picture and hands over each size of it. The name is invented.
INT CompressDXT(BYTE *Pixels, DWORD Width, DWORD Height, DWORD Stride, FDXTCompressionOptions *Options,
                DWORD PixelSize, DXTCallback Callback);                                 // 0x64b800

#endif // CAMPAIGN_MATERIALS_TEXTURE_COMPRESSION_H
