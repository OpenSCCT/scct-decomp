// pixel_codec.cpp -- D3DX 9: rows of pixels to colours and back (cd3dxcodec.obj)

#include "pixel_codec.h"

extern "C" double __cdecl sqrt(double);

#include "../../core/app_memory.h"
#include "gamma_tables.h"
#include "math_functions.h"
#include "rounding.h"

// Luminance: how bright a colour looks. The name is invented.
static __forceinline FLOAT Luminance(const D3DXCOLOR &color)
{
    return color.r * 0.2125f + color.g * 0.7154f + color.b * 0.0721f;
}

// SkipLowest: a signed channel has one code more below zero than above; it counts as the next one.
// The name is invented.
static inline signed char SkipLowest(signed char value, signed char lowest)
{
    return value + (value == lowest);
}

static inline short SkipLowest(short value, short lowest)
{
    return value + (value == lowest);
}

// EncodeGammaValue: the sRGB curve at one point, from the square root. The name is invented.
inline FLOAT EncodeGammaValue(FLOAT value)
{
    value = value * InverseSquareRoot(value) * 254.0f;
    DWORD index = RoundToInt(value);
    FLOAT low = g_EncodeGammaTable[index];
    FLOAT high = g_EncodeGammaTable[index + 1];
    return low + (high - low) * (value - (FLOAT)index);
}

// DecodeGammaValue: the inverse of the sRGB curve at one point, from the square. The name is invented.
inline FLOAT DecodeGammaValue(FLOAT value)
{
    value = value * value * 254.0f;
    DWORD index = RoundToInt(value);
    FLOAT low = g_DecodeGammaTable[index];
    FLOAT high = g_DecodeGammaTable[index + 1];
    return low + (high - low) * (value - (FLOAT)index);
}

// CD3DXCodec::CD3DXCodec: takes over the description of one side of a copy.
CD3DXCodec::CD3DXCodec(D3DX_BLT *blt, UINT bitsPerPixel, UINT channels)
{
    m_data = blt->data;
    m_format = blt->format;
    m_rowPitch = blt->rowPitch;
    m_slicePitch = blt->slicePitch;
    m_box = blt->box;
    m_dither = blt->dither ? g_DitherTable : g_NoDitherTable;
    m_pixelBytes = bitsPerPixel >> 3;
    m_sourceChannels = 0;
    m_converted = 0;
    m_hasPixels = bitsPerPixel != 0;
    m_channels = channels;
    m_colorKeyed = blt->colorKey;
    m_gammaEncoded = blt->gammaEncoded;
    m_gammaApproximate = 0;
    if (m_colorKeyed)
        m_colorKey = D3DXCOLOR(blt->colorKey);
    if (channels == CODEC_SIGNED && m_format != 61)
        m_gammaEncoded = 0;
    if (channels == CODEC_SIGNED_FOUR)
        m_gammaEncoded = 0;
    if (m_format != 41 && m_format != 40) {
        m_paletted = 0;
    } else {
        m_paletted = 1;
        if (blt->palette) {
            for (UINT i = 0; i < 256; i++) {
                m_palette[i].r = (FLOAT)blt->palette[i].peRed * (1.0f / 255.0f);
                m_palette[i].g = (FLOAT)blt->palette[i].peGreen * (1.0f / 255.0f);
                m_palette[i].b = (FLOAT)blt->palette[i].peBlue * (1.0f / 255.0f);
                m_palette[i].a = (FLOAT)blt->palette[i].peFlags * (1.0f / 255.0f);
            }
        } else {
            for (UINT i = 0; i < 256; i++)
                m_palette[i].r = m_palette[i].g = m_palette[i].b = m_palette[i].a = 1.0f;
        }
    }
    m_width = m_box.Right - m_box.Left;
    m_height = m_box.Bottom - m_box.Top;
    m_depth = m_box.Back - m_box.Front;
    m_rowBytes = m_pixelBytes * m_width;
    if (m_hasPixels) {
        m_data += m_box.Left * m_pixelBytes + m_box.Top * m_rowPitch + m_box.Front * m_slicePitch;
        m_box.Left = 0;
        m_box.Top = 0;
        m_box.Right = m_width;
        m_box.Bottom = m_height;
        m_box.Front = 0;
        m_box.Back = m_depth;
    }
}

// CD3DXCodec::MatchChannels: prepares this side of a copy for the colours that the other side reads. The
// name is invented.
HRESULT CD3DXCodec::MatchChannels(CD3DXCodec *source)
{
    if (m_channels != source->m_channels && m_channels != CODEC_FLOAT)
        m_sourceChannels = source->m_channels;
    if (m_sourceChannels || m_gammaEncoded) {
        m_converted = new D3DXCOLOR[m_width];
        if (!m_converted)
            return 0x8007000e;
        if (m_gammaEncoded && source->m_gammaEncoded) {
            source->m_gammaApproximate = 1;
            m_gammaApproximate = 1;
        }
    }
    return 0;
}

// CD3DXCodec::MatchFloatChannels: prepares this side of a copy for colours that come from outside. The
// name is invented.
HRESULT CD3DXCodec::MatchFloatChannels()
{
    if (m_channels != CODEC_FLOAT)
        m_sourceChannels = CODEC_FLOAT;
    if (m_sourceChannels) {
        m_converted = new D3DXCOLOR[m_width];
        if (!m_converted)
            return 0x8007000e;
    }
    return 0;
}

// CD3DXCodec::ApplyColorKey: clears the colours of a row that equal the colour key.
void CD3DXCodec::ApplyColorKey(D3DXCOLOR *colors)
{
    D3DXCOLOR *end = colors + m_width;

    for (D3DXCOLOR *color = colors; color < end; color++) {
        if (color->r == m_colorKey.r && color->g == m_colorKey.g
            && color->b == m_colorKey.b && color->a == m_colorKey.a)
            color->r = color->g = color->b = color->a = 0.0f;
    }
}

// CD3DXCodec::EncodeGamma: applies the sRGB curve to a row, or a square root where both sides have it.
D3DXCOLOR *CD3DXCodec::EncodeGamma(D3DXCOLOR *colors)
{
    UINT i;

    if (m_gammaApproximate) {
        if (m_channels == CODEC_UNSIGNED || m_channels == CODEC_FLOAT) {
            for (i = 0; i < m_width; i++) {
                m_converted[i].r = InverseSquareRoot(colors[i].r) * colors[i].r;
                m_converted[i].g = InverseSquareRoot(colors[i].g) * colors[i].g;
                m_converted[i].b = InverseSquareRoot(colors[i].b) * colors[i].b;
                m_converted[i].a = colors[i].a;
            }
        } else {
            for (i = 0; i < m_width; i++) {
                m_converted[i].r = colors[i].r;
                m_converted[i].g = colors[i].g;
                m_converted[i].b = colors[i].b;
                m_converted[i].a = InverseSquareRoot(colors[i].a) * colors[i].a;
            }
        }
    } else {
        BeginRounding();
        if (m_channels == CODEC_UNSIGNED || m_channels == CODEC_FLOAT) {
            for (i = 0; i < m_width; i++) {
                m_converted[i].r = EncodeGammaValue(colors[i].r);
                m_converted[i].g = EncodeGammaValue(colors[i].g);
                m_converted[i].b = EncodeGammaValue(colors[i].b);
                m_converted[i].a = colors[i].a;
            }
        } else {
            for (i = 0; i < m_width; i++) {
                m_converted[i].r = colors[i].r;
                m_converted[i].g = colors[i].g;
                m_converted[i].b = colors[i].b;
                m_converted[i].a = EncodeGammaValue(colors[i].a);
            }
        }
        EndRounding();
    }
    return m_converted;
}

// CD3DXCodec::DecodeGamma: takes the sRGB curve off a row, or squares it where both sides have it.
void CD3DXCodec::DecodeGamma(D3DXCOLOR *colors)
{
    D3DXCOLOR *end = colors + m_width;

    if (m_gammaApproximate) {
        if (m_channels == CODEC_UNSIGNED || m_channels == CODEC_FLOAT) {
            for (D3DXCOLOR *color = colors; color < end; color++) {
                color->r *= color->r;
                color->g *= color->g;
                color->b *= color->b;
            }
        } else {
            for (D3DXCOLOR *color = colors; color < end; color++)
                color->a *= color->a;
        }
    } else {
        BeginRounding();
        if (m_channels == CODEC_UNSIGNED || m_channels == CODEC_FLOAT) {
            for (D3DXCOLOR *color = colors; color < end; color++) {
                color->r = DecodeGammaValue(color->r);
                color->g = DecodeGammaValue(color->g);
                color->b = DecodeGammaValue(color->b);
            }
        } else {
            for (D3DXCOLOR *color = colors; color < end; color++)
                color->a = DecodeGammaValue(color->a);
        }
        EndRounding();
    }
}

// CD3DXCodec_R8G8B8::Encode: three bytes for each pixel.
void CD3DXCodec_R8G8B8::Encode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    if (m_sourceChannels)
        colors = ConvertChannels(colors);
    if (m_gammaEncoded)
        colors = EncodeGamma(colors);

    BYTE *pixel = (BYTE *)(m_data + row * m_rowPitch + slice * m_slicePitch);
    const FLOAT *dither = &m_dither[(row & 3) * 8 + (slice & 3)];

    BeginRounding();
    for (UINT i = 0; i < m_width; i++) {
        FLOAT offset = dither[i & 3];
        pixel[0] = (BYTE)RoundToInt(colors[i].b * 255.0f + offset);
        pixel[1] = (BYTE)RoundToInt(colors[i].g * 255.0f + offset);
        pixel[2] = (BYTE)RoundToInt(colors[i].r * 255.0f + offset);
        pixel += 3;
    }
    EndRounding();
}

