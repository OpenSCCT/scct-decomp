// blt.cpp -- D3DX 9: the copy between two surfaces of any formats, with every filter
//
// The name CD3DXBlt is that of the library's own object. The other names are invented.
#include "blt.h"
#include "d3dx_error.h"
#include "pixel_formats.h"
#include "rounding.h"
#include "surface_api.h"

#include <math.h>
#include <string.h>

CD3DXCodec *__stdcall CreateCodec(D3DX_BLT *blt);

// The part of the filter that names the way to copy.
#define FILTER_KIND(filter) ((BYTE)(filter))

// PixelWeight: the share that a pixel has in one pixel of the result.
struct PixelWeight {
    UINT index;
    FLOAT weight;
};

// TriangleEntry: where one pixel goes. The entries follow each other, each as long as it says.
struct TriangleEntry {
    UINT bytes;
    PixelWeight weights[1];
};

// CD3DXBlt::CD3DXBlt: starts without codecs.
CD3DXBlt::CD3DXBlt()
{
    m_dest = 0;
    m_source = 0;
}

// CD3DXBlt::~CD3DXBlt: deletes both codecs.
CD3DXBlt::~CD3DXBlt()
{
    delete m_dest;
    delete m_source;
}

// Floor: the next whole number below.
inline FLOAT Floor(FLOAT value)
{
    return (FLOAT)floor(value);
}

// BuildTriangleFilter: finds the pixels of the result that each pixel touches, and its share in each.
BYTE *BuildTriangleFilter(UINT source, UINT dest, BOOL wrap)
{
    if (!source || !dest) {
        return 0;
    }

    FLOAT destSize = (FLOAT)dest;
    FLOAT sourceSize = (FLOAT)source;
    FLOAT scale = destSize / sourceSize;
    FLOAT halfStep = 0.5f / scale;
    UINT extra = wrap != 0;

    UINT bytes = 16;
    for (UINT i = 0; i < source; i++) {
        FLOAT from = ((FLOAT)i - 0.5f) * scale;
        FLOAT to = from + scale;
        bytes += (UINT)(to - from + (FLOAT)extra + 1.0f) * 16 + 12;
    }

    BYTE *filter = new BYTE[bytes];
    if (!filter) {
        return 0;
    }

    int last = 0;
    FLOAT sum = 0.0f;
    UINT offset = 4;
    for (UINT x = 0; x < source; x++) {
        TriangleEntry *entry = (TriangleEntry *)(filter + offset);
        UINT start = offset;
        offset += 4;

        for (UINT side = 0; side < 2; side++) {
            FLOAT center = (FLOAT)x + (FLOAT)side - 0.5f;
            FLOAT from = center * scale;
            FLOAT to = from + scale;
            if (!wrap) {
                if (from < 0.0f) {
                    from = 0.0f;
                }
                if (to > destSize) {
                    to = destSize;
                }
            }

            for (int pixel = (int)Floor(from); (FLOAT)pixel < to; pixel++) {
                FLOAT left = (FLOAT)pixel;
                FLOAT right = left + 1.0f;

                int index;
                if (pixel < 0) {
                    index = pixel + dest;
                } else if (pixel >= (int)dest) {
                    index = pixel - dest;
                } else {
                    index = pixel;
                }

                if (index != last) {
                    if (sum > 0.00001f) {
                        PixelWeight *weight = (PixelWeight *)(filter + offset);
                        offset += sizeof(PixelWeight);
                        weight->index = last;
                        weight->weight = sum;
                    }
                    sum = 0.0f;
                    last = index;
                }

                if (left < from) {
                    left = from;
                }
                if (right > to) {
                    right = to;
                }

                FLOAT share;
                if (!wrap && center < 0.0f) {
                    share = 1.0f;
                } else if (!wrap && center + 1.0f >= sourceSize) {
                    share = 0.0f;
                } else {
                    share = (left + right) * halfStep - center;
                }
                if (side) {
                    share = 1.0f - share;
                }
                sum += (right - left) * share;
            }
        }

        if (sum > 0.00001f) {
            PixelWeight *weight = (PixelWeight *)(filter + offset);
            offset += sizeof(PixelWeight);
            weight->index = last;
            weight->weight = sum;
        }
        sum = 0.0f;
        entry->bytes = offset - start;
    }

    *(UINT *)filter = offset;
    return filter;
}

