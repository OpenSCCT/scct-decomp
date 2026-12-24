// image.cpp -- D3DX 9: makes, loads and saves an image in memory (cd3dximage.obj)
//
// The name CD3DXImage::LoadBMP is the library's own. The others are invented.
#include "image.h"
#include "blt.h"
#include "d3dx_error.h"
#include "mapped_file.h"
#include "pixel_formats.h"
#include "surface_api.h"

#include <string.h>

// The formats that each kind of file can hold.
extern const int g_BmpFormats[];    // 0x111d6da0
extern const int g_JpgFormats[];    // 0x111d6d98
extern const int g_DdsFormats[];    // 0x111d6df0

// CD3DXImage::CD3DXImage: starts without pixels.
CD3DXImage::CD3DXImage()
{
    m_format = 0;
    m_data = 0;
    m_palette = 0;
    m_ownsData = 0;
    m_ownsPalette = 0;
    m_nextLevel = 0;
    m_nextFace = 0;
}

// CD3DXImage::~CD3DXImage: gives the pixels, the smaller levels and the other faces back.
CD3DXImage::~CD3DXImage()
{
    if (m_data && m_ownsData) {
        delete m_data;
    }
    if (m_palette && m_ownsPalette) {
        delete m_palette;
    }
    delete m_nextLevel;
    delete m_nextFace;
}

// CD3DXImage::Attach: takes the pixels of one side of a copy without owning them.
HRESULT CD3DXImage::Attach(const D3DX_BLT *blt)
{
    if (m_data && m_ownsData) {
        delete m_data;
    }
    if (m_palette && m_ownsPalette) {
        delete m_palette;
    }

    m_format = blt->format;
    m_data = blt->data;
    m_palette = (PALETTEENTRY *)blt->palette;
    m_box = blt->box;
    m_rowPitch = blt->rowPitch;
    m_slicePitch = blt->slicePitch;

    switch (m_format) {
    case D3DFMT_DXT1:
    case D3DFMT_DXT2:
    case D3DFMT_DXT3:
    case D3DFMT_DXT4:
    case D3DFMT_DXT5:
        m_box.Left &= ~3;
        m_box.Top &= ~3;
        break;
    case D3DFMT_UYVY:
    case D3DFMT_YUY2:
    case D3DFMT_R8G8_B8G8:
    case D3DFMT_G8R8_G8B8:
        m_box.Left &= ~1;
        break;
    }

    m_width = m_box.Right - m_box.Left;
    m_height = m_box.Bottom - m_box.Top;
    m_depth = m_box.Back - m_box.Front;
    m_ownsData = 0;
    m_ownsPalette = 0;
    return S_OK;
}

// CD3DXImage::Save: writes the image to a file in one of the formats that the kind of file allows.
HRESULT CD3DXImage::Save(const void *name, D3DXIMAGE_FILEFORMAT fileFormat, BOOL wide)
{
    CD3DXFile file;
    const int *formats;

    switch (fileFormat) {
    case D3DXIFF_BMP:
        formats = g_BmpFormats;
        break;
    case D3DXIFF_JPG:
        formats = g_JpgFormats;
        break;
    case D3DXIFF_TGA:
    case D3DXIFF_PNG:
    case D3DXIFF_PPM:
        return D3DERR_INVALIDCALL;
    case D3DXIFF_DDS:
        formats = g_DdsFormats;
        break;
    case D3DXIFF_DIB:
        formats = g_BmpFormats;
        break;
    default:
        return D3DERR_INVALIDCALL;
    }

    int format = ClosestListedFormat(formats, m_palette, FindPixelFormat(m_format));
    if (!format) {
        return D3DERR_INVALIDCALL;
    }

    if (format != m_format) {
        CD3DXBlt blt;
        D3DX_BLT from;
        D3DX_BLT to;
        UINT bytesPerPixel = FindPixelFormat(format)->bitsPerPixel >> 3;

        for (CD3DXImage *face = this; face; face = face->m_nextFace) {
            for (CD3DXImage *level = face; level; level = level->m_nextLevel) {
                BYTE *data = new BYTE[level->m_width * level->m_height * bytesPerPixel * level->m_depth];
                if (!data) {
                    return E_OUTOFMEMORY;
                }

                from.data = level->m_data;
                from.format = level->m_format;
                from.rowPitch = level->m_rowPitch;
                from.slicePitch = level->m_slicePitch;
                from.size = level->m_box;
                from.box = level->m_box;
                from.colorKey = 0;
                from.dither = 1;
                from.palette = level->m_palette;

                to.data = data;
                to.format = format;
                to.rowPitch = level->m_width * bytesPerPixel;
                to.slicePitch = level->m_width * level->m_height * bytesPerPixel;
                to.size.Left = 0;
                to.size.Top = 0;
                to.size.Right = level->m_width;
                to.size.Bottom = level->m_height;
                to.size.Front = 0;
                to.size.Back = level->m_depth;
                to.box = to.size;
                to.colorKey = 0;
                to.dither = 1;
                to.palette = level->m_palette;

                HRESULT hr = blt.Blt(&to, &from, D3DX_FILTER_NONE | D3DX_FILTER_DITHER);
                if (FAILED(hr)) {
                    delete data;
                    return hr;
                }

                if (level->m_data && level->m_ownsData) {
                    delete level->m_data;
                    level->m_data = 0;
                }
                level->m_format = format;
                level->m_data = data;
                level->m_box = to.box;
                level->m_rowPitch = to.rowPitch;
                level->m_slicePitch = to.slicePitch;
                level->m_ownsData = 1;
            }
        }
    }

    HRESULT hr = file.Create(name, wide);
    if (FAILED(hr)) {
        return hr;
    }

    switch (fileFormat) {
    case D3DXIFF_BMP:
        hr = SaveBMP(file.m_file, 1);
        break;
    case D3DXIFF_DIB:
        hr = SaveBMP(file.m_file, 0);
        break;
    case D3DXIFF_JPG:
        hr = SaveJPG(file.m_file);
        break;
    case D3DXIFF_DDS:
        hr = SaveDDS(file.m_file);
        break;
    default:
        hr = E_NOTIMPL;
        break;
    }
    if (FAILED(hr)) {
        return hr;
    }
    return S_OK;
}