// CD3DXCodec_A8R8G8B8::Encode: one 32-bit value for each pixel.
void CD3DXCodec_A8R8G8B8::Encode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    if (m_sourceChannels)
        colors = ConvertChannels(colors);
    if (m_gammaEncoded)
        colors = EncodeGamma(colors);

    DWORD *pixel = (DWORD *)(m_data + row * m_rowPitch + slice * m_slicePitch);
    const FLOAT *dither = &m_dither[(row & 3) * 8 + (slice & 3)];

    BeginRounding();
    for (UINT i = 0; i < m_width; i++) {
        FLOAT offset = dither[i & 3];
        int red = RoundToInt(colors[i].r * 255.0f + offset);
        int green = RoundToInt(colors[i].g * 255.0f + offset);
        int blue = RoundToInt(colors[i].b * 255.0f + offset);
        int alpha = RoundToInt(colors[i].a * 255.0f + offset);
        *pixel++ = (DWORD)((((((alpha << 8) | red) << 8) | green) << 8) | blue);
    }
    EndRounding();
}

// CD3DXCodec_X8R8G8B8::Encode: one 32-bit value for each pixel.
void CD3DXCodec_X8R8G8B8::Encode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    if (m_sourceChannels)
        colors = ConvertChannels(colors);
    if (m_gammaEncoded)
        colors = EncodeGamma(colors);

    DWORD *pixel = (DWORD *)(m_data + row * m_rowPitch + slice * m_slicePitch);
    const FLOAT *dither = &m_dither[(row & 3) * 8 + (slice & 3)];

    BeginRounding();
    for (UINT i = 0; i < m_width; i++) {
        FLOAT offset = dither[i & 3];
        int red = RoundToInt(colors[i].r * 255.0f + offset);
        int green = RoundToInt(colors[i].g * 255.0f + offset);
        int blue = RoundToInt(colors[i].b * 255.0f + offset);
        *pixel++ = (DWORD)((((red << 8) | green) << 8) | blue);
    }
    EndRounding();
}

// CD3DXCodec_R5G6B5::Encode: one 16-bit value for each pixel.
void CD3DXCodec_R5G6B5::Encode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    if (m_sourceChannels)
        colors = ConvertChannels(colors);
    if (m_gammaEncoded)
        colors = EncodeGamma(colors);

    WORD *pixel = (WORD *)(m_data + row * m_rowPitch + slice * m_slicePitch);
    const FLOAT *dither = &m_dither[(row & 3) * 8 + (slice & 3)];

    BeginRounding();
    for (UINT i = 0; i < m_width; i++) {
        FLOAT offset = dither[i & 3];
        int red = RoundToInt(colors[i].r * 31.0f + offset);
        int green = RoundToInt(colors[i].g * 63.0f + offset);
        int blue = RoundToInt(colors[i].b * 31.0f + offset);
        *pixel++ = (WORD)((((red << 6) | green) << 5) | blue);
    }
    EndRounding();
}

// CD3DXCodec_X1R5G5B5::Encode: one 16-bit value for each pixel.
void CD3DXCodec_X1R5G5B5::Encode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    if (m_sourceChannels)
        colors = ConvertChannels(colors);
    if (m_gammaEncoded)
        colors = EncodeGamma(colors);

    WORD *pixel = (WORD *)(m_data + row * m_rowPitch + slice * m_slicePitch);
    const FLOAT *dither = &m_dither[(row & 3) * 8 + (slice & 3)];

    BeginRounding();
    for (UINT i = 0; i < m_width; i++) {
        FLOAT offset = dither[i & 3];
        int red = RoundToInt(colors[i].r * 31.0f + offset);
        int green = RoundToInt(colors[i].g * 31.0f + offset);
        int blue = RoundToInt(colors[i].b * 31.0f + offset);
        *pixel++ = (WORD)((((red << 5) | green) << 5) | blue);
    }
    EndRounding();
}

// CD3DXCodec_A1R5G5B5::Encode: one 16-bit value for each pixel.
void CD3DXCodec_A1R5G5B5::Encode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    if (m_sourceChannels)
        colors = ConvertChannels(colors);
    if (m_gammaEncoded)
        colors = EncodeGamma(colors);

    WORD *pixel = (WORD *)(m_data + row * m_rowPitch + slice * m_slicePitch);
    const FLOAT *dither = &m_dither[(row & 3) * 8 + (slice & 3)];

    BeginRounding();
    for (UINT i = 0; i < m_width; i++) {
        FLOAT offset = dither[i & 3];
        int red = RoundToInt(colors[i].r * 31.0f + offset);
        int green = RoundToInt(colors[i].g * 31.0f + offset);
        int blue = RoundToInt(colors[i].b * 31.0f + offset);
        int alpha = RoundToInt(colors[i].a * 1.0f + offset);
        *pixel++ = (WORD)((((((alpha << 5) | red) << 5) | green) << 5) | blue);
    }
    EndRounding();
}

// CD3DXCodec_A4R4G4B4::Encode: one 16-bit value for each pixel.
void CD3DXCodec_A4R4G4B4::Encode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    if (m_sourceChannels)
        colors = ConvertChannels(colors);
    if (m_gammaEncoded)
        colors = EncodeGamma(colors);

    WORD *pixel = (WORD *)(m_data + row * m_rowPitch + slice * m_slicePitch);
    const FLOAT *dither = &m_dither[(row & 3) * 8 + (slice & 3)];

    BeginRounding();
    for (UINT i = 0; i < m_width; i++) {
        FLOAT offset = dither[i & 3];
        int red = RoundToInt(colors[i].r * 15.0f + offset);
        int green = RoundToInt(colors[i].g * 15.0f + offset);
        int blue = RoundToInt(colors[i].b * 15.0f + offset);
        int alpha = RoundToInt(colors[i].a * 15.0f + offset);
        *pixel++ = (WORD)((((((alpha << 4) | red) << 4) | green) << 4) | blue);
    }
    EndRounding();
}

// CD3DXCodec_R3G3B2::Encode: one byte for each pixel.
void CD3DXCodec_R3G3B2::Encode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    if (m_sourceChannels)
        colors = ConvertChannels(colors);
    if (m_gammaEncoded)
        colors = EncodeGamma(colors);

    BYTE *pixel = (BYTE *)(m_data + row * m_rowPitch + slice * m_slicePitch);
    const FLOAT *dither = &m_dither[(row & 3) * 8 + (slice & 3)];

    BeginRounding();
    for (UINT i = 0; i < m_width; i++) {
        FLOAT offset = dither[i & 3];
        int red = RoundToInt(colors[i].r * 7.0f + offset);
        int green = RoundToInt(colors[i].g * 7.0f + offset);
        int blue = RoundToInt(colors[i].b * 3.0f + offset);
        *pixel++ = (BYTE)((((red << 3) | green) << 2) | blue);
    }
    EndRounding();
}

// CD3DXCodec_A8::Encode: one byte for each pixel.
void CD3DXCodec_A8::Encode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    if (m_sourceChannels)
        colors = ConvertChannels(colors);
    if (m_gammaEncoded)
        colors = EncodeGamma(colors);

    BYTE *pixel = (BYTE *)(m_data + row * m_rowPitch + slice * m_slicePitch);
    const FLOAT *dither = &m_dither[(row & 3) * 8 + (slice & 3)];

    BeginRounding();
    for (UINT i = 0; i < m_width; i++) {
        FLOAT offset = dither[i & 3];
        *pixel++ = (BYTE)RoundToInt(colors[i].a * 255.0f + offset);
    }
    EndRounding();
}

// CD3DXCodec_A8R3G3B2::Encode: one 16-bit value for each pixel.
void CD3DXCodec_A8R3G3B2::Encode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    if (m_sourceChannels)
        colors = ConvertChannels(colors);
    if (m_gammaEncoded)
        colors = EncodeGamma(colors);

    WORD *pixel = (WORD *)(m_data + row * m_rowPitch + slice * m_slicePitch);
    const FLOAT *dither = &m_dither[(row & 3) * 8 + (slice & 3)];

    BeginRounding();
    for (UINT i = 0; i < m_width; i++) {
        FLOAT offset = dither[i & 3];
        int red = RoundToInt(colors[i].r * 7.0f + offset);
        int green = RoundToInt(colors[i].g * 7.0f + offset);
        int blue = RoundToInt(colors[i].b * 3.0f + offset);
        int alpha = RoundToInt(colors[i].a * 255.0f + offset);
        *pixel++ = (WORD)((((((alpha << 3) | red) << 3) | green) << 2) | blue);
    }
    EndRounding();
}

// CD3DXCodec_X4R4G4B4::Encode: one 16-bit value for each pixel.
void CD3DXCodec_X4R4G4B4::Encode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    if (m_sourceChannels)
        colors = ConvertChannels(colors);
    if (m_gammaEncoded)
        colors = EncodeGamma(colors);

    WORD *pixel = (WORD *)(m_data + row * m_rowPitch + slice * m_slicePitch);
    const FLOAT *dither = &m_dither[(row & 3) * 8 + (slice & 3)];

    BeginRounding();
    for (UINT i = 0; i < m_width; i++) {
        FLOAT offset = dither[i & 3];
        int red = RoundToInt(colors[i].r * 15.0f + offset);
        int green = RoundToInt(colors[i].g * 15.0f + offset);
        int blue = RoundToInt(colors[i].b * 15.0f + offset);
        *pixel++ = (WORD)((((red << 4) | green) << 4) | blue);
    }
    EndRounding();
}

