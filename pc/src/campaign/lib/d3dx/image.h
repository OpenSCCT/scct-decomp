// image.h -- D3DX 9: an image in memory with its smaller levels and its further faces
//
// The name CD3DXImage and that of its function LoadBMP are those of the library's own object. The other names
// are invented.
#ifndef CAMPAIGN_LIB_D3DX_IMAGE_H
#define CAMPAIGN_LIB_D3DX_IMAGE_H

#include "../directx/d3d9_volume.h"
#include "pixel_codec.h"

enum D3DXIMAGE_FILEFORMAT {
    D3DXIFF_BMP = 0,
    D3DXIFF_JPG = 1,
    D3DXIFF_TGA = 2,
    D3DXIFF_PNG = 3,
    D3DXIFF_DDS = 4,
    D3DXIFF_PPM = 5,
    D3DXIFF_DIB = 6
};

// The head of a bitmap file, BITMAPFILEHEADER of Windows.
#pragma pack(push, 2)
struct BitmapFileHeader {
    WORD type;
    DWORD size;
    WORD reserved1;
    WORD reserved2;
    DWORD offset;
};
#pragma pack(pop)

struct D3DXIMAGE_INFO {
    UINT Width;
    UINT Height;
    UINT Depth;
    UINT MipLevels;
    D3DFORMAT Format;
    D3DRESOURCETYPE ResourceType;
    D3DXIMAGE_FILEFORMAT ImageFileFormat;
};

class CD3DXImage {
public:
    CD3DXImage();
    ~CD3DXImage();

    HRESULT Load(const void *data, UINT size, D3DXIMAGE_INFO *info, BOOL loadPixels);
    HRESULT Attach(const D3DX_BLT *blt);
    HRESULT Save(const void *name, D3DXIMAGE_FILEFORMAT fileFormat, BOOL wide);

    HRESULT LoadBMP(const void *data, UINT size);
    HRESULT LoadJPG(const void *data, UINT size);
    HRESULT LoadTGA(const void *data, UINT size);
    HRESULT LoadPNG(const void *data, UINT size);
    HRESULT LoadDDS(const void *data, UINT size);
    HRESULT LoadPPM(const void *data, UINT size);
    HRESULT LoadDIB(const void *data, UINT size);
    HRESULT SaveBMP(HANDLE file, BOOL header);
    HRESULT SaveJPG(HANDLE file);
    HRESULT SaveDDS(HANDLE file);

    int m_format;
    BYTE *m_data;
    PALETTEENTRY *m_palette;
    UINT m_width;
    UINT m_height;
    UINT m_depth;
    D3DBOX m_box;
    UINT m_rowPitch;
    UINT m_slicePitch;
    BOOL m_ownsData;
    BOOL m_ownsPalette;
    BOOL m_loadPixels;
    D3DRESOURCETYPE m_resourceType;
    D3DXIMAGE_FILEFORMAT m_fileFormat;
    CD3DXImage *m_nextLevel;
    CD3DXImage *m_nextFace;
};

#endif