// CD3DXBlt::CopyBlocks: copies whole blocks of a compressed format.
HRESULT CD3DXBlt::CopyBlocks()
{
    if (
        (m_source->m_box.Left | m_source->m_box.Top | m_source->m_box.Right
         | m_source->m_box.Bottom) & 3) {
        return E_FAIL;
    }
    if ((m_dest->m_box.Left | m_dest->m_box.Top | m_dest->m_box.Right | m_dest->m_box.Bottom) & 3) {
        return E_FAIL;
    }

    UINT blockBytes;
    switch (m_dest->m_format) {
    case D3DFMT_DXT1:
        blockBytes = 8;
        break;
    case D3DFMT_DXT2:
    case D3DFMT_DXT3:
    case D3DFMT_DXT4:
    case D3DFMT_DXT5:
        blockBytes = 16;
        break;
    default:
        return E_FAIL;
    }

    UINT rowBytes = (m_dest->m_width >> 2) * blockBytes;
    BYTE *destSlice = m_dest->m_data + (m_dest->m_box.Top >> 2) * m_dest->m_rowPitch
                    + m_dest->m_box.Front * m_dest->m_slicePitch + (
                        m_dest->m_box.Left >> 2) * blockBytes;
    BYTE *sourceSlice = m_source->m_data + (m_source->m_box.Top >> 2) * m_source->m_rowPitch
                      + m_source->m_box.Front * m_source->m_slicePitch
                      + (m_source->m_box.Left >> 2) * blockBytes;
    for (UINT z = 0; z < m_dest->m_depth; z++) {
        BYTE *dest = destSlice;
        BYTE *source = sourceSlice;
        for (UINT y = 0; y < m_dest->m_height; y += 4) {
            memcpy(dest, source, rowBytes);
            dest += m_dest->m_rowPitch;
            source += m_source->m_rowPitch;
        }
        destSlice += m_dest->m_slicePitch;
        sourceSlice += m_source->m_slicePitch;
    }
    return S_OK;
}

// CD3DXBlt::CopySame: copies the bytes where both sides have the same format and size.
HRESULT CD3DXBlt::CopySame()
{
    if (m_dest->m_format != m_source->m_format) {
        return E_FAIL;
    }
    if (m_source->m_colorKeyed || m_dest->m_width != m_source->m_width
        || m_dest->m_height != m_source->m_height || m_dest->m_depth != m_source->m_depth
        || m_dest->m_gammaEncoded != m_source->m_gammaEncoded) {
        return E_FAIL;
    }
    if (!m_dest->m_hasPixels) {
        return CopyBlocks();
    }
    if (m_dest->m_paletted && m_dest->m_palette != m_source->m_palette
        && memcmp(m_dest->m_palette, m_source->m_palette, 256 * sizeof(PALETTEENTRY)) != 0) {
        return E_FAIL;
    }

    m_dest->m_gammaEncoded = 0;
    m_source->m_gammaEncoded = 0;
    for (UINT z = 0; z < m_dest->m_depth; z++) {
        BYTE *dest = m_dest->m_data + z * m_dest->m_slicePitch;
        BYTE *source = m_source->m_data + z * m_source->m_slicePitch;
        for (UINT y = 0; y < m_dest->m_height; y++) {
            memcpy(dest, source, m_dest->m_rowBytes);
            dest += m_dest->m_rowPitch;
            source += m_source->m_rowPitch;
        }
    }
    return S_OK;
}

// CD3DXBlt::CopySameSize: converts the format of pictures of the same size.
HRESULT CD3DXBlt::CopySameSize()
{
    if (m_dest->m_width != m_source->m_width || m_dest->m_height != m_source->m_height
        || m_dest->m_depth != m_source->m_depth) {
        return E_FAIL;
    }

    D3DXCOLOR *colors = new D3DXCOLOR[m_dest->m_width];
    if (!colors) {
        return E_FAIL;
    }

    if (m_dest->m_gammaEncoded && m_source->m_gammaEncoded) {
        m_dest->m_gammaEncoded = 0;
        m_source->m_gammaEncoded = 0;
    }

    for (UINT z = 0; z < m_dest->m_depth; z++) {
        for (UINT y = 0; y < m_dest->m_height; y++) {
            m_source->Decode(y, z, colors);
            m_dest->Encode(y, z, colors);
        }
    }

    delete[] colors;
    return S_OK;
}

