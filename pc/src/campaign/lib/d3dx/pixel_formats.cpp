// pixel_formats.cpp -- D3DX 9: looks up pixel formats and chooses the one that loses least
//
// All names are invented.
#include "pixel_formats.h"
#include "debug_mute.h"

// Whether pixels of one kind can become pixels of another.
extern BOOL g_KindConverts[5][5];    // 0x1115de50

// FindPixelFormat: what is known about a format.
const PixelFormatInfo *__stdcall FindPixelFormat(int format)
{
    for (const PixelFormatInfo *info = g_PixelFormats; info < g_PixelFormatsEnd; info++) {
        if (format == info->format) {
            return info;
        }
    }
    return &g_UnknownPixelFormat;
}

// FormatDistance: how much a format loses or wastes compared with the wanted one, -1 if it does not fit at all.
static UINT FormatDistance(const PixelFormatInfo *wanted, const PixelFormatInfo *info)
{
    if (!g_KindConverts[wanted->kind][info->kind]) {
        return (UINT)-1;
    }

    UINT distance = 0;
    UINT channels = 0;
    for (UINT i = 0; i < 5; i++) {
        if (wanted->channelBits[i] > 0) {
            channels++;
        }
        if (wanted->channelBits[i] < info->channelBits[i]) {
            if (wanted->channelBits[i] == 0) {
                distance += 0x100;
            } else {
                distance += info->channelBits[i] - wanted->channelBits[i];
            }
        } else if (wanted->channelBits[i] > info->channelBits[i]) {
            if (info->channelBits[i] == 0) {
                distance += 0x1000000;
            } else {
                distance += (wanted->channelBits[i] - info->channelBits[i]) << 16;
            }
        }
    }

    if (channels == distance >> 24) {
        return (UINT)-1;
    }
    return distance;
}

// ClosestListedFormat: the format of a list that ends with 0 that is closest to the wanted one.
int __stdcall ClosestListedFormat(const int *formats, const PALETTEENTRY *palette,
                                  const PixelFormatInfo *wanted)
{
    UINT best = (UINT)-1;
    const PixelFormatInfo *closest = &g_UnknownPixelFormat;

    for (const int *format = formats; *format; format++) {
        const PixelFormatInfo *info = FindPixelFormat(*format);
        if (info->format == 0) {
            continue;
        }
        if (info->kind == 1 && !palette) {
            continue;
        }
        if (wanted->format == info->format) {
            return wanted->format;
        }
        UINT distance = FormatDistance(wanted, info);
        if (distance == (UINT)-1 || distance > best) {
            continue;
        }
        if (distance == best && info->bitsPerPixel >= closest->bitsPerPixel) {
            continue;
        }
        best = distance;
        closest = info;
    }
    return closest->format;
}

// ClosestDeviceFormat: the format that a device supports for a use that is closest to the wanted one.
int __stdcall ClosestDeviceFormat(IDirect3DDevice9 *device, DWORD usage, D3DRESOURCETYPE type,
                                  const PixelFormatInfo *wanted)
{
    IDirect3D9 *direct3D = 0;
    D3DCAPS9 caps;
    D3DDISPLAYMODE mode;
    D3DDEVICE_CREATION_PARAMETERS parameters;

    MuteDirect3D(1);
    if (device) {
        device->GetDirect3D(&direct3D);
        device->GetDeviceCaps(&caps);
        device->GetDisplayMode(0, &mode);
        if (usage & D3DUSAGE_QUERY_VERTEXTEXTURE) {
            device->GetCreationParameters(&parameters);
            if (parameters.BehaviorFlags & D3DCREATE_SOFTWARE_VERTEXPROCESSING) {
                usage |= D3DUSAGE_SOFTWAREPROCESSING;
            }
        }
    }

    UINT best = (UINT)-1;
    const PixelFormatInfo *closest = &g_UnknownPixelFormat;
    for (const PixelFormatInfo *info = g_PixelFormats; info < g_PixelFormatsEnd; info++) {
        if (info->format == 0) {
            continue;
        }
        if (direct3D && FAILED(direct3D->CheckDeviceFormat(caps.AdapterOrdinal, caps.DeviceType, mode.Format,
                                                           usage, type, (D3DFORMAT)info->format))) {
            continue;
        }
        if (wanted->format == info->format) {
            closest = info;
            break;
        }
        if (!info->convertible) {
            continue;
        }
        UINT distance = FormatDistance(wanted, info);
        if (distance == (UINT)-1 || distance > best) {
            continue;
        }
        if (distance == best && info->bitsPerPixel >= closest->bitsPerPixel) {
            continue;
        }
        best = distance;
        closest = info;
    }

    if (direct3D) {
        direct3D->Release();
        direct3D = 0;
    }
    MuteDirect3D(0);
    return closest->format;
}

// PublicPixelFormat: the format of the public interface for one that only the library knows.
D3DFORMAT __stdcall PublicPixelFormat(int format)
{
    switch (format) {
    case '61LA':
        return D3DFMT_A8L8;
    case '61R ':
        return D3DFMT_R8G8B8;
    }
    return (D3DFORMAT)format;
}
