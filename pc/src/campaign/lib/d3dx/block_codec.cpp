// block_codec.cpp -- D3DX 9: rows of pixels in formats that hold several pixels in one unit (cd3dxcodec.obj)

#include "block_codec.h"

#include "../../core/app_memory.h"
#include "gamma_tables.h"
#include "rounding.h"

// CD3DXCodec_DXT::~CD3DXCodec_DXT: gives back the rows that were not finished.
CD3DXCodec_DXT::~CD3DXCodec_DXT()
{
    if (m_openRows && m_rows) {
        D3DXBlockRow *row = m_rows;

        for (UINT slice = m_blockBox.Front; slice < m_blockBox.Back; slice++) {
            for (UINT y = m_blockBox.Top; y < m_blockBox.Bottom; y += 4) {
                delete[] row->colors;
                row++;
            }
        }
    }
    delete[] m_decoded;
    delete[] m_rows;
}

// CD3DXCodec_DXT::EncodeColorKey: gives the colour key the value that the format can hold.
void CD3DXCodec_DXT::EncodeColorKey()
{
    m_alphaScale = m_format == FORMAT_DXT2 || m_format == FORMAT_DXT3 ? 15.0f : 255.0f;
    m_alphaStep = 1.0f / m_alphaScale;
    m_colorKey.r = (FLOAT)RoundToInt(m_colorKey.r * 31.0f + 0.5f) * (1.0f / 31.0f);
    m_colorKey.g = (FLOAT)RoundToInt(m_colorKey.g * 63.0f + 0.5f) * (1.0f / 63.0f);
    m_colorKey.b = (FLOAT)RoundToInt(m_colorKey.b * 31.0f + 0.5f) * (1.0f / 31.0f);
    m_colorKey.a = (FLOAT)RoundToInt(m_colorKey.a * m_alphaScale + 0.5f) * m_alphaStep;
}

// CD3DXCodec_YUV::CD3DXCodec_YUV: makes room for one row.
CD3DXCodec_YUV::CD3DXCodec_YUV(D3DX_BLT *blt) : CD3DXCodec(blt, 0, CODEC_UNSIGNED)
{
    m_keptBox.Left = m_box.Left & ~1;
    m_keptBox.Right = (m_box.Right + 1) & ~1;
    m_keptBox.Top = 0;
    m_keptBox.Front = 0;
    m_keptBox.Bottom = 0;
    m_keptBox.Back = 0;
    m_keptWidth = m_keptBox.Right - m_keptBox.Left;
    m_changed = 0;
    m_valid = 1;
    m_kept = new D3DXCOLOR[m_keptWidth];
    if (!m_kept)
        m_valid = 0;
    switch (blt->format) {
    case FORMAT_UYVY:
    case FORMAT_GRGB:
        m_shiftOwn = 8;
        m_shiftShared = 0;
        break;
    case FORMAT_YUY2:
    case FORMAT_RGBG:
        m_shiftOwn = 0;
        m_shiftShared = 8;
        break;
    }
}

// CD3DXCodec_YUV::Commit: writes the kept row back if it has changed.
HRESULT CD3DXCodec_YUV::Commit()
{
    if (!m_changed || !m_valid)
        return 0;

    WORD *pixel = (WORD *)(m_data + m_keptBox.Top * m_rowPitch + m_keptBox.Front * m_slicePitch
        + m_keptBox.Left * 2);
    const D3DXCOLOR *colors = m_kept;

    BeginRounding();
    switch (m_format) {
    case FORMAT_RGBG:
    case FORMAT_GRGB:
        for (UINT x = m_keptBox.Left; x < m_keptBox.Right; x += 2) {
            pixel[0] = (WORD)((RoundToInt(colors[0].g * 255.0f + 0.5f) << m_shiftOwn)
                | (RoundToInt(colors[0].r * 255.0f + 0.5f) << m_shiftShared));
            pixel[1] = (WORD)((RoundToInt(colors[1].g * 255.0f + 0.5f) << m_shiftOwn)
                | (RoundToInt(colors[0].b * 255.0f + 0.5f) << m_shiftShared));
            colors += 2;
            pixel += 2;
        }
        break;
    case FORMAT_UYVY:
    case FORMAT_YUY2:
        for (UINT x = m_keptBox.Left; x < m_keptBox.Right; x += 2) {
            FLOAT y0 = colors[0].r * 65.481f + colors[0].g * 128.553f + colors[0].b * 24.966f;
            FLOAT y1 = colors[1].r * 65.481f + colors[1].g * 128.553f + colors[1].b * 24.966f;
            FLOAT u = colors[0].b * 112.0f - colors[0].g * 74.203f - colors[0].r * 37.797f;
            FLOAT v = colors[0].r * 112.0f - (colors[0].g * 93.786f + colors[0].b * 18.214f);
            int y0Code = RoundToInt(y0 + 0.5f) + 16;
            int y1Code = RoundToInt(y1 + 0.5f) + 16;
            int uCode = RoundToInt(u + 0.5f) + 128;
            int vCode = RoundToInt(v + 0.5f) + 128;

            y0Code = y0Code < 0 ? 0 : y0Code > 255 ? 255 : y0Code;
            y1Code = y1Code < 0 ? 0 : y1Code > 255 ? 255 : y1Code;
            uCode = uCode < 0 ? 0 : uCode > 255 ? 255 : uCode;
            vCode = vCode < 0 ? 0 : vCode > 255 ? 255 : vCode;
            pixel[0] = (WORD)((y0Code << m_shiftOwn) | (uCode << m_shiftShared));
            pixel[1] = (WORD)((y1Code << m_shiftOwn) | (vCode << m_shiftShared));
            colors += 2;
            pixel += 2;
        }
        break;
    }
    EndRounding();
    m_changed = 0;
    return 0;
}