// CD3DXBlt::CopyNoFilter: copies what fits and leaves the rest black.
HRESULT CD3DXBlt::CopyNoFilter()
{
    if (FILTER_KIND(m_filter) != D3DX_FILTER_NONE) {
        return E_FAIL;
    }

    UINT width = m_dest->m_width > m_source->m_width ? m_dest->m_width : m_source->m_width;
    UINT height = m_dest->m_height < m_source->m_height ? m_dest->m_height : m_source->m_height;
    UINT depth = m_dest->m_depth < m_source->m_depth ? m_dest->m_depth : m_source->m_depth;

    D3DXCOLOR *colors = new D3DXCOLOR[width];
    if (!colors) {
        return E_FAIL;
    }
    D3DXCOLOR *black = new D3DXCOLOR[m_dest->m_width];
    if (!black) {
        delete[] colors;
        return E_FAIL;
    }
    memset(colors, 0, width * sizeof(D3DXCOLOR));
    memset(black, 0, m_dest->m_width * sizeof(D3DXCOLOR));

    if (m_dest->m_gammaEncoded && m_source->m_gammaEncoded) {
        m_dest->m_gammaEncoded = 0;
        m_source->m_gammaEncoded = 0;
    }

    UINT y;
    UINT z;
    for (z = 0; z < depth; z++) {
        for (y = 0; y < height; y++) {
            m_source->Decode(y, z, colors);
            m_dest->Encode(y, z, colors);
        }
        for (y = height; y < m_dest->m_height; y++) {
            m_dest->Encode(y, z, black);
        }
    }
    for (z = depth; z < m_dest->m_depth; z++) {
        for (y = 0; y < m_dest->m_height; y++) {
            m_dest->Encode(y, z, black);
        }
    }

    delete[] colors;
    delete[] black;
    return S_OK;
}

// CD3DXBlt::CopyPoint: takes the nearest pixel.
HRESULT CD3DXBlt::CopyPoint()
{
    if (FILTER_KIND(m_filter) != D3DX_FILTER_POINT) {
        return E_FAIL;
    }

    D3DXCOLOR *source = new D3DXCOLOR[m_source->m_width];
    if (!source) {
        return E_OUTOFMEMORY;
    }
    D3DXCOLOR *dest = new D3DXCOLOR[m_dest->m_width];
    if (!dest) {
        delete[] source;
        return E_OUTOFMEMORY;
    }

    if (m_dest->m_gammaEncoded && m_source->m_gammaEncoded) {
        m_dest->m_gammaEncoded = 0;
        m_source->m_gammaEncoded = 0;
    }

    UINT stepX = (m_source->m_width << 16) / m_dest->m_width;
    UINT stepY = (m_source->m_height << 16) / m_dest->m_height;
    UINT stepZ = (m_source->m_depth << 16) / m_dest->m_depth;

    UINT sourceZ = 0;
    for (UINT z = 0; z < m_dest->m_depth; z++) {
        UINT sourceY = 0;
        UINT lastY = (UINT)-1;
        for (UINT y = 0; y < m_dest->m_height; y++) {
            UINT sourceX = 0;
            UINT x = 0;
            if ((lastY ^ sourceY) & 0xffff0000) {
                m_source->Decode(sourceY >> 16, sourceZ >> 16, source);
                lastY = sourceY;
            }

            for (; x < m_dest->m_width; x++) {
                dest[x] = source[sourceX >> 16];
                sourceX += stepX;
            }
            m_dest->Encode(y, z, dest);
            sourceY += stepY;
        }
        sourceZ += stepZ;
    }

    delete[] source;
    delete[] dest;
    return S_OK;
}