// CD3DXCodec_A2B10G10R10::Encode: one 32-bit value for each pixel.
void CD3DXCodec_A2B10G10R10::Encode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    if (m_sourceChannels)
        colors = ConvertChannels(colors);
    if (m_gammaEncoded)
        colors = EncodeGamma(colors);

    DWORD *pixel = (DWORD *)(m_data + row * m_rowPitch + slice * m_slicePitch);
    const FLOAT *dither = &m_dither[(row & 3) * 8 + (slice & 3)];

    BeginRounding();
    for (UINT i = 0; i < m_width; i++) {
        FLOAT offset = dither[i & 3];
        int red = RoundToInt(colors[i].r * 1023.0f + offset);
        int green = RoundToInt(colors[i].g * 1023.0f + offset);
        int blue = RoundToInt(colors[i].b * 1023.0f + offset);
        int alpha = RoundToInt(colors[i].a * 3.0f + offset);
        *pixel++ = (DWORD)((((((alpha << 10) | blue) << 10) | green) << 10) | red);
    }
    EndRounding();
}

// CD3DXCodec_A8B8G8R8::Encode: one 32-bit value for each pixel.
void CD3DXCodec_A8B8G8R8::Encode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    if (m_sourceChannels)
        colors = ConvertChannels(colors);
    if (m_gammaEncoded)
        colors = EncodeGamma(colors);

    DWORD *pixel = (DWORD *)(m_data + row * m_rowPitch + slice * m_slicePitch);
    const FLOAT *dither = &m_dither[(row & 3) * 8 + (slice & 3)];

    BeginRounding();
    for (UINT i = 0; i < m_width; i++) {
        FLOAT offset = dither[i & 3];
        int blue = RoundToInt(colors[i].b * 255.0f + offset);
        int green = RoundToInt(colors[i].g * 255.0f + offset);
        int red = RoundToInt(colors[i].r * 255.0f + offset);
        int alpha = RoundToInt(colors[i].a * 255.0f + offset);
        *pixel++ = (DWORD)((((((alpha << 8) | blue) << 8) | green) << 8) | red);
    }
    EndRounding();
}

// CD3DXCodec_X8B8G8R8::Encode: one 32-bit value for each pixel.
void CD3DXCodec_X8B8G8R8::Encode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    if (m_sourceChannels)
        colors = ConvertChannels(colors);
    if (m_gammaEncoded)
        colors = EncodeGamma(colors);

    DWORD *pixel = (DWORD *)(m_data + row * m_rowPitch + slice * m_slicePitch);
    const FLOAT *dither = &m_dither[(row & 3) * 8 + (slice & 3)];

    BeginRounding();
    for (UINT i = 0; i < m_width; i++) {
        FLOAT offset = dither[i & 3];
        int blue = RoundToInt(colors[i].b * 255.0f + offset);
        int green = RoundToInt(colors[i].g * 255.0f + offset);
        int red = RoundToInt(colors[i].r * 255.0f + offset);
        *pixel++ = (DWORD)((((blue << 8) | green) << 8) | red);
    }
    EndRounding();
}

// CD3DXCodec_G16R16::Encode: one 32-bit value for each pixel.
void CD3DXCodec_G16R16::Encode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    if (m_sourceChannels)
        colors = ConvertChannels(colors);
    if (m_gammaEncoded)
        colors = EncodeGamma(colors);

    DWORD *pixel = (DWORD *)(m_data + row * m_rowPitch + slice * m_slicePitch);
    const FLOAT *dither = &m_dither[(row & 3) * 8 + (slice & 3)];

    BeginRounding();
    for (UINT i = 0; i < m_width; i++) {
        FLOAT offset = dither[i & 3];
        int red = RoundToInt(colors[i].r * 65535.0f + offset);
        int green = RoundToInt(colors[i].g * 65535.0f + offset);
        *pixel++ = (DWORD)((green << 16) | red);
    }
    EndRounding();
}

// CD3DXCodec_A2R10G10B10::Encode: one 32-bit value for each pixel.
void CD3DXCodec_A2R10G10B10::Encode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    if (m_sourceChannels)
        colors = ConvertChannels(colors);
    if (m_gammaEncoded)
        colors = EncodeGamma(colors);

    DWORD *pixel = (DWORD *)(m_data + row * m_rowPitch + slice * m_slicePitch);
    const FLOAT *dither = &m_dither[(row & 3) * 8 + (slice & 3)];

    BeginRounding();
    for (UINT i = 0; i < m_width; i++) {
        FLOAT offset = dither[i & 3];
        int blue = RoundToInt(colors[i].b * 1023.0f + offset);
        int green = RoundToInt(colors[i].g * 1023.0f + offset);
        int red = RoundToInt(colors[i].r * 1023.0f + offset);
        int alpha = RoundToInt(colors[i].a * 3.0f + offset);
        *pixel++ = (DWORD)((((((alpha << 10) | red) << 10) | green) << 10) | blue);
    }
    EndRounding();
}

// CD3DXCodec_A16B16G16R16::Encode: one 64-bit value for each pixel.
void CD3DXCodec_A16B16G16R16::Encode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    if (m_sourceChannels)
        colors = ConvertChannels(colors);
    if (m_gammaEncoded)
        colors = EncodeGamma(colors);

    unsigned __int64 *pixel = (unsigned __int64 *)(m_data + row * m_rowPitch + slice * m_slicePitch);
    const FLOAT *dither = &m_dither[(row & 3) * 8 + (slice & 3)];

    BeginRounding();
    for (UINT i = 0; i < m_width; i++) {
        FLOAT offset = dither[i & 3];
        int red = RoundToInt(colors[i].r * 65535.0f + offset);
        int green = RoundToInt(colors[i].g * 65535.0f + offset);
        int blue = RoundToInt(colors[i].b * 65535.0f + offset);
        int alpha = RoundToInt(colors[i].a * 65535.0f + offset);
        *pixel++ = ((((((__int64)alpha << 16) | (__int64)blue) << 16) | (__int64)green) << 16)
            | (__int64)red;
    }
    EndRounding();
}

// CD3DXCodec_A8P8::Encode: the nearest palette entry, and the alpha value.
void CD3DXCodec_A8P8::Encode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    if (m_sourceChannels)
        colors = ConvertChannels(colors);
    if (m_gammaEncoded)
        colors = EncodeGamma(colors);

    WORD *pixel = (WORD *)(m_data + row * m_rowPitch + slice * m_slicePitch);
    const FLOAT *dither = &m_dither[(row & 3) * 8 + (slice & 3)];

    BeginRounding();
    for (UINT i = 0; i < m_width; i++) {
        FLOAT offset = dither[i & 3];
        DWORD index = 0;
        FLOAT nearest = 3.402823466e+38f;
        for (UINT j = 0; j < 256; j++) {
            const D3DXCOLOR &entry = m_palette[j];
            FLOAT red = colors[i].r - entry.r;
            FLOAT green = colors[i].g - entry.g;
            FLOAT blue = colors[i].b - entry.b;
            FLOAT distance = red * red + green * green + blue * blue;
            if (distance < nearest) {
                nearest = distance;
                index = j;
            }
        }
        int alpha = RoundToInt(colors[i].a * 255.0f + offset);
        *pixel++ = (WORD)((alpha << 8) | index);
    }
    EndRounding();
}

// CD3DXCodec_P8::Encode: the nearest palette entry.
void CD3DXCodec_P8::Encode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    if (m_sourceChannels)
        colors = ConvertChannels(colors);
    if (m_gammaEncoded)
        colors = EncodeGamma(colors);

    BYTE *pixel = (BYTE *)(m_data + row * m_rowPitch + slice * m_slicePitch);

    for (UINT i = 0; i < m_width; i++) {
        DWORD index = 0;
        FLOAT nearest = 3.402823466e+38f;
        for (UINT j = 0; j < 256; j++) {
            const D3DXCOLOR &entry = m_palette[j];
            FLOAT red = colors[i].r - entry.r;
            FLOAT green = colors[i].g - entry.g;
            FLOAT blue = colors[i].b - entry.b;
            FLOAT alpha = colors[i].a - entry.a;
            FLOAT distance = red * red + green * green + blue * blue + alpha * alpha;
            if (distance < nearest) {
                nearest = distance;
                index = j;
            }
        }
        *pixel++ = (BYTE)index;
    }
}

// CD3DXCodec_L8::Encode: one byte for each pixel.
void CD3DXCodec_L8::Encode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    if (m_sourceChannels)
        colors = ConvertChannels(colors);
    if (m_gammaEncoded)
        colors = EncodeGamma(colors);

    BYTE *pixel = (BYTE *)(m_data + row * m_rowPitch + slice * m_slicePitch);
    const FLOAT *dither = &m_dither[(row & 3) * 8 + (slice & 3)];

    BeginRounding();
    for (UINT i = 0; i < m_width; i++) {
        FLOAT grey = Luminance(colors[i]);
        FLOAT offset = dither[i & 3];
        *pixel++ = (BYTE)RoundToInt(grey * 255.0f + offset);
    }
    EndRounding();
}

// CD3DXCodec_A8L8::Encode: one 16-bit value for each pixel.
void CD3DXCodec_A8L8::Encode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    if (m_sourceChannels)
        colors = ConvertChannels(colors);
    if (m_gammaEncoded)
        colors = EncodeGamma(colors);

    WORD *pixel = (WORD *)(m_data + row * m_rowPitch + slice * m_slicePitch);
    const FLOAT *dither = &m_dither[(row & 3) * 8 + (slice & 3)];

    BeginRounding();
    for (UINT i = 0; i < m_width; i++) {
        FLOAT offset = dither[i & 3];
        FLOAT luminance = Luminance(colors[i]);
        int grey = RoundToInt(luminance * 255.0f + offset);
        int alpha = RoundToInt(colors[i].a * 255.0f + offset);
        *pixel++ = (WORD)((alpha << 8) | grey);
    }
    EndRounding();
}