// CD3DXCodec_YUV::Fetch: makes a row the kept one, and reads it if its old colours matter.
HRESULT CD3DXCodec_YUV::Fetch(UINT row, UINT slice, BOOL read)
{
    HRESULT result;

    if (!m_valid)
        return 0x8007000e;
    if (row >= m_keptBox.Top && row < m_keptBox.Bottom && slice >= m_keptBox.Front
        && slice < m_keptBox.Back)
        return 0;
    result = Commit();
    if (result < 0)
        return result;
    m_keptBox.Top = row;
    m_keptBox.Bottom = row + 1;
    m_keptBox.Front = slice;
    m_keptBox.Back = slice + 1;
    if (!read)
        return 0;

    const WORD *pixel = (const WORD *)(m_data + row * m_rowPitch + slice * m_slicePitch
        + m_keptBox.Left * 2);
    D3DXCOLOR *colors = m_kept;

    switch (m_format) {
    case FORMAT_UYVY:
    case FORMAT_YUY2:
        for (UINT x = m_keptBox.Left; x < m_keptBox.Right; x += 2) {
            FLOAT y0 = (FLOAT)((pixel[0] >> m_shiftOwn) & 0xff) - 16.0f;
            FLOAT u = (FLOAT)((pixel[0] >> m_shiftShared) & 0xff) - 128.0f;
            FLOAT y1 = (FLOAT)((pixel[1] >> m_shiftOwn) & 0xff) - 16.0f;
            FLOAT v = (FLOAT)((pixel[1] >> m_shiftShared) & 0xff) - 128.0f;

            colors[0].r = y0 * 0.00456621f + v * 0.00625893f;
            colors[0].g = y0 * 0.00456621f - u * 0.00153632f - v * 0.00318811f;
            colors[0].b = y0 * 0.00456621f + u * 0.00791071f;
            colors[0].a = 1.0f;
            colors[0].r = colors[0].r < 0.0f ? 0.0f : colors[0].r > 1.0f ? 1.0f : colors[0].r;
            colors[0].g = colors[0].g < 0.0f ? 0.0f : colors[0].g > 1.0f ? 1.0f : colors[0].g;
            colors[0].b = colors[0].b < 0.0f ? 0.0f : colors[0].b > 1.0f ? 1.0f : colors[0].b;
            colors[1].r = y1 * 0.00456621f + v * 0.00625893f;
            colors[1].g = y1 * 0.00456621f - u * 0.00153632f - v * 0.00318811f;
            colors[1].b = y1 * 0.00456621f + u * 0.00791071f;
            colors[1].a = 1.0f;
            colors[1].r = colors[1].r < 0.0f ? 0.0f : colors[1].r > 1.0f ? 1.0f : colors[1].r;
            colors[1].g = colors[1].g < 0.0f ? 0.0f : colors[1].g > 1.0f ? 1.0f : colors[1].g;
            colors[1].b = colors[1].b < 0.0f ? 0.0f : colors[1].b > 1.0f ? 1.0f : colors[1].b;
            colors += 2;
            pixel += 2;
        }
        break;
    case FORMAT_RGBG:
    case FORMAT_GRGB:
        for (UINT x = m_keptBox.Left; x < m_keptBox.Right; x += 2) {
            FLOAT g0 = (FLOAT)((pixel[0] >> m_shiftOwn) & 0xff) * (1.0f / 255.0f);
            FLOAT r = (FLOAT)((pixel[0] >> m_shiftShared) & 0xff) * (1.0f / 255.0f);
            FLOAT g1 = (FLOAT)((pixel[1] >> m_shiftOwn) & 0xff) * (1.0f / 255.0f);
            FLOAT b = (FLOAT)((pixel[1] >> m_shiftShared) & 0xff) * (1.0f / 255.0f);

            colors[0].r = r;
            colors[0].g = g0;
            colors[0].b = b;
            colors[0].a = 1.0f;
            colors[1].r = r;
            colors[1].g = g1;
            colors[1].b = b;
            colors[1].a = 1.0f;
            colors += 2;
            pixel += 2;
        }
        break;
    }
    return 0;
}