// CD3DXBlt::CopyBox2D: averages two by two pixels into one.
HRESULT CD3DXBlt::CopyBox2D()
{
    if (FILTER_KIND(m_filter) != D3DX_FILTER_BOX) {
        return E_FAIL;
    }
    if ((m_dest->m_width != m_source->m_width >> 1
         && (m_dest->m_width != 1 || m_source->m_width != m_dest->m_width))
        || (m_dest->m_height != m_source->m_height >> 1
            && (m_dest->m_height != 1 || m_source->m_height != m_dest->m_height))
        || m_dest->m_depth != 1 || m_source->m_depth != 1) {
        return E_FAIL;
    }

    if (m_source->m_width > 1 && (m_source->m_width & 1)) {
        m_source->m_width &= ~1;
        m_source->m_rowBytes -= m_source->m_pixelBytes;
    }
    if (m_source->m_height > 1) {
        m_source->m_height &= ~1;
    }

    HRESULT hr;
    if (!(m_filter & D3DX_FILTER_DITHER) && m_source->m_format == m_dest->m_format
        && m_source->m_width >= 2 && m_source->m_height >= 2 && !m_dest->m_gammaEncoded
        && !m_source->m_gammaEncoded) {
        switch (m_source->m_format) {
        case D3DFMT_R8G8B8:
            hr = E_FAIL;
            break;
        case D3DFMT_A8R8G8B8:
        case D3DFMT_A8B8G8R8:
            hr = HalveA8R8G8B8();
            break;
        case D3DFMT_X8R8G8B8:
        case D3DFMT_X8B8G8R8:
            hr = HalveX8R8G8B8();
            break;
        case D3DFMT_R5G6B5:
            hr = HalveR5G6B5();
            break;
        case D3DFMT_X1R5G5B5:
            hr = HalveX1R5G5B5();
            break;
        case D3DFMT_A1R5G5B5:
            hr = HalveA1R5G5B5();
            break;
        case D3DFMT_A4R4G4B4:
            hr = HalveA4R4G4B4();
            break;
        case D3DFMT_R3G3B2:
            hr = HalveR3G3B2();
            break;
        case D3DFMT_A8R3G3B2:
            hr = HalveA8R3G3B2();
            break;
        case D3DFMT_X4R4G4B4:
            hr = HalveX4R4G4B4();
            break;
        case D3DFMT_A8P8:
            hr = E_FAIL;
            break;
        case D3DFMT_P8:
            hr = E_FAIL;
            break;
        case D3DFMT_A8:
        case D3DFMT_L8:
            hr = HalveL8();
            break;
        case D3DFMT_A8L8:
            hr = HalveA8L8();
            break;
        case D3DFMT_A4L4:
            hr = HalveA4L4();
            break;
        default:
            hr = E_FAIL;
            break;
        }
        if (SUCCEEDED(hr)) {
            return S_OK;
        }
    }

    D3DXCOLOR *dest = new D3DXCOLOR[m_dest->m_width];
    if (!dest) {
        return E_OUTOFMEMORY;
    }

    D3DXCOLOR *top;
    D3DXCOLOR *bottom;
    if (m_source->m_height == 1) {
        top = new D3DXCOLOR[m_source->m_width];
        bottom = top;
    } else {
        top = new D3DXCOLOR[m_source->m_width * 2];
        bottom = top + m_source->m_width;
    }

    if (!top) {
        hr = E_OUTOFMEMORY;
    } else {
        D3DXCOLOR *topRight;
        D3DXCOLOR *bottomRight;
        if (m_source->m_width == 1) {
            topRight = top;
            bottomRight = bottom;
        } else {
            topRight = top + 1;
            bottomRight = bottom + 1;
        }

        for (UINT y = 0; y < m_dest->m_height; y++) {
            UINT row = y << 1;
            m_source->Decode(row, 0, top);
            if (bottom != top) {
                m_source->Decode(row + 1, 0, bottom);
            }
            for (UINT x = 0; x < m_dest->m_width; x++) {
                UINT pair = x << 1;
                dest[x] = (top[pair] + topRight[pair] + bottom[pair] + bottomRight[pair]) * 0.25f;
            }
            m_dest->Encode(y, 0, dest);
        }
        delete[] top;
        hr = S_OK;
    }

    delete[] dest;
    return hr;
}