// CD3DXCodec_A4L4::Encode: one byte for each pixel.
void CD3DXCodec_A4L4::Encode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    if (m_sourceChannels)
        colors = ConvertChannels(colors);
    if (m_gammaEncoded)
        colors = EncodeGamma(colors);

    BYTE *pixel = (BYTE *)(m_data + row * m_rowPitch + slice * m_slicePitch);
    const FLOAT *dither = &m_dither[(row & 3) * 8 + (slice & 3)];

    BeginRounding();
    for (UINT i = 0; i < m_width; i++) {
        FLOAT offset = dither[i & 3];
        FLOAT luminance = Luminance(colors[i]);
        int grey = RoundToInt(luminance * 15.0f + offset);
        int alpha = RoundToInt(colors[i].a * 15.0f + offset);
        *pixel++ = (BYTE)((alpha << 4) | grey);
    }
    EndRounding();
}

// CD3DXCodec_L16::Encode: one 16-bit value for each pixel.
void CD3DXCodec_L16::Encode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    if (m_sourceChannels)
        colors = ConvertChannels(colors);
    if (m_gammaEncoded)
        colors = EncodeGamma(colors);

    WORD *pixel = (WORD *)(m_data + row * m_rowPitch + slice * m_slicePitch);
    const FLOAT *dither = &m_dither[(row & 3) * 8 + (slice & 3)];

    BeginRounding();
    for (UINT i = 0; i < m_width; i++) {
        FLOAT grey = Luminance(colors[i]);
        FLOAT offset = dither[i & 3];
        *pixel++ = (WORD)RoundToInt(grey * 65535.0f + offset);
    }
    EndRounding();
}

// CD3DXCodec_V8U8::Encode: one 16-bit value for each pixel.
void CD3DXCodec_V8U8::Encode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    if (m_sourceChannels)
        colors = ConvertChannels(colors);
    if (m_gammaEncoded)
        colors = EncodeGamma(colors);

    WORD *pixel = (WORD *)(m_data + row * m_rowPitch + slice * m_slicePitch);
    const FLOAT *dither = &m_dither[(row & 3) * 8 + (slice & 3)];

    BeginRounding();
    for (UINT i = 0; i < m_width; i++) {
        FLOAT offset = dither[i & 3];
        int red = RoundToInt(colors[i].r * 127.0f + offset);
        int green = RoundToInt(colors[i].g * 127.0f + offset);
        *pixel++ = (WORD)((green << 8) | (red & 0xff));
    }
    EndRounding();
}

// CD3DXCodec_L6V5U5::Encode: one 16-bit value for each pixel.
void CD3DXCodec_L6V5U5::Encode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    if (m_sourceChannels)
        colors = ConvertChannels(colors);
    if (m_gammaEncoded)
        colors = EncodeGamma(colors);

    WORD *pixel = (WORD *)(m_data + row * m_rowPitch + slice * m_slicePitch);
    const FLOAT *dither = &m_dither[(row & 3) * 8 + (slice & 3)];

    BeginRounding();
    for (UINT i = 0; i < m_width; i++) {
        FLOAT offset = dither[i & 3];
        int red = RoundToInt(colors[i].r * 15.0f + offset);
        int green = RoundToInt(colors[i].g * 15.0f + offset);
        int alpha = RoundToInt(colors[i].a * 63.0f + offset);
        *pixel++ = (WORD)((((alpha << 5) | (green & 0x1f)) << 5) | (red & 0x1f));
    }
    EndRounding();
}

// CD3DXCodec_X8L8V8U8::Encode: one 32-bit value for each pixel.
void CD3DXCodec_X8L8V8U8::Encode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    if (m_sourceChannels)
        colors = ConvertChannels(colors);
    if (m_gammaEncoded)
        colors = EncodeGamma(colors);

    DWORD *pixel = (DWORD *)(m_data + row * m_rowPitch + slice * m_slicePitch);
    const FLOAT *dither = &m_dither[(row & 3) * 8 + (slice & 3)];

    BeginRounding();
    for (UINT i = 0; i < m_width; i++) {
        FLOAT offset = dither[i & 3];
        int red = RoundToInt(colors[i].r * 127.0f + offset);
        int green = RoundToInt(colors[i].g * 127.0f + offset);
        int alpha = RoundToInt(colors[i].a * 255.0f + offset);
        *pixel++ = ((((alpha & 0xff) << 8) | (green & 0xff)) << 8) | (red & 0xff);
    }
    EndRounding();
}

// CD3DXCodec_Q8W8V8U8::Encode: one 32-bit value for each pixel.
void CD3DXCodec_Q8W8V8U8::Encode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    if (m_sourceChannels)
        colors = ConvertChannels(colors);
    if (m_gammaEncoded)
        colors = EncodeGamma(colors);

    DWORD *pixel = (DWORD *)(m_data + row * m_rowPitch + slice * m_slicePitch);
    const FLOAT *dither = &m_dither[(row & 3) * 8 + (slice & 3)];

    BeginRounding();
    for (UINT i = 0; i < m_width; i++) {
        FLOAT offset = dither[i & 3];
        int red = RoundToInt(colors[i].r * 127.0f + offset);
        int green = RoundToInt(colors[i].g * 127.0f + offset);
        int blue = RoundToInt(colors[i].b * 127.0f + offset);
        int alpha = RoundToInt(colors[i].a * 127.0f + offset);
        *pixel++ = (((((alpha << 8) | (blue & 0xff)) << 8) | (green & 0xff)) << 8)
            | (red & 0xff);
    }
    EndRounding();
}

// CD3DXCodec_V16U16::Encode: one 32-bit value for each pixel.
void CD3DXCodec_V16U16::Encode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    if (m_sourceChannels)
        colors = ConvertChannels(colors);
    if (m_gammaEncoded)
        colors = EncodeGamma(colors);

    DWORD *pixel = (DWORD *)(m_data + row * m_rowPitch + slice * m_slicePitch);
    const FLOAT *dither = &m_dither[(row & 3) * 8 + (slice & 3)];

    BeginRounding();
    for (UINT i = 0; i < m_width; i++) {
        FLOAT offset = dither[i & 3];
        int red = RoundToInt(colors[i].r * 32767.0f + offset);
        int green = RoundToInt(colors[i].g * 32767.0f + offset);
        *pixel++ = (green << 16) | (red & 0xffff);
    }
    EndRounding();
}

// CD3DXCodec_A2W10V10U10::Encode: one 32-bit value for each pixel.
void CD3DXCodec_A2W10V10U10::Encode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    if (m_sourceChannels)
        colors = ConvertChannels(colors);
    if (m_gammaEncoded)
        colors = EncodeGamma(colors);

    DWORD *pixel = (DWORD *)(m_data + row * m_rowPitch + slice * m_slicePitch);
    const FLOAT *dither = &m_dither[(row & 3) * 8 + (slice & 3)];

    BeginRounding();
    for (UINT i = 0; i < m_width; i++) {
        FLOAT offset = dither[i & 3];
        int red = RoundToInt(colors[i].r * 511.0f + offset);
        int green = RoundToInt(colors[i].g * 511.0f + offset);
        int blue = RoundToInt(colors[i].b * 511.0f + offset);
        int alpha = RoundToInt(colors[i].a * 3.0f + offset);
        *pixel++ = (((((alpha << 10) | (blue & 0x3ff)) << 10) | (green & 0x3ff)) << 10)
            | (red & 0x3ff);
    }
    EndRounding();
}

// CD3DXCodec_Q16W16V16U16::Encode: one 64-bit value for each pixel.
void CD3DXCodec_Q16W16V16U16::Encode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    if (m_sourceChannels)
        colors = ConvertChannels(colors);
    if (m_gammaEncoded)
        colors = EncodeGamma(colors);

    unsigned __int64 *pixel = (unsigned __int64 *)(m_data + row * m_rowPitch + slice * m_slicePitch);
    const FLOAT *dither = &m_dither[(row & 3) * 8 + (slice & 3)];

    BeginRounding();
    for (UINT i = 0; i < m_width; i++) {
        FLOAT offset = dither[i & 3];
        int red = RoundToInt(colors[i].r * 32767.0f + offset);
        int green = RoundToInt(colors[i].g * 32767.0f + offset);
        int blue = RoundToInt(colors[i].b * 32767.0f + offset);
        int alpha = RoundToInt(colors[i].a * 32767.0f + offset);
        *pixel++ = ((((((__int64)(alpha & 0xffff) << 16) | (__int64)(blue & 0xffff)) << 16)
            | (__int64)(green & 0xffff)) << 16) | (__int64)(red & 0xffff);
    }
    EndRounding();
}

// CD3DXCodec_CxV8U8::Encode: the unit vector, without its third part.
void CD3DXCodec_CxV8U8::Encode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    if (m_sourceChannels)
        colors = ConvertChannels(colors);
    if (m_gammaEncoded)
        colors = EncodeGamma(colors);

    WORD *pixel = (WORD *)(m_data + row * m_rowPitch + slice * m_slicePitch);
    const FLOAT *dither = &m_dither[(row & 3) * 8 + (slice & 3)];

    BeginRounding();
    for (UINT i = 0; i < m_width; i++) {
        D3DXCOLOR normal;
        D3DXVec3Normalize((D3DXVECTOR3 *)&normal, (const D3DXVECTOR3 *)&colors[i]);
        FLOAT offset = dither[i & 3];
        int x = RoundToInt(normal.r * 127.0f + offset);
        int y = RoundToInt(normal.g * 127.0f + offset);
        *pixel++ = (WORD)((y << 8) | (x & 0xff));
    }
    EndRounding();
}