// CD3DXCodec_YUV::Encode: puts a row of colours into the kept row.
void CD3DXCodec_YUV::Encode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    if (m_sourceChannels)
        colors = ConvertChannels(colors);
    if (m_gammaEncoded)
        colors = EncodeGamma(colors);
    row += m_box.Top;
    slice += m_box.Front;
    if (Fetch(row, slice, m_keptWidth != m_width) < 0)
        return;
    memcpy(m_kept + (m_box.Left - m_keptBox.Left), colors, m_width * sizeof(D3DXCOLOR));
    m_changed = 1;
}

// CD3DXCodec_YUV::Decode: takes a row of colours from the kept row.
void CD3DXCodec_YUV::Decode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    row += m_box.Top;
    slice += m_box.Front;
    if (Fetch(row, slice, 1) < 0)
        return;
    memcpy(colors, m_kept + (m_box.Left - m_keptBox.Left), m_width * sizeof(D3DXCOLOR));
    if (m_colorKeyed)
        ApplyColorKey(colors);
    if (m_gammaEncoded)
        DecodeGamma(colors);
}

// CD3DXCodec_DXT::CD3DXCodec_DXT: chooses the block coders and widens the boxes to whole blocks.
CD3DXCodec_DXT::CD3DXCodec_DXT(D3DX_BLT *blt) : CD3DXCodec(blt, 0, CODEC_UNSIGNED)
{
    switch (m_format) {
    case FORMAT_DXT1:
        m_blockBytes = 8;
        m_encodeBlock = EncodeBlockDXT1;
        m_decodeBlock = DecodeBlockDXT1;
        break;
    case FORMAT_DXT2:
        m_blockBytes = 16;
        m_encodeBlock = EncodeBlockDXT2;
        m_decodeBlock = DecodeBlockDXT2;
        break;
    case FORMAT_DXT3:
        m_blockBytes = 16;
        m_encodeBlock = EncodeBlockDXT3;
        m_decodeBlock = DecodeBlockDXT3;
        break;
    case FORMAT_DXT4:
        m_blockBytes = 16;
        m_encodeBlock = EncodeBlockDXT4;
        m_decodeBlock = DecodeBlockDXT4;
        break;
    case FORMAT_DXT5:
        m_blockBytes = 16;
        m_encodeBlock = EncodeBlockDXT5;
        m_decodeBlock = DecodeBlockDXT5;
        break;
    }
    m_size = blt->size;
    m_blockSize.Left = m_size.Left & ~3;
    m_blockSize.Top = m_size.Top & ~3;
    m_blockSize.Front = m_size.Front;
    m_blockSize.Right = (m_size.Right + 3) & ~3;
    m_blockSize.Bottom = (m_size.Bottom + 3) & ~3;
    m_blockSize.Back = m_size.Back;
    m_blockBox.Left = m_box.Left & ~3;
    m_blockBox.Top = m_box.Top & ~3;
    m_blockBox.Front = m_box.Front;
    m_blockBox.Right = (m_box.Right + 3) & ~3;
    m_blockBox.Bottom = (m_box.Bottom + 3) & ~3;
    m_blockBox.Back = m_box.Back;
    m_blocksWide = (m_blockBox.Right - m_blockBox.Left) >> 2;
    m_blocksHigh = (m_blockBox.Bottom - m_blockBox.Top) >> 2;
    m_blocksDeep = m_blockBox.Back - m_blockBox.Front;
    m_decodedRow = 0xffffffff;
    m_decodedSlice = 0xffffffff;
    m_decoded = 0;
    m_openRows = 0;
    m_rows = 0;
}

