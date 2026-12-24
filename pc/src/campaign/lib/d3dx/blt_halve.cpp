// blt_halve.cpp -- D3DX 9: halves pictures without decoding their pixels
//
// All names are invented.
#include "blt.h"
#include "box_filter.h"

// NextRow: the row some bytes further.
template <class T>
static inline T *NextRow(T *row, UINT pitch)
{
    return (T *)((BYTE *)row + pitch);
}

// CD3DXBlt::HalveA8R8G8B8: averages two by two pixels of four full channels.
HRESULT CD3DXBlt::HalveA8R8G8B8()
{
    UINT *dest = (UINT *)m_dest->m_data;
    UINT *source = (UINT *)m_source->m_data;
    return g_pBoxFilter2D_A8R8G8B8(dest, source, m_source->m_width, m_source->m_height,
                                   m_source->m_rowPitch, m_dest->m_rowPitch);
}

// CD3DXBlt::HalveX8R8G8B8: averages two by two pixels of three full channels.
HRESULT CD3DXBlt::HalveX8R8G8B8()
{
    UINT *dest = (UINT *)m_dest->m_data;
    UINT *source = (UINT *)m_source->m_data;
    return g_pBoxFilter2D_X8R8G8B8(dest, source, m_source->m_width, m_source->m_height,
                                   m_source->m_rowPitch, m_dest->m_rowPitch);
}

// CD3DXBlt::HalveR5G6B5: averages two by two pixels.
HRESULT CD3DXBlt::HalveR5G6B5()
{
    WORD *dest = (WORD *)m_dest->m_data;
    WORD *source = (WORD *)m_source->m_data;
    WORD *end = NextRow(source, m_source->m_height * m_source->m_rowPitch);
    for (; source < end; dest = NextRow(dest, m_dest->m_rowPitch),
                         source = NextRow(source, 2 * m_source->m_rowPitch)) {
        WORD *out = dest;
        WORD *top = source;
        WORD *bottom = NextRow(source, m_source->m_rowPitch);
        WORD *rowEnd = source + m_source->m_width;
        for (; top < rowEnd; top += 2, bottom += 2) {
            UINT first = (
                top[0] & 0xf81f) + (top[1] & 0xf81f) + (bottom[0] & 0xf81f) + (bottom[1] & 0xf81f) + 0x1002;
            UINT second = (
                top[0] & 0x7e0) + (top[1] & 0x7e0) + (bottom[0] & 0x7e0) + (bottom[1] & 0x7e0) + 0x40;
            first = (first >> 2) & 0xf81f;
            second = (second >> 2) & 0x7e0;
            *out++ = (WORD)(first | second);
        }
    }
    return S_OK;
}

// CD3DXBlt::HalveX1R5G5B5: averages two by two pixels.
HRESULT CD3DXBlt::HalveX1R5G5B5()
{
    WORD *dest = (WORD *)m_dest->m_data;
    WORD *source = (WORD *)m_source->m_data;
    WORD *end = NextRow(source, m_source->m_height * m_source->m_rowPitch);
    for (; source < end; dest = NextRow(dest, m_dest->m_rowPitch),
                         source = NextRow(source, 2 * m_source->m_rowPitch)) {
        WORD *out = dest;
        WORD *top = source;
        WORD *bottom = NextRow(source, m_source->m_rowPitch);
        WORD *rowEnd = source + m_source->m_width;
        for (; top < rowEnd; top += 2, bottom += 2) {
            UINT first = (
                top[0] & 0x3e0) + (top[1] & 0x3e0) + (bottom[0] & 0x3e0) + (bottom[1] & 0x3e0) + 0x40;
            UINT second = (
                top[0] & 0x7c1f) + (top[1] & 0x7c1f) + (bottom[0] & 0x7c1f) + (bottom[1] & 0x7c1f) + 0x802;
            first = (first >> 2) & 0x3e0;
            second = (second >> 2) & 0x7c1f;
            *out++ = (WORD)(first | second);
        }
    }
    return S_OK;
}

// CD3DXBlt::HalveA1R5G5B5: averages two by two pixels.
HRESULT CD3DXBlt::HalveA1R5G5B5()
{
    WORD *dest = (WORD *)m_dest->m_data;
    WORD *source = (WORD *)m_source->m_data;
    WORD *end = NextRow(source, m_source->m_height * m_source->m_rowPitch);
    for (; source < end; dest = NextRow(dest, m_dest->m_rowPitch),
                         source = NextRow(source, 2 * m_source->m_rowPitch)) {
        WORD *out = dest;
        WORD *top = source;
        WORD *bottom = NextRow(source, m_source->m_rowPitch);
        WORD *rowEnd = source + m_source->m_width;
        for (; top < rowEnd; top += 2, bottom += 2) {
            UINT first = (
                top[0] & 0x7c1f) + (top[1] & 0x7c1f) + (bottom[0] & 0x7c1f) + (bottom[1] & 0x7c1f) + 0x802;
            UINT second = (
                top[0] & 0x83e0) + (top[1] & 0x83e0) + (bottom[0] & 0x83e0) + (bottom[1] & 0x83e0) + 0x10040;
            first = (first >> 2) & 0x7c1f;
            second = (second >> 2) & 0x83e0;
            *out++ = (WORD)(first | second);
        }
    }
    return S_OK;
}