// CD3DXCodec_D16_LOCKABLE::Encode: one 16-bit value for each pixel.
void CD3DXCodec_D16_LOCKABLE::Encode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    if (m_sourceChannels)
        colors = ConvertChannels(colors);
    if (m_gammaEncoded)
        colors = EncodeGamma(colors);

    WORD *pixel = (WORD *)(m_data + row * m_rowPitch + slice * m_slicePitch);
    const FLOAT *dither = &m_dither[(row & 3) * 8 + (slice & 3)];

    BeginRounding();
    for (UINT i = 0; i < m_width; i++) {
        FLOAT grey = Luminance(colors[i]);
        FLOAT offset = dither[i & 3];
        *pixel++ = (WORD)RoundToInt(grey * 65535.0f + offset);
    }
    EndRounding();
}

// CD3DXCodec_D32F_LOCKABLE::Encode: one float for each pixel.
void CD3DXCodec_D32F_LOCKABLE::Encode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    if (m_gammaEncoded)
        colors = EncodeGamma(colors);

    FLOAT *pixel = (FLOAT *)(m_data + row * m_rowPitch + slice * m_slicePitch);

    for (UINT i = 0; i < m_width; i++) {
        *pixel++ = colors[i].r;
    }
}

// CD3DXCodec_R16F::Encode: one small float for each pixel.
void CD3DXCodec_R16F::Encode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    if (m_gammaEncoded)
        colors = EncodeGamma(colors);

    D3DXFLOAT16 *pixel = (D3DXFLOAT16 *)(m_data + row * m_rowPitch + slice * m_slicePitch);

    for (UINT i = 0; i < m_width; i++) {
        D3DXFloat32To16Array(pixel, &colors[i].r, 1);
        pixel++;
    }
}

// CD3DXCodec_G16R16F::Encode: two small floats for each pixel.
void CD3DXCodec_G16R16F::Encode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    if (m_gammaEncoded)
        colors = EncodeGamma(colors);

    D3DXFLOAT16 *pixel = (D3DXFLOAT16 *)(m_data + row * m_rowPitch + slice * m_slicePitch);

    for (UINT i = 0; i < m_width; i++) {
        D3DXFloat32To16Array(pixel, &colors[i].r, 2);
        pixel += 2;
    }
}

// CD3DXCodec_A16B16G16R16F::Encode: four small floats for each pixel.
void CD3DXCodec_A16B16G16R16F::Encode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    if (m_gammaEncoded)
        colors = EncodeGamma(colors);

    D3DXFloat32To16Array((D3DXFLOAT16 *)(m_data + row * m_rowPitch + slice * m_slicePitch),
        &colors->r, m_width * 4);
}

// CD3DXCodec_R32F::Encode: one float for each pixel.
void CD3DXCodec_R32F::Encode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    if (m_gammaEncoded)
        colors = EncodeGamma(colors);

    FLOAT *pixel = (FLOAT *)(m_data + row * m_rowPitch + slice * m_slicePitch);

    for (UINT i = 0; i < m_width; i++) {
        *pixel++ = colors[i].r;
    }
}

// CD3DXCodec_G32R32F::Encode: two floats for each pixel.
void CD3DXCodec_G32R32F::Encode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    if (m_gammaEncoded)
        colors = EncodeGamma(colors);

    FLOAT *pixel = (FLOAT *)(m_data + row * m_rowPitch + slice * m_slicePitch);

    for (UINT i = 0; i < m_width; i++) {
        pixel[0] = colors[i].r;
        pixel[1] = colors[i].g;
        pixel += 2;
    }
}

// CD3DXCodec_A32B32G32R32F::Encode: the colours as they are.
void CD3DXCodec_A32B32G32R32F::Encode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    if (m_gammaEncoded)
        colors = EncodeGamma(colors);

    memcpy((m_data + row * m_rowPitch + slice * m_slicePitch), colors,
        m_width * sizeof(D3DXCOLOR));
}

// CD3DXCodec_AL16::Encode: grey and alpha, 16 bits each.
void CD3DXCodec_AL16::Encode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    if (m_sourceChannels)
        colors = ConvertChannels(colors);
    if (m_gammaEncoded)
        colors = EncodeGamma(colors);

    DWORD *pixel = (DWORD *)(m_data + row * m_rowPitch + slice * m_slicePitch);
    const FLOAT *dither = &m_dither[(row & 3) * 8 + (slice & 3)];

    BeginRounding();
    for (UINT i = 0; i < m_width; i++) {
        FLOAT offset = dither[i & 3];
        FLOAT luminance = Luminance(colors[i]);
        int grey = RoundToInt(luminance * 65535.0f + offset);
        int alpha = RoundToInt(colors[i].a * 65535.0f + offset);
        *pixel++ = (alpha << 16) | grey;
    }
    EndRounding();
}

// CD3DXCodec_R16G16B16::Encode: three 16-bit values for each pixel.
void CD3DXCodec_R16G16B16::Encode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    if (m_sourceChannels)
        colors = ConvertChannels(colors);
    if (m_gammaEncoded)
        colors = EncodeGamma(colors);

    WORD *pixel = (WORD *)(m_data + row * m_rowPitch + slice * m_slicePitch);
    const FLOAT *dither = &m_dither[(row & 3) * 8 + (slice & 3)];

    BeginRounding();
    for (UINT i = 0; i < m_width; i++) {
        FLOAT offset = dither[i & 3];
        pixel[0] = (WORD)RoundToInt(colors[i].b * 65535.0f + offset);
        pixel[1] = (WORD)RoundToInt(colors[i].g * 65535.0f + offset);
        pixel[2] = (WORD)RoundToInt(colors[i].r * 65535.0f + offset);
        pixel += 3;
    }
    EndRounding();
}

// CD3DXCodec_R8G8B8::Decode: three bytes for each pixel.
void CD3DXCodec_R8G8B8::Decode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    const BYTE *pixel = (const BYTE *)(m_data + row * m_rowPitch + slice * m_slicePitch);
    const BYTE *end = pixel + m_rowBytes;

    while (pixel < end) {
        colors->r = (FLOAT)pixel[2] * (1.0f / 255.0f);
        colors->g = (FLOAT)pixel[1] * (1.0f / 255.0f);
        colors->b = (FLOAT)pixel[0] * (1.0f / 255.0f);
        colors->a = 1.0f;
        pixel += 3;
        colors++;
    }
    if (m_colorKeyed)
        ApplyColorKey(colors - m_width);
    if (m_gammaEncoded)
        DecodeGamma(colors - m_width);
}

// CD3DXCodec_A8R8G8B8::Decode: one 32-bit value for each pixel.
void CD3DXCodec_A8R8G8B8::Decode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    const DWORD *pixel = (const DWORD *)(m_data + row * m_rowPitch + slice * m_slicePitch);
    const DWORD *end = pixel + m_width;

    while (pixel < end) {
        colors->r = (FLOAT)((*pixel >> 16) & 0xff) * (1.0f / 255.0f);
        colors->g = (FLOAT)((*pixel >> 8) & 0xff) * (1.0f / 255.0f);
        colors->b = (FLOAT)(*pixel & 0xff) * (1.0f / 255.0f);
        colors->a = (FLOAT)(*pixel >> 24) * (1.0f / 255.0f);
        pixel++;
        colors++;
    }
    if (m_colorKeyed)
        ApplyColorKey(colors - m_width);
    if (m_gammaEncoded)
        DecodeGamma(colors - m_width);
}

// CD3DXCodec_X8R8G8B8::Decode: one 32-bit value for each pixel.
void CD3DXCodec_X8R8G8B8::Decode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    const DWORD *pixel = (const DWORD *)(m_data + row * m_rowPitch + slice * m_slicePitch);
    const DWORD *end = pixel + m_width;

    while (pixel < end) {
        colors->r = (FLOAT)((*pixel >> 16) & 0xff) * (1.0f / 255.0f);
        colors->g = (FLOAT)((*pixel >> 8) & 0xff) * (1.0f / 255.0f);
        colors->b = (FLOAT)(*pixel & 0xff) * (1.0f / 255.0f);
        colors->a = 1.0f;
        pixel++;
        colors++;
    }
    if (m_colorKeyed)
        ApplyColorKey(colors - m_width);
    if (m_gammaEncoded)
        DecodeGamma(colors - m_width);
}

// CD3DXCodec_R5G6B5::Decode: one 16-bit value for each pixel.
void CD3DXCodec_R5G6B5::Decode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    const WORD *pixel = (const WORD *)(m_data + row * m_rowPitch + slice * m_slicePitch);
    const WORD *end = pixel + m_width;

    while (pixel < end) {
        colors->r = (FLOAT)(*pixel >> 11) * (1.0f / 31.0f);
        colors->g = (FLOAT)((*pixel >> 5) & 0x3f) * (1.0f / 63.0f);
        colors->b = (FLOAT)(*pixel & 0x1f) * (1.0f / 31.0f);
        colors->a = 1.0f;
        pixel++;
        colors++;
    }
    if (m_colorKeyed)
        ApplyColorKey(colors - m_width);
    if (m_gammaEncoded)
        DecodeGamma(colors - m_width);
}

// CD3DXCodec_X1R5G5B5::Decode: one 16-bit value for each pixel.
void CD3DXCodec_X1R5G5B5::Decode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    const WORD *pixel = (const WORD *)(m_data + row * m_rowPitch + slice * m_slicePitch);
    const WORD *end = pixel + m_width;

    while (pixel < end) {
        colors->r = (FLOAT)((*pixel >> 10) & 0x1f) * (1.0f / 31.0f);
        colors->g = (FLOAT)((*pixel >> 5) & 0x1f) * (1.0f / 31.0f);
        colors->b = (FLOAT)(*pixel & 0x1f) * (1.0f / 31.0f);
        colors->a = 1.0f;
        pixel++;
        colors++;
    }
    if (m_colorKeyed)
        ApplyColorKey(colors - m_width);
    if (m_gammaEncoded)
        DecodeGamma(colors - m_width);
}