// CD3DXBlt::CopyBox3D: averages two by two by two pixels into one.
HRESULT CD3DXBlt::CopyBox3D()
{
    if (FILTER_KIND(m_filter) != D3DX_FILTER_BOX) {
        return E_FAIL;
    }
    if (m_dest->m_width != m_source->m_width >> 1
        && (m_dest->m_width != 1 || m_source->m_width != m_dest->m_width)) {
        return E_FAIL;
    }
    if (m_dest->m_height != m_source->m_height >> 1
        && (m_dest->m_height != 1 || m_source->m_height != m_dest->m_height)) {
        return E_FAIL;
    }
    if (m_dest->m_depth != m_source->m_depth >> 1) {
        return E_FAIL;
    }

    if (m_source->m_width > 1 && (m_source->m_width & 1)) {
        m_source->m_width &= ~1;
        m_source->m_rowBytes -= m_source->m_pixelBytes;
    }
    if (m_source->m_height > 1) {
        m_source->m_height &= ~1;
    }
    if (m_source->m_depth > 1) {
        m_source->m_depth &= ~1;
    }

    D3DXCOLOR *dest = new D3DXCOLOR[m_dest->m_width];
    if (!dest) {
        return E_OUTOFMEMORY;
    }

    HRESULT hr;
    D3DXCOLOR *topFront;
    D3DXCOLOR *topBack;
    D3DXCOLOR *bottomFront;
    D3DXCOLOR *bottomBack;
    if (m_source->m_height == 1) {
        topFront = new D3DXCOLOR[m_source->m_width * 2];
        topBack = topFront + m_source->m_width;
        bottomFront = topFront;
        bottomBack = topBack;
    } else {
        topFront = new D3DXCOLOR[m_source->m_width * 4];
        topBack = topFront + m_source->m_width;
        bottomFront = topFront + m_source->m_width * 2;
        bottomBack = topFront + m_source->m_width * 3;
    }

    if (!topFront) {
        hr = E_OUTOFMEMORY;
    } else {
        D3DXCOLOR *topFrontRight;
        D3DXCOLOR *topBackRight;
        D3DXCOLOR *bottomFrontRight;
        D3DXCOLOR *bottomBackRight;
        if (m_source->m_width == 1) {
            topFrontRight = topFront;
            topBackRight = topBack;
            bottomFrontRight = bottomFront;
            bottomBackRight = bottomBack;
        } else {
            topFrontRight = topFront + 1;
            topBackRight = topBack + 1;
            bottomFrontRight = bottomFront + 1;
            bottomBackRight = bottomBack + 1;
        }

        for (UINT z = 0; z < m_dest->m_depth; z++) {
            for (UINT y = 0; y < m_dest->m_height; y++) {
                UINT row = y << 1;
                m_source->Decode(row, z * 2, topFront);
                if (topBack != topFront) {
                    m_source->Decode(row, z * 2 + 1, topBack);
                }
                if (bottomFront != topFront) {
                    m_source->Decode(row + 1, z * 2, bottomFront);
                }
                if (bottomBack != topBack && bottomBack != bottomFront) {
                    m_source->Decode(row + 1, z * 2 + 1, bottomBack);
                }
                for (UINT x = 0; x < m_dest->m_width; x++) {
                    UINT pair = x << 1;
                    dest[x] = (topFront[pair] + topFrontRight[pair] + topBack[pair]
                               + topBackRight[pair] + bottomFront[pair] + bottomFrontRight[pair]
                               + bottomBack[pair] + bottomBackRight[pair])
                            * 0.125f;
                }
                m_dest->Encode(y, z, dest);
            }
        }
        delete[] topFront;
        hr = S_OK;
    }

    delete[] dest;
    return hr;
}

// BuildLinearFilter: finds the two pixels that each pixel of the result lies between.
static PixelWeight *BuildLinearFilter(UINT source, UINT dest, BOOL wrap)
{
    PixelWeight *weights = new PixelWeight[dest * 2];
    if (!weights) {
        return 0;
    }

    PixelWeight *filter = weights;
    FLOAT scale = (FLOAT)source / (FLOAT)dest;
    BeginRounding();
    for (UINT i = 0; i < dest; i++) {
        FLOAT at = ((FLOAT)i + 0.5f) * scale + 0.5f;
        int second = RoundToInt(at);
        FLOAT share = (FLOAT)second + 1.0f - at;
        int first = second - 1;
        if (first < 0) {
            first = wrap ? source - 1 : 0;
        }
        if ((UINT)second >= source) {
            second = wrap ? 0 : source - 1;
        }

        PixelWeight *left = weights;
        PixelWeight *right = left + 1;
        left->index = first;
        left->weight = share;
        right->index = second;
        right->weight = 1.0f - share;
        weights = right + 1;
    }
    EndRounding();
    return filter;
}