// CD3DXImage::LoadBMP: reads a bitmap file, which is the header of the file and then a bitmap in memory.
HRESULT CD3DXImage::LoadBMP(const void *data, UINT size)
{
    const BitmapFileHeader *header = (const BitmapFileHeader *)data;

    if (size < sizeof(BitmapFileHeader) || header->type != 'MB' || header->size > size) {
        return E_FAIL;
    }
    return LoadDIB(header + 1, size - sizeof(BitmapFileHeader));
}

// CD3DXImage::Load: tries each kind of file in turn and describes what it found.
// FAKEMATCH: the original calls the deleting destructor here without this pragma. What keeps the compiler
// from expanding it is not known.
#pragma inline_depth(0)
HRESULT CD3DXImage::Load(const void *data, UINT size, D3DXIMAGE_INFO *info, BOOL loadPixels)
{
    if (!data || !size) {
        return D3DERR_INVALIDCALL;
    }
    if (!info && !loadPixels) {
        return S_OK;
    }

    D3DXIMAGE_FILEFORMAT fileFormats[7] = {D3DXIFF_BMP, D3DXIFF_PPM, D3DXIFF_DDS, D3DXIFF_JPG,
                                           D3DXIFF_PNG, D3DXIFF_TGA, D3DXIFF_DIB};
    HRESULT hr;
    UINT i;

    for (i = 0; i < 7; i++) {
        m_loadPixels = loadPixels;
        m_resourceType = D3DRTYPE_TEXTURE;
        m_fileFormat = fileFormats[i];

        switch (m_fileFormat) {
        case D3DXIFF_BMP:
            hr = LoadBMP(data, size);
            break;
        case D3DXIFF_JPG:
            hr = LoadJPG(data, size);
            break;
        case D3DXIFF_TGA:
            hr = LoadTGA(data, size);
            break;
        case D3DXIFF_PNG:
            hr = LoadPNG(data, size);
            break;
        case D3DXIFF_DDS:
            hr = LoadDDS(data, size);
            break;
        case D3DXIFF_PPM:
            hr = LoadPPM(data, size);
            break;
        case D3DXIFF_DIB:
            hr = LoadDIB(data, size);
            break;
        }
        if (SUCCEEDED(hr)) {
            break;
        }

        if (m_data && m_ownsData) {
            delete m_data;
        }
        if (m_palette && m_ownsPalette) {
            delete m_palette;
        }
        delete m_nextLevel;
        delete m_nextFace;
        m_data = 0;
        m_palette = 0;
        m_ownsData = 0;
        m_ownsPalette = 0;
        m_nextLevel = 0;
        m_nextFace = 0;
    }
    if (i == 7) {
        return D3DXERR_INVALIDDATA;
    }

    if (info) {
        memset(info, 0, sizeof(*info));
        info->Width = m_width;
        info->Height = m_height;
        info->Depth = m_depth;
        info->MipLevels = 1;
        info->Format = PublicPixelFormat(m_format);
        info->ResourceType = m_resourceType;
        info->ImageFileFormat = m_fileFormat;
        for (CD3DXImage **level = &m_nextLevel; *level; level = &(*level)->m_nextLevel) {
            info->MipLevels++;
        }
    }

    for (CD3DXImage *face = this; face; face = face->m_nextFace) {
        for (CD3DXImage *level = face; level; level = level->m_nextLevel) {
            level->m_box.Left = 0;
            level->m_box.Top = 0;
            level->m_box.Right = level->m_width;
            level->m_box.Bottom = level->m_height;
            level->m_box.Front = 0;
            level->m_box.Back = level->m_depth;
        }
    }
    return S_OK;
}
#pragma inline_depth()
