// pixel_codec.h -- D3DX 9: conversion between the pixel formats of a surface and rows of D3DXCOLOR
//
// The names CD3DXCodec_R8G8B8, CD3DXCodec_X8L8V8U8 and D3DX_BLT are those of the D3DX library's own
// objects. The other classes follow the same pattern with the names of the D3DFORMAT values for which
// the factory (0x6710e4) makes them. AL16 has these four characters as its number, R16G16B16 a blank
// and R16. The names of the members are invented.
#ifndef CAMPAIGN_LIB_D3DX_PIXEL_CODEC_H
#define CAMPAIGN_LIB_D3DX_PIXEL_CODEC_H

#include "../../core/windows_com.h"
#include "../directx/d3d9_box.h"
#include "../win32/palette_entry.h"
#include "math_types.h"

// D3DX_BLT: one side of a copy between surfaces.
struct D3DX_BLT {
    BYTE *data;
    int format;
    UINT rowPitch;
    UINT slicePitch;
    D3DBOX size;
    D3DBOX box;
    BOOL dither;
    BOOL gammaEncoded;
    DWORD colorKey;
    const PALETTEENTRY *palette;
};

// What the channels of a format hold.
enum CodecChannels {
    CODEC_UNSIGNED = 1,
    CODEC_SIGNED = 2,
    CODEC_SIGNED_FOUR = 3,
    CODEC_FLOAT = 4
};

class CD3DXCodec {
public:
    CD3DXCodec(D3DX_BLT *blt, UINT bitsPerPixel, UINT channels);
    virtual ~CD3DXCodec();

    // Reads a row of pixels as colours.
    virtual void Decode(UINT row, UINT slice, D3DXCOLOR *colors) = 0;
    // Writes a row of colours as pixels.
    virtual void Encode(UINT row, UINT slice, D3DXCOLOR *colors) = 0;
    virtual void EncodeColorKey();

    void ApplyColorKey(D3DXCOLOR *colors);
    void DecodeGamma(D3DXCOLOR *colors);
    D3DXCOLOR *EncodeGamma(D3DXCOLOR *colors);
    D3DXCOLOR *ConvertChannels(D3DXCOLOR *colors);
    HRESULT MatchChannels(CD3DXCodec *source);
    HRESULT MatchFloatChannels();

    int m_format;
    UINT m_channels;
    BOOL m_hasPixels;
    BOOL m_gammaEncoded;
    BOOL m_gammaApproximate;
    DWORD m_colorKeyed;
    BOOL m_paletted;
    BYTE *m_data;
    D3DXCOLOR m_colorKey;
    const FLOAT *m_dither;
    D3DXCOLOR m_palette[256];
    D3DBOX m_box;
    UINT m_sourceChannels;
    D3DXCOLOR *m_converted;
    UINT m_rowPitch;
    UINT m_slicePitch;
    UINT m_width;
    UINT m_height;
    UINT m_depth;
    UINT m_rowBytes;
    UINT m_pixelBytes;
};

// One class for each uncompressed format.
#define D3DX_CODEC(Format) \
    class CD3DXCodec_##Format : public CD3DXCodec { \
    public: \
        CD3DXCodec_##Format(D3DX_BLT *blt); \
        virtual void Decode(UINT row, UINT slice, D3DXCOLOR *colors); \
        virtual void Encode(UINT row, UINT slice, D3DXCOLOR *colors); \
    }

D3DX_CODEC(R8G8B8);
D3DX_CODEC(A8R8G8B8);
D3DX_CODEC(X8R8G8B8);
D3DX_CODEC(R5G6B5);
D3DX_CODEC(X1R5G5B5);
D3DX_CODEC(A1R5G5B5);
D3DX_CODEC(A4R4G4B4);
D3DX_CODEC(R3G3B2);
D3DX_CODEC(A8);
D3DX_CODEC(A8R3G3B2);
D3DX_CODEC(X4R4G4B4);
D3DX_CODEC(A2B10G10R10);
D3DX_CODEC(A8B8G8R8);
D3DX_CODEC(X8B8G8R8);
D3DX_CODEC(G16R16);
D3DX_CODEC(A2R10G10B10);
D3DX_CODEC(A16B16G16R16);
D3DX_CODEC(A8P8);
D3DX_CODEC(P8);
D3DX_CODEC(L8);
D3DX_CODEC(A8L8);
D3DX_CODEC(A4L4);
D3DX_CODEC(L16);
D3DX_CODEC(V8U8);
D3DX_CODEC(L6V5U5);
D3DX_CODEC(X8L8V8U8);
D3DX_CODEC(Q8W8V8U8);
D3DX_CODEC(V16U16);
D3DX_CODEC(A2W10V10U10);
D3DX_CODEC(Q16W16V16U16);
D3DX_CODEC(CxV8U8);
D3DX_CODEC(D16_LOCKABLE);
D3DX_CODEC(D32F_LOCKABLE);
D3DX_CODEC(R16F);
D3DX_CODEC(G16R16F);
D3DX_CODEC(A16B16G16R16F);
D3DX_CODEC(R32F);
D3DX_CODEC(G32R32F);
D3DX_CODEC(A32B32G32R32F);
D3DX_CODEC(AL16);
D3DX_CODEC(R16G16B16);

#undef D3DX_CODEC

#endif
