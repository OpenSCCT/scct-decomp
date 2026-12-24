// pixel_formats.h -- D3DX 9: what the library knows about each pixel format
//
// All names are invented.
#ifndef CAMPAIGN_LIB_D3DX_PIXEL_FORMATS_H
#define CAMPAIGN_LIB_D3DX_PIXEL_FORMATS_H

#include "../directx/d3d9_volume.h"

#define D3DFMT_R8G8B8 ((D3DFORMAT)20)
#define D3DFMT_A8B8G8R8 ((D3DFORMAT)32)
#define D3DFMT_X8B8G8R8 ((D3DFORMAT)33)
#define D3DFMT_DXT2 ((D3DFORMAT)0x32545844)
#define D3DFMT_DXT4 ((D3DFORMAT)0x34545844)
#define D3DFMT_UYVY ((D3DFORMAT)0x59565955)
#define D3DFMT_YUY2 ((D3DFORMAT)0x32595559)
#define D3DFMT_R8G8_B8G8 ((D3DFORMAT)0x47424752)
#define D3DFMT_G8R8_G8B8 ((D3DFORMAT)0x42475247)
#define D3DUSAGE_SOFTWAREPROCESSING 0x10
#define D3DUSAGE_QUERY_VERTEXTEXTURE 0x100000
#define D3DCREATE_SOFTWARE_VERTEXPROCESSING 0x20

struct PixelFormatInfo {
    int format;
    int kind;                 // 1: colours of a palette
    UINT bitsPerPixel;
    UINT channelBits[5];
    BOOL convertible;
};

extern PixelFormatInfo g_UnknownPixelFormat;    // 0x1115d620
extern PixelFormatInfo g_PixelFormats[];        // 0x1115d648
extern PixelFormatInfo *g_PixelFormatsEnd;      // 0x111d6b54

const PixelFormatInfo *__stdcall FindPixelFormat(int format);
int __stdcall ClosestListedFormat(const int *formats, const PALETTEENTRY *palette,
                                  const PixelFormatInfo *wanted);
int __stdcall ClosestDeviceFormat(IDirect3DDevice9 *device, DWORD usage, D3DRESOURCETYPE type,
                                  const PixelFormatInfo *wanted);
D3DFORMAT __stdcall PublicPixelFormat(int format);

#endif
