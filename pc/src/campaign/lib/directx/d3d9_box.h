// d3d9_box.h -- D3DBOX, a block of pixels in a Direct3D 9 volume (public Direct3D 9 interface)
#ifndef CAMPAIGN_LIB_DIRECTX_D3D9_BOX_H
#define CAMPAIGN_LIB_DIRECTX_D3D9_BOX_H

#include "../../core/windows_types.h"

struct D3DBOX {
    UINT Left;
    UINT Top;
    UINT Right;
    UINT Bottom;
    UINT Front;
    UINT Back;
};

#endif