// CD3DXBlt::CopyLinear2D: mixes the four nearest pixels.
HRESULT CD3DXBlt::CopyLinear2D()
{
    HRESULT hr;
    D3DXCOLOR *dest = 0;
    D3DXCOLOR *source = 0;

    if ((m_filter & 0xff) != D3DX_FILTER_LINEAR) {
        return E_FAIL;
    }
    if (m_dest->m_depth != 1 || m_source->m_depth != 1) {
        return E_FAIL;
    }

    BOOL wrapX = !(m_filter & D3DX_FILTER_MIRROR_U);
    BOOL wrapY = !(m_filter & D3DX_FILTER_MIRROR_V);
    PixelWeight *filterX = BuildLinearFilter(m_source->m_width, m_dest->m_width, wrapX);
    PixelWeight *filterY = BuildLinearFilter(m_source->m_height, m_dest->m_height, wrapY);
    if (!filterX || !filterY) {
        hr = E_OUTOFMEMORY;
        goto done;
    }

    dest = new D3DXCOLOR[m_dest->m_width];
    if (!dest) {
        hr = E_OUTOFMEMORY;
        goto done;
    }
    source = new D3DXCOLOR[m_source->m_width * 2];
    if (!source) {
        hr = E_OUTOFMEMORY;
        goto done;
    }

    {
        D3DXCOLOR *top = source;
        D3DXCOLOR *bottom = source + m_source->m_width;
        UINT y = 0;
        UINT topRow = (UINT)-1;
        UINT bottomRow = (UINT)-1;
        PixelWeight *row = filterY;
        for (; y < m_dest->m_height; y++) {
            UINT x = 0;
            if (row[0].index != topRow) {
                if (row[0].index != bottomRow) {
                    topRow = row[0].index;
                    m_source->Decode(topRow, 0, top);
                } else {
                    topRow = bottomRow;
                    bottomRow = (UINT)-1;
                    D3DXCOLOR *swap = top;
                    top = bottom;
                    bottom = swap;
                }
            }
            if (row[1].index != bottomRow) {
                bottomRow = row[1].index;
                m_source->Decode(bottomRow, 0, bottom);
            }

            PixelWeight *column = filterX;
            for (; x < m_dest->m_width; x++) {
                dest[x] = (top[column[0].index] * column[0].weight
                           + top[column[1].index] * column[1].weight) * row[0].weight
                        + (bottom[column[0].index] * column[0].weight
                           + bottom[column[1].index] * column[1].weight) * row[1].weight;
                column += 2;
            }
            m_dest->Encode(y, 0, dest);
            row += 2;
        }
        hr = S_OK;
    }

done:
    delete[] filterX;
    delete[] filterY;
    delete[] dest;
    delete[] source;
    return hr;
}