// CD3DXCodec_A1R5G5B5::Decode: one 16-bit value for each pixel.
void CD3DXCodec_A1R5G5B5::Decode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    const WORD *pixel = (const WORD *)(m_data + row * m_rowPitch + slice * m_slicePitch);
    const WORD *end = pixel + m_width;

    while (pixel < end) {
        colors->r = (FLOAT)((*pixel >> 10) & 0x1f) * (1.0f / 31.0f);
        colors->g = (FLOAT)((*pixel >> 5) & 0x1f) * (1.0f / 31.0f);
        colors->b = (FLOAT)(*pixel & 0x1f) * (1.0f / 31.0f);
        colors->a = (FLOAT)(*pixel >> 15);
        pixel++;
        colors++;
    }
    if (m_colorKeyed)
        ApplyColorKey(colors - m_width);
    if (m_gammaEncoded)
        DecodeGamma(colors - m_width);
}

// CD3DXCodec_A4R4G4B4::Decode: one 16-bit value for each pixel.
void CD3DXCodec_A4R4G4B4::Decode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    const WORD *pixel = (const WORD *)(m_data + row * m_rowPitch + slice * m_slicePitch);
    const WORD *end = pixel + m_width;

    while (pixel < end) {
        colors->r = (FLOAT)((*pixel >> 8) & 0xf) * (1.0f / 15.0f);
        colors->g = (FLOAT)((*pixel >> 4) & 0xf) * (1.0f / 15.0f);
        colors->b = (FLOAT)(*pixel & 0xf) * (1.0f / 15.0f);
        colors->a = (FLOAT)(*pixel >> 12) * (1.0f / 15.0f);
        pixel++;
        colors++;
    }
    if (m_colorKeyed)
        ApplyColorKey(colors - m_width);
    if (m_gammaEncoded)
        DecodeGamma(colors - m_width);
}

// CD3DXCodec_A2B10G10R10::Decode: one 32-bit value for each pixel.
void CD3DXCodec_A2B10G10R10::Decode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    const DWORD *pixel = (const DWORD *)(m_data + row * m_rowPitch + slice * m_slicePitch);
    const DWORD *end = pixel + m_width;

    while (pixel < end) {
        colors->r = (FLOAT)(*pixel & 0x3ff) * (1.0f / 1023.0f);
        colors->g = (FLOAT)((*pixel >> 10) & 0x3ff) * (1.0f / 1023.0f);
        colors->b = (FLOAT)((*pixel >> 20) & 0x3ff) * (1.0f / 1023.0f);
        colors->a = (FLOAT)(*pixel >> 30) * (1.0f / 3.0f);
        pixel++;
        colors++;
    }
    if (m_colorKeyed)
        ApplyColorKey(colors - m_width);
    if (m_gammaEncoded)
        DecodeGamma(colors - m_width);
}

// CD3DXCodec_A8B8G8R8::Decode: one 32-bit value for each pixel.
void CD3DXCodec_A8B8G8R8::Decode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    const DWORD *pixel = (const DWORD *)(m_data + row * m_rowPitch + slice * m_slicePitch);
    const DWORD *end = pixel + m_width;

    while (pixel < end) {
        colors->r = (FLOAT)(*pixel & 0xff) * (1.0f / 255.0f);
        colors->g = (FLOAT)((*pixel >> 8) & 0xff) * (1.0f / 255.0f);
        colors->b = (FLOAT)((*pixel >> 16) & 0xff) * (1.0f / 255.0f);
        colors->a = (FLOAT)(*pixel >> 24) * (1.0f / 255.0f);
        pixel++;
        colors++;
    }
    if (m_colorKeyed)
        ApplyColorKey(colors - m_width);
    if (m_gammaEncoded)
        DecodeGamma(colors - m_width);
}

// CD3DXCodec_X8B8G8R8::Decode: one 32-bit value for each pixel.
void CD3DXCodec_X8B8G8R8::Decode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    const DWORD *pixel = (const DWORD *)(m_data + row * m_rowPitch + slice * m_slicePitch);
    const DWORD *end = pixel + m_width;

    while (pixel < end) {
        colors->r = (FLOAT)(*pixel & 0xff) * (1.0f / 255.0f);
        colors->g = (FLOAT)((*pixel >> 8) & 0xff) * (1.0f / 255.0f);
        colors->b = (FLOAT)((*pixel >> 16) & 0xff) * (1.0f / 255.0f);
        colors->a = 1.0f;
        pixel++;
        colors++;
    }
    if (m_colorKeyed)
        ApplyColorKey(colors - m_width);
    if (m_gammaEncoded)
        DecodeGamma(colors - m_width);
}

// CD3DXCodec_G16R16::Decode: one 32-bit value for each pixel.
void CD3DXCodec_G16R16::Decode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    const DWORD *pixel = (const DWORD *)(m_data + row * m_rowPitch + slice * m_slicePitch);
    const DWORD *end = pixel + m_width;

    while (pixel < end) {
        colors->r = (FLOAT)(*pixel & 0xffff) * (1.0f / 65535.0f);
        colors->g = (FLOAT)(*pixel >> 16) * (1.0f / 65535.0f);
        colors->b = 1.0f;
        colors->a = 1.0f;
        pixel++;
        colors++;
    }
    if (m_colorKeyed)
        ApplyColorKey(colors - m_width);
    if (m_gammaEncoded)
        DecodeGamma(colors - m_width);
}

// CD3DXCodec_A2R10G10B10::Decode: one 32-bit value for each pixel.
void CD3DXCodec_A2R10G10B10::Decode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    const DWORD *pixel = (const DWORD *)(m_data + row * m_rowPitch + slice * m_slicePitch);
    const DWORD *end = pixel + m_width;

    while (pixel < end) {
        colors->r = (FLOAT)((*pixel >> 20) & 0x3ff) * (1.0f / 1023.0f);
        colors->g = (FLOAT)((*pixel >> 10) & 0x3ff) * (1.0f / 1023.0f);
        colors->b = (FLOAT)(*pixel & 0x3ff) * (1.0f / 1023.0f);
        colors->a = (FLOAT)(*pixel >> 30) * (1.0f / 3.0f);
        pixel++;
        colors++;
    }
    if (m_colorKeyed)
        ApplyColorKey(colors - m_width);
    if (m_gammaEncoded)
        DecodeGamma(colors - m_width);
}

// CD3DXCodec_A16B16G16R16::Decode: one 64-bit value for each pixel.
void CD3DXCodec_A16B16G16R16::Decode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    const unsigned __int64 *pixel = (const unsigned __int64 *)(m_data + row * m_rowPitch + slice * m_slicePitch);
    const unsigned __int64 *end = pixel + m_width;

    while (pixel < end) {
        colors->r = (FLOAT)((DWORD)*pixel & 0xffff) * (1.0f / 65535.0f);
        colors->g = (FLOAT)((DWORD)(*pixel >> 16) & 0xffff) * (1.0f / 65535.0f);
        colors->b = (FLOAT)((DWORD)(*pixel >> 32) & 0xffff) * (1.0f / 65535.0f);
        colors->a = (FLOAT)(WORD)(*pixel >> 48) * (1.0f / 65535.0f);
        pixel++;
        colors++;
    }
    if (m_colorKeyed)
        ApplyColorKey(colors - m_width);
    if (m_gammaEncoded)
        DecodeGamma(colors - m_width);
}

// CD3DXCodec_R3G3B2::Decode: one byte for each pixel.
void CD3DXCodec_R3G3B2::Decode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    const BYTE *pixel = (const BYTE *)(m_data + row * m_rowPitch + slice * m_slicePitch);
    const BYTE *end = pixel + m_width;

    while (pixel < end) {
        colors->r = (FLOAT)(*pixel >> 5) * (1.0f / 7.0f);
        colors->g = (FLOAT)((*pixel >> 2) & 0x7) * (1.0f / 7.0f);
        colors->b = (FLOAT)(*pixel & 0x3) * (1.0f / 3.0f);
        colors->a = 1.0f;
        pixel++;
        colors++;
    }
    if (m_colorKeyed)
        ApplyColorKey(colors - m_width);
    if (m_gammaEncoded)
        DecodeGamma(colors - m_width);
}

// CD3DXCodec_A8::Decode: one byte for each pixel.
void CD3DXCodec_A8::Decode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    const BYTE *pixel = (const BYTE *)(m_data + row * m_rowPitch + slice * m_slicePitch);
    const BYTE *end = pixel + m_width;

    while (pixel < end) {
        colors->r = 0.0f;
        colors->g = 0.0f;
        colors->b = 0.0f;
        colors->a = (FLOAT)*pixel * (1.0f / 255.0f);
        pixel++;
        colors++;
    }
    if (m_colorKeyed)
        ApplyColorKey(colors - m_width);
    if (m_gammaEncoded)
        DecodeGamma(colors - m_width);
}

// CD3DXCodec_A8R3G3B2::Decode: one 16-bit value for each pixel.
void CD3DXCodec_A8R3G3B2::Decode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    const WORD *pixel = (const WORD *)(m_data + row * m_rowPitch + slice * m_slicePitch);
    const WORD *end = pixel + m_width;

    while (pixel < end) {
        colors->r = (FLOAT)((*pixel >> 5) & 0x7) * (1.0f / 7.0f);
        colors->g = (FLOAT)((*pixel >> 2) & 0x7) * (1.0f / 7.0f);
        colors->b = (FLOAT)(*pixel & 0x3) * (1.0f / 3.0f);
        colors->a = (FLOAT)(*pixel >> 8) * (1.0f / 255.0f);
        pixel++;
        colors++;
    }
    if (m_colorKeyed)
        ApplyColorKey(colors - m_width);
    if (m_gammaEncoded)
        DecodeGamma(colors - m_width);
}