// CD3DXCodec_DXT3::CD3DXCodec_DXT3: the constructor.
CD3DXCodec_DXT3::CD3DXCodec_DXT3(D3DX_BLT *blt) : CD3DXCodec_DXT(blt)
{
}

// CD3DXCodec_DXT4::CD3DXCodec_DXT4: the constructor.
CD3DXCodec_DXT4::CD3DXCodec_DXT4(D3DX_BLT *blt) : CD3DXCodec_DXT(blt)
{
}

// CD3DXCodec_DXT5::CD3DXCodec_DXT5: the constructor.
CD3DXCodec_DXT5::CD3DXCodec_DXT5(D3DX_BLT *blt) : CD3DXCodec_DXT(blt)
{
}

// CD3DXCodec_DXT::Encode: collects rows of colours and codes a row of blocks when all of it is there.
void CD3DXCodec_DXT::Encode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    row += m_box.Top;
    slice += m_box.Front;
    if (!m_rows) {
        m_rows = new D3DXBlockRow[m_blocksHigh * m_blocksDeep];
        if (!m_rows)
            return;
        memset(m_rows, 0, m_blocksHigh * m_blocksDeep * sizeof(D3DXBlockRow));
    }

    D3DXBlockRow *open = &m_rows[(slice - m_blockBox.Front) * m_blocksHigh
        + ((row - m_blockBox.Top) >> 2)];

    if (!open->colors) {
        open->colors = new D3DXCOLOR[m_blocksWide * 16];
        if (!open->colors)
            return;
        open->written = 0;
        m_openRows++;
    }
    if (!open->written) {
        UINT top = row & ~3;
        UINT bottom = top + 4;

        if ((top < m_box.Top && m_box.Top > m_size.Top)
            || (bottom > m_box.Bottom && m_box.Bottom < m_size.Bottom)) {
            const BYTE *block = m_data + (row >> 2) * m_rowPitch + (m_blockBox.Left >> 2) * m_blockBytes
                + slice * m_slicePitch;
            D3DXCOLOR *decoded = open->colors;

            for (UINT x = m_blockBox.Left; x < m_blockBox.Right; x += 4) {
                m_decodeBlock(decoded, block);
                block += m_blockBytes;
                decoded += 16;
            }
        } else {
            if (m_blockBox.Left < m_box.Left && m_box.Left > m_size.Left)
                m_decodeBlock(open->colors, m_data + (m_blockBox.Left >> 2) * m_blockBytes
                    + (row >> 2) * m_rowPitch + slice * m_slicePitch);
            if (m_blockBox.Right > m_box.Right && m_box.Right < m_size.Right)
                m_decodeBlock(open->colors, m_data + ((m_blockBox.Right - 4) >> 2) * m_blockBytes
                    + (row >> 2) * m_rowPitch + slice * m_slicePitch);
        }
        for (UINT i = 0; i < 4; i++) {
            if (top + i < m_box.Top || top + i >= m_box.Bottom)
                open->written |= 1 << i;
        }
    }
    if (m_sourceChannels)
        colors = ConvertChannels(colors);
    if (m_gammaEncoded)
        colors = EncodeGamma(colors);

    UINT x = m_box.Left - m_blockBox.Left;
    UINT y = (row - m_blockBox.Top) & 3;
    UINT end = x + m_width;

    for (; x < end; x++)
        open->colors[((((x & ~3) | y) << 2) | (x & 3))] = *colors++;
    open->written |= 1 << (row & 3);
    if (open->written != 0xf)
        return;

    BYTE *block = m_data + (row >> 2) * m_rowPitch + (m_blockBox.Left >> 2) * m_blockBytes
        + slice * m_slicePitch;
    D3DXCOLOR *source = open->colors;

    for (UINT left = m_blockBox.Left; left < m_blockBox.Right; left += 4) {
        UINT repeat[4] = { 0, 0, 0, 1 };
        UINT width = m_size.Right - left;
        UINT height = m_size.Bottom - (row & ~3);
        UINT i;
        UINT j;

        if (width < 4) {
            for (j = 0; j < height && j < 4; j++) {
                for (i = width; i < 4; i++)
                    source[(j << 2) | i] = source[(j << 2) | repeat[i]];
            }
        }
        if (height < 4) {
            for (j = height; j < 4; j++) {
                for (i = 0; i < 4; i++)
                    source[(j << 2) | i] = source[(repeat[j] << 2) | i];
            }
        }
        m_encodeBlock(block, source);
        block += m_blockBytes;
        source += 16;
    }

    if (open + 1 < m_rows + m_blocksHigh * m_blocksDeep && !open[1].written && !open[1].colors) {
        open[1].colors = open->colors;
        open->colors = 0;
    } else {
        delete[] open->colors;
        m_openRows--;
    }
    open->colors = 0;
}

