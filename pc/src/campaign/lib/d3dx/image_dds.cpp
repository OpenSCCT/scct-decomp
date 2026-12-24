// image_dds.cpp -- D3DX 9: images in DirectDraw surface files
//
// The names of the functions and of the structures are invented.
#include "image.h"
#include "d3dx_error.h"
#include "file_output.h"
#include "pixel_formats.h"

#include <string.h>

// "DDS "
#define DDS_MAGIC 0x20534444

// Which parts of the head hold a value.
#define DDSD_CAPS 0x1
#define DDSD_HEIGHT 0x2
#define DDSD_WIDTH 0x4
#define DDSD_PIXELFORMAT 0x1000
#define DDSD_MIPMAPCOUNT 0x20000
#define DDSD_DEPTH 0x800000

#define DDPF_ALPHAPIXELS 0x1
#define DDPF_ALPHA 0x2
#define DDPF_PALETTEINDEXED8 0x20

#define DDSCAPS_ALPHA 0x2
#define DDSCAPS_COMPLEX 0x8
#define DDSCAPS_PALETTE 0x100
#define DDSCAPS_TEXTURE 0x1000
#define DDSCAPS_MIPMAP 0x400000

#define DDSCAPS2_CUBEMAP 0x200
#define DDSCAPS2_CUBEMAP_ALLFACES 0xfc00
#define DDSCAPS2_VOLUME 0x200000

struct DdsPixelFormat {
    DWORD size;
    DWORD flags;
    DWORD fourCC;
    DWORD bitsPerPixel;
    DWORD redMask;
    DWORD greenMask;
    DWORD blueMask;
    DWORD alphaMask;
};

struct DdsHeader {
    DWORD size;
    DWORD flags;
    DWORD height;
    DWORD width;
    DWORD pitch;
    DWORD depth;
    DWORD mipLevels;
    DWORD unk_1c[11];
    DdsPixelFormat pixelFormat;
    DWORD caps;
    DWORD caps2;
    DWORD unk_70[3];
};

// How the head of a file describes a format.
struct DdsFormatEntry {
    int format;
    DdsPixelFormat pixelFormat;
};

extern const DdsFormatEntry g_DdsFormatEntries[];    // 0x111d6eb8

// FindFormatEntry: the entry of a format, or the empty one at the end.
static const DdsFormatEntry *FindFormatEntry(int format)
{
    const DdsFormatEntry *entry;
    for (entry = g_DdsFormatEntries; entry->format; entry++) {
        if (entry->format == format) {
            break;
        }
    }
    return entry;
}

// CD3DXImage::SaveDDS: writes the image with all its levels and faces.
HRESULT CD3DXImage::SaveDDS(HANDLE file)
{
    const CD3DXImage *image;
    UINT levels = 0;
    for (image = this; image; image = image->m_nextLevel) {
        levels++;
    }

    const DdsFormatEntry *entry = FindFormatEntry(m_format);
    if (!entry->format) {
        return E_FAIL;
    }
    const PixelFormatInfo *info = FindPixelFormat(m_format);
    UINT bytesPerPixel = info->bitsPerPixel >> 3;

    DWORD written;
    DWORD magic = DDS_MAGIC;
    WriteFile(file, &magic, sizeof(magic), &written, 0);

    DdsHeader header;
    memset(&header, 0, sizeof(header));
    header.size = sizeof(header);
    header.flags = DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH | DDSD_PIXELFORMAT;
    header.height = m_height;
    header.width = m_width;
    header.pixelFormat = entry->pixelFormat;
    header.caps = DDSCAPS_TEXTURE;
    if (entry->pixelFormat.flags & (DDPF_ALPHAPIXELS | DDPF_ALPHA)) {
        header.caps |= DDSCAPS_ALPHA;
    }
    if (entry->pixelFormat.flags & DDPF_PALETTEINDEXED8) {
        header.caps |= DDSCAPS_PALETTE;
    }
    if (m_nextLevel) {
        header.caps |= DDSCAPS_MIPMAP | DDSCAPS_COMPLEX;
        header.flags |= DDSD_MIPMAPCOUNT;
        header.mipLevels = levels;
    }
    if (m_nextFace) {
        header.caps |= DDSCAPS_COMPLEX;
        header.caps2 |= DDSCAPS2_CUBEMAP | DDSCAPS2_CUBEMAP_ALLFACES;
    }
    if (m_depth > 1) {
        header.flags |= DDSD_DEPTH;
        header.caps2 |= DDSCAPS2_VOLUME;
        header.depth = m_depth;
    }
    WriteFile(file, &header, sizeof(header), &written, 0);
    if (info->kind == 1) {
        WriteFile(file, m_palette, 256 * sizeof(PALETTEENTRY), &written, 0);
    }

    for (const CD3DXImage *face = this; face; face = face->m_nextFace) {
        for (image = face; image; image = image->m_nextLevel) {
            for (UINT slice = 0; slice < image->m_depth; slice++) {
                for (UINT row = 0; row < image->m_height; row++) {
                    const BYTE *data;
                    UINT count;
                    switch (m_format) {
                    case D3DFMT_DXT1:
                        data = image->m_data + ((image->m_box.Left >> 2) * 8)
                             + ((image->m_box.Top + row) >> 2) * image->m_rowPitch
                             + (image->m_box.Front + slice) * image->m_slicePitch;
                        count = ((image->m_width + 3) >> 2) * 8;
                        row += 3;
                        break;
                    case D3DFMT_DXT2:
                    case D3DFMT_DXT3:
                    case D3DFMT_DXT4:
                    case D3DFMT_DXT5:
                        data = image->m_data + ((image->m_box.Left >> 2) * 16)
                             + ((image->m_box.Top + row) >> 2) * image->m_rowPitch
                             + (image->m_box.Front + slice) * image->m_slicePitch;
                        count = ((image->m_width + 3) >> 2) * 16;
                        row += 3;
                        break;
                    case D3DFMT_UYVY:
                    case D3DFMT_YUY2:
                    case D3DFMT_R8G8_B8G8:
                    case D3DFMT_G8R8_G8B8:
                        data = image->m_data + image->m_box.Left * bytesPerPixel
                             + (image->m_box.Top + row) * image->m_rowPitch
                             + (image->m_box.Front + slice) * image->m_slicePitch;
                        count = ((image->m_width + 1) >> 1) * 4;
                        break;
                    default:
                        data = image->m_data + image->m_box.Left * bytesPerPixel
                             + (image->m_box.Top + row) * image->m_rowPitch
                             + (image->m_box.Front + slice) * image->m_slicePitch;
                        count = image->m_width * bytesPerPixel;
                        break;
                    }
                    WriteFile(file, data, count, &written, 0);
                }
            }
        }
    }
    return S_OK;
}