// CD3DXCodec_X4R4G4B4::Decode: one 16-bit value for each pixel.
void CD3DXCodec_X4R4G4B4::Decode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    const WORD *pixel = (const WORD *)(m_data + row * m_rowPitch + slice * m_slicePitch);
    const WORD *end = pixel + m_width;

    while (pixel < end) {
        colors->r = (FLOAT)((*pixel >> 8) & 0xf) * (1.0f / 15.0f);
        colors->g = (FLOAT)((*pixel >> 4) & 0xf) * (1.0f / 15.0f);
        colors->b = (FLOAT)(*pixel & 0xf) * (1.0f / 15.0f);
        colors->a = 1.0f;
        pixel++;
        colors++;
    }
    if (m_colorKeyed)
        ApplyColorKey(colors - m_width);
    if (m_gammaEncoded)
        DecodeGamma(colors - m_width);
}

// CD3DXCodec_A8P8::Decode: a palette index and an alpha value for each pixel.
void CD3DXCodec_A8P8::Decode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    const WORD *pixel = (const WORD *)(m_data + row * m_rowPitch + slice * m_slicePitch);
    const WORD *end = pixel + m_width;

    while (pixel < end) {
        *colors = m_palette[*pixel & 0xff];
        colors->a = (FLOAT)(*pixel >> 8) * (1.0f / 255.0f);
        pixel++;
        colors++;
    }
    if (m_colorKeyed)
        ApplyColorKey(colors - m_width);
    if (m_gammaEncoded)
        DecodeGamma(colors - m_width);
}

// CD3DXCodec_P8::Decode: a palette index for each pixel.
void CD3DXCodec_P8::Decode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    const BYTE *pixel = (const BYTE *)(m_data + row * m_rowPitch + slice * m_slicePitch);
    const BYTE *end = pixel + m_width;

    while (pixel < end) {
        *colors = m_palette[*pixel];
        pixel++;
        colors++;
    }
    if (m_colorKeyed)
        ApplyColorKey(colors - m_width);
    if (m_gammaEncoded)
        DecodeGamma(colors - m_width);
}

// CD3DXCodec_L8::Decode: one byte for each pixel.
void CD3DXCodec_L8::Decode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    const BYTE *pixel = (const BYTE *)(m_data + row * m_rowPitch + slice * m_slicePitch);
    const BYTE *end = pixel + m_width;

    while (pixel < end) {
        colors->r = colors->g = colors->b = (FLOAT)*pixel * (1.0f / 255.0f);
        colors->a = 1.0f;
        pixel++;
        colors++;
    }
    if (m_colorKeyed)
        ApplyColorKey(colors - m_width);
    if (m_gammaEncoded)
        DecodeGamma(colors - m_width);
}

// CD3DXCodec_A8L8::Decode: one 16-bit value for each pixel.
void CD3DXCodec_A8L8::Decode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    const WORD *pixel = (const WORD *)(m_data + row * m_rowPitch + slice * m_slicePitch);
    const WORD *end = pixel + m_width;

    while (pixel < end) {
        colors->r = colors->g = colors->b = (FLOAT)(*pixel & 0xff) * (1.0f / 255.0f);
        colors->a = (FLOAT)(*pixel >> 8) * (1.0f / 255.0f);
        pixel++;
        colors++;
    }
    if (m_colorKeyed)
        ApplyColorKey(colors - m_width);
    if (m_gammaEncoded)
        DecodeGamma(colors - m_width);
}

// CD3DXCodec_A4L4::Decode: one byte for each pixel.
void CD3DXCodec_A4L4::Decode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    const BYTE *pixel = (const BYTE *)(m_data + row * m_rowPitch + slice * m_slicePitch);
    const BYTE *end = pixel + m_width;

    while (pixel < end) {
        colors->r = colors->g = colors->b = (FLOAT)(*pixel & 0xf) * (1.0f / 15.0f);
        colors->a = (FLOAT)(*pixel >> 4) * (1.0f / 15.0f);
        pixel++;
        colors++;
    }
    if (m_colorKeyed)
        ApplyColorKey(colors - m_width);
    if (m_gammaEncoded)
        DecodeGamma(colors - m_width);
}

// CD3DXCodec_L16::Decode: one 16-bit value for each pixel.
void CD3DXCodec_L16::Decode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    const WORD *pixel = (const WORD *)(m_data + row * m_rowPitch + slice * m_slicePitch);
    const WORD *end = pixel + m_width;

    while (pixel < end) {
        colors->r = colors->g = colors->b = (FLOAT)*pixel * (1.0f / 65535.0f);
        colors->a = 1.0f;
        pixel++;
        colors++;
    }
    if (m_colorKeyed)
        ApplyColorKey(colors - m_width);
    if (m_gammaEncoded)
        DecodeGamma(colors - m_width);
}

// CD3DXCodec_V8U8::Decode: one 16-bit value for each pixel.
void CD3DXCodec_V8U8::Decode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    const WORD *pixel = (const WORD *)(m_data + row * m_rowPitch + slice * m_slicePitch);
    const WORD *end = pixel + m_width;

    while (pixel < end) {
        signed char x = (signed char)(*pixel);
        signed char y = (signed char)(*pixel >> 8);
        colors->r = (FLOAT)SkipLowest(x, -128) * (1.0f / 127.0f);
        colors->g = (FLOAT)SkipLowest(y, -128) * (1.0f / 127.0f);
        colors->b = 1.0f;
        colors->a = 1.0f;
        pixel++;
        colors++;
    }
    if (m_colorKeyed)
        ApplyColorKey(colors - m_width);
    if (m_gammaEncoded)
        DecodeGamma(colors - m_width);
}

// CD3DXCodec_L6V5U5::Decode: one 16-bit value for each pixel.
void CD3DXCodec_L6V5U5::Decode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    const WORD *pixel = (const WORD *)(m_data + row * m_rowPitch + slice * m_slicePitch);
    const WORD *end = pixel + m_width;

    while (pixel < end) {
        signed char x = (signed char)(*pixel);
        signed char y = (signed char)(*pixel >> 5);
        x = (signed char)(x << 3) >> 3;
        y = (signed char)(y << 3) >> 3;
        colors->r = (FLOAT)SkipLowest(x, -16) * (1.0f / 15.0f);
        colors->g = (FLOAT)SkipLowest(y, -16) * (1.0f / 15.0f);
        colors->b = 1.0f;
        colors->a = (FLOAT)(*pixel >> 10) * (1.0f / 63.0f);
        pixel++;
        colors++;
    }
    if (m_colorKeyed)
        ApplyColorKey(colors - m_width);
    if (m_gammaEncoded)
        DecodeGamma(colors - m_width);
}

// CD3DXCodec_X8L8V8U8::Decode: one 32-bit value for each pixel.
void CD3DXCodec_X8L8V8U8::Decode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    const DWORD *pixel = (const DWORD *)(m_data + row * m_rowPitch + slice * m_slicePitch);
    const DWORD *end = pixel + m_width;

    while (pixel < end) {
        signed char x = (signed char)(*pixel);
        signed char y = (signed char)(*pixel >> 8);
        colors->r = (FLOAT)SkipLowest(x, -128) * (1.0f / 127.0f);
        colors->g = (FLOAT)SkipLowest(y, -128) * (1.0f / 127.0f);
        colors->b = 1.0f;
        colors->a = (FLOAT)((*pixel >> 16) & 0xff) * (1.0f / 255.0f);
        pixel++;
        colors++;
    }
    if (m_colorKeyed)
        ApplyColorKey(colors - m_width);
    if (m_gammaEncoded)
        DecodeGamma(colors - m_width);
}

// CD3DXCodec_Q8W8V8U8::Decode: one 32-bit value for each pixel.
void CD3DXCodec_Q8W8V8U8::Decode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    const DWORD *pixel = (const DWORD *)(m_data + row * m_rowPitch + slice * m_slicePitch);
    const DWORD *end = pixel + m_width;

    while (pixel < end) {
        signed char x = (signed char)(*pixel);
        signed char y = (signed char)(*pixel >> 8);
        signed char z = (signed char)(*pixel >> 16);
        signed char w = (signed char)(*pixel >> 24);
        colors->r = (FLOAT)SkipLowest(x, -128) * (1.0f / 127.0f);
        colors->g = (FLOAT)SkipLowest(y, -128) * (1.0f / 127.0f);
        colors->b = (FLOAT)SkipLowest(z, -128) * (1.0f / 127.0f);
        colors->a = (FLOAT)SkipLowest(w, -128) * (1.0f / 127.0f);

        pixel++;
        colors++;
    }
    if (m_colorKeyed)
        ApplyColorKey(colors - m_width);
    if (m_gammaEncoded)
        DecodeGamma(colors - m_width);
}

// CD3DXCodec_V16U16::Decode: one 32-bit value for each pixel.
void CD3DXCodec_V16U16::Decode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    const DWORD *pixel = (const DWORD *)(m_data + row * m_rowPitch + slice * m_slicePitch);
    const DWORD *end = pixel + m_width;

    while (pixel < end) {
        short x = (short)(*pixel);
        short y = (short)(*pixel >> 16);
        colors->r = (FLOAT)SkipLowest(x, -32768) * (1.0f / 32767.0f);
        colors->g = (FLOAT)SkipLowest(y, -32768) * (1.0f / 32767.0f);
        colors->b = 1.0f;
        colors->a = 1.0f;
        pixel++;
        colors++;
    }
    if (m_colorKeyed)
        ApplyColorKey(colors - m_width);
    if (m_gammaEncoded)
        DecodeGamma(colors - m_width);
}