// CD3DXCodec_DXT::Decode: decodes a row of blocks when it is a new one, and copies one row of it.
void CD3DXCodec_DXT::Decode(UINT row, UINT slice, D3DXCOLOR *colors)
{
    row += m_box.Top;
    slice += m_box.Front;
    if (!m_decoded) {
        if (0 == (m_decoded = new D3DXCOLOR[m_blocksWide * 16]))
            return;
    }
    if ((row & ~3) != m_decodedRow || slice != m_decodedSlice) {
        m_decodedRow = row & ~3;
        m_decodedSlice = slice;

        const BYTE *block = m_data + (m_decodedRow >> 2) * m_rowPitch
            + (m_blockBox.Left >> 2) * m_blockBytes + m_decodedSlice * m_slicePitch;
        D3DXCOLOR *decoded = m_decoded;

        for (UINT left = m_blockBox.Left; left < m_blockBox.Right; left += 4) {
            m_decodeBlock(decoded, block);
            block += m_blockBytes;
            decoded += 16;
        }
    }

    UINT x = m_box.Left - m_blockBox.Left;
    UINT y = (row - m_blockBox.Top) & 3;
    UINT end = x + m_width;

    for (; x < end; x++)
        *colors++ = m_decoded[(((x & ~3) | y) << 2) | (x & 3)];
    if (m_colorKeyed) {
        D3DXCOLOR *last = colors;

        colors -= m_width;
        BeginRounding();
        for (; colors < last; colors++) {
            D3DXCOLOR color;

            color.r = (FLOAT)RoundToInt(colors->r * 31.0f + 0.5f) * (1.0f / 31.0f);
            color.g = (FLOAT)RoundToInt(colors->g * 63.0f + 0.5f) * (1.0f / 63.0f);
            color.b = (FLOAT)RoundToInt(colors->b * 31.0f + 0.5f) * (1.0f / 31.0f);
            color.a = (FLOAT)RoundToInt(colors->a * m_alphaScale + 0.5f) * m_alphaStep;
            if (color == m_colorKey)
                *colors = D3DXCOLOR(0.0f, 0.0f, 0.0f, 0.0f);
        }
        EndRounding();
    }
    if (m_gammaEncoded)
        DecodeGamma(colors - m_width);
}

// CD3DXCodec_YUV::~CD3DXCodec_YUV: writes the kept row back.
CD3DXCodec_YUV::~CD3DXCodec_YUV()
{
    Commit();
    if (m_kept)
        delete[] m_kept;
}

// CD3DXCodec_UYVY::CD3DXCodec_UYVY: the constructor.
CD3DXCodec_UYVY::CD3DXCodec_UYVY(D3DX_BLT *blt) : CD3DXCodec_YUV(blt)
{
}

// CD3DXCodec_GRGB::CD3DXCodec_GRGB: the constructor.
CD3DXCodec_GRGB::CD3DXCodec_GRGB(D3DX_BLT *blt) : CD3DXCodec_YUV(blt)
{
}

// CD3DXCodec_YUY2::CD3DXCodec_YUY2: the constructor.
CD3DXCodec_YUY2::CD3DXCodec_YUY2(D3DX_BLT *blt) : CD3DXCodec_YUV(blt)
{
}

// CD3DXCodec_RGBG::CD3DXCodec_RGBG: the constructor.
CD3DXCodec_RGBG::CD3DXCodec_RGBG(D3DX_BLT *blt) : CD3DXCodec_YUV(blt)
{
}

// CD3DXCodec_DXT1::CD3DXCodec_DXT1: the constructor.
CD3DXCodec_DXT1::CD3DXCodec_DXT1(D3DX_BLT *blt) : CD3DXCodec_DXT(blt)
{
}

// CD3DXCodec_DXT2::CD3DXCodec_DXT2: the constructor.
CD3DXCodec_DXT2::CD3DXCodec_DXT2(D3DX_BLT *blt) : CD3DXCodec_DXT(blt)
{
}
