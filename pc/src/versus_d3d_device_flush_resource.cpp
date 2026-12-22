// versus_d3d_device_flush_resource.cpp -- the Direct3D render device drops one cached resource
#include "versus_d3d_device_detail.h"

// UD3DRenderDevice::FlushResource
void UD3DRenderDevice::FlushResource(unsigned __int64 CacheId)
{
    FD3DResource *Resource = GetCachedResource(CacheId);
    if (Resource)
        delete Resource;
}