// CD3DXCodec_A2W10V10U10::Decode: one 32-bit value for each pixel.
void CD3DXCodec_A2W10V10U10::Decode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    const DWORD *pixel = (const DWORD *)(m_data + row * m_rowPitch + slice * m_slicePitch);
    const DWORD *end = pixel + m_width;

    while (pixel < end) {
        short x = (short)(*pixel);
        short y = (short)(*pixel >> 10);
        short z = (short)(*pixel >> 20);
        x = (short)(x << 6) >> 6;
        y = (short)(y << 6) >> 6;
        z = (short)(z << 6) >> 6;
        colors->r = (FLOAT)SkipLowest(x, -512) * (1.0f / 511.0f);
        colors->g = (FLOAT)SkipLowest(y, -512) * (1.0f / 511.0f);
        colors->b = (FLOAT)SkipLowest(z, -512) * (1.0f / 511.0f);
        colors->a = (FLOAT)(*pixel >> 30) * (1.0f / 3.0f);
        pixel++;
        colors++;
    }
    if (m_colorKeyed)
        ApplyColorKey(colors - m_width);
    if (m_gammaEncoded)
        DecodeGamma(colors - m_width);
}

// CD3DXCodec_Q16W16V16U16::Decode: one 64-bit value for each pixel.
void CD3DXCodec_Q16W16V16U16::Decode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    const unsigned __int64 *pixel = (const unsigned __int64 *)(m_data + row * m_rowPitch + slice * m_slicePitch);
    const unsigned __int64 *end = pixel + m_width;

    while (pixel < end) {
        short x = (short)(*pixel);
        short y = (short)(*pixel >> 16);
        short z = (short)(*pixel >> 32);
        short w = (short)(*pixel >> 48);
        colors->r = (FLOAT)SkipLowest(x, -32768) * (1.0f / 32767.0f);
        colors->g = (FLOAT)SkipLowest(y, -32768) * (1.0f / 32767.0f);
        colors->b = (FLOAT)SkipLowest(z, -32768) * (1.0f / 32767.0f);
        colors->a = (FLOAT)SkipLowest(w, -32768) * (1.0f / 32767.0f);

        pixel++;
        colors++;
    }
    if (m_colorKeyed)
        ApplyColorKey(colors - m_width);
    if (m_gammaEncoded)
        DecodeGamma(colors - m_width);
}

// CD3DXCodec_CxV8U8::Decode: a unit vector whose third part is worked out.
void CD3DXCodec_CxV8U8::Decode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    const WORD *pixel = (const WORD *)(m_data + row * m_rowPitch + slice * m_slicePitch);
    const WORD *end = pixel + m_width;

    while (pixel < end) {
        signed char x = (signed char)*pixel;
        signed char y = (signed char)(*pixel >> 8);
        colors->r = (FLOAT)SkipLowest(x, -128) * (1.0f / 127.0f);
        colors->g = (FLOAT)SkipLowest(y, -128) * (1.0f / 127.0f);
        FLOAT rest = 1.0f - colors->r * colors->r - colors->g * colors->g;
        colors->b = rest <= 0.0f ? 0.0f : (FLOAT)sqrt(rest);
        colors->a = 1.0f;
        pixel++;
        colors++;
    }
    if (m_colorKeyed)
        ApplyColorKey(colors - m_width);
    if (m_gammaEncoded)
        DecodeGamma(colors - m_width);
}

// CD3DXCodec_D16_LOCKABLE::Decode: one 16-bit value for each pixel.
void CD3DXCodec_D16_LOCKABLE::Decode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    const WORD *pixel = (const WORD *)(m_data + row * m_rowPitch + slice * m_slicePitch);
    const WORD *end = pixel + m_width;

    while (pixel < end) {
        colors->r = colors->g = colors->b = (FLOAT)*pixel * (1.0f / 65535.0f);
        colors->a = 1.0f;
        pixel++;
        colors++;
    }
    if (m_colorKeyed)
        ApplyColorKey(colors - m_width);
    if (m_gammaEncoded)
        DecodeGamma(colors - m_width);
}

// CD3DXCodec_D32F_LOCKABLE::Decode: one float for each pixel.
void CD3DXCodec_D32F_LOCKABLE::Decode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    const FLOAT *pixel = (const FLOAT *)(m_data + row * m_rowPitch + slice * m_slicePitch);
    const FLOAT *end = pixel + m_width;

    while (pixel < end) {
        colors->r = *pixel;
        colors->g = colors->b = colors->a = 1.0f;
        pixel++;
        colors++;
    }
    if (m_colorKeyed)
        ApplyColorKey(colors - m_width);
    if (m_gammaEncoded)
        DecodeGamma(colors - m_width);
}

// CD3DXCodec_R16F::Decode: one small float for each pixel.
void CD3DXCodec_R16F::Decode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    const D3DXFLOAT16 *pixel = (const D3DXFLOAT16 *)(m_data + row * m_rowPitch + slice * m_slicePitch);
    const D3DXFLOAT16 *end = pixel + m_width;

    while (pixel < end) {
        D3DXFloat16To32Array(&colors->r, pixel, 1);
        colors->g = colors->b = colors->a = 1.0f;
        pixel++;
        colors++;
    }
    if (m_colorKeyed)
        ApplyColorKey(colors - m_width);
    if (m_gammaEncoded)
        DecodeGamma(colors - m_width);
}

// CD3DXCodec_G16R16F::Decode: two small floats for each pixel.
void CD3DXCodec_G16R16F::Decode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    const D3DXFLOAT16 *pixel = (const D3DXFLOAT16 *)(m_data + row * m_rowPitch + slice * m_slicePitch);
    const D3DXFLOAT16 *end = pixel + m_width * 2;

    while (pixel < end) {
        D3DXFloat16To32Array(&colors->r, pixel, 2);
        colors->b = colors->a = 1.0f;
        pixel += 2;
        colors++;
    }
    if (m_colorKeyed)
        ApplyColorKey(colors - m_width);
    if (m_gammaEncoded)
        DecodeGamma(colors - m_width);
}

// CD3DXCodec_A16B16G16R16F::Decode: four small floats for each pixel.
void CD3DXCodec_A16B16G16R16F::Decode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    D3DXFloat16To32Array(&colors->r,
        (const D3DXFLOAT16 *)(m_data + row * m_rowPitch + slice * m_slicePitch), m_width * 4);
    if (m_colorKeyed)
        ApplyColorKey(colors);
    if (m_gammaEncoded)
        DecodeGamma(colors);
}

// CD3DXCodec_R32F::Decode: one float for each pixel.
void CD3DXCodec_R32F::Decode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    const FLOAT *pixel = (const FLOAT *)(m_data + row * m_rowPitch + slice * m_slicePitch);
    const FLOAT *end = pixel + m_width;

    while (pixel < end) {
        colors->r = *pixel;
        colors->g = colors->b = colors->a = 1.0f;
        pixel++;
        colors++;
    }
    if (m_colorKeyed)
        ApplyColorKey(colors - m_width);
    if (m_gammaEncoded)
        DecodeGamma(colors - m_width);
}

// CD3DXCodec_G32R32F::Decode: two floats for each pixel.
void CD3DXCodec_G32R32F::Decode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    const FLOAT *pixel = (const FLOAT *)(m_data + row * m_rowPitch + slice * m_slicePitch);
    const FLOAT *end = pixel + m_width * 2;

    while (pixel < end) {
        colors->r = pixel[0];
        colors->g = pixel[1];
        colors->b = colors->a = 1.0f;
        pixel += 2;
        colors++;
    }
    if (m_colorKeyed)
        ApplyColorKey(colors - m_width);
    if (m_gammaEncoded)
        DecodeGamma(colors - m_width);
}

// CD3DXCodec_A32B32G32R32F::Decode: the colours as they are.
void CD3DXCodec_A32B32G32R32F::Decode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    memcpy(colors, (m_data + row * m_rowPitch + slice * m_slicePitch),
        m_width * sizeof(D3DXCOLOR));
    if (m_colorKeyed)
        ApplyColorKey(colors);
    if (m_gammaEncoded)
        DecodeGamma(colors);
}

// CD3DXCodec_AL16::Decode: grey and alpha, 16 bits each.
void CD3DXCodec_AL16::Decode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    const DWORD *pixel = (const DWORD *)(m_data + row * m_rowPitch + slice * m_slicePitch);
    const DWORD *end = pixel + m_width;

    while (pixel < end) {
        colors->r = colors->g = colors->b = (FLOAT)(*pixel & 0xffff) * (1.0f / 65535.0f);
        colors->a = (FLOAT)(*pixel >> 16) * (1.0f / 65535.0f);
        pixel++;
        colors++;
    }
    if (m_colorKeyed)
        ApplyColorKey(colors - m_width);
    if (m_gammaEncoded)
        DecodeGamma(colors - m_width);
}

// CD3DXCodec_R16G16B16::Decode: three 16-bit values for each pixel.
void CD3DXCodec_R16G16B16::Decode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    const WORD *pixel = (const WORD *)(m_data + row * m_rowPitch + slice * m_slicePitch);
    const WORD *end = (const WORD *)((const BYTE *)pixel + m_rowBytes);

    while (pixel < end) {
        colors->r = (FLOAT)pixel[2] * (1.0f / 65535.0f);
        colors->g = (FLOAT)pixel[1] * (1.0f / 65535.0f);
        colors->b = (FLOAT)pixel[0] * (1.0f / 65535.0f);
        colors->a = 1.0f;
        pixel += 3;
        colors++;
    }
    if (m_colorKeyed)
        ApplyColorKey(colors - m_width);
    if (m_gammaEncoded)
        DecodeGamma(colors - m_width);
}
