// image_bmp_save.cpp -- D3DX 9: images written to bitmap files
//
// The names of the functions and of the structures are invented.
#include "image.h"
#include "d3dx_error.h"
#include "file_output.h"
#include "pixel_formats.h"
#define D3DFMT_A2B10G10R10 ((D3DFORMAT)31)
#define D3DFMT_A2R10G10B10 ((D3DFORMAT)35)

#include <string.h>

// How the masks of a bitmap apply.
#define BI_RGB 0
#define BI_BITFIELDS 3

// 72 dots per inch
#define PIXELS_PER_METER 2834

// The head of a bitmap in memory, BITMAPV4HEADER of Windows. The older kinds end earlier.
struct BitmapHeaderV4 {
    DWORD size;
    LONG width;
    LONG height;
    WORD planes;
    WORD bitCount;
    DWORD compression;
    DWORD imageSize;
    LONG horizontalResolution;
    LONG verticalResolution;
    DWORD colorsUsed;
    DWORD colorsImportant;
    DWORD redMask;
    DWORD greenMask;
    DWORD blueMask;
    DWORD alphaMask;
    DWORD unk_38[13];
};

// The sizes of the older kinds: without masks, with three masks and with four.
#define HEADER_SIZE 40
#define HEADER_SIZE_MASKS 52
#define HEADER_SIZE_ALPHA_MASK 56

struct BitmapColor {
    BYTE blue;
    BYTE green;
    BYTE red;
    BYTE reserved;
};

