// stencil_modes.cpp -- how the Direct3D render interface marks surfaces in the stencil buffer
#include "d3d_render_device.h"

// FD3DRenderInterface::SetStencilMode: chooses what the next surfaces write to the stencil buffer and where they are
// drawn. A mirrored view keeps the stencil test for its mirror.
void FD3DRenderInterface::SetStencilMode(INT Mode)
{
    if (bMirrored)
        return;
    UD3DRenderDevice *Device = RenDev;
    switch (Mode) {
    case 0:
        StencilBit = 1;
        Device->SetRenderState(D3DSI_StencilRef, 5);
        Device->SetRenderState(D3DSI_StencilMask, 12);
        Device->SetRenderState(D3DSI_StencilWriteMask, StencilBit);
        Device->SetRenderState(D3DSI_StencilPass, D3DSTENCILOP_REPLACE);
        Device->SetRenderState(D3DSI_StencilFunc, unk_488 ? D3DCMP_EQUAL : D3DCMP_GREATER);
        break;
    case 1:
        Device->SetRenderState(D3DSI_StencilRef, unk_488 ? 4 : 0);
        Device->SetRenderState(D3DSI_StencilMask, 5);
        Device->SetRenderState(D3DSI_StencilPass, D3DSTENCILOP_KEEP);
        Device->SetRenderState(D3DSI_StencilFunc, D3DCMP_EQUAL);
        break;
    case 2:
        StencilBit = 5;
        Device->SetRenderState(D3DSI_StencilRef, 5);
        Device->SetRenderState(D3DSI_StencilWriteMask, StencilBit);
        Device->SetRenderState(D3DSI_StencilPass, D3DSTENCILOP_REPLACE);
        Device->SetRenderState(D3DSI_StencilFunc, D3DCMP_ALWAYS);
        break;
    case 3:
        StencilBit = 4;
        Device->SetRenderState(D3DSI_StencilRef, 4);
        Device->SetRenderState(D3DSI_StencilWriteMask, StencilBit);
        Device->SetRenderState(D3DSI_StencilPass, D3DSTENCILOP_REPLACE);
        Device->SetRenderState(D3DSI_StencilFunc, D3DCMP_ALWAYS);
        break;
    case 4:
        StencilBit = 8;
        Device->SetRenderState(D3DSI_StencilRef, 12);
        Device->SetRenderState(D3DSI_StencilMask, 4);
        Device->SetRenderState(D3DSI_StencilWriteMask, StencilBit);
        Device->SetRenderState(D3DSI_StencilPass, D3DSTENCILOP_REPLACE);
        Device->SetRenderState(D3DSI_StencilFunc, unk_488 ? D3DCMP_EQUAL : D3DCMP_NOTEQUAL);
        break;
    case 5:
        StencilBit = 8;
        Device->SetRenderState(D3DSI_StencilRef, 8);
        Device->SetRenderState(D3DSI_StencilMask, 8);
        Device->SetRenderState(D3DSI_StencilWriteMask, StencilBit);
        Device->SetRenderState(D3DSI_StencilPass, D3DSTENCILOP_INVERT);
        Device->SetRenderState(D3DSI_StencilFunc, D3DCMP_EQUAL);
        break;
    case 6:
        StencilBit = 8;
        Device->SetRenderState(D3DSI_StencilRef, 8);
        Device->SetRenderState(D3DSI_StencilMask, 8);
        Device->SetRenderState(D3DSI_StencilWriteMask, StencilBit);
        Device->SetRenderState(D3DSI_StencilPass, D3DSTENCILOP_ZERO);
        Device->SetRenderState(D3DSI_StencilFunc, D3DCMP_EQUAL);
        break;
    case 7:
        StencilBit = 2;
        Device->SetRenderState(D3DSI_StencilRef, 6);
        Device->SetRenderState(D3DSI_StencilMask, 4);
        Device->SetRenderState(D3DSI_StencilWriteMask, StencilBit);
        Device->SetRenderState(D3DSI_StencilPass, D3DSTENCILOP_REPLACE);
        Device->SetRenderState(D3DSI_StencilFunc, unk_488 ? D3DCMP_EQUAL : D3DCMP_NOTEQUAL);
        break;
    case 8:
        StencilBit = 2;
        Device->SetRenderState(D3DSI_StencilRef, 2);
        Device->SetRenderState(D3DSI_StencilMask, 2);
        Device->SetRenderState(D3DSI_StencilPass, D3DSTENCILOP_KEEP);
        Device->SetRenderState(D3DSI_StencilFunc, D3DCMP_EQUAL);
        break;
    case 9:
        StencilBit = 0;
        Device->SetRenderState(D3DSI_StencilRef, 1);
        Device->SetRenderState(D3DSI_StencilWriteMask, 3);
        Device->SetRenderState(D3DSI_StencilPass, D3DSTENCILOP_REPLACE);
        Device->SetRenderState(D3DSI_StencilFunc, D3DCMP_NOTEQUAL);
        break;
    case 10:
        StencilBit = 1;
        Device->SetRenderState(D3DSI_StencilWriteMask, StencilBit);
        Device->SetRenderState(D3DSI_StencilFunc, D3DCMP_ALWAYS);
        break;
    default:
        break;
    }
    StencilMode = Mode;
}