// CD3DXBlt::CopyLinear3D: mixes the eight nearest pixels.
HRESULT CD3DXBlt::CopyLinear3D()
{
    HRESULT hr;
    D3DXCOLOR *dest = 0;
    D3DXCOLOR *source = 0;

    if ((m_filter & 0xff) != D3DX_FILTER_LINEAR) {
        return E_FAIL;
    }

    BOOL wrapX = !(m_filter & D3DX_FILTER_MIRROR_U);
    BOOL wrapY = !(m_filter & D3DX_FILTER_MIRROR_V);
    BOOL wrapZ = !(m_filter & D3DX_FILTER_MIRROR_W);
    PixelWeight *filterX = BuildLinearFilter(m_source->m_width, m_dest->m_width, wrapX);
    PixelWeight *filterY = BuildLinearFilter(m_source->m_height, m_dest->m_height, wrapY);
    PixelWeight *filterZ = BuildLinearFilter(m_source->m_depth, m_dest->m_depth, wrapZ);
    if (!filterX || !filterY || !filterZ) {
        hr = E_OUTOFMEMORY;
        goto done;
    }

    dest = new D3DXCOLOR[m_dest->m_width];
    if (!dest) {
        hr = E_OUTOFMEMORY;
        goto done;
    }
    source = new D3DXCOLOR[m_source->m_width * 4];
    if (!source) {
        hr = E_OUTOFMEMORY;
        goto done;
    }

    {
        D3DXCOLOR *topFront = source;
        D3DXCOLOR *bottomFront = source + m_source->m_width;
        D3DXCOLOR *topBack = source + m_source->m_width * 2;
        D3DXCOLOR *bottomBack = source + m_source->m_width * 3;
        PixelWeight *slice = filterZ;
        for (UINT z = 0; z < m_dest->m_depth; z++) {
            UINT y = 0;
        UINT topRow = (UINT)-1;
            UINT bottomRow = (UINT)-1;
            PixelWeight *row = filterY;
            for (; y < m_dest->m_height; y++) {
                UINT x = 0;
                if (row[0].index != topRow) {
                    if (row[0].index != bottomRow) {
                        topRow = row[0].index;
                        m_source->Decode(topRow, slice[0].index, topFront);
                        m_source->Decode(topRow, slice[1].index, topBack);
                    } else {
                        topRow = bottomRow;
                        bottomRow = (UINT)-1;
                        D3DXCOLOR *swap = topFront;
                        topFront = bottomFront;
                        bottomFront = swap;
                        swap = topBack;
                        topBack = bottomBack;
                        bottomBack = swap;
                    }
                }
                if (row[1].index != bottomRow) {
                    bottomRow = row[1].index;
                    m_source->Decode(bottomRow, slice[0].index, bottomFront);
                    m_source->Decode(bottomRow, slice[1].index, bottomBack);
                }

                PixelWeight *column = filterX;
                for (; x < m_dest->m_width; x++) {
                    dest[x] = ((topFront[column[0].index] * column[0].weight
                                + topFront[column[1].index] * column[1].weight)
                                   * row[0].weight
                               + (bottomFront[column[0].index] * column[0].weight
                                  + bottomFront[column[1].index] * column[1].weight)
                                     * row[1].weight)
                                  * slice[0].weight
                            + ((topBack[column[0].index] * column[0].weight
                                + topBack[column[1].index] * column[1].weight)
                                   * row[0].weight
                               + (bottomBack[column[0].index] * column[0].weight
                                  + bottomBack[column[1].index] * column[1].weight)
                                     * row[1].weight)
                                  * slice[1].weight;
                    column += 2;
                }
                m_dest->Encode(y, z, dest);
                row += 2;
            }
            slice += 2;
        }
        hr = S_OK;
    }

done:
    delete[] filterX;
    delete[] filterY;
    delete[] filterZ;
    delete[] dest;
    delete[] source;
    return hr;
}

// CD3DXBlt::Blt: makes both codecs and takes the first way to copy that applies.
HRESULT CD3DXBlt::Blt(D3DX_BLT *dest, D3DX_BLT *source, DWORD filter)
{
    m_dest = 0;
    m_source = 0;
    m_filter = filter;

    DWORD kind = filter & 0xffff;
    if (kind <= 0 || kind > D3DX_FILTER_BOX || (filter & 0xffc00000)) {
        return D3DERR_INVALIDCALL;
    }

    source->gammaEncoded = filter & D3DX_FILTER_SRGB_IN;
    dest->gammaEncoded = filter & D3DX_FILTER_SRGB_OUT;
    dest->dither = filter & D3DX_FILTER_DITHER;

    HRESULT hr;
    m_dest = CreateCodec(dest);
    if (!m_dest || (m_source = CreateCodec(source)) == 0) {
        hr = E_FAIL;
    } else {
        hr = m_dest->MatchChannels(m_source);
        if (SUCCEEDED(hr)) {
            if (SUCCEEDED(CopySame()) || SUCCEEDED(CopySameSize()) || SUCCEEDED(CopyNoFilter())
                || SUCCEEDED(CopyPoint()) || SUCCEEDED(CopyBox2D()) || SUCCEEDED(CopyBox3D())
                || SUCCEEDED(
                    CopyLinear2D()) || SUCCEEDED(CopyLinear3D()) || SUCCEEDED(CopyTriangle2D())
                || SUCCEEDED(CopyTriangle3D())) {
                hr = S_OK;
            } else {
                hr = E_FAIL;
            }
        }
    }

    if (m_dest) {
        delete m_dest;
        m_dest = 0;
    }
    if (m_source) {
        delete m_source;
        m_source = 0;
    }
    return hr;
}
