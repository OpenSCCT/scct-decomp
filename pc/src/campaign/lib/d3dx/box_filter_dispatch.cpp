// box_filter_dispatch.cpp -- D3DX: chooses the box filter for the processor

#include "box_filter.h"
#include "settings.h"

// init_BoxFilter2D_A8R8G8B8: chooses, then filters. The name is that of the same D3DX function in Versus.
LONG init_BoxFilter2D_A8R8G8B8(UINT *dst, UINT *src, UINT width, UINT height, UINT srcPitch, UINT dstPitch)
{
    if (isMMXprocessor()) {
        g_pBoxFilter2D_A8R8G8B8 = mmx_BoxFilter2D_A8R8G8B8;
        g_pBoxFilter2D_X8R8G8B8 = mmx_BoxFilter2D_A8R8G8B8;
    } else {
        g_pBoxFilter2D_A8R8G8B8 = c_BoxFilter2D_A8R8G8B8;
        g_pBoxFilter2D_X8R8G8B8 = c_BoxFilter2D_X8R8G8B8;
    }
    return g_pBoxFilter2D_A8R8G8B8(dst, src, width, height, srcPitch, dstPitch);
}

// init_BoxFilter2D_X8R8G8B8: chooses, then filters. The name is that of the same D3DX function in Versus.
LONG init_BoxFilter2D_X8R8G8B8(UINT *dst, UINT *src, UINT width, UINT height, UINT srcPitch, UINT dstPitch)
{
    if (isMMXprocessor()) {
        g_pBoxFilter2D_A8R8G8B8 = mmx_BoxFilter2D_A8R8G8B8;
        g_pBoxFilter2D_X8R8G8B8 = mmx_BoxFilter2D_A8R8G8B8;
    } else {
        g_pBoxFilter2D_A8R8G8B8 = c_BoxFilter2D_A8R8G8B8;
        g_pBoxFilter2D_X8R8G8B8 = c_BoxFilter2D_X8R8G8B8;
    }
    return g_pBoxFilter2D_X8R8G8B8(dst, src, width, height, srcPitch, dstPitch);
}