// CD3DXImage::SaveBMP: writes the image as a bitmap, with or without the head that a bitmap file has.
HRESULT CD3DXImage::SaveBMP(HANDLE file, BOOL withFileHeader)
{
    BYTE zeros[4] = {0, 0, 0, 0};
    BYTE expand2[4] = {0x00, 0x55, 0xaa, 0xff};
    BYTE expand3[8] = {0x00, 0x24, 0x49, 0x6d, 0x92, 0xb6, 0xdb, 0xff};
    BitmapFileHeader fileHeader;
    BitmapHeaderV4 header;
    BitmapColor colors[256];
    UINT colorBytes = 0;
    UINT i;

    memset(&header, 0, sizeof(header));

    switch (m_format) {
    case D3DFMT_R3G3B2:
        header.size = HEADER_SIZE;
        header.compression = BI_RGB;
        header.bitCount = 8;
        colorBytes = sizeof(colors);
        for (i = 0; i < 256; i++) {
            colors[i].red = expand3[i >> 5];
            colors[i].green = expand3[(i >> 2) & 7];
            colors[i].blue = expand2[i & 3];
            colors[i].reserved = 0;
        }
        break;
    case D3DFMT_R8G8B8:
        header.size = HEADER_SIZE;
        header.compression = BI_RGB;
        header.bitCount = 24;
        break;
    case D3DFMT_X1R5G5B5:
        header.size = HEADER_SIZE;
        header.compression = BI_RGB;
        header.bitCount = 16;
        break;
    case D3DFMT_A8R8G8B8:
    case D3DFMT_X8R8G8B8:
        header.size = HEADER_SIZE;
        header.compression = BI_RGB;
        header.bitCount = 32;
        break;
    case D3DFMT_R5G6B5:
        header.size = HEADER_SIZE_MASKS;
        header.compression = BI_BITFIELDS;
        header.bitCount = 16;
        header.redMask = 0xf800;
        header.greenMask = 0x07e0;
        header.blueMask = 0x001f;
        break;
    case D3DFMT_X4R4G4B4:
        header.size = HEADER_SIZE_MASKS;
        header.compression = BI_BITFIELDS;
        header.bitCount = 16;
        header.redMask = 0x0f00;
        header.greenMask = 0x00f0;
        header.blueMask = 0x000f;
        break;
    case D3DFMT_A1R5G5B5:
        header.size = HEADER_SIZE_ALPHA_MASK;
        header.compression = BI_BITFIELDS;
        header.bitCount = 16;
        header.redMask = 0x7c00;
        header.greenMask = 0x03e0;
        header.blueMask = 0x001f;
        header.alphaMask = 0x8000;
        break;
    case D3DFMT_A4R4G4B4:
        header.size = HEADER_SIZE_ALPHA_MASK;
        header.compression = BI_BITFIELDS;
        header.bitCount = 16;
        header.redMask = 0x0f00;
        header.greenMask = 0x00f0;
        header.blueMask = 0x000f;
        header.alphaMask = 0xf000;
        break;
    case D3DFMT_A8L8:
        header.size = HEADER_SIZE_ALPHA_MASK;
        header.compression = BI_BITFIELDS;
        header.bitCount = 16;
        header.redMask = 0x00ff;
        header.greenMask = 0x00ff;
        header.blueMask = 0x00ff;
        header.alphaMask = 0xff00;
        break;
    case D3DFMT_A8R3G3B2:
        header.size = HEADER_SIZE_ALPHA_MASK;
        header.compression = BI_BITFIELDS;
        header.bitCount = 16;
        header.redMask = 0x00e0;
        header.greenMask = 0x001c;
        header.blueMask = 0x0003;
        header.alphaMask = 0xff00;
        break;
    case D3DFMT_X8B8G8R8:
        header.size = HEADER_SIZE_MASKS;
        header.compression = BI_BITFIELDS;
        header.bitCount = 32;
        header.redMask = 0x000000ff;
        header.greenMask = 0x0000ff00;
        header.blueMask = 0x00ff0000;
        break;
    case D3DFMT_A8B8G8R8:
        header.size = HEADER_SIZE_ALPHA_MASK;
        header.compression = BI_BITFIELDS;
        header.bitCount = 32;
        header.redMask = 0x000000ff;
        header.greenMask = 0x0000ff00;
        header.blueMask = 0x00ff0000;
        header.alphaMask = 0xff000000;
        break;
    case D3DFMT_A2B10G10R10:
        header.size = HEADER_SIZE_ALPHA_MASK;
        header.compression = BI_BITFIELDS;
        header.bitCount = 32;
        header.redMask = 0x000003ff;
        header.greenMask = 0x000ffc00;
        header.blueMask = 0x3ff00000;
        header.alphaMask = 0xc0000000;
        break;
    case D3DFMT_A2R10G10B10:
        header.size = HEADER_SIZE_ALPHA_MASK;
        header.compression = BI_BITFIELDS;
        header.bitCount = 32;
        header.redMask = 0x3ff00000;
        header.greenMask = 0x000ffc00;
        header.blueMask = 0x000003ff;
        header.alphaMask = 0xc0000000;
        break;
    case D3DFMT_G16R16:
        header.size = HEADER_SIZE_MASKS;
        header.compression = BI_BITFIELDS;
        header.bitCount = 32;
        header.redMask = 0x0000ffff;
        header.greenMask = 0xffff0000;
        header.blueMask = 0x00000000;
        break;
    case D3DFMT_P8:
        header.size = HEADER_SIZE;
        header.compression = BI_RGB;
        header.bitCount = 8;
        colorBytes = sizeof(colors);
        for (i = 0; i < 256; i++) {
            colors[i].red = m_palette[i].peRed;
            colors[i].green = m_palette[i].peGreen;
            colors[i].blue = m_palette[i].peBlue;
            colors[i].reserved = 0;
        }
        break;
    case D3DFMT_L8:
        header.size = HEADER_SIZE;
        header.compression = BI_RGB;
        header.bitCount = 8;
        colorBytes = sizeof(colors);
        for (i = 0; i < 256; i++) {
            colors[i].red = (BYTE)i;
            colors[i].green = (BYTE)i;
            colors[i].blue = (BYTE)i;
            colors[i].reserved = 0;
        }
        break;
    case D3DFMT_L16:
        header.size = HEADER_SIZE_MASKS;
        header.compression = BI_BITFIELDS;
        header.bitCount = 16;
        header.redMask = 0xffff;
        header.greenMask = 0xffff;
        header.blueMask = 0xffff;
        break;
    default:
        return E_FAIL;
    }

    UINT bytesPerPixel = header.bitCount >> 3;
    header.width = m_width;
    header.height = m_height;
    UINT rowBytes = m_width * bytesPerPixel;
    UINT rowPitch = (rowBytes + 3) & ~3;
    header.planes = 1;
    header.horizontalResolution = PIXELS_PER_METER;
    header.verticalResolution = PIXELS_PER_METER;

    UINT headerBytes = header.size;
    UINT fileBytes = sizeof(fileHeader) + headerBytes + colorBytes + m_height * rowPitch;
    UINT padding = ((fileBytes + 3) & ~3) - fileBytes;

    memset(&fileHeader, 0, sizeof(fileHeader));
    fileHeader.type = 'MB';
    fileHeader.size = fileBytes + padding;
    fileHeader.offset = sizeof(fileHeader) + header.size + colorBytes;

    DWORD written;
    if (withFileHeader) {
        WriteFile(file, &fileHeader, sizeof(fileHeader), &written, 0);
    }
    if (headerBytes) {
        WriteFile(file, &header, headerBytes, &written, 0);
    }
    if (colorBytes) {
        WriteFile(file, colors, colorBytes, &written, 0);
    }

    const BYTE *first = m_data + m_box.Top * m_rowPitch + m_box.Left * bytesPerPixel;
    const BYTE *row = first + (m_height - 1) * m_rowPitch;
    while (row >= first) {
        WriteFile(file, row, rowBytes, &written, 0);
        if (rowBytes < rowPitch) {
            WriteFile(file, zeros, rowPitch - rowBytes, &written, 0);
        }
        row -= m_rowPitch;
    }
    if (padding) {
        WriteFile(file, zeros, padding, &written, 0);
    }
    return S_OK;
}
