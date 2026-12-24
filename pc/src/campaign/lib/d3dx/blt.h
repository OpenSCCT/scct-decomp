// blt.h -- D3DX 9: the copy between two surfaces of any formats
//
// The name CD3DXBlt is that of the library's own object. The other names are invented.
#ifndef CAMPAIGN_LIB_D3DX_BLT_H
#define CAMPAIGN_LIB_D3DX_BLT_H

#include "pixel_codec.h"

class CD3DXBlt {
public:
    CD3DXBlt();
    ~CD3DXBlt();

    HRESULT Blt(D3DX_BLT *dest, D3DX_BLT *source, DWORD filter);

    // The ways to copy, from the narrowest to the most general. Each fails where it does not apply.
    HRESULT CopySame();
    HRESULT CopySameSize();
    HRESULT CopyNoFilter();
    HRESULT CopyPoint();
    HRESULT CopyBox2D();
    HRESULT CopyBox3D();
    HRESULT CopyLinear2D();
    HRESULT CopyLinear3D();
    HRESULT CopyTriangle2D();
    HRESULT CopyTriangle3D();

    // Copies whole blocks of a compressed format.
    HRESULT CopyBlocks();

    // Halve a picture without decoding its pixels, one for each format.
    HRESULT HalveA8R8G8B8();
    HRESULT HalveX8R8G8B8();
    HRESULT HalveR5G6B5();
    HRESULT HalveX1R5G5B5();
    HRESULT HalveA1R5G5B5();
    HRESULT HalveA4R4G4B4();
    HRESULT HalveR3G3B2();
    HRESULT HalveL8();
    HRESULT HalveA8R3G3B2();
    HRESULT HalveX4R4G4B4();
    HRESULT HalveA8L8();
    HRESULT HalveA4L4();

    CD3DXCodec *m_source;
    CD3DXCodec *m_dest;
    DWORD m_filter;
};

#endif
