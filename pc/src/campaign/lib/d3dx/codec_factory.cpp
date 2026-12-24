// codec_factory.cpp -- D3DX 9: the codec of a pixel format (cd3dxcodec.obj)

#include "block_codec.h"

// CreateCodec: makes the codec for the format of one side of a copy, or gives 0 for an unknown format.
// The numbers are those of D3DFORMAT. The name is invented.
CD3DXCodec *__stdcall CreateCodec(D3DX_BLT *blt)
{
    CD3DXCodec *codec = 0;

    switch (blt->format) {
    case 20:
        codec = new CD3DXCodec_R8G8B8(blt);
        break;
    case 21:
        codec = new CD3DXCodec_A8R8G8B8(blt);
        break;
    case 22:
        codec = new CD3DXCodec_X8R8G8B8(blt);
        break;
    case 23:
        codec = new CD3DXCodec_R5G6B5(blt);
        break;
    case 24:
        codec = new CD3DXCodec_X1R5G5B5(blt);
        break;
    case 25:
        codec = new CD3DXCodec_A1R5G5B5(blt);
        break;
    case 26:
        codec = new CD3DXCodec_A4R4G4B4(blt);
        break;
    case 27:
        codec = new CD3DXCodec_R3G3B2(blt);
        break;
    case 28:
        codec = new CD3DXCodec_A8(blt);
        break;
    case 29:
        codec = new CD3DXCodec_A8R3G3B2(blt);
        break;
    case 30:
        codec = new CD3DXCodec_X4R4G4B4(blt);
        break;
    case 31:
        codec = new CD3DXCodec_A2B10G10R10(blt);
        break;
    case 32:
        codec = new CD3DXCodec_A8B8G8R8(blt);
        break;
    case 33:
        codec = new CD3DXCodec_X8B8G8R8(blt);
        break;
    case 34:
        codec = new CD3DXCodec_G16R16(blt);
        break;
    case 35:
        codec = new CD3DXCodec_A2R10G10B10(blt);
        break;
    case 36:
        codec = new CD3DXCodec_A16B16G16R16(blt);
        break;
    case 40:
        codec = new CD3DXCodec_A8P8(blt);
        break;
    case 41:
        codec = new CD3DXCodec_P8(blt);
        break;
    case 50:
        codec = new CD3DXCodec_L8(blt);
        break;
    case 51:
        codec = new CD3DXCodec_A8L8(blt);
        break;
    case 52:
        codec = new CD3DXCodec_A4L4(blt);
        break;
    case 60:
        codec = new CD3DXCodec_V8U8(blt);
        break;
    case 61:
        codec = new CD3DXCodec_L6V5U5(blt);
        break;
    case 62:
        codec = new CD3DXCodec_X8L8V8U8(blt);
        break;
    case 63:
        codec = new CD3DXCodec_Q8W8V8U8(blt);
        break;
    case 64:
        codec = new CD3DXCodec_V16U16(blt);
        break;
    case 67:
        codec = new CD3DXCodec_A2W10V10U10(blt);
        break;
    case 70:
        codec = new CD3DXCodec_D16_LOCKABLE(blt);
        break;
    case 81:
        codec = new CD3DXCodec_L16(blt);
        break;
    case 82:
        codec = new CD3DXCodec_D32F_LOCKABLE(blt);
        break;
    case 110:
        codec = new CD3DXCodec_Q16W16V16U16(blt);
        break;
    case 111:
        codec = new CD3DXCodec_R16F(blt);
        break;
    case 112:
        codec = new CD3DXCodec_G16R16F(blt);
        break;
    case 113:
        codec = new CD3DXCodec_A16B16G16R16F(blt);
        break;
    case 114:
        codec = new CD3DXCodec_R32F(blt);
        break;
    case 115:
        codec = new CD3DXCodec_G32R32F(blt);
        break;
    case 116:
        codec = new CD3DXCodec_A32B32G32R32F(blt);
        break;
    case 117:
        codec = new CD3DXCodec_CxV8U8(blt);
        break;
    case FORMAT_DXT1:
        codec = new CD3DXCodec_DXT1(blt);
        break;
    case FORMAT_DXT2:
        codec = new CD3DXCodec_DXT2(blt);
        break;
    case FORMAT_DXT3:
        codec = new CD3DXCodec_DXT3(blt);
        break;
    case FORMAT_DXT4:
        codec = new CD3DXCodec_DXT4(blt);
        break;
    case FORMAT_DXT5:
        codec = new CD3DXCodec_DXT5(blt);
        break;
    case FORMAT_UYVY:
        codec = new CD3DXCodec_UYVY(blt);
        break;
    case FORMAT_GRGB:
        codec = new CD3DXCodec_GRGB(blt);
        break;
    case FORMAT_YUY2:
        codec = new CD3DXCodec_YUY2(blt);
        break;
    case FORMAT_RGBG:
        codec = new CD3DXCodec_RGBG(blt);
        break;
    case FORMAT_AL16:
        codec = new CD3DXCodec_AL16(blt);
        break;
    case FORMAT_R16:
        codec = new CD3DXCodec_R16G16B16(blt);
        break;
    }
    if (codec && codec->m_colorKeyed)
        codec->EncodeColorKey();
    return codec;
}