// CD3DXBlt::HalveA4R4G4B4: averages two by two pixels.
HRESULT CD3DXBlt::HalveA4R4G4B4()
{
    WORD *dest = (WORD *)m_dest->m_data;
    WORD *source = (WORD *)m_source->m_data;
    WORD *end = NextRow(source, m_source->m_height * m_source->m_rowPitch);
    for (; source < end; dest = NextRow(dest, m_dest->m_rowPitch),
                         source = NextRow(source, 2 * m_source->m_rowPitch)) {
        WORD *out = dest;
        WORD *top = source;
        WORD *bottom = NextRow(source, m_source->m_rowPitch);
        WORD *rowEnd = source + m_source->m_width;
        for (; top < rowEnd; top += 2, bottom += 2) {
            UINT first = (
                top[0] & 0xf0f) + (top[1] & 0xf0f) + (bottom[0] & 0xf0f) + (bottom[1] & 0xf0f) + 0x202;
            UINT second = (
                top[0] & 0xf0f0) + (top[1] & 0xf0f0) + (bottom[0] & 0xf0f0) + (bottom[1] & 0xf0f0) + 0x2020;
            first = (first >> 2) & 0xf0f;
            second = (second >> 2) & 0xf0f0;
            *out++ = (WORD)(first | second);
        }
    }
    return S_OK;
}

// CD3DXBlt::HalveL8: averages two by two pixels.
HRESULT CD3DXBlt::HalveL8()
{
    BYTE *dest = (BYTE *)m_dest->m_data;
    BYTE *source = (BYTE *)m_source->m_data;
    BYTE *end = NextRow(source, m_source->m_height * m_source->m_rowPitch);
    for (; source < end; dest = NextRow(dest, m_dest->m_rowPitch),
                         source = NextRow(source, 2 * m_source->m_rowPitch)) {
        BYTE *out = dest;
        BYTE *top = source;
        BYTE *bottom = NextRow(source, m_source->m_rowPitch);
        BYTE *rowEnd = source + m_source->m_width;
        for (; top < rowEnd; top += 2, bottom += 2) {
            UINT sum = top[0] + top[1] + bottom[0] + bottom[1] + 2;
            *out++ = (BYTE)(sum >> 2);
        }
    }
    return S_OK;
}

// CD3DXBlt::HalveA8R3G3B2: averages two by two pixels.
HRESULT CD3DXBlt::HalveA8R3G3B2()
{
    WORD *dest = (WORD *)m_dest->m_data;
    WORD *source = (WORD *)m_source->m_data;
    WORD *end = NextRow(source, m_source->m_height * m_source->m_rowPitch);
    for (; source < end; dest = NextRow(dest, m_dest->m_rowPitch),
                         source = NextRow(source, 2 * m_source->m_rowPitch)) {
        WORD *out = dest;
        WORD *top = source;
        WORD *bottom = NextRow(source, m_source->m_rowPitch);
        WORD *rowEnd = source + m_source->m_width;
        for (; top < rowEnd; top += 2, bottom += 2) {
            UINT first = (
                top[0] & 0xe3) + (top[1] & 0xe3) + (bottom[0] & 0xe3) + (bottom[1] & 0xe3) + 0x42;
            UINT second = (
                top[0] & 0xff1c) + (top[1] & 0xff1c) + (bottom[0] & 0xff1c) + (bottom[1] & 0xff1c) + 0x208;
            first = (first >> 2) & 0xe3;
            second = (second >> 2) & 0xff1c;
            *out++ = (WORD)(first | second);
        }
    }
    return S_OK;
}

// CD3DXBlt::HalveX4R4G4B4: averages two by two pixels.
HRESULT CD3DXBlt::HalveX4R4G4B4()
{
    WORD *dest = (WORD *)m_dest->m_data;
    WORD *source = (WORD *)m_source->m_data;
    WORD *end = NextRow(source, m_source->m_height * m_source->m_rowPitch);
    for (; source < end; dest = NextRow(dest, m_dest->m_rowPitch),
                         source = NextRow(source, 2 * m_source->m_rowPitch)) {
        WORD *out = dest;
        WORD *top = source;
        WORD *bottom = NextRow(source, m_source->m_rowPitch);
        WORD *rowEnd = source + m_source->m_width;
        for (; top < rowEnd; top += 2, bottom += 2) {
            UINT first = (
                top[0] & 0xf0f) + (top[1] & 0xf0f) + (bottom[0] & 0xf0f) + (bottom[1] & 0xf0f) + 0x202;
            UINT second = (
                top[0] & 0xf0) + (top[1] & 0xf0) + (bottom[0] & 0xf0) + (bottom[1] & 0xf0) + 0x20;
            first = (first >> 2) & 0xf0f;
            second = (second >> 2) & 0xf0;
            *out++ = (WORD)(first | second);
        }
    }
    return S_OK;
}

// CD3DXBlt::HalveA8L8: averages two by two pixels.
HRESULT CD3DXBlt::HalveA8L8()
{
    WORD *dest = (WORD *)m_dest->m_data;
    WORD *source = (WORD *)m_source->m_data;
    WORD *end = NextRow(source, m_source->m_height * m_source->m_rowPitch);
    for (; source < end; dest = NextRow(dest, m_dest->m_rowPitch),
                         source = NextRow(source, 2 * m_source->m_rowPitch)) {
        WORD *out = dest;
        WORD *top = source;
        WORD *bottom = NextRow(source, m_source->m_rowPitch);
        WORD *rowEnd = source + m_source->m_width;
        for (; top < rowEnd; top += 2, bottom += 2) {
            UINT first = (
                top[0] & 0xff) + (top[1] & 0xff) + (bottom[0] & 0xff) + (bottom[1] & 0xff) + 0x2;
            UINT second = (
                top[0] & 0xff00) + (top[1] & 0xff00) + (bottom[0] & 0xff00) + (bottom[1] & 0xff00) + 0x200;
            first = (first >> 2) & 0xff;
            second = (second >> 2) & 0xff00;
            *out++ = (WORD)(first | second);
        }
    }
    return S_OK;
}
