// d3d_format_bits.h -- the size of a texel
#ifndef CAMPAIGN_D3D_D3D_FORMAT_BITS_H
#define CAMPAIGN_D3D_D3D_FORMAT_BITS_H

#include "../../unreal_types.h"
#include "../lib/directx/d3d9_device.h"

// GetFormatBits: the bits that one texel of a format takes. Each file has a copy of its own. The name is invented.
static INT GetFormatBits(D3DFORMAT Format)
{
    switch (Format) {
    case D3DFMT_R8G8B8:
        return 24;
    case D3DFMT_A8R8G8B8:
    case D3DFMT_X8R8G8B8:
    case D3DFMT_X8L8V8U8:
    case D3DFMT_Q8W8V8U8:
    case D3DFMT_V16U16:
    case D3DFMT_D32:
    case D3DFMT_D24S8:
    case D3DFMT_D24X8:
    case D3DFMT_D24X4S4:
        return 32;
    case D3DFMT_R5G6B5:
    case D3DFMT_X1R5G5B5:
    case D3DFMT_A1R5G5B5:
    case D3DFMT_A4R4G4B4:
    case D3DFMT_A8R3G3B2:
    case D3DFMT_X4R4G4B4:
    case D3DFMT_A8P8:
    case D3DFMT_A8L8:
    case D3DFMT_V8U8:
    case D3DFMT_L6V5U5:
    case D3DFMT_D16_LOCKABLE:
    case D3DFMT_D15S1:
    case D3DFMT_D16:
        return 16;
    case D3DFMT_R3G3B2:
    case D3DFMT_A8:
    case D3DFMT_P8:
    case D3DFMT_L8:
    case D3DFMT_A4L4:
    case D3DFMT_DXT3:
    case D3DFMT_DXT5:
        return 8;
    case D3DFMT_DXT1:
        return 4;
    }
    return 0;
}

#endif // CAMPAIGN_D3D_D3D_FORMAT_BITS_H
